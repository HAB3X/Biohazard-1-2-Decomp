/* FILE 1 ONLY | game > scripts > thanatos_scripted_chase_walk_step_f1.c */
/* Thanatos's scripted chase walk in File 1. */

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
#include "thanatos_scripted_chase_walk_step_f1_decls.h"


/* A scripted Thanatos's chase walk (a step from its tables): like Thanatos_ChaseWalkStep it walks after its
   target, by the route map (Nav_NextPoint) while func_006D4040 finds the way blocked, and starts running as soon as
   func_006D2B30 gives a speed (not while unkD65 is set). Once unkD48 has run out it may switch target
   (Thanatos_ScriptedTryRetarget) or, within 500, pick a range attack (Scr_PickRangeAction). It gives up (action 5)
   when its target
   no longer interests it.
   File 2 turns away and checks its speed only on the machine that runs it, measures the distance before the timer,
   and asks the room owner with 13.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_ScriptedChaseWalkStep(Thing *t) {
    RouteGoalView *g = (RouteGoalView *)t;
    f32 speed;

    t->parts[33] |= 1;
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x40;
        /* fall through */
    case 0:
        t->act[2] = 1;
        /* File 2: only on the machine that runs it */
        if (VER(1, func_006DE5A0(t)) && Enemy_IsInView((Actor *)t, &g->goal.x, 0xAAA0) == 0) {
            t->act[2] = 2;
            Enemy_StartMotionForSet(t, 10, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks((Actor *)t);
            return;
        }
        if (D_00709516[0] != (u16)t->layers[0].motion) {
            Enemy_StartMotionForSet(t, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        if (t->unkD65 == 0 && VER(1, func_006DE5A0(t))) {
            speed = (f32)func_006D2B30(t);
            if (speed) {
                t->act[1] = 1;
#ifdef VERSION_F2
                t->act[2] = 0xFF;
#endif
                or_primary_motion_track_flags_82((DrawObjFull *)t);
                Enemy_StartMotionForSet(t, 4, 0, speed, 10.0f);
                return;
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (t->unkD48 != 0) {
            break;
        }
        if (Thanatos_ScriptedTryRetarget(t)) {
            return;
        }
        if (Enemy_NoticesIfRunHere(t, gScriptedThanatosTarget, 0x4718, VER(0, 13), 500.0f)
            && Scr_PickRangeAction(t)) {
            return;
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            t->act[2]++;
            t->timer0 = 4 / gFrameStep;
            Enemy_StartMotionForSet(t, 3, 0, 0.0f, 10.0f);
        }
        return;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (--t->timer0 <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= -0x8000;
        }
        return;
    }
    if (func_006D4040(t, gScriptedThanatosTarget->kind)) {
#ifdef VERSION_F2
        D_0023C020 = g->goal.x - t->pos[0];
        D_0023C01C = g->goal.z - t->pos[2];
        D_0023C018 = Math_SafeSqrt(D_0023C020 * D_0023C020 + D_0023C01C * D_0023C01C);
        if (t->unkD68 != 0) {
            if (--t->timer1 <= 0) {
                t->targetDist = 0.0f;
            }
        } else {
            t->targetDist = 0.0f;
        }
#else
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
#endif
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
    if (t->interest[0][gScriptedThanatosTarget->kind] == 0) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        return;
    }
    if (VER_LABEL(t->targetHidden, (s8)t->targetHidden) != 0) {
        t->rot[1] += Enemy_TurnTowardPos(t, &g->goal,
            t->turnSpeed2, 0xE38, 0);
    } else {
        t->rot[1] += Enemy_TurnTowardPos(t, &g->goal,
            t->turnSpeed, 0x6AA4, t->unkC84);
    }
}
