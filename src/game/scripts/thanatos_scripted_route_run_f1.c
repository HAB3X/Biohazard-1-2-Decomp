/* FILE 1 ONLY | game > scripts > thanatos_scripted_route_run_f1.c */
/* Two steps of the scripted Thanatos in File 1: walking the route ahead, and running after its target.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"
#include "thanatos_scripted_route_run_f1_decls.h"

/* A scripted Thanatos walks the route ahead: from route point to route point, each time to the neighbour most nearly
   ahead (Nav_NeighbourToward), with motion 4. It waits 90 sixtieths of a second before it steers, turns twice as fast
   as usual, and ends the action (Enemy_RecoverFromHit) when there is no next point or its timer (D_0023B3D8) runs out.
   It looks for a target it is keen on (interest 250) unless unkD65 is set. Its collision sphere comes from the third
   entry of its model's list every frame.
   When the game runs it: once a frame as step 3 of the table D_00709230. In: t. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 2 gives it two more seconds when it starts.

   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_ScriptedRouteAheadStep(Thing *t) {
    RouteGoalView *g = (RouteGoalView *)t;

    t->postureQuat = *D_006F4D2C[0][2];
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    if (t->unkD65 == 0) {
        Enemy_PickTarget(t, 0xFA);
    }
    switch (t->act[2]) {
    case 0xFF:
        t->nextNode = Nav_NeighbourToward(&g->goal.x, t->pos, t->node, 0, t->unkB9D, t->rot[1]);
        if (D_0070951C[0] != (u16)t->layers[0].motion) {
            Enemy_StartMotionForSet(t, 4, 0, 0.0f, 10.0f);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        }
        if (Enemy_IsInView((Actor *)t, &g->goal.x, 0xAAA0) == 0) {
            t->act[0] = 1;
            t->act[1] = 2;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        } else {
            t->act[2] = 1;
            t->act[3] = 0;
        }
        t->timer1 = D_0023B3D8[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        t->tellOthers = 0x3B;
        return;
    case 0:
        t->act[2]++;
        if ((u16)t->layers[0].motion != 0x6E) {
            or_primary_motion_track_flags_82((DrawObjFull *)t);
            Enemy_StartMotionForSet(t, 4, 0, 0.0f, 10.0f);
            t->parts[33] = 0;
            Sound_StartFromBank((SndOwner *)t, 0x70, 1);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        }
        t->timer0 = 90 / gFrameStep;
        break;
    case 1:
        if (--t->timer0 <= 0) {
            t->timer0 = 0;
            if (t->targetDist <= 100.0f) {
                t->node = t->nextNode;
                t->nextNode = Nav_NeighbourToward(&g->goal.x, t->pos, t->node, 0, t->unkB9D, t->rot[1]);
                if (t->nextNode == 0xFF) {
                    Enemy_RecoverFromHit(t);
                    return;
                }
                t->tellOthers = 0x44;
                if (Enemy_IsInView((Actor *)t, &g->goal.x, 0x71C) == 0) {
                    return;
                }
                t->act[2] = 1;
                t->timer1 = D_0023B3D8[random_number(1) & 3];
                t->timer1 = t->timer1 / gFrameStep;
            }
        }
        if (t->targetHidden != 0) {
            t->rot[1] += Enemy_TurnTowardPos(t, &g->goal,
                t->turnSpeed * 2, 0xE38, 0);
        } else {
            t->rot[1] += Enemy_TurnTowardPos(t, &g->goal,
                t->turnSpeed * 2, 0x6AA4, t->unkC84);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            Enemy_RecoverFromHit(t);
        }
        return;
    }
    if (--t->timer1 <= 0) {
        Enemy_RecoverFromHit(t);
    }
}

/* A scripted Thanatos runs after its target for up to 4 seconds (then rests: action 2, step 3), steering at four times
   its turn speed. It stops to swipe (piece 2, then action 1) once its wait has run out and the target is close
   (Enemy_IsTargetClose), or once the target is within 150 game units. It gives up (action 5) when its target no longer
   interests it, and turns half round first when the target starts out of view (pieces 3 and 4). While something is
   between them it runs by the route points.
   When the game runs it: once a frame while it is in that step. In: t. Out: nothing.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_ScriptedChaseRunStep(Thing *t) {
    RouteGoalView *g = (RouteGoalView *)t;

    t->postureQuat = *D_006F4D2C[0][2];
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x40;
        /* fall through */
    case 0:
        t->act[2] = 1;
        t->timer1 = 0xF0 / gFrameStep;
        if (Enemy_IsInView((Actor *)t, &g->goal.x, 0xAAA0) == 0) {
            t->act[2] = 3;
            t->parts[33] |= 1;
            Enemy_StartMotionForSet(t, 10, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks((Actor *)t);
            return;
        }
        if (D_0070951C[0] != (u16)t->layers[0].motion) {
            or_primary_motion_track_flags_82((DrawObjFull *)t);
            Enemy_StartMotionForSet(t, 4, 0, 0.0f, 10.0f);
        }
        t->parts[33] = 0;
        Sound_StartFromBank((SndOwner *)t, 0x70, 1);
        break;
    case 1:
        t->noHitTimer = 0xFF;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[0] = 2;
            t->act[1] = 3;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        if (--t->timer0 <= 0) {
            t->timer0 = 0;
            if (Enemy_IsTargetClose(t)) {
                t->act[2] = 2;
                Enemy_StartMotionForSet(t, 5, 0, 0.0f, 5.0f);
                Actor_ClearTrackRestartMarks((Actor *)t);
                t->parts[33] |= 1;
                return;
            }
        } else if (t->targetDist <= 150.0f) {
            t->act[2] = 2;
            Enemy_StartMotionForSet(t, 5, 0, 0.0f, 5.0f);
            Actor_ClearTrackRestartMarks((Actor *)t);
            t->parts[33] |= 1;
            return;
        }
        if (t->interest[0][gScriptedThanatosTarget->kind] == 0) {
            t->act[2] = 5;
            return;
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        return;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            t->act[2]++;
            t->timer3 = 4 / gFrameStep;
            Enemy_StartMotionForSet(t, 4, 0, 0.0f, 10.0f);
        }
        return;
    case 4:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (--t->timer3 <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= -0x8000;
            t->parts[33] = 0;
            Sound_StartFromBank((SndOwner *)t, 0x70, 1);
        }
        return;
    case 5:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            t->act[0] = 5;
            t->act[1] = 0;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        }
        return;
    }
    if (func_006D4040(t, gScriptedThanatosTarget->kind)) {
        if (t->unkD68 != 0) {
            if (--t->timer1 <= 0) {
                t->targetDist = 0.0f;
            }
        } else {
            t->targetDist = 0.0f;
        }
        D_0023C020 = g->goal.x - t->pos[0];
        D_0023C01C = g->goal.z - t->pos[2];
        D_0023C018 = Math_SafeSqrt(D_0023C020 * D_0023C020 + D_0023C01C * D_0023C01C);
        if (D_0023C018 <= 100.0f) {
            t->node = t->nextNode;
            t->nextNode = Nav_NextPoint(&g->goal.x, gScriptedThanatosTarget->pos, t->pos);
            t->timer1 = 0x258 / gFrameStep;
        }
        t->unkD68 = 1;
    } else {
        t->unkD68 = 0;
        g->goal.x = gScriptedThanatosTarget->pos[0];
        g->goal.z = gScriptedThanatosTarget->pos[2];
    }
    if (t->targetHidden != 0) {
        t->rot[1] += Enemy_TurnTowardPos(t, &g->goal,
            t->turnSpeed2 * 4, 0xE38, 0);
    } else {
        t->rot[1] += Enemy_TurnTowardPos(t, &g->goal,
            t->turnSpeed * 4, 0x6AA4, 1);
    }
}
