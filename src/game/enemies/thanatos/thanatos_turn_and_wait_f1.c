/* FILE 1 ONLY | game > enemies > thanatos > thanatos_turn_and_wait_f1.c */
/* Thanatos Tyrant (type 43). Its actions are listed at the top of thanatos_f1.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "savedtarget.h"
#include "vu0.h"
#include "thanatos.h"
#include "enemy_update.h"
#include "game_enemies_thanatos_types.h"
#include "actor_step.h"
#include "enemy_splash.h"
#include "game_setup.h"
#include "regis_licker.h"
#include "game_enemies_thanatos_decls.h"
#include "enums/act_thanatos.h"

extern Thing *gThanatosTarget;

s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Thanatos_ChooseNext(Thing *t);
void Vec3_Sub();

/* Action 1, step 1: turns round with motion 7, then waits for a target (action 5).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_TurnAndWaitStep(Thing *t) {
    t->parts[33] |= 1;
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        Thanatos_SetMotion(t, 7, 0, 0.0f, 10.0f);
        t->tellOthers = 0x3C;
        break;
    case 0:
        t->act[2] = 1;
        Thanatos_SetMotion(t, 7, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = 2 / gFrameStep;
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer0 <= 0) {
            t->act[0] = THANATOS_ACT_WAIT;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            t->rot[1] ^= -0x8000;
        }
        break;
    }
}

/* Starts action 7 (piece 0xFF) at the place and heading it has saved (0xD14, 0xD4C). In rooms 0x50 and 0x56 a table
   picks step 0 or 1; elsewhere it is step 0.
   Games: File 1 only.
   Versions: Japanese. */
void func_006C0840(Thing *t) {
    t->act[0] = THANATOS_ACT_RUN_TARGET_ACTION;
    t->act[1] = 0;
    t->act[2] = 0xFF;
    t->act[3] = 0;
    switch (t->room) {
    case 0x50:
        if (D_0023B2EE[FIELD(t, u8, 0xD6C)] == 1) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
        break;
    case 0x56:
        if (D_0023B310[FIELD(t, u8, 0xD6C)] == 1) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
        break;
    }
    *(Vec3 *)t->pos = FIELD(t, Vec3, 0xD14);
    t->rot[1] = FIELD(t, s16, 0xD4C);
}

/* Whether its route point (goalPos) is the place saved at 0xD14.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
u8 Thanatos_IsRouteSetToSavedPlace(Thing *t) {
    if (FIELD(t, f32, 0xD14) != (t->goalPos)[0]) {
        return 0;
    }
    if (FIELD(t, f32, 0xD18) != (t->goalPos)[1]) {
        return 0;
    }
    return FIELD(t, f32, 0xD1C) == (t->goalPos)[2];
}

/* Whether its route point (goalPos) is where to stand for the door it is heading for (0xABC).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
u8 Thanatos_IsRouteSetToDoor(Thing *t) {
    if (t->standPos[0] != (t->goalPos)[0]) {
        return 0;
    }
    if (FIELD(t, f32, 0xAC0) != (t->goalPos)[1]) {
        return 0;
    }
    return FIELD(t, f32, 0xAC4) == (t->goalPos)[2];
}

/* Action 5, waiting: goes for a target as soon as it has one, else runs the function of its current step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_Wait(Thing *t) {
    if (Enemy_PickTarget(t, 0xFA) != 0) {
        Thanatos_PickSpottedAction(t);
        return;
    }
    t->parts[33] |= 1;
    D_00707AF8[t->act[1]](t);
    PlayerFlag_Put(0x50, 1, 0);
}

#ifdef NON_MATCHING   /* 5 of 89 instructions differ: the original leaves the delay slot of the second room test empty
                         and fills that of the "behind" test */
/* Where to stand for a door, and the rest of the block. */
typedef struct {
    u8 pad0[0xABC];
    f32 unkABC[3]; /* 0xABC */
    f32 unkAC8[2]; /* 0xAC8 */
    f32 unkAD0[2]; /* 0xAD0 */
} V6C0BE0;

s32 Enemy_IsRunByThisMachine(Thing *t);
s32 Enemy_FindNextRouteDoorPose(DrawObjFull *t, s8 *a, s16 *b, Vec3 *c);

s32 Enemy_FindNextRouteDoorPose(DrawObjFull *o, s8 *edge, s16 *frame, Vec3 *pos);

/* Compares where it stands with the door it is heading for, by Thanatos_GetRoomFloorBand's number for a place in the
   room. 0 when
   it is not ours to run, is in room 0x56, knows a player (over 250) or has no door to go to; 1 for the same number (and
   in any room but 0x50), 2 when the door's is higher, 3 when it is lower.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Thanatos_CompareFloorWithDoor(Thing *t) {
    V6C0BE0 *v = (V6C0BE0 *)t;
    s16 i;
    s8 mine;
    s8 theirs;
    s32 result;

    if (!(Enemy_IsRunByThisMachine(t) & 0xFF)) {
        return 0;
    }
    if (t->room == 0x56) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (t->interest[0][i] > 0xFA) {
            return 0;
        }
    }
    if (Enemy_FindNextRouteDoorPose((Character *)t, (s8 *)v->unkAD0, (s16 *)v->unkAC8, (Vec3 *)v->unkABC) == 0) {
        return 0;
    }
    if (t->room == 0x56 || t->room == 0x50) {
    } else {
        return 1;
    }
    mine = Thanatos_GetRoomFloorBand(t->room, t->pos);
    theirs = Thanatos_GetRoomFloorBand(t->room, v->unkABC);
    if (mine == -1 || theirs == -1) {
        return 0;
    }
    if (mine == theirs) {
        return 1;
    }
    if (mine < theirs) {
        return 2;
    }
    result = 0;
    if (theirs < mine) {
        result = 3;
    }
    return result;
}
#endif

/* Action 7: runs the function of its current step, or picks another action when it has no target.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_RunTargetAction(Thing *t) {
    Thing *target = t->target;

    gThanatosTarget = target;
    if (target == NULL) {
        Thanatos_ChooseNext(t);
        return;
    }
    D_0023B290[t->act[1]](t);
    PlayerFlag_Put(0x50, 1, 0);
}

/* Its jump: how far it moves each frame (0xD58). */
#define JUMP(t) (((ThanatosJumpView *)(t))->jump)
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the moves read the jump
   through a raw offset from 0xD54, the step before it. */
#define JUMP_RAW(t) ((f32 *)((u8 *)(t) + 0xD54))


/* A jump step (act[2] 0xFF, 0 to 5): starts motion 0xE, and in room 0x50 or 0x56 leaps forward (15 or 8 game units a
   frame, 24 or 20 up, slowed by 4 or 3 a frame) until it lands on its floor, plays motion 0xF and puts effect 0x81
   on its matrix, then hands over to Thanatos_ChooseNext when the motion says so. Nothing in the game points at it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_JumpInRoomStep(Thing *t) {
    Mat44 m;
    Vec3 out;
    Vec3 in;

    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x40;
        /* fall through */
    case 0:
        t->act[2] = 1;
        if (D_00707EE8[0] != (u16)t->layers[0].motion) {
            Thanatos_SetMotion(t, 0xE, 0, 0.0f, 20.0f);
        }
        in.x = 0.0f;
        in.y = 0.0f;
        switch (t->room) {
        case 0x50:
            in.z = 15.0f;
            Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&out, &in, &m);
            *(Vec3 *)JUMP(t) = out;
            JUMP(t)[1] = 24.0f;
            t->accel[0] = -0.0f;
            t->accel[1] = -4.0f;
            t->accel[2] = -0.0f;
            break;
        case 0x56:
            in.z = 8.0f;
            Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&out, &in, &m);
            *(Vec3 *)JUMP(t) = out;
            JUMP(t)[1] = 20.0f;
            t->accel[0] = -0.0f;
            t->accel[1] = -3.0f;
            t->accel[2] = -0.0f;
            break;
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 36.0f)) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        t->noFloor = 1; /* it is not put on the floor */
        t->moveFlags = 1;
        t->pos[1] += JUMP_RAW(t)[2];
        JUMP(t)[1] += t->accel[1];
        t->pos[0] += JUMP_RAW(t)[1];
        JUMP(t)[0] += t->accel[0];
        t->pos[2] += JUMP_RAW(t)[3];
        JUMP(t)[2] += t->accel[2];
        if (JUMP(t)[1] < 0.0f) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        t->noFloor = 1; /* it is not put on the floor */
        t->moveFlags = 1;
        t->pos[1] += JUMP_RAW(t)[2];
        JUMP(t)[1] += t->accel[1];
        t->pos[2] += JUMP_RAW(t)[3];
        if (t->pos[1] < t->floorY) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->floorY;
            Thanatos_SetMotion(t, 0xF, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(t);
        }
        break;
    case 4:
        t->act[2]++; /* on to the next piece */
        Effect_SpawnWithCounter(0x81, t->mtx, NULL, 0);
        /* fall through */
    case 5:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            Thanatos_ChooseNext(t);
        }
        break;
    }
}

/* Which of the four players it would notice within 500 behind it (turned half round for the test), or -1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s8 Thanatos_FindPlayerBehind(Thing *t) {
    DrawObjFull *p = gPlayers;

    t->rot[1] ^= 0x8000;
    for (gSharedLoopCounter = 0; gSharedLoopCounter < 4; gSharedLoopCounter++) {
        if (Enemy_NoticesIfRunHere(t, p, 0x5550, 0x14, 500.0f)) {
            t->rot[1] ^= 0x8000;
            return gSharedLoopCounter;
        }
        p++;
    }
    t->rot[1] ^= 0x8000;
    return -1;
}

/* When the saved action is 1, 5 or 6, works out the way and the turn to the saved place, and whether it is more than
   200 away. Returns 1 when it is less than 500 away.
   Name: from a community label, not checked against the game.
   Games: File 1 only.
   Versions: Japanese. */
s32 test_actor_6f18a0_cached_target_range(Thing *t) {
    SavedTargetThing *v = (SavedTargetThing *)t;
    f32 d;

    if (test_actor_6f18a0_target_class_is_one(t) != 0) {
        Vec3_Sub((Vec3 *)v->toTarget, (Vec3 *)v->savedPos, (Vec3 *)t->pos);
        d = flvecCalcLength((Vec3 *)v->toTarget);
        v->turnError = v->savedYaw - v->yaw;
        if (d >= 500.0f) {
            return 0;
        }
        if (d <= 200.0f) {
            v->farBand = 0;
        } else {
            v->farBand = 1;
        }
        return 1;
    }
    return 0;
}


/* Plays motion 0x14 and turns toward gThanatosTarget until the target enters the view cone.
   File 1 only. */
// src: BEHAVIOUR (action 6 turn and watch target)

/* Maps a world y coordinate in room 0x50 or 0x56 to floor band 0..2, or -1 outside those bands.
   File 1 only. */
// src: BEHAVIOUR (multi-level room floor band)

/* Applies incoming hit damage, runs the hit reaction callback, and sets defeat or flinch actions.
   File 1 only. */
// src: BEHAVIOUR (damage intake and defeat check)


/* Opens or enters the target door in motions 0x17, 0x12, and 3 while sliding toward saved.
   File 1 only. */
// src: BEHAVIOUR (action 8 door open and cross)
