/* FILE 2 ONLY | game > not sorted yet > effect_starters_and_model_slot_raise_f2.c */
/* File 2 code with no folder of its own yet: three character steps that play a short motion and then stand (action 1
   steps 0xD9, 0xDB and 0xDC; 0xD7 and 0xD8 are in scripted_motion_steps_d7_d8_f2.c), effect starters (a turned
   delayed effect, a requested effect group, an effect toward the camera, three effects on the floor), and a task
   that lifts a room model along a curve. The tentacle tip's steps that were here are in
   enemies/tentacle_tip/tentacle_tip_glide_and_die_f2.c.
   Words: action 1 is the normal actions (docs/VALUES.md, "Player actions"), and each of its steps runs every frame
   while a character is in it. Effect numbers are rows of the game's effect table, each a picture or particle set;
   most have no name yet, and which picture each is has not been checked in the game. A "matrix" is the 16 numbers
   that hold a thing's position and turn. Callers named func_ plus an address are File 2 routines not yet turned into
   C. A "model slot" is one of the room's movable models, kept in numbered places of the room's work area.
   Games: File 2 only.
   Versions: Japanese. */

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

extern void (*gHitEffects[])(HitEnemy *t, u8 a);
extern u8 D_00470090[];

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

/* Adds rise to height. It exists only so the compiler adds the two numbers in the original's order, to rebuild the
   original exactly (ModelSlot_RaiseAlongCurve uses it).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline f32 Raised(f32 height, f32 rise) {
    return height + rise;
}

extern u8 D_00470090[];

/* Plays one scripted motion of a character once (the motion named in the program's data at D_007173A0, blended in
   over 10 frames), with its motion kind set to 37 (0x25, not named yet). When the motion ends the character stands
   again (action 1, the standing motion 0x2050). It is step 217 (0xD9) of action 1, run every frame while the
   character is in that step; which scenes put a character in it is not worked out yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Plays a short motion of a character (the one named in the program's data at D_0023A7D0) with no blend, and starts
   a count of half a second on the character (15 frames at 30 a second, 30 at 60; start_actor_ce8_highbyte_increase,
   which raises one of its numbers over that time; what that number drives is not worked out yet). When the motion
   ends the character stands again (action 1, the standing motion 0x2050). It is step 219 (0xDB) of action 1, run
   every frame while the character is in that step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Walks a character to its standing spot in front of a door (Char_StepToDoorSpot), then plays a short motion there
   (the one named in the program's data at D_0023A7D8), blended in from 16 frames back for a character whose type
   byte (at 0xBB2 in File 2's character record) is 2, and from 8 for the others (which characters have type 2 is not
   worked out yet). When the motion ends the character stands again (action 1, the standing motion 0x2050). It is
   step 220 (0xDC) of action 1, run every frame while the character is in that step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Starts effect 0x62 at a point, turned a random way about the up-down line, after life frames (30 a second), and
   scales it unless scale is 1 (full size). Two File 2 routines not yet turned into C call it: Door_SpawnSplinters
   (which starts a group of effects) and Job_SpawnEffectListThenSound; what the player sees is not worked out yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_StartTurnedDelayed(f32 *ofs, s32 life, f32 scale) {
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

/* Starts the effects a request names at its point: kind 0 the group of effects that Door_SpawnSplinters (not turned
   into C yet) starts, for life frames; kind 1 effects 0x81 and 0xC2 (the second 3 frames later, 0.1 seconds at 30 a
   second); kind 2 effect 0x41 after 26 frames (about 0.9 seconds). A File 2 routine not yet turned into C calls it
   (func_0066FC30), so what the player sees is not worked out yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_SpawnFromRequest(EffectRequest *req) {
    f32 at[3];
    Obj250L *fx;
    s32 kind = req->kind;
    s32 life;

    at[0] = req->pos[0];
    at[1] = req->pos[1];
    at[2] = req->pos[2];
    life = req->life;
    switch (kind) {
    case 0:
        Door_SpawnSplinters(at, 1.0f, life, 1, 1);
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

/* Starts effect 0x62 at a random point near a matrix's place (42 to 57 game units across, 109 to 140 up, turned
   with it), moved 30 game units toward the camera so it shows in front. A File 2 routine not yet turned into C calls
   it (Door_TakeDamage), so what the player sees is not worked out yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Starts three effects 1 game unit above the floor below a point near a character (0x28 with a random spin, 0x29 and
   0x2A), all lying flat on the floor (turned a quarter turn, 0x4000 of 0x10000). A File 2 routine not yet turned into
   C calls it (Enemy_StepShootAtPlayer), so which marks the player sees is not worked out yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Code note: match: (kept this way to rebuild the original exactly) the #pragma lines turn one compiler setting off
   for this function (moving unchanging sums out of the loop); without it 99 of its 139 machine words differ, checked
   with tools/try.py. */
#pragma push
#pragma opt_loop_invariants off
/* A task that lifts one of the room's models (a model slot) along a curve (D_0024A5F0 in the program's data: a list
   of keys, each a height in game units at a time in 60ths of a second). Each frame it moves the time on by two steps
   at 30 frames a second (one at 60), so the curve plays at the same speed either way. On its first frame it copies
   the slot's place, ties the model to that copy (bind_model_slot_to_pose) and plays sound 155 (0x9B) of sound bank 2;
   when the curve ends it puts the moved place back into the slot, clears its flag and ends. The player sees the room
   model rise. A File 2 routine not yet turned into C (Job_RaiseModelWithPrompt) starts it, so which room model it
   lifts is not worked out yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ModelSlot_RaiseAlongCurve(SlotTask *t) {
    u8 *base = D_00470090;
    MoveKey *key;
    f32 y;
    s8 i;

    switch (t->step) {
    /* first frame: copy the place, bind the model to it, play the sound */
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        bind_model_slot_to_pose(t->slot, t->pose);
        request_bank2_sound_remapped(NULL, 0x9B);
        break;
    /* every frame: move along the curve (two time steps at 30 a second) */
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
    /* the curve has ended: keep the new place and end */
    case 2:
        Model_ClearSlotFlag(t->slot);
        *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(Pose16 *)t->pose;
        Task_Free(t);
        break;
    }
}
#pragma pop
