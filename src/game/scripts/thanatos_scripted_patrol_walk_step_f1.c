/* FILE 1 ONLY | game > scripts > thanatos_scripted_patrol_walk_step_f1.c */
/* Thanatos's scripted patrol walk in File 1. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "zone.h"
#include "gamedecl.h"
#include "options.h"
#include "item.h"
#include "game.h"
#include "script.h"
#include "message.h"
#include "job.h"
#include "thanatos_scripted_patrol_walk_step_f1_decls.h"


/* A scripted Thanatos's patrol walk: it walks (motion 3) from route node to node, each time taking the neighbour
   most nearly ahead, steering at its own turn speed, and ends the action (Enemy_RecoverFromHit) when there is no next
   node
   or its timer (D_0023B3D8) runs out. Unless unkD65 is set, a target within 250 makes it pick a calm action
   (Thanatos_PickActionFromTable); in action 1 step 0 it then starts to run (motion 4) at the speed func_006D2B30 gives.
   Thanatos_ScriptedTryRetarget may switch it to its target on the way.
   File 2 looks for a target only past the first steps, and after each start holds off for 30 frames (the counter at
   0xD70); starting also adds 120 frames to its time.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_ScriptedPatrolWalkStep(Thing *t) {
    RouteGoalView *g = (RouteGoalView *)t;
    f32 speed;

    t->parts[33] |= 1;
    if (VER(1, t->act[2] != 0xFF && t->act[2] != 0) && t->unkD65 == 0 && Enemy_PickTarget(t, 0xFA)) {
        Thanatos_PickActionFromTable(t);
        if (t->act[0] == 1 && t->act[1] == 0) {
            speed = (f32)func_006D2B30(t);
            if (speed) {
                t->act[1] = 1;
                t->parts[33] = 0;
                or_primary_motion_track_flags_82((DrawObjFull *)t);
                Enemy_StartMotionForSet(t, 4, 0, speed, 10.0f);
                return;
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->nextNode = Nav_NeighbourToward(&g->goal.x, t->pos, t->node, 0, t->unkB9D, t->rot[1]);
        if (t->nextNode == 0xFF) {
            Enemy_RecoverFromHit(t);
            return;
        }
        if (D_00709516[0] != (u16)t->layers[0].motion) {
            Enemy_StartMotionForSet(t, 3, 0, 0.0f, 10.0f);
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
        if (D_00709516[0] != (u16)t->layers[0].motion) {
            Enemy_StartMotionForSet(t, 3, 0, 0.0f, 10.0f);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        }
        t->timer0 = 60 / gFrameStep;
        break;
    case 1:
        if (Thanatos_ScriptedTryRetarget(t)) {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
            return;
        }
        D_0023C020 = g->goal.x - t->pos[0];
        D_0023C01C = g->goal.z - t->pos[2];
        D_0023C018 = Math_SafeSqrt(D_0023C020 * D_0023C020 + D_0023C01C * D_0023C01C);
        if (--t->timer0 <= 0) {
            t->timer0 = 0;
            if (D_0023C018 <= 100.0f) {
                t->node = t->nextNode;
                if (Thanatos_ScriptedTryRetarget(t)) {
                    return;
                }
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
        if (VER_LABEL(t->targetHidden, (s8)t->targetHidden) != 0) {
            t->rot[1] += Enemy_TurnTowardPos(t, &g->goal,
                t->turnSpeed, 0xE38, 0);
        } else {
            t->rot[1] += Enemy_TurnTowardPos(t, &g->goal,
                t->turnSpeed, 0x6AA4, t->unkC84);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        break;
    }
    if (--t->timer1 <= 0) {
        Enemy_RecoverFromHit(t);
    }
}
