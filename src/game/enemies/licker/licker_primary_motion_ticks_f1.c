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

/* Action 4 (down), step 1: the licker gets back up after lying on the floor (step 3). It runs every frame of the
   step; you see it rise (its getting-up motion, 0x2A), then go on to its next move. Nothing can hit it meanwhile. As
   it starts it is made whole again: full health if it had none, its knock-down count back to 0, the get-up timer of
   its enemy set stopped, and its set no longer marked dead.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_ReviveA(Thing *o) {
    o->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Licker_SetMotion(o, 0x2A, 0.0f);
        gEnemySetTimer[o->set] = 0xFF; /* its set's get-up timer off (0xFF) */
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

/* Action 4 (down), step 5: as Licker_ReviveA, for a licker lying on its other side (step 7): its getting-up motion
   is 0x2E.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_ReviveB(Thing *o) {
    o->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Licker_SetMotion(o, 0x2E, 0.0f);
        gEnemySetTimer[o->set] = 0xFF; /* its set's get-up timer off (0xFF) */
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

/* Action 4 (down), step 2: the licker collapses dead (it fell with no health left). It runs every frame of the
   step; you see it slump (its dying motion, 0x2B) and nothing can hit or aim at it. When the motion ends: a licker
   whose enemy set comes back elsewhere later (respawn 1) fades away (step 8); any other lies there (step 3).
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

/* Action 4 (down), step 6: as Licker_CollapseA, for a licker falling on its other side: its dying motion is 0x2F,
   and a licker that does not come back lies on its other side (step 7).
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

/* Action 1 (moving about), step 5: the licker walks after its target. It runs every frame of the step; you see it
   crawl toward you in its walking motion (6). It heads for the next point of its chase route (points the game lays
   between it and the target), steering clear of edges and walls, until its time (timer1) runs out or the target is
   nearer than 130 game units. Then it picks its next move. Pieces 10 and 11 first stand it up from its resting crouch
   (Licker_LeaveRestingPoseStep).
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
        /* A fresh chase starts a new route; one that carries on from this step keeps its route. */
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
            /* Not steered round an edge or wall (Licker_SteerOffSurface answers 0): turn toward the route point, at
               most turnSpeed a frame, and move the route on. */
            if (Licker_SteerOffSurface(o) == 0) {
                o->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(o->pos, o->goalPos) - o->rot[1], o->turnSpeed);
                Enemy_UpdateChaseGoal(o, 1);
            }
        }
        /* Play the animation on at its walking speed (its row of gEnemySpeeds); the animation moves it. */
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[o->speedRow].col0);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(o);
        break;
    }
}

/* Action 1 (moving about), step 6: the licker runs after its target. As the walking chase (step 5), with its running
   motion (7), its running turn speed (turnSpeed2) and its running speed.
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
            /* Not steered round an edge or wall: turn toward the route point. */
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
