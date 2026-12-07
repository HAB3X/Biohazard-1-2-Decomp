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

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void func_00590380(DrawObjFull *o);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void request_class_zero_actor_sound_from_identity_bank_candidate(DrawObjFull *o, s32 a);
void clear_active_byte_zero_for_both_actor_animation_track_banks(DrawObjFull *o);
extern u16 D_0023A7F8;
extern u8 D_006D5980[];
void func_00590380(DrawObjFull *o);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void request_class_zero_actor_sound_from_identity_bank_candidate(DrawObjFull *o, s32 a);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void delay_action3d_motion_then_clear_control_bit_complete_event_and_restore_idle(DrawObjFull *o);
void enter_zero_health_stop_then_tick_animation_with_root_delta_cleared_candidate(DrawObjFull *o);
u8 select_actor_inventory_slot_by_type_and_positive_quantity_candidate(DrawObjFull *o, u8 mode, u16 id);

void delay_action3d_motion_then_clear_control_bit_complete_event_and_restore_idle(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0xC5;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x3D;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        FIELD(o, u32, 0xBB8) |= 0x8000000;
        FIELD(o, u16, 0xC) = D_0023A7F8;
    case 1:
        if (FIELD(o, s16, 0xC)-- == 0) {
            o->act[2]++;
        }
        break;
    case 2:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5980);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        FIELD(o, u32, 0xBB8) &= ~0x8000000;
        func_00590380(o);
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        o->unk54F = 0;
        FIELD(o, s16, 0x544) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

void enter_zero_health_stop_then_tick_animation_with_root_delta_cleared_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xA0;
        o->unkBA0 |= 0x140;
        FIELD(o, u8, 0xD14) = 1;
        FIELD(o, s16, 0x540) = 0;
        Char_SaveStart(o);
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        if (o->type == 0) {
            request_room_owner_by_session_mode_candidate(o->kind);
        }
        if (is_locally_controlled_actor_candidate(o) == 1) {
            D_0048BF60.unkA7 = 1;
            request_class_zero_actor_sound_from_identity_bank_candidate(o, 0);
        }
        clear_active_byte_zero_for_both_actor_animation_track_banks(o);
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        break;
    }
}

u8 select_actor_inventory_slot_by_type_and_positive_quantity_candidate(DrawObjFull *o, u8 mode, u16 id) {
    u16 q;
    u8 slot;
    ItemSlot *e;
    u8 best = 0xFF;
    u8 i;
    u16 bestq = 0xFFFF;

    switch (mode) {
    case 0:
        break;
    case 1:
        bestq = 0;
        break;
    }
    for (i = 0; i < 4; i++) {
        slot = FIELD((u8 *)o + i, u8, 0xC94);
        if (slot != 0) {
            e = &D_003967D0[slot];
            if (id == e->unk6) {
                switch (mode) {
                case 0:
                    q = *(u16 *)&e->unk24;
                    if (!(q > bestq) && q != 0) {
                        bestq = q;
                        best = i;
                    }
                    break;
                case 1:
                    q = *(u16 *)&e->unk24;
                    if (q >= bestq && q != 0) {
                        bestq = q;
                        best = i;
                    }
                    break;
                }
            }
        }
    }
    return best;
}
