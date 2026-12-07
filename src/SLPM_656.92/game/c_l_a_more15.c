#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"

void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(DrawObjFull *o);
void *Char_Get(u8 type, u8 n);
s32 func_00346C50(const f32 *a, const f32 *b);
void request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(DrawObjFull *o);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void *Char_Get(u8 type, u8 n);
s32 func_00346C50(const f32 *a, const f32 *b);
void request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(DrawObjFull *o);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o);
extern u8 D_00718EE0[];
extern u8 D_00718F50[];
extern u8 D_00718FD0[];
extern u8 D_00719020[];
extern u8 D_007190C0[];
f32 flAbs(f32 x);
void Char_DropHeldItems(DrawObjFull *o, s32 a);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void *Char_Get(u8 type, u8 n);
s32 func_00346C50(const f32 *a, const f32 *b);
void request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(DrawObjFull *o);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o);
extern u8 D_00718EE0[];
extern u8 D_00718F50[];
extern u8 D_00718FD0[];
extern u8 D_00719020[];
extern u8 D_007190C0[];
f32 flAbs(f32 x);
void Char_DropHeldItems(DrawObjFull *o, s32 a);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void *Char_Get(u8 type, u8 n);
s32 func_00346C50(const f32 *a, const f32 *b);
void request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(DrawObjFull *o);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o);
f32 flAbs(f32 x);
void Char_DropHeldItems(DrawObjFull *o, s32 a);
void func_0059F690(DrawObjFull *o);
void func_0059FE70(DrawObjFull *o);
void f2_func_005A0720(DrawObjFull *o);
void func_005A1530(DrawObjFull *o);
void func_005A1C60(DrawObjFull *o);

void func_0059F690(DrawObjFull *o) {
    u8 *p;
    s16 yaw;
    s16 idx;

    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        p = Char_Get(FIELD(o, u8, 0x148), FIELD(o, u8, 0x149));
        if (p == NULL) {
            o->unk54F = 0;
            FIELD(o, s16, 0x544) &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        } else {
            yaw = func_00346C50((f32 *)((u8 *)o + 0x38), (f32 *)(p + 0x38));
            if (flAbs((s16)(yaw - o->unk92)) < 16384.0f) {
                idx = FIELD(o, u8, 0xBB1) * 2;
                o->unk92 = yaw;
            } else {
                idx = FIELD(o, u8, 0xBB1) * 2 + 1;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_00718EE0 + idx * 8);
            request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(o);
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        FIELD(o, u32, 0xBB8) |= 0x140;
        FIELD(o, s16, 0x540) = 0;
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        break;
    }
}

void func_0059FE70(DrawObjFull *o) {
    u8 *p;
    s16 yaw;
    s16 idx;

    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        p = Char_Get(FIELD(o, u8, 0x148), FIELD(o, u8, 0x149));
        if (p == NULL) {
            o->unk54F = 0;
            FIELD(o, s16, 0x544) &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        } else {
            yaw = func_00346C50((f32 *)((u8 *)o + 0x38), (f32 *)(p + 0x38));
            if (flAbs((s16)(yaw - o->unk92)) < 16384.0f) {
                idx = FIELD(o, u8, 0xBB1) * 2;
                o->unk92 = yaw;
            } else {
                idx = FIELD(o, u8, 0xBB1) * 2 + 1;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_00718F50 + idx * 8);
            request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(o);
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        FIELD(o, u32, 0xBB8) |= 0x140;
        FIELD(o, s16, 0x540) = 0;
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        break;
    }
}

void f2_func_005A0720(DrawObjFull *o) {
    u8 *p;
    s16 yaw;
    s16 idx;

    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        p = Char_Get(FIELD(o, u8, 0x148), FIELD(o, u8, 0x149));
        if (p == NULL) {
            o->unk54F = 0;
            FIELD(o, s16, 0x544) &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        } else {
            yaw = func_00346C50((f32 *)((u8 *)o + 0x38), (f32 *)(p + 0x38));
            if (flAbs((s16)(yaw - o->unk92)) < 16384.0f) {
                idx = FIELD(o, u8, 0xBB1) * 2;
                o->unk92 = yaw;
            } else {
                idx = FIELD(o, u8, 0xBB1) * 2 + 1;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_00718FD0 + idx * 8);
            request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(o);
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        FIELD(o, u32, 0xBB8) |= 0x140;
        FIELD(o, s16, 0x540) = 0;
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        break;
    }
}

void func_005A1530(DrawObjFull *o) {
    u8 *p;
    s16 yaw;
    s16 idx;

    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        p = Char_Get(FIELD(o, u8, 0x148), FIELD(o, u8, 0x149));
        if (p == NULL) {
            o->unk54F = 0;
            FIELD(o, s16, 0x544) &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        } else {
            yaw = func_00346C50((f32 *)((u8 *)o + 0x38), (f32 *)(p + 0x38));
            if (flAbs((s16)(yaw - o->unk92)) < 16384.0f) {
                idx = FIELD(o, u8, 0xBB1) * 2;
                o->unk92 = yaw;
            } else {
                idx = FIELD(o, u8, 0xBB1) * 2 + 1;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_00719020 + idx * 8);
            request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(o);
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        FIELD(o, u32, 0xBB8) |= 0x140;
        FIELD(o, s16, 0x540) = 0;
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        break;
    }
}

void func_005A1C60(DrawObjFull *o) {
    u8 *p;
    s16 yaw;
    s16 idx;

    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        p = Char_Get(FIELD(o, u8, 0x148), FIELD(o, u8, 0x149));
        if (p == NULL) {
            o->unk54F = 0;
            FIELD(o, s16, 0x544) &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        } else {
            yaw = func_00346C50((f32 *)((u8 *)o + 0x38), (f32 *)(p + 0x38));
            if (flAbs((s16)(yaw - o->unk92)) < 16384.0f) {
                idx = FIELD(o, u8, 0xBB1) * 2;
                o->unk92 = yaw;
            } else {
                idx = FIELD(o, u8, 0xBB1) * 2 + 1;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_007190C0 + idx * 8);
            request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(o);
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        FIELD(o, u32, 0xBB8) |= 0x140;
        FIELD(o, s16, 0x540) = 0;
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        break;
    }
}
