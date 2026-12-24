/* FILE 2 ONLY | game > enemies > common > fall_fade_wait_f2.c */
/* Three enemy actions, File 2: a fall, a fade-out, and idling with a random animation.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "enemy.h"
#include "gamedecl.h"
#include "game_player_f2_decls.h"
#include "player_21_f2_decls.h"

s32 Actor_AdvanceMotionTracks(ActorF2 *a, f32 speed);
void Actor_SetTrackRestartMarks(ActorF2 *a);
void func_006F7500(ActorF2 *a, s32 motion, f32 start);
void Enemy_SendChangedMessage(ActorF2 *a, s32 cmd, s32 slot, s32 val);
s32 Enemy_PickTarget(ActorF2 *a, s32 range);
void Enemy_GoAfterTarget(ActorF2 *a);
void Enemy_PickNextIdleStep(ActorF2 *a);

/* An enemy falls to the floor.

   What the player sees: the enemy falls, speeding up, lands and gets up.
   When the game runs it: once a frame while the enemy is in this action.
   In: a, the enemy. Out: nothing; at the end it goes to action 1, step 8.

   The pieces, by the number in act[2]:
        0  start the falling animation (0x1A) and take the fall's speed-up from D_249198
        1  fall, never below the floor; when the animation ends, start animation 7
        2  the same; once the fall speed has reached 1, go to action 1, step 8

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunFallAction(ActorF2 *a) {
    f32 lim;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkD0 = D_249198;
        a->unkCC = 0;
        a->unkD4 = 0;
        func_006F7500(a, 0x1A, 20.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        /* Add the fall speed to its height and the speed-up to the fall speed; stop at the floor. */
        a->pos[1] = a->pos[1] + a->unkD1C;
        a->unkD1C = a->unkD1C + a->unkD0;
        lim = a->unkD20[2];
        if (a->pos[1] <= lim) {
            a->pos[1] = lim;
        }
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 1) {
            a->act[2]++; /* on to the next piece */
            func_006F7500(a, 7, 20.0f);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        break;
    case 2:
        a->pos[1] = a->pos[1] + a->unkD1C;
        a->unkD1C = a->unkD1C + a->unkD0;
        lim = a->unkD20[2];
        if (a->pos[1] <= lim) {
            a->pos[1] = lim;
        }
        if (!(a->unkD1C < 1.0f)) {
            Enemy_EnterActionStep(a, 1, 8);
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* An enemy fades out.

   What the player sees: over one second the enemy becomes see-through and is gone.
   When the game runs it: once a frame while the enemy is in this action.
   In: a, the enemy. Out: nothing; at the end the room's record of this enemy gets a new "hidden step", the other
   players are told (message 0x32: its hidden step), and the enemy goes to action 5: step 3 with hidden step 4 for
   variant 1 with unkC55 set; step 0 with hidden step 1 for the rest.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunFadeOutAction(ActorF2 *a) {
    s16 left;
    s32 time;
    s32 slot;

    /* Every frame: nothing can hit it, and partners ignore it. */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->moveFlags |= 4; /* for this frame: nothing can hit it */
    a->enemyFlags |= 0x301;
    switch (a->act[2]) {
    case 0:
        /* Piece 0: no health; one second (60 frames of game time) for the fade. */
        a->act[2]++; /* on to the next piece */
        a->hp = 0; /* no health left */
        time = 0x3C / gFrameStep;
        a->timer3 = time;
        a->timer1 = time;
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            if (a->unkC55 != 0 && a->unk5 == 1) {
                a->unkC48 = 4;
                slot = a->set;
                gEnemySets[slot].hiddenStep = 4;
                Enemy_SendChangedMessage(a, 0x32, slot, 4);
                Enemy_ChangeAction(a, 5, 3);
            } else {
                ((ActorAltF2 *)a)->unkBBB = 0;
                a->unkC48 = 1;
                slot = a->set;
                gEnemySets[slot].hiddenStep = 1;
                Enemy_SendChangedMessage(a, 0x32, slot, 1);
                Enemy_ChangeAction(a, 5, 0);
            }
        } else {
            /* how see-through it is: from solid (255) down to 0 as the time runs out */
            a->unkCE7 = (a->timer1 * 0xFF) / a->timer3;
        }
        break;
    }
    Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
}

/* An enemy idles, playing one of two animations (5 or 0x1B) picked at random, until it finds a target.

   When the game runs it: once a frame while the enemy is in this step.
   In: a, the enemy. Out: nothing.

   The pieces, by the number in act[2]:
        0  start the animation
        1  play it. With timer3 set, go after the target at once. When the animation ends, pick the next idle step.
           When a target is found, wait a short random time (piece 2)
        2  after the wait: go after the target if there still is one; else back to piece 1

   The same pieces as Crow_IdleLookout (player_9_f2.c).

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_IdleRandomMotion(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        if (random_number(1) & 1) {
            func_006F7500(a, 5, 0.0f);
        } else {
            func_006F7500(a, 0x1B, 0.0f);
        }
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        if (a->timer3 != 0) {
            Enemy_GoAfterTarget(a);
            break;
        }
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 2) {
            Enemy_PickNextIdleStep(a);
            break;
        }
        if (Enemy_PickTarget(a, 0xFA) != 0) {
            a->act[2]++; /* on to the next piece */
            a->timer0 = Enemy_RollWaitFrames(a->unkCA2);
        }
        break;
    case 2:
        if (a->timer3 != 0) {
            Enemy_GoAfterTarget(a);
        } else {
            left = a->timer0 - 1;
            a->timer0 = left;
            if (left < 0) {
                if (Enemy_PickTarget(a, 0xFA) != 0) {
                    Enemy_GoAfterTarget(a);
                } else {
                    a->act[2] = 1;
                }
            }
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}
