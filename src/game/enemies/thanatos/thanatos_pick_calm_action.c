/* BOTH GAMES | game > enemies > thanatos > thanatos_pick_calm_action.c */
/* Thanatos Tyrant (type 43).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "game_enemies_targeting_decls.h"
#include "game_enemies_thanatos_decls.h"
#include "actor_step.h"
#include "hit_shapes_decls.h"
#include "neptune_shark.h"
#include "game_enemies_thanatos_file_types.h"
#include "enums/condition.h"
#ifdef VERSION_F2
#include "thanatos_pick_calm_action_f2_names.h"
#endif

extern u8 gFrameStep;
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void *EnemySet_FindRouteList(void *rec);
void EnemySet_AdvanceRouteCursor(void *rec, void *seq);
void Enemy_PickRoutePoint(void *out, s32 node, s32 scen);
void Thanatos_ChooseNext(void);
void Enemy_ForgetTargets(Thing *t);

extern DrawObjFull *gThanatosTarget;

#ifdef VERSION_F2
u8 func_006D4B20(Thing *t);
s8 func_006D4F90(Thing *t);
#endif

#ifdef VERSION_F1
/* Sets the turn rate (0x9A) and the frame count (0xC) needed to face point p.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_SetTurnToPoint(Thing *t, Vec3 *p, s16 rate) {
    Vec3 v = *p;
    u32 d;
    u32 cur;
    s32 step;

    d = (u16)Geom_HeadingTo(t->pos, &v.x);
    cur = (u16)t->rot[1];
    if (d < cur) {
        d += 0x10000;
    }
    d -= cur;
    /* @bug: turning back takes 0x10000 - d, not d - 0x8000, so the count is right only for a quarter turn. */
    if (d > 0x8000) {
        step = rate * gFrameStep;
        t->turnStep = -step;
        t->timer0 = (d - 0x8000) / step;
    } else {
        step = rate * gFrameStep;
        t->turnStep = step;
        t->timer0 = d / step;
    }
}

/* Maps the frame of motion 0xC8 (low byte, bits 0x7E, so the 0x8C case never comes up) to 0x18, 0x1A, 0x28 or 0x2A; 0
   for other frames or when the target is within 300 game units, 1 in another motion.
   Games: File 1 only.
   Versions: Japanese. */
s32 func_006C21E0(Thing *t) {
    if (t->targetDist <= 300.0f) {
        return 0;
    }
    if ((u16)t->layers[0].motion == 0xC8) {
        switch ((u8)((u8)(u32)t->layers[0].frame & 0x7E)) {
        case 0x1A:
            return 0x2A;
        case 0x30:
            return 0x18;
        case 0x3E:
            return 0x1A;
        case 0x6C:
            return 0x28;
        case 0x8C:
            return 0x18;
        default:
            return 0;
        }
    }
    return 1;
}

/* Advances the record route of this actor's slot, samples its first route point and updates the actor's record
   position from the resolved descriptor with a random 0 to 7 variant.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_AdvanceRoute(Thing *t, s8 a, void *b) {
    void *seq;
    Vec3 pt;

    seq = EnemySet_FindRouteList(&gEnemySets[t->set]);
    if (seq != NULL) {
        EnemySet_AdvanceRouteCursor(&gEnemySets[t->set], seq);
    }
    Enemy_PickRoutePoint(&pt, a, (s8)t->room);
    EnemySet_MoveThroughLinkAndTell(t, b, 0x23, random_number(1) & 7);
}

#endif

/* The float the slide keeps the root motion's z in: at 0xD60 in File 1, 0xD7C in File 2. */
#define SLIDE_SAVED_Z(t) (*(f32 *)VER(&(t)->unkD60, &(t)->f2_unkD7C))


/* One step (act[3]) of moving onto a spot over a number of frames: step 0 sets the forward speed so the walk covers
   the distance to the spot in `frames` frames (frames / gFrameStep ticks) and a turn per tick that reaches heading
   `yaw` the short way round, and faces the spot; step 1 counts down, then puts the actor at goalPos facing `yaw`.
   Returns 1 when done, 0 while moving.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Thanatos_SlideToSpot(Thing *t, Vec3 *to, u16 yaw, u16 frames) {
    Vec3 p = *to;
    s16 ang[4];
    u32 y;
    u32 cur;
    u32 d;
    s32 n;

    switch (t->act[3]) {
    case 0:
        D_0023BFE0 = 1;
        t->act[3]++;
        gThanatosDx = t->pos[0] - p.x;
        gThanatosDz = t->pos[2] - p.z;
        gThanatosDistance = Math_SafeSqrt(gThanatosDx * gThanatosDx + gThanatosDz * gThanatosDz);
        t->rootMove[0] = 0.0f;
        t->rootMove[1] = 0.0f;
        n = frames / gFrameStep;
        t->rootMove[2] = gThanatosDistance / (f32)n;
        SLIDE_SAVED_Z(t) = t->rootMove[2];
        t->timer0 = n;
        y = yaw;
        cur = (u16)t->rot[1];
        if (cur < y) {
            d = y - cur;
        } else {
            d = cur - y;
        }
        if (d > 0x8000) {
            d = 0x10000 - d;
        }
        if (y < cur) {
            y += 0x10000;
        }
        y -= cur;
        if (y > 0x8000) {
            t->spin[1] = -(d / n);
        } else {
            t->spin[1] = d / n;
        }
        Geom_PitchAndHeadingTo(ang, t->pos, &p.x);
        t->unk96 = ang[1];
        break;
    case 1:
        D_0023BFE0 = 1;
        if (--t->timer0 <= 0) {
            t->act[3]++;
            *(Vec3 *)t->pos = t->goalPosVec;
            t->rot[1] = yaw;
            return 1;
        }
        t->rootMove[2] = SLIDE_SAVED_Z(t);
        t->rot[1] += t->spin[1];
        break;
    default:
        return 1;
    }
    return 0;
}

#ifdef VERSION_F2
/* The caterpillar's Thanatos_SlideToSpot: goes to `to` over `frames` frames and turns to `yaw`; the root motion a frame
   is worked out from a quarter of the time. Returns 1 at the end.
   File 2 only. */
s32 Caterpillar_SlideToSpot(Thing *t, Vec3 *to, u16 yaw, u16 frames) {
    Vec3 p = *to;
    s16 ang[4];
    u32 y;
    u32 cur;
    u32 d;
    s32 n;

    switch (t->act[3]) {
    case 0:
        gCaterpillarIsSliding = 1;
        t->act[3]++;
        D_24B1EC = t->pos[0] - p.x;
        D_24B1E8 = t->pos[2] - p.z;
        gCaterpillarGoalDistance = Math_SafeSqrt(D_24B1EC * D_24B1EC + D_24B1E8 * D_24B1E8);
        t->rootMove[0] = 0.0f;
        t->rootMove[1] = 0.0f;
        CATERPILLAR_SLIDE(t) = t->rootMove[2] = gCaterpillarGoalDistance / (f32)((s32)((u32)frames >> 2) / gFrameStep);
        n = frames / gFrameStep;
        t->timer0 = n;
        y = yaw;
        cur = (u16)t->rot[1];
        if (cur < y) {
            d = y - cur;
        } else {
            d = cur - y;
        }
        if (d > 0x8000) {
            d = 0x10000 - d;
        }
        if (y < cur) {
            y += 0x10000;
        }
        y -= cur;
        if (y > 0x8000) {
            t->spin[1] = -(d / n);
        } else {
            t->spin[1] = d / n;
        }
        Geom_PitchAndHeadingTo(ang, t->pos, &p.x);
        t->unk96 = ang[1];
        break;
    case 1:
        gCaterpillarIsSliding = 1;
        if (--t->timer0 <= 0) {
            t->act[3]++;
            t->rot[1] = yaw;
            return 1;
        }
        t->rootMove[2] = CATERPILLAR_SLIDE(t);
        t->rot[1] += t->spin[1];
        break;
    default:
        return 1;
    }
    return 0;
}
#endif

#ifdef VERSION_F1
/* Two-step timer tick (act[2] 0 and 1): sets a countdown, then calls Thanatos_ChooseNext and Enemy_ForgetTargets
   when it ends; runs the actor's animation and sets player flag 0x50 every frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_PauseAfterEntryStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer0 = 0xB4 / gFrameStep;
        break;
    case 1:
        if (--t->timer0 <= 0) {
            Thanatos_ChooseNext();
            Enemy_ForgetTargets(t);
        }
        break;
    }
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    PlayerFlag_Put(0x50, 1, 0);
}
#endif

/* Picks a new four-step action for the actor from the table row the dice choose and arms its wait, unless the actor's
   state check refuses. File 2 uses its own check and its own look behind.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_PickCalmAction(Thing *t) {
    s32 i;

    /* File 2 asks its own check, which answers the other way round, and looks behind with its own routine */
    if (VER(Thanatos_WaitIfNotRoomOwner(t) == 0, func_006D4B20(t) != 0)) {
        VER(Thanatos_FindPlayerBehind, func_006D4F90)(t);
        gThanatosRandom = random_number(1) & 0xF;
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the index is copied
           in the condition; using the counter itself loads it again */
        for (gSharedLoopCounter = 0; (i = gSharedLoopCounter) < 4; gSharedLoopCounter++) {
            t->act[i] = D_00707BA0[gThanatosRandom][i];
        }
        t->act[2] = 0xFF;
        t->timer1 = D_0023B2F0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
    }
}

/* As Thanatos_PickCalmAction for a three-step row: also copies the row's fourth byte into the actor and clears the
   last step.
   File 2 uses its own check first, as in Thanatos_PickCalmAction.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_PickSpottedAction(Thing *t) {
    s32 i;

    if (VER(Thanatos_WaitIfNotRoomOwner(t) == 0, func_006D4B20(t) != 0)) {
        gThanatosRandom = random_number(1) & 0xF;
        for (gSharedLoopCounter = 0; (i = gSharedLoopCounter) < 3; gSharedLoopCounter++) {
            t->act[i] = D_00707BE0[gThanatosRandom][i];
        }
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->unkD65 = D_00707BE3[gThanatosRandom * 4];
        t->timer1 = D_0023B2F0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
    }
}

/* As Thanatos_PickSpottedAction, also timing its next move from the actor's step row; for a player in danger
   (condition 2) step 2
   becomes step 1.
   File 2 uses its own check first, as in Thanatos_PickCalmAction.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_PickAttack(Thing *t) {
    s32 i;

    if (VER(Thanatos_WaitIfNotRoomOwner(t) == 0, func_006D4B20(t) != 0)) {
        gThanatosRandom = random_number(1) & 0xF;
        for (gSharedLoopCounter = 0; (i = gSharedLoopCounter) < 3; gSharedLoopCounter++) {
            t->act[i] = D_00707C20[gThanatosRandom][i];
        }
        t->act[2] = 0xFF;
        t->unkD65 = D_00707C23[gThanatosRandom * 4];
        t->timer1 = D_0023B2F0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        t->timer3 = Enemy_PickRandomWait(t->unkC88);
        if (gThanatosTarget->condition == CONDITION_DANGER && t->act[1] == 2) {
            t->act[1] = 1;
        }
    }
}
