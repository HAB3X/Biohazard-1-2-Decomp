/* File 2 game functions rebuilt byte-exact: motion event dispatchers, a falling pose effect and a positional sound task. */
#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "effect.h"
#include "game.h"
#include "motionm.h"
#include "thing.h"

/* A falling-pose effect (a body part or an item that tumbles forward and lands). */
typedef struct FallingPose {
    u8 pad00;
    s8 visible; /* 0x001 */
    u8 pad02[0x8 - 0x2];
    u8 step; /* 0x008 */
    u8 pad09[0x28 - 0x9];
    s32 owner; /* 0x028: the actor it came from */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3]; /* 0x038 */
    u8 pad44[0x90 - 0x44];
    s16 angle[3]; /* 0x090 */
    u8 pad96[0xC4 - 0x96];
    f32 fallSpeed; /* 0x0C4 */
    u8 padC8[0xD0 - 0xC8];
    f32 gravity; /* 0x0D0 */
    u8 padD4[0x115 - 0xD4];
    u8 flags115; /* 0x115 */
    u8 pad116[0x170 - 0x116];
    f32 floorY; /* 0x170 */
} FallingPose;

extern f32 D_0024917C; /* the fall acceleration */
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void attach_contact_descriptor_from_three_banks_to_owner_packet(void *o, s32 a, s32 b);
void request_actor_bone_offset_child_resource64_with_callback580230_candidate(void *o);
void construct_actor_bone_offset_resource65_with_callback57fd50_candidate(void *o);
void clear_pose_work_active_and_render_flags_then_return_pool_record(void *o);
void request_spatial_actor_sound_bank12(s32 owner, s32 sound, s32 a);
void flmatInit(f32 *m);

/* Per-frame task of a falling-pose effect: the first step starts the fall (speed -2 and the floor height under it); the second
   moves it forward by 1.5 times its facing, drops it by the fall speed and, when it reaches the floor, lands it,
   marks it done, frees its pose work and plays the landing sound of its owner. */
void advance_forward_falling_pose_effect_and_request_owner_sound_on_floor_contact(FallingPose *e) {
    f32 rot[16];
    f32 moved[3];
    f32 forward[3];
    u8 kind;

    flmatInit(rot);
    switch (e->step) {
    case 0:
        e->step++;
        e->visible = 1;
        e->fallSpeed = -2.0f;
        e->gravity = D_0024917C;
        e->floorY = Coll_GetFloorHeight(e->pos, &kind, 0xFF);
        attach_contact_descriptor_from_three_banks_to_owner_packet(e, 3, 1);
        request_actor_bone_offset_child_resource64_with_callback580230_candidate(e);
        construct_actor_bone_offset_resource65_with_callback57fd50_candidate(e);
        break;
    case 1:
        func_00340210(e->angle[0], e->angle[1], e->angle[2], rot);
        forward[0] = 0.0f;
        forward[1] = 0.0f;
        forward[2] = 1.0f;
        flvecApplyMat33(moved, forward, rot);
        e->pos[0] += (f32)(1.5 * moved[0]);
        e->pos[2] += (f32)(1.5 * moved[2]);
        e->pos[1] += e->fallSpeed;
        if (e->pos[1] > e->floorY) {
            e->fallSpeed += e->gravity;
            break;
        }
        e->step++;
        e->pos[1] = e->floorY;
        e->flags115 |= 1;
        clear_pose_work_active_and_render_flags_then_return_pool_record(e);
        request_spatial_actor_sound_bank12(e->owner, 7, 0);
        break;
    }
}

/* The smoothing block of a positional sound task: gain and pan move from their old value to a new one over four updates. */
typedef struct SoundSmoothing {
    s16 gainFrames; /* 0x00: updates left for the gain */
    s16 panFrames; /* 0x02 */
    s32 gain; /* 0x04: the value sent to the sound */
    s32 pan; /* 0x08 */
    s32 gainTarget; /* 0x0C */
    s32 panTarget; /* 0x10 */
    f32 gainStep; /* 0x14 */
    f32 panStep; /* 0x18 */
    s16 id; /* 0x1C: the sound */
    u8 option; /* 0x1E: the sound option the sound was started with */
    u8 pad1F;
} SoundSmoothing;

typedef struct PositionalSoundTask {
    u8 pad00[8];
    u8 step; /* 0x08 */
    u8 pad09[0xC - 0x9];
    s16 id; /* 0x0C */
    u8 pad0E[0x70 - 0xE];
    f32 pos[3]; /* 0x70: where the sound is */
    u8 pad7C[0x80 - 0x7C];
    SoundSmoothing smooth; /* 0x80 */
} PositionalSoundTask;

extern s32 D_0021C954[];
s32 compute_placed_sound_volume_pan(f32 *pos, s32 a, s32 *out1, s32 *out2);
s32 request_linked_sound_descriptor_events(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2, s32 flag);
void change_linked_sound_descriptor_events(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

/* Per-frame task of a sound that follows a position: the first call starts the sound at the volume and pan the listener's
   position gives; later calls restart it when the sound option changes, otherwise they ease the volume and pan to a
   new target over four updates. */
void request_positional_sound_and_smooth_gain_pan_changes_over_four_updates_candidate(PositionalSoundTask *t) {
    SoundSmoothing *s = &t->smooth;
    s32 gain;
    s32 pan;
    s32 optionChanged;
    s32 update;
    s16 left;

    switch (t->step) {
    case 0:
        t->step++;
        s->option = *(u8 *)0x3137A5;
        s->id = t->id;
        compute_placed_sound_volume_pan(t->pos, D_0021C954[0], &s->gainTarget, &s->panTarget);
        s->gain = s->gainTarget;
        s->pan = s->panTarget;
        request_linked_sound_descriptor_events(2, (u16)s->id, 0, s->gainTarget, s->panTarget, -1, 0);
        change_linked_sound_descriptor_events(2, (u16)s->id, 0, s->gainTarget, s->panTarget, 0x2000);
        t->id = 4;
    case 1:
        optionChanged = 0;
        if (s->option != *(u8 *)0x3137A5) {
            s->option = *(u8 *)0x3137A5;
            optionChanged = 1;
        }
        compute_placed_sound_volume_pan(t->pos, D_0021C954[0], &gain, &pan);
        if (!optionChanged) {
            if (s->gainTarget != gain) {
                s->gain = s->gainTarget;
                s->gainTarget = gain;
                s->gainFrames = 4;
                s->gainStep = (f32)(s->gainTarget - s->gain) / 4.0f;
            }
            if (s->panTarget != pan) {
                s->pan = s->panTarget;
                s->panTarget = pan;
                s->panFrames = 4;
                s->panStep = (f32)(s->panTarget - s->pan) / 4.0f;
            }
            update = 0;
            if (s->gainFrames != 0) {
                left = s->gainFrames - 1;
                s->gainFrames = left;
                if (left == 0) {
                    s->gain = s->gainTarget;
                } else {
                    s->gain = (f32)s->gain + s->gainStep;
                }
                update = 1;
            }
            if (s->panFrames != 0) {
                left = s->panFrames - 1;
                s->panFrames = left;
                if (left == 0) {
                    s->pan = s->panTarget;
                } else {
                    s->pan = (f32)s->pan + s->panStep;
                }
                update = 1;
            }
        } else {
            update = 1;
            s->gainTarget = gain;
            s->gain = s->gainTarget;
            s->panTarget = pan;
            s->pan = s->panTarget;
        }
        if (update != 0) {
            change_linked_sound_descriptor_events(2, (u16)s->id, 0, s->gain, s->pan, 0x2000);
        }
        return;
    }
}

/* Plays the sounds and applies the collision and descriptor changes of the 703300 actor's motions as their listed frames pass. */
void dispatch_actor_703300_motion_frame_audio_and_event_crossings_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0xD2:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x38, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x60, t, 0, 1, speed);
        break;
    case 0xD3:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x18, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x2A, t, 0, 1, speed);
        break;
    case 0xCB:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x6E, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x16, t, 7, 0, speed);
        break;
    case 0x136:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x24, t, 3, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x3C, t, 0, 0x83, speed);
        break;
    case 0x137:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0, t, 2, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 2, 0, speed);
        break;
    case 0x140:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0, t, 0x33, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x32, t, 0, 0x7A, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x32, t, 0, 0x7E, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x38, t, 8, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x46, t, 0, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x48, t, 2, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x5E, t, 0, 0x7A, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x5E, t, 0, 0x7E, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x6C, t, 8, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x70, t, 0, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x7C, t, 2, 0, speed);
        break;
    case 0x141:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0, t, 0x33, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x2E, t, 8, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x5E, t, 0, 0x7C, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x6C, t, 0xC, 0, speed);
        break;
    case 0x190:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0x30, 1, speed);
        break;
    case 0x191:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 0x30, 1, speed);
        break;
    case 0x192:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 0x30, 1, speed);
        break;
    case 0x193:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0x30, 1, speed);
        break;
    case 0x194:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(8, t, 0x30, 1, speed);
        break;
    case 0x195:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        break;
    case 0x196:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 0x30, 1, speed);
        break;
    case 0x199:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0, t, 0x32, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x4A, t, 5, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xFE, t, 4, 0, speed);
        break;
    }
}


/* Plays the sounds of the 6D actor's primary motions as their listed frames pass. */
void dispatch_actor_6d_motion_primary_track_sound_crossings_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0xB, 0, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 2, speed);
        break;
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 2, speed);
        break;
    case 0xCA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x52, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x78, t, 0, 2, speed);
        break;
    case 0xCD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 2, 0, speed);
        break;
    case 0xCE:
    case 0xCF:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
        break;
    case 0x12C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 5, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 2, speed);
        break;
    case 0x12D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7E, t, 3, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x98, t, 2, 0, speed);
        break;
    case 0x12E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 5, 0, speed);
        break;
    case 0x12F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 3, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 2, 0, speed);
        break;
    case 0x191:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3E, t, 4, 0, speed);
        break;
    case 0x192:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 4, 0, speed);
        break;
    case 0x193:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x44, t, 0, 2, speed);
        break;
    case 0x194:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 2, speed);
        break;
    case 0x195:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x60, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x76, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB2, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC0, t, 4, 0, speed);
        break;
    case 0x196:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4C, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4C, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5E, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5E, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 0xA, 0, speed);
        break;
    case 0x199:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 4, 0, speed);
        break;
    }
}
