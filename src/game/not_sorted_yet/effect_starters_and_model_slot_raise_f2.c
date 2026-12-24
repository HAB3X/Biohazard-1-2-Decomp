/* FILE 2 ONLY | game > not sorted yet > effect_starters_and_model_slot_raise_f2.c */
/* File 2 code with no part of its own yet: the scripted motion step 0xD9 (0xD7 and 0xD8 are in
   scripted_motion_steps_d7_d8_f2.c), effect starters (a turned delayed effect, an effect group, an effect toward the
   camera, three ground effects), and a task that raises a model slot along a curve. The tentacle tip's steps that were
   here are in enemies/tentacle_tip/tentacle_tip_glide_and_die_f2.c. */

#include "common.h"
#include "room_model_keys.h"
#include "object.h"
#include "job.h"
#include "thing.h"
#include "effect.h"
#include "vu0.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "cam_height_step.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "game_types.h"
#include "partner_ai_file2.h"
#include "player_movement.h"
#include "enemy_splash.h"
#include "motionm.h"
#include "game_not_sorted_yet_f2_decls.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "effect_starters_f2_decls.h"

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);

f32 flConvertStoR(u16 a);

/* A request to start an effect: its kind, where, and how long. */
typedef struct {
    s32 kind;           /* 0x00: 0, 1 or 2 */
    s32 pos[3];         /* 0x04 */
    s16 life;           /* 0x10 */
} EffectRequest;
void Mtx_RotAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);

void Vec3_Add(f32 *out, const f32 *a, const f32 *b);

/* An enemy as the hit-reaction code sees it. */

extern void (*gHitEffects[])(HitEnemy *t, u8 a);
extern u8 D_00470090[];

/* The standing ready-weapon action of a player: takes the weapon out, starts the aim, the fire or the reload
   from the buttons, and counts down the repeat delay. Returns 1 when it started another action. */

/* A task that moves a bound model slot along keyframes, and the task that spawned it. */
typedef struct SlotTask SlotTask;
typedef struct {
    u8 pad0[0x74];
    SlotTask *children[2]; /* 0x74 */
    u8 pad7C;
    u8 done;                /* 0x7D: how many of its children have finished */
} SlotOwner;

struct SlotTask {
    u8 pad0[4];
    u8 moveIndex;           /* 0x04: its entry in D_0023B320 */
    u8 pad5;
    u8 slot;                /* 0x06: the model slot it moves */
    u8 pad7;
    u8 step;                /* 0x08: 0 start, 1 and 3 move, 2 wait, 4 and up clean up */
    u8 pad9[3];
    s16 time;               /* 0x0C: frames into the current key pair */
    s16 key;                /* 0x0E: the current key */
    u8 pad10[2];
    s16 delay;              /* 0x12: frames to wait in step 2 */
    u8 pad14[0x28 - 0x14];
    SlotOwner *owner;      /* 0x28 */
    u8 pad2C[4];
    f32 pose[16];           /* 0x30: the slot's matrix when it started; moved along x */
    u8 pad70[0x10];
    f32 angle;              /* 0x80: (the yaw task) its angle in degrees */
    f32 angleStep;          /* 0x84: degrees per frame */
};
extern u8 D_00470090[];
void bind_model_slot_to_pose(s32 slot, void *pose);
void Model_ClearSlotFlag(u8 n);
void request_bank2_sound_remapped(f32 *pos, s32 a);

/* The first time a player enters one of the listed room pairs, raises its event flag and starts the scene's matrix
   curve task and sound; returns the kind it started (2 when the pair was already done, 0 when it is not listed). */

/* A 4x4 matrix copied as one block. */

/* Written this way so it rebuilds the original exactly; the game plays the same. match: the sum as a call keeps the
   matrix height as the first operand. File 2 only.
   Games: File 2 only.
   Versions: Japanese. */
static inline f32 Raised(f32 height, f32 rise) {
    return height + rise;
}

extern u8 D_00470090[];

/* Step 0xD9 of action 1: plays one scripted motion of the character once, then returns it to its standing action
   and motion.
   File 2 only. */
void Char_StepScriptedMotionD9(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x25; /* what others see it doing: number 0x25 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_007173A0);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
}

/* Plays a short motion from a table without a blend, waits for it to end, then makes the character stand.
   File 2 also starts a timer (15 or 30 frames by the frame rate) and ends in step 0xFF.
   File 2 only. */
void Char_PlayShortMotionThenStandF2(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x26; /* what others see it doing: number 0x26 (not named yet) */
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
#ifdef VERSION_F2
        start_actor_ce8_highbyte_increase(o, 0, gOptions.halfRate ? 15 : 30); /* File 2 only */
#endif
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0023A7D0);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
#ifdef VERSION_F2
            o->act[2] = 0xFF; /* File 2 ends in step 0xFF */
#else
            o->act[2]++; /* on to the next piece */
#endif
        }
        break;
    case VER(3, 0xFF):
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
}

/* Walks a character to the spot in front of a door, plays a short motion there and then makes it stand.
   File 2 blends the motion in from 16 frames back for character type 2 and 8 for the others.
   File 2 only. */
void Char_WalkToDoorSpotThenPlayMotionF2(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x35; /* what others see it doing: number 0x35 (not named yet) */
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 0);
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
#ifdef VERSION_F2
        /* File 2 blends in over 16 frames back for character type 2 (byte 0xBB2), 8 for the others */
        Char_StartMotionRef(o, 0.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f, &D_0023A7D8);
#else
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0023A7D8);
#endif
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
}

/* Starts effect 0x62 at a point with a random turn about the vertical axis, after `life` frames, and scales it
   unless `scale` is 1.
   File 2 only. */
void Effect_StartTurnedDelayed(f32 *ofs, s16 life, f32 scale) {
    Mat44 m;
    Obj250L *fx;

    flmatInit((f32 *)&m);
    flmatRotY33((f32 *)&m, flConvertStoR(random_number(1)));
    fx = Effect_Spawn(&m, ofs, D_0071F5A2[0], 0x62, 0, 0x1A193,
        Effect_WaitThenStart);
    if (fx != NULL) {
        fx->timer0 = life;
        if (scale != 1.0f) {
            fx->velocity[2] = scale;
            fx->velocity[1] = scale;
            fx->velocity[0] = scale;
            fx->unk23E = 4;
        }
    }
}

/* Starts the effect group a request names: kind 0 a flame group, kind 1 effects 0x81 and 0xC2 (the second held for
   3 frames), kind 2 effect 0x41 with a 26-frame delay.
   File 2 only. */
void Effect_SpawnFromRequest(EffectRequest *req) {
    f32 at[3];
    Obj250L *fx;
    s32 kind = req->kind;
    s16 life;

    at[0] = req->pos[0];
    at[1] = req->pos[1];
    at[2] = req->pos[2];
    life = req->life;
    switch (kind) {
    case 0:
        func_005B2C80(at, life, 1, 1, 1.0f);
        break;
    case 1:
        Effect_Spawn(NULL, at, D_0071F5C1[0], 0x81, 0, 0x1A193,
            Effect_UpdateSimple);
        fx = Effect_SpawnStandard(NULL, at, D_0071F602[0], 0xC2, 0,
            0x1A193);
        if (fx != NULL) {
            fx->timer0 = 3;
        }
        break;
    case 2:
        fx = Effect_Spawn(NULL, at, D_0071F581[0], 0x41, 0, 0x1A193,
            Effect_WaitThenStart);
        if (fx != NULL) {
            fx->timer0 = 0x1A;
        }
        break;
    }
}

/* Starts effect 0x62 at a random point near an actor's matrix, moved 30 units toward the camera.
   File 2 only. */
void Effect_StartNearMatrixTowardCamera(Mat44 *m) {
    f32 at[3];
    f32 dir[3];
    u16 r;

    r = random_number(1);
    at[0] = 42.0f + (r & 0xF);
    at[1] = 109.0f + ((r >> 8) & 0x1F);
    at[2] = 0.0f;
    flvecApplyMat33_2(at, (f32 *)m);
    at[0] += m->m[3][0];
    at[1] += m->m[3][1];
    at[2] += m->m[3][2];
    PointToPoint(dir, gCameraPos, at);
    Vec3_AddScaledDirection(30.0f, dir, at, at);
    Effect_SpawnStandard(NULL, at, D_0071F5A2[0], 0x62, 0, 0x1A193);
}

/* Starts three ground effects (0x28 with a random spin, 0x29 and 0x2A) just above the floor under a point, all
   turned a quarter turn.
   File 2 only. */
void Effect_StartThreeGroundEffects(DrawObjFull *o, f32 *ofs) {
    Mat44 m;
    f32 at[3];
    u8 kind;
    Obj250L *fx;

    flmatInit((f32 *)&m);
    Mtx_RotAngles(0x4000, 0x4000, 0, &m);
    Vec3_Add(at, o->pos, ofs);
    at[1] += 100.0f;
    at[1] = 1.0f + Coll_GetFloorHeight(at, &kind, 0xFF);
    fx = Effect_Spawn(&m, at, -1, 0x28, 0, 0x1A193,
        Effect_UpdateSimple);
    if (fx != NULL) {
        FIELD(fx, s16, 0x94) = random_number(1);
        fx->unk23E = 2;
    }
    Effect_SpawnStandard(&m, at, -1, 0x29, 0, 0x1A193);
    Effect_SpawnStandard(&m, at, 0, 0x2A, 0, 0x1A193);
}

/* Written this way so it rebuilds the original exactly; the game plays the same. match: built with loop-invariant
   code motion off (99 of 139 words differ without it, checked with tools/try.py). */
#pragma push
#pragma opt_loop_invariants off
/* A task that raises a model slot along a keyframed curve, with a sound at the start, and unbinds the slot when the
   curve ends.
   File 2 only. */
void ModelSlot_RaiseAlongCurve(SlotTask *t) {
    u8 *base = D_00470090;
    MoveKey *key;
    f32 y;
    s8 i;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        bind_model_slot_to_pose(t->slot, t->pose);
        request_bank2_sound_remapped(NULL, 0x9B);
        break;
    case 1:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
            key = &D_0024A5F0[t->key];
            y = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            y += key[0].offset;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
            }
            t->pose[12] = ((f32 *)(base + (t->slot << 6)))[0xB50 / 4];
            t->pose[13] = Raised(((f32 *)(base + (t->slot << 6)))[0xB54 / 4], y);
            t->pose[14] = ((f32 *)(base + (t->slot << 6)))[0xB58 / 4];
            t->pose[15] = ((f32 *)(base + (t->slot << 6)))[0xB5C / 4];
        }
        break;
    case 2:
        Model_ClearSlotFlag(t->slot);
        *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(Pose16 *)t->pose;
        Task_Free(t);
        break;
    }
}
#pragma pop
