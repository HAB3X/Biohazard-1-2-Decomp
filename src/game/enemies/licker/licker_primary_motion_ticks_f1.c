/* FILE 1 ONLY | game > enemies > licker > licker_primary_motion_ticks_f1.c */
/* Licker steps of File 1: the steps of action 4 that play motion 0x2A, 0x2B, 0x2E or 0x2F, and the chase steps 5 and
   6 of action 1 (motions 6 and 7).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "regis_licker.h"
#include "gamma_hunter.h"
#include "game_enemies_licker_decls.h"
#include "game_enemies_licker_file_types.h"
#include "avatar_scene_f1_decls.h"

extern LickerSpeedRow gEnemySpeeds[];
void Actor_SetTrackRestartMarks(void *o);   /* a DrawObjFull or a Thing */
void Licker_ChooseNextAction(Thing *t);
void Enemy_UpdateChaseGoal(Thing *t, s32 a);
void Licker_SetMotion(Thing *t, s32 motion, f32 start);
void Licker_LeaveRestingPoseStep(Thing *t);
s8 Actor_AdvanceMotionTracks(void *o, f32 speed);   /* a DrawObjFull or a Thing */
void Licker_ChangeAction(Thing *t, s32 act, s32 step);

/* Starts motion 0x2A and clears the actor's counters, then picks its next action when the animation ends.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_ReviveA(Thing *o) {
    o->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Licker_SetMotion(o, 0x2A, 0.0f);
        gEnemySetTimer[o->set] = 0xFF;
        if (o->hp <= 0) {
            o->hp = o->maxHp;
        }
        o->knockDown = 0;
        gEnemySets[o->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Licker_ChooseNextAction(o);
        }
        break;
    }
}

/* Starts motion 0x2E and clears the actor's counters, then picks its next action when the animation ends.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_ReviveB(Thing *o) {
    o->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Licker_SetMotion(o, 0x2E, 0.0f);
        gEnemySetTimer[o->set] = 0xFF;
        if (o->hp <= 0) {
            o->hp = o->maxHp;
        }
        o->knockDown = 0;
        gEnemySets[o->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Licker_ChooseNextAction(o);
        }
        break;
    }
}

/* Starts motion 0x2B, then moves the actor to action 4, substate 8 or 3 by a saved flag when the animation ends.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_CollapseA(Thing *o) {
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    o->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Licker_SetMotion(o, 0x2B, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            if (gEnemySets[o->set].respawn == 1) {
                Licker_ChangeAction(o, 4, 8);
            } else {
                Licker_ChangeAction(o, 4, 3);
            }
        }
        break;
    }
}

/* Starts motion 0x2F, then moves the actor to action 4, substate 8 or 7 by a saved flag when the animation ends.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_CollapseB(Thing *o) {
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    o->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Licker_SetMotion(o, 0x2F, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            if (gEnemySets[o->set].respawn == 1) {
                Licker_ChangeAction(o, 4, 8);
            } else {
                Licker_ChangeAction(o, 4, 7);
            }
        }
        break;
    }
}

/* Starts motion 6 and chases the target while its wait runs, steering away from walls, then chooses its next
   action.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_ChaseWithMotion6(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Licker_SetMotion(o, 6, 0.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        if (o->prevAct[0] != 1 || o->prevAct[1] != 5) {
            Enemy_UpdateChaseGoal(o, 0);
        } else {
            Enemy_UpdateChaseGoal(o, 1);
        }
        break;
    case 1:
        t = o->timer1 - 1;
        o->timer1 = t;
        if (t < 0) {
            Licker_ChooseNextAction(o);
        } else if (o->targetDist < 130.0f) {
            Licker_ChooseNextAction(o);
        } else {
            if (Licker_SteerOffSurface(o) == 0) {
                o->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(o->pos, o->goalPos) - o->rot[1], o->turnSpeed);
                Enemy_UpdateChaseGoal(o, 1);
            }
        }
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[o->speedRow].col0); /* move the animation on by one frame */
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(o);
        break;
    }
}

/* Starts motion 7 and chases the target while its wait runs, steering away from walls, then chooses its next
   action.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_ChaseWithMotion7(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Licker_SetMotion(o, 7, 0.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        if (o->prevAct[0] != 1 || o->prevAct[1] != 6) {
            Enemy_UpdateChaseGoal(o, 0);
        } else {
            Enemy_UpdateChaseGoal(o, 1);
        }
        break;
    case 1:
        t = o->timer1 - 1;
        o->timer1 = t;
        if (t < 0) {
            Licker_ChooseNextAction(o);
        } else if (o->targetDist < 130.0f) {
            Licker_ChooseNextAction(o);
        } else {
            if (Licker_SteerOffSurface(o) == 0) {
                o->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(o->pos, o->goalPos) - o->rot[1], o->turnSpeed2);
                Enemy_UpdateChaseGoal(o, 1);
            }
        }
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[o->speedRow].col1); /* move the animation on by one frame */
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(o);
        break;
    }
}
