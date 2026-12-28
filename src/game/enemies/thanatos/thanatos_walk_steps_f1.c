/* FILE 1 ONLY | game > enemies > thanatos > thanatos_walk_steps_f1.c */
/* Thanatos Tyrant (enemy type 43), File 1: walking about from route point to route point, and walking back to the place
   it has saved. File 2's two are in thanatos_walk_steps_f2.c.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "savedtarget.h"
#include "vu0.h"
#include "thanatos_walk_steps_f1_decls.h"
#include "enums/act_thanatos.h"

/* Action 1, steps 2 and 3: Thanatos walks about, from route point to route point, each time to the neighbour that lies
   most nearly ahead of it (Nav_NeighbourToward), with motion 4. It starts over when the first point is out of view. It
   takes the next point when its target distance is within 100, and chooses anew (Thanatos_ChooseNext) when there is no
   next point or its timer (D_0023B2F8) runs out. It looks for a target it is keen on (interest 250) all the while.
   Name: worked out from what it does (its twin in File 2 has it).

   How the games differ: File 2 gives the first piece 120 more frames, and counts down only on the machine that runs
   the enemy.

   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_StepWalkAbout(Thing *t) {
    HomeView *g = (HomeView *)t;
    u8 started;

    if (t->unkD65 == 0) {
        Enemy_PickTarget(t, 0xFA);
    }
    switch (t->act[2]) {
    case 0xFF:
        t->nextNode = Nav_NeighbourToward(&g->goal.x, t->pos, t->node, 0, t->unkB9D, t->rot[1]);
        if (t->nextNode == 0xFF) {
            Thanatos_ChooseNext(t);
            return;
        }
        if ((u16)t->layers[0].motion != 0x6E) {
            Thanatos_SetMotion(t, 3, 0, 0.0f, 10.0f);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        }
        if (Enemy_IsInView((Actor *)t, &g->goal.x, 0x7FF8) == 0) {
            t->act[0] = THANATOS_ACT_ROAM;
            t->act[1] = 2;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        } else {
            t->act[2] = 1;
            t->act[3] = 0;
        }
        t->timer1 = D_0023B2F8[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        t->tellOthers = 0x3B;
        return;
    case 0:
        t->act[2]++;
        if ((u16)t->layers[0].motion != 0x6E) {
            or_primary_motion_track_flags_82((DrawObjFull *)t);
            Thanatos_SetMotion(t, 4, 0, 0.0f, 10.0f);
            t->parts[33] = 0;
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        }
        break;
    case 1:
        started = 0;
        if ((u16)t->layers[0].motion != (u16)t->layers[1].motion
            && !(((MotionTrack *)&t->layers[1])->frame < ((MotionTrack *)&t->layers[1])->endFrame)) {
            or_primary_motion_track_flags_82((DrawObjFull *)t);
            Thanatos_SetMotion(t, 4, 0, t->layers[0].frame, 10.0f);
            t->parts[33] = 0;
            started = 1; /* match: a byte, so the 1 loads with daddiu */
        }
        if (t->targetDist <= 100.0f) {
            t->node = t->nextNode;
            t->nextNode = Nav_NeighbourToward(&g->goal.x, t->pos, t->node, 0, t->unkB9D, t->rot[1]);
            t->tellOthers = 0x44;
            if (Enemy_IsInView((Actor *)t, &g->goal.x, 0x71C) == 0) {
                return;
            }
            t->act[2] = 1;
            t->timer1 = D_0023B2F8[random_number(1) & 3];
            t->timer1 = t->timer1 / gFrameStep;
        }
        if (t->targetHidden != 0) {
            t->rot[1] += Enemy_TurnTowardPos(t, &g->goal,
                t->turnSpeed2, 0xE38, 0);
        } else {
            t->rot[1] += Enemy_TurnTowardPos(t, &g->goal,
                t->turnSpeed, 0x6AA4, t->unkC84);
        }
        if ((started & 0xFF) == 0) {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            Thanatos_ChooseNext(t);
        }
        return;
    }
    if (--t->timer1 <= 0) {
        Thanatos_ChooseNext(t);
    }
}

/* Action 1, step 4: Thanatos heads back to the place it has saved (0xD14): straight when nothing is in the way, else
   by the route points, over twice its usual time. On the way any other player it would notice within 170 game units
   becomes its target (action 6, step 1, piece 5). Within 30 of the saved place it settles there (func_006C0840); at
   the last route point it slides in with motion 5 (piece 4). It turns round first (pieces 2 and 3) when the first
   point is out of view.
   Name: worked out from what it does (its twin in File 2 has it).

   How the games differ: File 2 gives the first piece 120 more frames, and counts down only on the machine that runs
   the enemy.

   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_StepGoToSpot(Thing *t) {
    HomeView *g = (HomeView *)t;
    s32 hit;
    u8 started; /* only cleared in sub-step 1: the other sub-steps that fall through test whatever it holds */

    t->parts[33] |= 1;
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        t->act[3] = 0;
        t->timer1 = D_0023B2F8[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        t->timer1 = t->timer1 * 2;
        if (Coll_IsBlockedOnGrid0(t->pos, &g->home.x, 0x20FFFF, 0, &hit) == 0) {
            g->goal = g->home;
        } else {
            t->nextNode = Nav_NextPoint(&g->goal.x, &g->home.x, t->pos);
            if (t->nextNode == 0xFF) {
                Thanatos_ChooseNext(t);
                return;
            }
        }
        t->tellOthers = 0x3B;
        if (Enemy_IsInView((Actor *)t, &g->goal.x, 0x6388) == 0) {
            t->act[2] = 2;
            Thanatos_SetMotion(t, 7, 0, 0.0f, 10.0f);
            return;
        }
        if (D_00707EA6[3] != (u16)t->layers[0].motion) {
            Thanatos_SetMotion(t, 4, 0, 0.0f, 10.0f);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        }
        break;
    case 0:
        t->act[2]++;
        if ((u16)t->layers[0].motion != 0x6E) {
            Thanatos_SetMotion(t, 3, 0, 0.0f, 10.0f);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        }
        break;
    case 1:
        started = 0;
        for (gSharedLoopCounter = 0; gSharedLoopCounter < 4; gSharedLoopCounter++) {
            if (t->targetIndex != gSharedLoopCounter
                && Enemy_NoticesIfRunHere(t, &gPlayers[gSharedLoopCounter],
                       0x4718, 0, 170.0f)) {
                gThanatosTarget = (Thing *)&gPlayers[gSharedLoopCounter];
                t->target = gThanatosTarget;
                t->targetIndex = gSharedLoopCounter;
                t->act[0] = THANATOS_ACT_CHASE;
                t->act[1] = 1;
                t->act[2] = 5;
                t->act[3] = 0;
                return;
            }
        }
        gThanatosDx = g->goal.x - t->pos[0];
        gThanatosDz = g->goal.z - t->pos[2];
        gThanatosDistance = Math_SafeSqrt(gThanatosDx * gThanatosDx + gThanatosDz * gThanatosDz);
        if (gThanatosDistance <= 100.0f) {
            t->node = t->nextNode;
            if (Thanatos_IsRouteSetToSavedPlace(t)) {
                if (gThanatosDistance <= 30.0f) {
                    func_006C0840(t);
                    return;
                }
                t->act[2] = 4;
                Thanatos_SetMotion(t, 5, 0, 0.0f, 5.0f);
                Actor_ClearTrackRestartMarks((Actor *)t);
            } else {
                t->nextNode = Nav_NextPoint(&g->goal.x, &g->home.x, t->pos);
                if (t->nextNode == 0xFF) {
                    Thanatos_ChooseNext(t);
                    return;
                }
                t->act[2] = 1;
                t->timer1 = D_0023B2F8[random_number(1) & 3];
                t->timer1 = t->timer1 / gFrameStep;
            }
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            t->act[2]++;
            t->timer0 = 2 / gFrameStep;
        }
        return;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (--t->timer0 <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= -0x8000;
            Thanatos_SetMotion(t, 4, 0, 0.0f, 10.0f);
        }
        return;
    case 4:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (Thanatos_SlideToSpot(t, &g->goal, g->homeYaw, 0x14)) {
            func_006C0840(t);
            return;
        }
        gThanatosDx = g->goal.x - t->pos[0];
        gThanatosDz = g->goal.z - t->pos[2];
        gThanatosDistance = Math_SafeSqrt(gThanatosDx * gThanatosDx + gThanatosDz * gThanatosDz);
        if (gThanatosDistance <= 30.0f) {
            func_006C0840(t);
        }
        return;
    }
    if (t->targetHidden != 0) {
        t->rot[1] += Enemy_TurnTowardPos(t, &g->goal,
            (s16)(t->turnSpeed2 * 2), 0xE38, 0);
    } else {
        t->rot[1] += Enemy_TurnTowardPos(t, &g->goal,
            t->turnSpeed, 0x6AA4, t->unkC84);
    }
    if ((started & 0xFF) == 0) {
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
    }
    if (--t->timer1 <= 0) {
        Thanatos_ChooseNext(t);
    }
}
