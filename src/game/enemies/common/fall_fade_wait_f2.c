/* FILE 2 ONLY | game > enemies > common > fall_fade_wait_f2.c */
/* GAME.BIN, File 2: action handlers of enemies that fall, fade out, wait or start an attack, between 0x654000 and
   0x6F8000. */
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

/* Action handler of a fall: step 0 starts motion 0x1A and takes the fall's acceleration from D_249198; steps 1 and 2
   add the fall speed (0xD1C) to the actor's height, down to the floor at 0xD28. Step 1 starts motion 7 when the
   animation ends and step 2 goes to action 1 step 8 once the speed reaches 1.
   File 2 only. */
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

/* Fade-out action handler: step 0 clears the health and sets a timer of 60 ticks (over gFrameStep), step 1 fades the
   actor's alpha while it runs and then sets its set's byte 0x2A to 4 and goes to action 5 step 3, or, unless byte 0xC55
   is set and the variant byte at 5 is 1, to 1 and step 0.
   File 2 only. */
void Enemy_RunFadeOutAction(ActorF2 *a) {
    s16 left;
    s32 time;
    s32 slot;

    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->moveFlags |= 4; /* for this frame: nothing can hit it */
    a->enemyFlags |= 0x301;
    switch (a->act[2]) {
    case 0:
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
            a->unkCE7 = (a->timer1 * 0xFF) / a->timer3;
        }
        break;
    }
    Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
}

/* The idle steps of Crow_IdleLookout (player_9_f2.c) with motion 5 or 0x1B at random.
   File 2 only. */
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
