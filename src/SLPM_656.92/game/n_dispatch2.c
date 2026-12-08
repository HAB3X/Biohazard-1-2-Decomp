/* File 2 motion event dispatchers: per-frame functions that request the sounds and effects of an actor's motions as the listed animation frames pass. */
#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "effect.h"
#include "game.h"
#include "motionm.h"
#include "thing.h"
#include "gamem.h"

void MotionEvents_005764C0(MotionActor *t, f32 speed);
void MotionEvents_00576BA0(MotionActor *t, f32 speed);
void MotionEvents_00576FC0(MotionActor *t, f32 speed);
void MotionEvents_005775B0(MotionActor *t, f32 speed);
void MotionEvents_005777D0(MotionActor *t, f32 speed);
void MotionEvents_00577C20(MotionActor *t, f32 speed);
void MotionEvents_00578280(MotionActor *t, f32 speed);
void MotionEvents_005783B0(MotionActor *t, f32 speed);
void MotionEvents_00578530(MotionActor *t, f32 speed);
 void dispatch_five_paired_motion_node15(MotionActor *t, f32 speed);
 void dispatch_four_paired_motion_node14(MotionActor *t, f32 speed);
 void dispatch_six_paired_motion_node_audio(MotionActor *t, f32 speed);
 void dispatch_three_paired_motion_node(MotionActor *t, f32 speed);
 void func_00576470(MotionActor *t);
 void func_00576B20(MotionActor *t, f32 speed);
 void func_00576F70(MotionActor *t);
 void func_005772D0(MotionActor *t);
 void func_005774F0(MotionActor *t, f32 x);
 void func_00577AE0(MotionActor *t);
 void func_00578840(MotionActor *t, f32 x);
 void func_00578900(MotionActor *t, f32 x);

/* Requests the sounds and effects of the actor's motions as their listed frames pass. */
void dispatch_actor_61c3e0_secondary_motion_sound_crossings_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x6E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        break;
    case 0x6F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 8, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0xA, 0, speed);
        break;
    case 0xCA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4E, t, 0xB, 4, speed);
        break;
    case 0xCB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 2, 2, speed);
        break;
    case 0x130:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 7, 2, speed);
        break;
    case 0x132:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 7, 2, speed);
        break;
    case 0x133:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 5, 2, speed);
        break;
    case 0x134:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 4, 2, speed);
        break;
    case 0x135:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 4, 2, speed);
        break;
    case 0x136:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 5, 2, speed);
        break;
    }
}

/* Requests the sounds and effects of the actor's motions as their listed frames pass. */
void dispatch_extended_actor_ce_effect_sparse_types_to_fifteen_handlers(MotionActor *t, f32 speed) {
    switch (t->unkCE9) {
    case 0:
        func_00576470(t);
        break;
    case 1:
        MotionEvents_005764C0(t, speed);
        break;
    case 2:
        dispatch_three_paired_motion_node(t, speed);
        break;
    case 5:
        func_00576B10();
        break;
    case 0xC:
        func_00576B20(t, speed);
        break;
    case 0x10:
        MotionEvents_00576BA0(t, speed);
        break;
    case 0x12:
        dispatch_five_paired_motion_node15(t, speed);
        break;
    case 0x14:
        func_00576F70(t);
        break;
    case 0x16:
        MotionEvents_00576FC0(t, speed);
        break;
    case 0x1A:
        func_005772D0(t);
        break;
    case 0x1B:
        dispatch_six_paired_motion_node_audio(t, speed);
        break;
    case 0x1D:
        func_005774F0(t, speed);
        break;
    case 0x20:
        MotionEvents_005775B0(t, speed);
        break;
    case 0x21:
        MotionEvents_005777D0(t, speed);
        break;
    case 0x23:
        func_00577AE0(t);
        break;
    case 0x24:
        dispatch_four_paired_motion_node14(t, speed);
        break;
    case 0x29:
        MotionEvents_00577C20(t, speed);
        break;
    case 0x2B:
        MotionEvents_00578280(t, speed);
        break;
    case 0x2C:
        MotionEvents_005783B0(t, speed);
        break;
    case 0x2D:
        MotionEvents_00578530(t, speed);
        break;
    case 0x3F:
        func_00578840(t, speed);
        break;
    case 0x40:
        func_00578900(t, speed);
        break;
    }
}

/* Requests the sounds and effects of the actor's motions as their listed frames pass. */
void dispatch_actor_61c3e0_motion_primary_track_sound_crossings_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 8, 2, speed);
        break;
    case 0xFA:
    case 0xFB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0xC, 0, speed);
        break;
    case 0xFC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 5, 0, speed);
        break;
    case 0xFD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x44, t, 0xA, 0, speed);
        break;
    case 0xFE:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0xA, 0, speed);
        break;
    case 0x131:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 4, 0, speed);
        break;
    case 0x133:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 7, 0, speed);
        break;
    case 0x135:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9E, t, 4, 0, speed);
        break;
    case 0x15E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0xC, 0, speed);
        break;
    case 0x15F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0xD, 0, speed);
        break;
    case 0x160:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0xC, 0, speed);
        break;
    }
}

/* Requests the sounds and effects of the actor's motions as their listed frames pass. */
void request_sound_crossings_for_fourteen_primary_clip_ids_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 8, 0, speed);
        break;
    case 0x96:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x21, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3E, t, 1, 0, speed);
        break;
    case 0x97:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 2, 0, speed);
        break;
    case 0xFA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 0, speed);
        break;
    case 0xFB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0, 0, speed);
        break;
    case 0xFC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 0, speed);
        break;
    case 0xFD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 1, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 6, 0, speed);
        break;
    case 0x130:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 4, 0, speed);
        break;
    case 0x132:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 0, 0, speed);
        break;
    case 0x15E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0xC, 0, speed);
        break;
    case 0x15F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 1, 0, speed);
        break;
    }
}

/* Requests the sounds of the actor's motions as their listed frames pass; motion 0x130 looks up the floor type at its position (probe point raised by 200) to choose its sound. */
void func_006F2810(MotionActor *t, f32 speed) {
    f32 probe[3];
    u8 kind;

    switch ((u16)t->layers[0].frame) {
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 8, 0, speed);
        break;
    case 0x96:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x21, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3E, t, 1, 0, speed);
        break;
    case 0x97:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 2, 0, speed);
        break;
    case 0xFA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 0, speed);
        break;
    case 0xFB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0, 0, speed);
        break;
    case 0xFC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 0, speed);
        break;
    case 0xFD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 1, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 6, 0, speed);
        break;
    case 0x130:
        *(V3F *)probe = *(V3F *)t->pos;
        probe[1] += 200.0f;
        Coll_GetFloorHeight(probe, &kind, 0x81);
        if (kind == 0x81) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0xD, 0, speed);
        } else {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 4, 0, speed);
        }
        break;
    case 0x132:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 0, 0, speed);
        break;
    case 0x15E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0xC, 0, speed);
        break;
    case 0x15F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 1, 0, speed);
        break;
    }
}

/* Requests the sounds and effects of the actor's motions as their listed frames pass; motion 0x12F looks up the floor type at its position (probe point raised by 500) and stays silent on type 0x81. */
void func_006AC260(MotionActor *t, f32 speed) {
    f32 probe[3];
    u8 kind;

    switch ((u16)t->layers[0].frame) {
    case 0xA0:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x48, t, 0, 2, speed);
        break;
    case 0xA1:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0, 2, speed);
        break;
    case 0xA2:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 2, 0, speed);
        break;
    case 0xA3:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 2, 0, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x54, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6C, t, 0, 2, speed);
        break;
    case 0xFA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        break;
    case 0xFB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x42, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x52, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 3, 0, speed);
        break;
    case 0xFC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        break;
    case 0x12C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0, 2, speed);
        break;
    case 0x12E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        break;
    case 0x12F:
        *(V3F *)probe = *(V3F *)t->pos;
        probe[1] += 500.0f;
        Coll_GetFloorHeight(probe, &kind, 0x81);
        if (kind != 0x81) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 4, 0, speed);
        }
        break;
    case 0x131:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0, 2, speed);
        break;
    case 0x132:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 9, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 5, 0, speed);
        break;
    case 0x133:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        break;
    case 0x134:
        if (t->unk540 > 0) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 6, 0, speed);
        } else {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 7, 0, speed);
        }
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        break;
    }
}
