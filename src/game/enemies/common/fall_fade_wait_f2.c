/* FILE 2 ONLY | game > enemies > common > fall_fade_wait_f2.c */
/* Three enemy actions, File 2: a fall, a fade-out, and idling with a random animation. Which enemies use them is not
   known yet; the fade-out sits in the action table D_007201B0 of the family in enemy_action_steps_f2.c.

   An action is what the enemy is doing; it runs in numbered pieces (act[2]), one piece after another.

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
/* Starts animation "motion" for the enemy from frame "start", unless it already plays it (player_37_f2.c). */
void Enemy_SetMotion(Enemy *t, s32 motion, f32 start);
void Enemy_SendChangedMessage(ActorF2 *a, s32 cmd, s32 slot, s32 val);
s32 Enemy_PickTarget(ActorF2 *a, s32 range);
void Enemy_GoAfterTarget(ActorF2 *a);
void Enemy_PickNextIdleStep(ActorF2 *a);

/* An enemy's drop: its height follows its up-down speed, which keeps turning upward.

   What the player sees: the enemy plays its drop animations (0x1A, then 7) while it moves up or down by its speed;
   a downward speed slows each frame and turns into a rise, and it never sinks below the floor.
   When the game runs it: once a frame while the enemy is in this action; no C code calls it by name (a table of enemy
   functions, game_ptr_tables_f2.c, holds it). Out: nothing; at the end it goes to action 1 (moving about), step 8.

   Each frame its up-down speed (a value of its record, unkD1C; set before this action starts) is added to its height
   (up is a larger height), and then 0.8 game units a frame is added to the speed (the word D_249198, kept in the
   enemy's up-down push, unkD0). So a fall slows, stops and becomes a rise. Its height never goes below a floor height
   it keeps (unkD20[2]).

   The pieces, by the number in act[2]:
        0  start the drop animation (0x1A) and set the push of 0.8 a frame
        1  move by the speed; when the animation ends, start animation 7
        2  move on; once the up-down speed has grown to 1 or more (it is rising), go to action 1, step 8

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunFallAction(ActorF2 *a) {
    f32 lim;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkD0 = D_249198; /* the push added to the speed each frame (unkCC, unkD0, unkD4: across, up-down, along) */
        a->unkCC = 0;
        a->unkD4 = 0;
        Enemy_SetMotion((Enemy *)a, 0x1A, 20.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        /* Add the up-down speed to its height and the push to the speed; never below the floor height. */
        a->pos[1] = a->pos[1] + a->unkD1C;
        a->unkD1C = a->unkD1C + a->unkD0;
        lim = a->unkD20[2];
        if (a->pos[1] <= lim) {
            a->pos[1] = lim;
        }
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 1) {
            a->act[2]++; /* on to the next piece */
            Enemy_SetMotion((Enemy *)a, 7, 20.0f);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        break;
    case 2:
        /* The same move as piece 1. */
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
   In: a, the enemy. Out: nothing.

   At the end the enemy goes into hiding: action 5 (hidden, waiting to come back). Its "hidden step" says how far a
   hidden enemy has got towards coming back; the enemy keeps it (unkC48), so does the room's record of it
   (gEnemySets), and the other players are told (message 0x32: an enemy's hidden step changed). Variant 1 with a switch
   of its record on (unkC55; what turns it on is not known yet) goes to hidden step 4 and action 5, step 3
   (Enemy_StepHidden). Every other enemy goes to hidden step 1 and action 5, step 0 (Enemy_HiddenWaitForRespawn: it
   waits to come back). No C code calls it by name (a table of enemy functions, game_ptr_tables_f2.c, holds it).

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunFadeOutAction(ActorF2 *a) {
    s16 left;
    s32 time;
    s32 slot;

    /* Every frame: nothing can hit it, and players' aim (flag 1) and partners (0x200) skip it; what flag 0x100 does is
       not known yet. */
    a->noHitTimer = NO_HIT_FOREVER;
    a->moveFlags |= 4; /* move switch 4 (MOVE_NO_HITS), for this frame: nothing can hit it */
    a->enemyFlags |= 0x301;
    switch (a->act[2]) {
    case 0:
        /* Piece 0: no health; one second for the fade (0x3C / gFrameStep: 60 60ths of a second, 30 frames). */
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
                ((ActorAltF2 *)a)->unkBBB = 0; /* not known yet */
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

/* An enemy stands idle, playing one of two idle animations (numbers 5 and 0x1B) picked at random, until it notices
   someone to go after.

   When the game runs it: once a frame while the enemy is in this step.
   In: a, the enemy. Out: nothing.

   The pieces, by the number in act[2]:
        0  start the animation
        1  play it. With timer3 set (code elsewhere sets it to send the enemy after its target at once; which code is
           not traced here), go after the target at once. When the animation ends, pick the next idle step. When it
           notices a target, wait a short random time (piece 2)
        2  after the wait: go after the target if it still notices one; else back to piece 1

   Crow_IdleLookout (player_9_f2.c) has the same pieces.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_IdleRandomMotion(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        if (random_number(1) & 1) {
            Enemy_SetMotion((Enemy *)a, 5, 0.0f);
        } else {
            Enemy_SetMotion((Enemy *)a, 0x1B, 0.0f);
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
        /* 0xFA (250): how much interest someone must hold to be picked (Enemy_PickTarget) */
        if (Enemy_PickTarget(a, 0xFA) != 0) {
            a->act[2]++; /* on to the next piece */
            a->timer0 = Enemy_RollWaitFrames(a->unkCA2); /* unkCA2: which row of wait times to roll from */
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
