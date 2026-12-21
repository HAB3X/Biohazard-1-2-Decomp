/* BOTH GAMES | game > sound > sound.c */
/* Sound. */

#include "common.h"
#include "thing.h"
#include "enemy_splash.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "ver.h"
#include "options.h"
#include "job.h"
#include "zone.h"
#include "item.h"
#include "model.h"
#include "effect.h"
#include "vu0.h"

extern u16 gFrameCounter;          /* the frame counter */
void Enemy_SelectDoorModelAtFrame(s32 frame, Thing *t, f32 speed);
s32 Enemy_PlayVariedSoundAtFrame(s32 frame, Thing *t, s32 sound, s32 vary,
    f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
void crossing_gated_surface_audio_and_bank_one_variant_candidate(s32 frame, Thing *t, s32 kind, f32 speed);
void Enemy_PlaySoundAtFrame(s32 frame, Thing *t, s32 sound, s32 range,
    f32 speed);
void request_spatial_actor_sound_bank12(Thing *t, s32 sound, s32 a);

#include "room_model_task.h"

typedef struct {
    u8 unk0[0xB20];
    Mat44 pose[1];
} PoseTab;

#define RPART(k) (&((PoseTab *)(r + (k) * 0x40))->pose[0])


/* Plays the sounds of six motions of a related actor as their listed frames pass.
   File 1 only. */
void Sound_PlayMotionCrossings(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x6E:
        if (gGame.playFrames & 1) {
            Enemy_PlaySoundAtFrame(0xC, t, 0, 0, speed);
        } else {
            Enemy_PlaySoundAtFrame(0xC, t, 1, 0, speed);
        }
        Enemy_PlayVariedSoundAtFrame(0xC, t, 0, 1, speed);
        break;
    case 0x70:
        Enemy_PlaySoundAtFrame(0, t, 2, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(0x52, t, 3, 2, speed);
        break;
    case 0x12E:
    case 0x12F:
        Enemy_PlaySoundAtFrame(2, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(2, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        break;
    }
}

#pragma push
/* match: the original reads gOptions.halfRate again on every pass of the step loop instead of hoisting it. */
#pragma opt_loop_invariants off
/* Turns a bound room model slot around Y along keyframe curve D_0023AAF0[t->curve] while awake, then restores its
   matrix on step 2.
   Both games. */
void ModelSlot_TurnYByCurve(TurnTask *t) {
    SwitchKey *k;
    f32 f;
    Mat44 m;
    s8 j;
    u8 *r = D_00470090;

    switch (t->state) {
    case 0:
        t->state++;
        t->frame = 0;
        t->key = 0;
        t->mtx = ((PoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0];
        bind_model_slot_to_external_pose_and_copy_current_pose(t->model, &t->mtx);
        break;
    case 1:
        for (j = 0; j < gOptions.halfRate + 1; j++) {
            if (t->go != 1) {
                continue;
            }
            k = &D_0023AAF0[t->curve][t->key];
            f = (k[1].v - k[0].v) * (f32)(t->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            f += k[0].v;
            t->frame++;
            if (k[1].t <= t->frame) {
                k++;
                t->key++;
            }
            if (k[1].t < 0) {
                t->go = 0;
                t->state = 0;
            }
            func_00340310(0, flConvertRtoS(f) & 0xFFFF, 0, &m);
            flmatInit(&t->mtx);
            flmatMul33(&t->mtx, RPART(t->model), &m);
            t->mtx.m[3][0] = RPART(t->model)->m[3][0];
            t->mtx.m[3][1] = RPART(t->model)->m[3][1];
            t->mtx.m[3][2] = RPART(t->model)->m[3][2];
            t->mtx.m[3][3] = RPART(t->model)->m[3][3];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->model);
        ((PoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0] = t->mtx;
        Task_Free(t);
        break;
    }
}

/* Turns a bound room model slot around X along keyframe curve D_0023AAF8[t->curve] while awake, clearing both signal
   halfwords when the curve finishes.
   Both games. */
void ModelSlot_TurnXByCurve(TurnTask *t) {
    SwitchKey *k;
    f32 f;
    Mat44 m;
    s8 j;
    u8 *r = D_00470090;

    switch (t->state) {
    case 0:
        t->state++;
        t->frame = 0;
        t->key = 0;
        t->mtx = ((PoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0];
        bind_model_slot_to_external_pose_and_copy_current_pose(t->model, &t->mtx);
        break;
    case 1:
        for (j = 0; j < gOptions.halfRate + 1; j++) {
            if (t->go != 1) {
                continue;
            }
            k = &D_0023AAF8[t->curve][t->key];
            f = (k[1].v - k[0].v) * (f32)(t->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            f += k[0].v;
            t->frame++;
            if (k[1].t <= t->frame) {
                k++;
                t->key++;
            }
            if (k[1].t < 0) {
                t->go = 0;
                t->unk12 = 0;
                t->state = 0;
            }
            func_00340310(flConvertRtoS(f) & 0xFFFF, 0, 0, &m);
            flmatInit(&t->mtx);
            flmatMul33(&t->mtx, RPART(t->model), &m);
            t->mtx.m[3][0] = RPART(t->model)->m[3][0];
            t->mtx.m[3][1] = RPART(t->model)->m[3][1];
            t->mtx.m[3][2] = RPART(t->model)->m[3][2];
            t->mtx.m[3][3] = RPART(t->model)->m[3][3];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->model);
        ((PoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0] = t->mtx;
        Task_Free(t);
        break;
    }
}
#pragma pop

/* File 1 only. */
void animate_z_rotation_child_using_split_curve_and_time_tables_candidate(TurnTask *t) {
    s8 j;
    u8 *r;
    SwitchKey *k;
    SwitchKey *e;
    f32 f;
    Mat44 m;

    r = D_00470090;
    switch (t->state) {
    case 0:
        t->state++;
        t->frame = 0;
        t->key = 0;
        t->mtx = *(Mat44 *)((u32)(t->model << 6) + (u32)r + 0xB20);
        bind_model_slot_to_external_pose_and_copy_current_pose(t->model, &t->mtx);
        break;
    case 1:
        for (j = 0; j < gOptions.halfRate + 1; j++) {
            if (t->go != 1) {
                continue;
            }
            k = D_0023AB00 + t->key;
            f = (k[1].v - k[0].v) * (f32)(t->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            e = D_0023AB04 + t->key;
            f += k[0].v;
            t->frame++;
            if (e[1].t <= t->frame) {
                t->key++;
                e++;
            }
            if (e[1].t < 0) {
                t->go = 0;
                t->state = 0;
            }
            func_00340310(0, flConvertRtoS(f) & 0xFFFF, 0, &m);
            flmatInit((f32 *)&t->mtx);
            flmatMul33((f32 *)&t->mtx, (f32 *)RPART(t->model), (f32 *)&m);
            t->mtx.m[3][0] = RPART(t->model)->m[3][0];
            t->mtx.m[3][1] = RPART(t->model)->m[3][1];
            t->mtx.m[3][2] = RPART(t->model)->m[3][2];
            t->mtx.m[3][3] = RPART(t->model)->m[3][3];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->model);
        ((PoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0] = t->mtx;
        Task_Free(t);
        break;
    }
}

/* Requests the sounds and effects of the actor's motions as their listed frames pass.
   File 1 only. */
void dispatch_actor_key_1f2_frame_crossing_sound_and_collision_schedules_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x66:
        Enemy_PlaySoundAtFrame(8, t, 0x15, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0x15, 2, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 0x15, 2, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0x15, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0x14, 0, speed);
        Enemy_PlaySoundAtFrame(0x66, t, 0x17, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(8, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 0, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(8, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x60, t, 0, 0, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x10, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 1, 0, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(0xC, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 0, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(0x10, t, 9, 0, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(2, t, 2, 0, speed);
        break;
    case 0x12E:
        Enemy_PlaySoundAtFrame(0x10, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0xA, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x2E, t, 0, 0x67, speed);
        break;
    case 0x12F:
        Enemy_PlaySoundAtFrame(2, t, 2, 0, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(8, t, 0xA, 0, speed);
        if (t->act[0] == 7) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x86, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 2, 0, speed);
        } else {
            crossing_gated_collision_flag_and_descriptor_update_candidate(6, t, 0, 0x63, speed);
        }
        break;
    case 0x137:
        Enemy_PlaySoundAtFrame(0x1C, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0x12, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 0, 0x66, speed);
        break;
    case 0x138:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x9C, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0xAE, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xC4, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xD6, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0x13, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x9C, t, 0, 0x65, speed);
        break;
    case 0x139:
        Enemy_PlaySoundAtFrame(0x14, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x64, speed);
        break;
    case 0x13A:
        Enemy_PlaySoundAtFrame(0x1C, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 0, 0x7F, speed);
        break;
    case 0x190:
        Enemy_PlaySoundAtFrame(0xA, t, 6, 0, speed);
        if (t->act[0] == 7) {
            Enemy_SelectDoorModelAtFrame(0x28, t, speed);
        }
        break;
    case 0x191:
    case 0x192:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        break;
    case 0x193:
        Enemy_PlaySoundAtFrame(0xA, t, 6, 0, speed);
        break;
    case 0x194:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0, 0, speed);
        break;
    case 0x195:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 0, speed);
        break;
    case 0x196:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 4, 0, speed);
        break;
    case 0x197:
        Enemy_PlaySoundAtFrame(6, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 4, 0, speed);
        break;
    case 0x19A:
        Enemy_PlaySoundAtFrame(0x34, t, 5, 0, speed);
        break;
    case 0x19C:
        Enemy_PlaySoundAtFrame(8, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 4, 0, speed);
        break;
    case 0x19D:
        Enemy_PlaySoundAtFrame(8, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x82, t, 4, 0, speed);
        break;
    }
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays the sounds of the 61c3e0 actor's secondary motions as their listed frames pass.
   File 1 only. */
void dispatch_actor_61c3e0_secondary_motion_sound_crossings_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x6E:
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        break;
    case 0x6F:
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(4, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0xA, 0, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x4E, t, 0xB, 4, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(6, t, 2, 2, speed);
        break;
    case 0x130:
        Enemy_PlaySoundAtFrame(6, t, 7, 2, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(6, t, 7, 2, speed);
        break;
    case 0x133:
        Enemy_PlaySoundAtFrame(0, t, 5, 2, speed);
        break;
    case 0x134:
        Enemy_PlaySoundAtFrame(0xE, t, 4, 2, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(0x16, t, 4, 2, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(0, t, 5, 2, speed);
        break;
    }
}
#endif
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays the sounds of fourteen primary motions as their listed frames pass.
   File 1 only. */
void request_sound_crossings_for_fourteen_primary_clip_ids_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x69:
        Enemy_PlaySoundAtFrame(6, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 8, 0, speed);
        break;
    case 0x96:
        Enemy_PlaySoundAtFrame(4, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x21, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, 1, 0, speed);
        break;
    case 0x97:
        Enemy_PlaySoundAtFrame(4, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 2, 0, speed);
        break;
    case 0xFA:
        Enemy_PlaySoundAtFrame(4, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0, 0, speed);
        break;
    case 0xFB:
        Enemy_PlaySoundAtFrame(0, t, 0, 0, speed);
        break;
    case 0xFC:
        Enemy_PlaySoundAtFrame(4, t, 0, 0, speed);
        break;
    case 0xFD:
        Enemy_PlaySoundAtFrame(0xA, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 1, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
        Enemy_PlaySoundAtFrame(0, t, 6, 0, speed);
        break;
    case 0x130:
        Enemy_PlaySoundAtFrame(2, t, 4, 0, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(0x26, t, 0, 0, speed);
        break;
    case 0x15E:
        Enemy_PlaySoundAtFrame(2, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0xC, 0, speed);
        break;
    case 0x15F:
        Enemy_PlaySoundAtFrame(4, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 1, 0, speed);
        break;
    }
}
#endif

/* Three floats and four halfword angles, for copying pos and rot into prevPos and prevRot. */
typedef struct {
    f32 v[3];
} PropVec3Copy;

typedef struct {
    s16 a[4];
} PropRot4Copy;

/* Sets up a static room prop on its first frame with a 100x100x100 type-0x86 trigger zone around its position, then
   queues the prop for frame work each tick.
   Both games. */
void StaticProp_InitZoneAndQueue(Thing *t) {
    s32 corners[4][2];
#ifdef VERSION_F2
    QuadUnitCorners unit = D_0071E2E0;
#else
    QuadUnitCorners unit = D_006DC750;
#endif
    s32 i;
    Zone *z;

    t->moveFlags = 0x13;
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    t->enemyFlags |= 0x309;
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1;
        t->castsShadow = 0;
        flmatInit(t->mtx);
        func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
        if (t->def == 1) {
            t->moveFlags &= ~4;
#ifdef VERSION_F2
            t->shadowDef = D_0071E2A0;
#else
            t->shadowDef = D_006DC710;
#endif
        } else {
            t->moveFlags |= 4;
            t->shadowDef = NULL;
        }
        *(PropVec3Copy *)t->prevPos = *(PropVec3Copy *)t->pos;
        *(PropRot4Copy *)t->prevRot = *(PropRot4Copy *)t->rot;
        for (i = 0; i < 4; i++) {
            corners[i][0] = (s32)(t->pos[0] + 50.0f * unit.c[i][0]);
            corners[i][1] = (s32)(t->pos[2] + 50.0f * unit.c[i][1]);
        }
        z = Zone_CreateKind86(corners, (s32)(t->pos[1] - 50.0f), (s32)(t->pos[1] + 50.0f));
#ifdef VERSION_F2
        *(u8 *)&z->unk44 = t->params[0];
        z->u.def = (s32 *)t;
#else
        *(u8 *)&z->u.id = t->params[0];
#endif
        break;
    case 1:
        break;
    }
    enqueue_work_pointer_with_tags2_7(t);
}

/* Plays the sounds of thirty-seven motions of the actor as their listed frames pass, and spatial sound 0x11 every 30
   frames.
   File 1 only. */
void dispatch_thirty_seven_motion_audio_schedules_and_periodic_event11_candidate(Thing *t, f32 speed) {
    if (gFrameCounter % 30 == 0) {
        request_spatial_actor_sound_bank12(t, 0x11, 0);
    }

    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(0x14, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0xA8, t, 0x13, 6, speed);
        break;
    case 0x65:
        Enemy_PlaySoundAtFrame(0x18, t, 0x13, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 0x13, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xC, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xCC, t, 3, speed);
        break;
    case 0x78:
        Enemy_PlaySoundAtFrame(0x70, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0xFA, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0x1AE, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x50, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x84, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xBE, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x106, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x15A, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x1B0, t, 3, speed);
        break;
    case 0x79:
        Enemy_PlaySoundAtFrame(0x12, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0x48, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0xAC, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x22, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x3E, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x54, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x76, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x92, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xB4, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xCE, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xEC, t, 1, speed);
        break;
    case 0x7A:
        Enemy_PlaySoundAtFrame(0, t, 0x13, 0, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x20, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x4A, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x60, t, 1, speed);
        break;
    case 0x7B:
        Enemy_PlaySoundAtFrame(0x50, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x7A, t, 0, speed);
        break;
    case 0x7C:
        Enemy_PlaySoundAtFrame(0x28, t, 0x13, 6, speed);
        break;
    case 0x7D:
        Enemy_PlaySoundAtFrame(0x12, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x18, t, 3, speed);
        break;
    case 0x7E:
        Enemy_PlaySoundAtFrame(0x12, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x3C, t, 3, speed);
        break;
    case 0x7F:
        Enemy_PlaySoundAtFrame(0xC, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x18, t, 0, speed);
        break;
    case 0x80:
        Enemy_PlaySoundAtFrame(0x38, t, 8, 0, speed);
        break;
    case 0x81:
        crossing_gated_surface_audio_and_bank_one_variant_candidate(8, t, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0x13, 6, speed);
        break;
    case 0x82:
        Enemy_PlaySoundAtFrame(0, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x18, t, 3, speed);
        break;
    case 0x83:
        Enemy_PlaySoundAtFrame(0x3C, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x18, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xD8, t, 3, speed);
        break;
    case 0xC8:
    case 0xC9:
        Enemy_PlaySoundAtFrame(0x20, t, 0xB, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x2C, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x4C, t, 0, speed);
        break;
    case 0xCA:
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xC, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x14, t, 0, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(0xE, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x1C, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x36, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x4A, t, 0, speed);
        break;
    case 0xCC:
        Enemy_PlaySoundAtFrame(0x18, t, 0xD, 0, speed);
        break;
    case 0xCD:
        Enemy_PlaySoundAtFrame(0x28, t, 0xD, 0, speed);
        break;
    case 0xCE:
        Enemy_PlaySoundAtFrame(0xA, t, 6, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x16, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x2E, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x4E, t, 0, speed);
        break;
    case 0xCF:
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x16, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x20, t, 0, speed);
        break;
    case 0xD0:
        Enemy_PlaySoundAtFrame(0x22, t, 0xD, 0, speed);
        break;
    case 0xD1:
        Enemy_PlaySoundAtFrame(0x16, t, 0xD, 0, speed);
        break;
    case 0xD2:
        Enemy_PlaySoundAtFrame(0x32, t, 6, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x40, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x5A, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x78, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xD0, t, 0, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(0xA, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x4E, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0x90, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x7E, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x9C, t, 3, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(0xA, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0x8C, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x46, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x60, t, 0, speed);
        break;
    case 0x12E:
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xC, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x20, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x46, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x74, t, 0, speed);
        Enemy_PlaySoundAtFrame(0x86, t, 0x13, 6, speed);
        break;
    case 0x12F:
        Enemy_PlaySoundAtFrame(0x28, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x24, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x3A, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x6C, t, 0, speed);
        break;
    case 0x130:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x1C, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x36, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x4E, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x80, t, 2, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x86, t, 2, speed);
        break;
    case 0x131:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x19, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x18, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x2E, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x6A, t, 4, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x84, t, 2, speed);
        break;
    case 0x132:
    case 0x133:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x74, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x22, t, 4, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x50, t, 2, speed);
        break;
    case 0x134:
        Enemy_PlaySoundAtFrame(2, t, 0x12, 0, speed);
        Enemy_PlaySoundAtFrame(0x44, t, 0x12, 0, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(0x16, t, 0x12, 0, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 0x12, 0, speed);
        break;
    case 0x136:
    case 0x137:
        Enemy_PlaySoundAtFrame(0xA, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0x13, 6, speed);
        break;
    }
}

/* Requests the sounds of motion 0x66: one when it starts and one at its frame 12.
   Both games. */
void dispatch_motion66_audio_with_520_duplicate_marker_candidate(Thing *t, f32 speed) {
    u16 motion = t->layers[0].motion;

    switch (motion) {
    case 0x66:
        if (t->motion != motion) {
            t->motion = motion;
            Enemy_PlaySoundAtFrame(0, t, 2, 3, speed);
        }
        Enemy_PlaySoundAtFrame(0xC, t, 0, 2, speed);
        break;
    }
}

/* Plays the sounds of an actor motion list as their listed frames pass; motion 0x134 depends on its health.
   File 1 only. */
void func_006999A0(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0xA0:
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x30, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x48, t, 0, 2, speed);
        break;
    case 0xA1:
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 0, 2, speed);
        break;
    case 0xA2:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 2, 0, speed);
        break;
    case 0xA3:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 2, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(0x54, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x74, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6C, t, 0, 2, speed);
        break;
    case 0xFA:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        break;
    case 0xFB:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x42, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 3, 0, speed);
        break;
    case 0xFC:
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xC, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(2, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0, 2, speed);
        break;
    case 0x12E:
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        break;
    case 0x12F:
        Enemy_PlaySoundAtFrame(2, t, 4, 0, speed);
        break;
    case 0x131:
        Enemy_PlaySoundAtFrame(0x2C, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0, 2, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(2, t, 9, 0, speed);
        Enemy_PlaySoundAtFrame(2, t, 5, 0, speed);
        break;
    case 0x133:
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        break;
    case 0x134:
        if (t->hp > 0) {
            Enemy_PlaySoundAtFrame(2, t, 6, 0, speed);
        } else {
            Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        }
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        break;
    }
}

void Enemy_SpawnFloorEffectAtFrame(s32 frame, Thing *t, s32 kind, s32 unused, s32 part, f32 speed);

/* Plays the sounds, surface effects and events of the 6ce actor's motions as their listed frames pass.
   File 1 only. */
void dispatch_actor_6ce_motion_sound_surface_and_event_crossings_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x76, t, 0, 2, speed);
        break;
    case 0x6F:
    case 0x70:
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        break;
    case 0xC8:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0xE, t, 0, 0x54, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(4, t, 3, 2, speed);
        Enemy_PlaySoundAtFrame(0x54, t, 4, 2, speed);
        Enemy_PlaySoundAtFrame(0x58, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x6A, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 4, 2, speed);
        Enemy_PlaySoundAtFrame(0xAA, t, 4, 2, speed);
        Enemy_PlaySoundAtFrame(0xD8, t, 0xB, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x60, t, 0, 0x55, speed);
        Enemy_SpawnFloorEffectAtFrame(0x6E, t, 3, 0, 4, speed);
        Enemy_SpawnFloorEffectAtFrame(0x8C, t, 3, 0, 4, speed);
        Enemy_SpawnFloorEffectAtFrame(0xB4, t, 3, 0, 4, speed);
        break;
    case 0xD2:
        Enemy_PlaySoundAtFrame(0xA, t, 3, 0, speed);
        Enemy_SpawnFloorEffectAtFrame(0, t, 2, 0, 0xE, speed);
        break;
    case 0xD3:
        Enemy_PlaySoundAtFrame(0x1A, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 4, 2, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 0, 2, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x3E, t, 0, 0x6B, speed);
        break;
    case 0xD4:
        Enemy_PlaySoundAtFrame(0x28, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 9, 0, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 9, 0, speed);
        Enemy_PlaySoundAtFrame(0x90, t, 0xB, 0, speed);
        Enemy_SpawnFloorEffectAtFrame(0x1E, t, 2, 0, 0xE, speed);
        Enemy_SpawnFloorEffectAtFrame(0x3C, t, 2, 0, 0xE, speed);
        Enemy_SpawnFloorEffectAtFrame(0x96, t, 2, 0, 0xE, speed);
        break;
    case 0xD5:
        Enemy_PlaySoundAtFrame(0x1E, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0xB, 0, speed);
        break;
    case 0xD6:
        Enemy_SpawnFloorEffectAtFrame(0x1E, t, 2, 0, 0xE, speed);
        Enemy_SpawnFloorEffectAtFrame(0x5A, t, 2, 0, 0xE, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x58, t, 0, 0x6B, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x30, t, 4, 2, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 0xB, 0, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(2, t, 6, 0, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(4, t, 6, 0, speed);
        break;
    case 0x12E:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(4, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0xB, 0, speed);
        Enemy_SpawnFloorEffectAtFrame(4, t, 2, 0, 0xE, speed);
        Enemy_SpawnFloorEffectAtFrame(6, t, 2, 0, 4, speed);
        Enemy_SpawnFloorEffectAtFrame(0x1E, t, 2, 0, 3, speed);
        Enemy_SpawnFloorEffectAtFrame(0x1E, t, 2, 0, 4, speed);
        Enemy_SpawnFloorEffectAtFrame(0x1E, t, 2, 0, 0x1A, speed);
        Enemy_SpawnFloorEffectAtFrame(0x3C, t, 1, 0, 3, speed);
        Enemy_SpawnFloorEffectAtFrame(0x3C, t, 1, 0, 4, speed);
        Enemy_SpawnFloorEffectAtFrame(0x3C, t, 1, 0, 0x1A, speed);
        break;
    }
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays the sounds of the 6d actor's primary motions as their listed frames pass.
   File 1 only. */
void dispatch_actor_6d_motion_primary_track_sound_crossings_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(0, t, 0xB, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xC, t, 0, 2, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 2, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x46, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 0, 2, speed);
        break;
    case 0xCD:
        Enemy_PlaySoundAtFrame(0xC, t, 2, 0, speed);
        break;
    case 0xCE:
    case 0xCF:
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(0x10, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7E, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x98, t, 2, 0, speed);
        break;
    case 0x12E:
        Enemy_PlaySoundAtFrame(0x2A, t, 5, 0, speed);
        break;
    case 0x12F:
        Enemy_PlaySoundAtFrame(0x14, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 2, 0, speed);
        break;
    case 0x191:
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, 4, 0, speed);
        break;
    case 0x192:
        Enemy_PlaySoundAtFrame(0x16, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 4, 0, speed);
        break;
    case 0x193:
        Enemy_PlaySoundAtFrame(0, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x44, t, 0, 2, speed);
        break;
    case 0x194:
        Enemy_PlaySoundAtFrame(0x36, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        break;
    case 0x195:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x60, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x76, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xB2, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0xC0, t, 4, 0, speed);
        break;
    case 0x196:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 0xA, 0, speed);
        break;
    case 0x199:
        Enemy_PlaySoundAtFrame(8, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 4, 0, speed);
        break;
    }
}
#endif
