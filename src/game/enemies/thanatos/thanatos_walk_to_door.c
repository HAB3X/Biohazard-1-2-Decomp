/* BOTH GAMES | game > enemies > thanatos > thanatos_walk_to_door.c */
/* Thanatos Tyrant (enemy type 43): walking to the door to the next room (action 8, step 0).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "vu0.h"
#include "thanatos.h"
#include "actor_steps_f2.h"
#include "game_enemies_thanatos_decls.h"
#include "game_setup.h"
#include "regis_licker.h"


extern void *gThanatosTarget;

s32 Char_FindPosePlace(s32 id, Thing *t, Vec3 *pos, s32 *yaw, s32 z);
void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Thanatos_ChooseNext(Thing *t);
s16 Enemy_TurnTowardPos(Thing *t, void *pos, s32 a, u16 view,
                                                                                 s8 frames);
s8 Enemy_FindNextRouteDoorPose(Thing *t, u8 *id, s32 *yaw, Vec3 *pos);
u8 Nav_NextPointInSightNoArg(Thing *t, Vec3 *goal, Vec3 *from, f32 *pos);
s8 Enemy_NoticesIfRunHere(Thing *t, void *p, s32 a, s32 b, f32 c);
s32 Thanatos_IsRouteSetToDoor(Thing *t);
void Thanatos_PickAttack(Thing *t);

#ifdef VERSION_F2
/* File 2's Thanatos has its own versions of these three. */
s32 func_006D0950(Thing *t);
void Thanatos_PickAttack(Thing *t);
s16 Enemy_TurnTowardPosF2(Thing *t, void *goal, s16 step, u16 view, s8 frames);
#define Thanatos_IsRouteSetToDoor func_006D0950
#define Thanatos_PickAttack Thanatos_PickAttack
#define Enemy_TurnTowardPos Enemy_TurnTowardPosF2
#endif

/* Action 8, step 0: Thanatos walks to the door to the next room, from route point to route point (within 100 game
   units of one it takes the next), and goes through it (step 1) when it gets there. When the first point is behind
   it, it turns round first (pieces 2 and 3). The first player it notices within 170 game units, inside a view 0x4718
   wide (about 100 degrees), becomes its target and it attacks (Thanatos_PickAttack).
   Runs every frame it is in action 8, step 0: entry 0 of the table D_0023B2A0 (Thanatos_GoToNextRoom) points at it;
   you see it stride off towards a door.
   How the games differ: File 2 calls its own versions of three helpers.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_WalkToDoorStep(Thing *t) {
    ThanatosDoorLinkView *v = (ThanatosDoorLinkView *)t;
    ThanatosGoalView *g = (ThanatosGoalView *)t;

    switch (t->act[2]) {
    case 0xFF:
        if (Enemy_FindNextRouteDoorPose(t, &v->link, &v->savedYaw, &v->saved) == 0) {
            Thanatos_ChooseNext(t);
            return;
        }
        t->tellOthers = 0x47; /* tell the others (event 0x47) */
        /* Code note: pieces 0xFF and 0 share one copy of the block below, as in the original; the game plays the
           same. */
        goto start;
    /* Piece 0: find where to stand for the door it remembers (Char_FindPosePlace); not found: try again next frame. */
    case 0:
        if (Char_FindPosePlace(v->link, t, &v->saved, &v->savedYaw, 0) == 0) {
            return;
        }
    /* Both: aim at the door's spot, a walk time of 10 seconds (600 sixtieths), the next route point towards it; with
       that point outside its view (0x7FF8, about half of all round) turn round first (motion 7); else walk (motion 3,
       unless it plays the motion in D_00707EA6 already). Piece 0xFF first found the door (none: choose again). */
    start:
        t->act[2] = 1;
        t->unkD68 = 0;
        g->goal = v->saved;
        t->timer1 = 600 / gFrameStep;
        t->node = t->nextNode;
        t->nextNode = Nav_NextPointInSightNoArg(t, &g->goal, &v->saved, t->pos);
        if (Enemy_IsInView(&t->actor, (f32 *)&g->goal, 0x7FF8) == 0) {
            t->act[2] = 2;
            Thanatos_SetMotion(t, 7, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(t);
            return;
        }
        if (D_00707EA6[0] != (u16)t->layers[0].motion) {
            Thanatos_SetMotion(t, 3, 0, 0.0f, 10.0f);
        }
        break;
    /* Piece 1: walk; watch the four players (the 0x14 is File 2's extra value, which Enemy_Notices does not read). */
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        for (gSharedLoopCounter = 0; gSharedLoopCounter < 4; gSharedLoopCounter++) {
            if (Enemy_NoticesIfRunHere(t, &gPlayers[gSharedLoopCounter],
                    0x4718, VER(0, 0x14),
                                                                               170.0f)) {
                gThanatosTarget = &gPlayers[gSharedLoopCounter];
                t->target = gThanatosTarget;
                t->targetIndex = gSharedLoopCounter;
                Thanatos_PickAttack(t);
                return;
            }
        }
        break;
    /* Piece 2: when the turning motion ends, walk again and wait 4 sixtieths (2 frames). */
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = 4 / gFrameStep;
            Thanatos_SetMotion(t, 3, 0, 0.0f, 10.0f);
        }
        return;
    /* Piece 3: then face the other way (half a turn) and walk on. */
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer0 <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= 0x8000;
        }
        return;
    }
    /* Pieces 0, 0xFF and 1 go on here: near the point (100 game units), go through the door when the point is the
       door's spot, else take the next point and a new 10-second walk time. Then turn towards the point, as
       Thanatos_WanderStep does. */
    gThanatosDx = g->goal.x - t->pos[0];
    gThanatosDz = g->goal.z - t->pos[2];
    gThanatosDistance = Math_SafeSqrt(gThanatosDx * gThanatosDx + gThanatosDz * gThanatosDz);
    if (gThanatosDistance <= 100.0f) {
        if (Thanatos_IsRouteSetToDoor(t) != 0) {
            t->act[0] = 8;
            t->act[1] = 1;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        t->node = t->nextNode;
        t->nextNode = Nav_NextPointInSightNoArg(t, &g->goal, &v->saved, t->pos);
        t->timer1 = 600 / gFrameStep;
    }
    if (VER(t->targetHidden, (s8)t->targetHidden) != 0) {
        t->rot[1] += Enemy_TurnTowardPos(t, &g->goal,
                                                                                                  t->turnSpeed2, 0xE38,
                                                                                                          0);
    } else {
        t->rot[1] += Enemy_TurnTowardPos(t, &g->goal,
            t->turnSpeed, 0x6AA4, t->unkC84);
    }
}
