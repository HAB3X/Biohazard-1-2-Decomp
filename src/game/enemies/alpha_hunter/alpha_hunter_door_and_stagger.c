/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter_door_and_stagger.c */
/* The alpha hunter, MA-124 (enemy type 22), both games: appearing at its stored place (entrance action) and
   staggering from a hit (hurt step 1).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "alpha_hunter.h"
#include "gamma_hunter_f1.h"
#include "regis_licker.h"
#include "game_enemies_alpha_hunter_decls.h"
#include "caterpillar.h"

/* File 2 names these callees by its own addresses. */
#ifdef VERSION_F2
#define Licker_SetMotion \
    Licker_SetMotionF2
#define AlphaHunter_ChangeMotionNoBlend \
    AlphaHunter_ChangeMotionNoBlendF2
#define Licker_ChangeAction \
    Licker_StartActionSavingOld
#define AlphaHunter_ChangeMotion \
    AlphaHunter_ChangeMotionF2
#endif
void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
void Char_StartDoorOrPose(u8 a, s32 b, DrawObjFull *player);
void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 a);
void Licker_SetMotion(Thing *t, s32 motion, f32 start);
void Licker_ChangeAction(Thing *t, s32 act, s32 step);

/* Appears at its stored place and heading, plays motion 1 for 30 frames, then idles or roams.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_AppearAtStoredPlace(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 0;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Char_StartDoorOrPose(
            2, (u8)(gEnemySets[t->set].unk23[1] - 0x10), (DrawObjFull *)t);
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = FIELD(t, Vec3, 0xABC);
        t->timer1 = 0x1E;
        AlphaHunter_ChangeMotionNoBlend(t, 1);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            AlphaHunter_StartIdleOrRoam(t);
        }
        break;
    }
}

/* Staggers back or forward from a hit (motion 0xB or 0xA), noting whether a wall is within 150 that way, then picks
   the next action.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_StaggerFromHit(Thing *t) {
    f32 normal[3];
    f32 hit[3];
    s32 motion;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->hitWhere != 0) {
            motion = 0xB;
            if (AlphaHunter_ProbeForWall((DrawObjFull *)t, normal, hit, 0, 150.0f)) {
                t->timer2 = 1;
            } else {
                t->timer2 = 0;
            }
        } else {
            motion = 0xA;
            if (AlphaHunter_ProbeForWall((DrawObjFull *)t, normal, hit, -0x8000, 150.0f)) {
                t->timer2 = 2;
            } else {
                t->timer2 = 0;
            }
        }
        AlphaHunter_ChangeMotion(t, motion);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (Enemy_PickTarget(t, 0xFA)) {
                AlphaHunter_ChooseNextAction(t);
            } else {
                AlphaHunter_StartIdleOrRoam(t);
            }
        }
        break;
    }
}

#ifdef VERSION_F2
/* Step 3 of the hurt action: turns to face whoever hit it (partner), or away from them when the hit landed behind
   (hitWhere), and hops away from them at 5 game units a frame, backward or forward, with an upward speed of 12 (motion
   0x1A or 0x1B). It
   lands on the floor with motion 5 (File 2: with no blend (straight into the new pose)) and then picks a target and
   its next action, or idles. File 2 only.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_HopFromHit(Thing *t) {
    Thing *target = t->partner;
    s16 yaw;
    s32 motion;
    f32 floorY;
    u8 kind;

    switch (t->act[2]) {
    case 0:
        t->postureQuat = *gHunterPoseSources[0]->pose;
        *(ThingVec4 *)t->sphere = t->postureQuat;
        *(ThingVec4 *)t->prevSphere = *(ThingVec4 *)t->sphere;
        t->act[2]++; /* on to the next piece */
        yaw = Enemy_BearingFromTarget(t, target);
        if (t->hitWhere != 0) {
            t->rot[1] = yaw ^ 0x8000;
            t->unkD4 = 5.0f;
            motion = 0x1B;
        } else {
            t->rot[1] = yaw;
            t->unkD4 = -5.0f;
            motion = 0x1A;
        }
        t->unkD0 = 0.0f;
        t->unkCC = 0.0f;
        flvecRotY(&t->unkCC, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        t->unkD0 = 12.0f;
        *(s16 *)t->unk10 = 0;
        AlphaHunter_ChangeMotion(t, motion);
        break;
    case 1:
        t->postureQuat = *gHunterPoseSources[0]->pose;
        *(ThingVec4 *)t->sphere = t->postureQuat;
        *(ThingVec4 *)t->prevSphere = *(ThingVec4 *)t->sphere;
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (!(floorY < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 0;
            t->pos[1] = floorY;
            *(s16 *)t->unk10 = 1;
#ifdef VERSION_F2
            AlphaHunter_ChangeMotionNoBlend(t, 5); /* File 2 lands without the blend */
#else
            AlphaHunter_ChangeMotion(t, 5);
#endif
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (Enemy_PickTarget(t, 0xFA) != 0) {
                AlphaHunter_ChooseNextAction(t);
            } else {
                AlphaHunter_StartIdleOrRoam(t);
            }
        }
        break;
    }
}
#endif
