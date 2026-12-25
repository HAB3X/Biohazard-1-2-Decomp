/* FILE 2 ONLY | game > enemies > zombie > zombie_patrol_f2.c */
/* Zombie (type 1).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "vu0.h"
#include "object.h"
#include "thanatos.h"
#include "game_enemies_zombie_decls.h"
#include "game_enemies_zombie_types.h"
#include "regis_licker.h"
#include "enums/act_zombie.h"

/* The halfword at 0x3E of an enemy set (the 0x60 byte rows of gEnemySets). */

extern HalfRow D_0071A06E[];
void Enemy_UpdateRouteGoal();
void Enemy_TurnTowardPoint(ActorF2 *a, f32 *pos, s16 step);
void Zombie_SetMotionBlend();
s32 Actor_AdvanceMotionTracks(ActorF2 *a, f32 speed);
void Actor_SetTrackRestartMarks(ActorF2 *a);
void Zombie_StartWander(ActorF2 *a);
void Enemy_SaveOldActionAndEnd(ActorF2 *a);
void Enemy_EndAction(ActorF2 *a);
s32 Enemy_TakeCachedTarget(ActorF2 *a);
void Enemy_EnterAction(ActorF2 *a, s32 state,
                                                                                                  s32 x);
void request_spatial_actor_sound_bank12(ActorF2 *a, s32 sound, s32 x);

void Zombie_SetMotion();
void Enemy_ClearAndSendEvent(ActorF2 *a, s32 x);

/* Step of a walk: steers the actor toward its route goal (0xC60) and starts the motion stored at 0xD7A when the current
   one ends.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PatrolSetOff(ActorF2 *a) {
    Enemy_UpdateRouteGoal(a, 1, a->unkBB5);
    Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
    if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 1) {
        a->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(a, a->unkD7A, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
    }
}

/* Step of a walk: steers toward the route goal (0xC60) and counts the timer at 0xE down. The end of the timer saves the
   state and starts the next action; flag 0x800 at 0xCB0 moves to the next step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PatrolLoop(ActorF2 *a) {
    s16 left;

    Enemy_UpdateRouteGoal(a, 1, a->unkBB5);
    Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
    Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
    left = a->timer1 - 1;
    a->timer1 = left;
    if (left <= 0) {
        Enemy_SaveOldActionAndEnd(a);
        return;
    }
    if (a->enemyFlags & 0x800) {
        a->act[2]++; /* on to the next piece */
    }
}

/* The same walk step for a motion that closes the walk: when it ends, flag 0x800 at 0xCB0 starts the alternate control
   route, otherwise it goes back to step 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PatrolFinish(ActorF2 *a) {
    Enemy_UpdateRouteGoal(a, 1, a->unkBB5);
    Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
    if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 1) {
        if (a->enemyFlags & 0x800) {
            Zombie_StartWander(a);
            return;
        }
        a->act[2] = 2;
    }
}

/* Plays the action out and picks the next one when the motion ends. Before that, a hit answer of 1 (byte 0xB36) that
   Enemy_TakeCachedTarget accepts enters state 2 step 2 with sound 0xE.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ReachGrabTry(ActorF2 *a) {
    if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
        Enemy_EndAction(a);
        return;
    }
    if (a->unkB36 == 1 && Enemy_TakeCachedTarget(a) != 0) {
        Enemy_EnterAction(a, 2, 2);
        a->enemyFlags |= 0x2000;
        request_spatial_actor_sound_bank12(a, 0xE, 0);
    }
}

/* Starts motion 3 with a timer of 120 ticks (over gFrameStep) and picks the scene program for the door at 0xAD0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_OpenDoorWalkStart(ActorF2 *a) {
    a->moveFlags = 0xF;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    a->act[2]++; /* on to the next piece */
    a->unkD92 = 1;
    a->timer1 = 0x78 / gFrameStep;
    Zombie_SetMotionBlend(a, 3, 0);
    Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
    Switch_SetUpFromZone(a, a->doorId);
}

/* Starts motion 3 with a timer from D_00726CF0, chosen by the halfword at 0x3E of its set.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_DoorWalkStart(ActorF2 *a) {
    a->act[2]++; /* on to the next piece */
    a->castsShadow = 1;
    a->unkD92 = 1;
    a->timer1 = D_00726CF0[D_0071A06E[a->set].val];
    Zombie_SetMotionBlend(a, 3, 0);
    Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
}

/* Action handler of a hidden enemy: step 0 copies its set's byte 0x43 to 36 and byte 0x41 (modulo 8) to the halfword
   at 0x3E and starts a 10 frame wait, step 1 counts it down and then switches to action 7 step 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ReturnToRoomStart(ActorF2 *a) {
    s16 left;

    a->moveFlags = 5;
    a->noFloor = 1; /* it is not put on the floor */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        ((ActorAltF2 *)a)->unkBBB = 0;
        a->visible = 0; /* not drawn */
        gEnemySets[a->set].unk23[1] = gEnemySets[a->set].unk43[0];
        D_0071A06E[a->set].val = gEnemySets[a->set].startDelay % 8;
        a->timer1 = 10;
        Zombie_SetMotion(a, 0, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Enemy_ClearAndSendEvent(a, 1);
        reset_four_target_bytes_to_ff(a);
        break;
    case 1:
        a->visible = 0; /* not drawn */
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            a->act[0] = ZOMBIE_ACT_USE_DOOR;
            a->act[1] = 4;
            a->act[2] = 0;
            a->act[3] = 0;
        }
        break;
    }
}

/* 1 when the actor is in action 3 and the count at 0x140 is above the action's step (0 or 1 only), otherwise 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Zombie_IsStrongerHit(ActorF2 *a) {
    u8 n;

    if (a->act[0] != 3) {
        return 0;
    }
    switch (a->act[1]) {
    case 0:
        n = 0;
        break;
    case 1:
        n = 1;
        break;
    default:
        return 0;
    }
    if (a->hitStrength > n) {
        return 1;
    }
    return 0;
}
