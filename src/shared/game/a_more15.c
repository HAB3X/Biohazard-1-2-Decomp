/* GAME.BIN: state seeders, item and actor helpers (run 11). */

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

/* match: the action-two and action-three seeds end in `return`, which makes the original's jump to the end (and its kept action byte). */
void seed_actor_61c3e0_phase_variant_by_action_and_bearing_candidate(Thing *t) {
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 3:
            t->act[3] = func_001ADEF0(1) & 1;
            break;
        case 7:
            if (FIELD(t, s16, 0xBD8) < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        case 9:
            if (FIELD(t, s16, 0xBD8) < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        case 10:
            if (FIELD(t, s16, 0xBD8) > 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        case 12:
            if (FIELD(t, s16, 0xBD8) < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        }
    } else {
        if (t->act[0] == 2) {
            if (t->act[1] == 0) {
                t->act[3] = func_001ADEF0(1) & 1;
                return;
            }
        }
        if (t->act[0] == 3) {
            if (t->act[1] == 0) {
                s32 m = FIELD(t, s16, 0x520);

                if (m == 4 || m == 5 || m == 0x1A || m == 0x1B || m == 0x1D || m == 0x1E) {
                    t->act[3] = 2;
                    return;
                }
                t->act[3] = func_001ADEF0(1) & 1;
                return;
            }
        }
        if (t->act[0] == 4) {
            if (t->act[1] == 3 || t->act[1] == 7) {
                t->act[3] = func_001ADEF0(1) & 7;
            }
        }
    }
}

void construct_context_attached_type15_effect_with_random_counter_candidate(DrawObjFull *player);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);

/* match: each range bound is written out as its own ternary (the original evaluates the low bound twice), the remainder is a u16. */


void set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(DrawObjFull *o, s32 mode) {
    switch (mode) {
    case 1:
        o->unkBA0 |= 1;
        break;
    case 2:
        if (!(o->unkBA0 & 2)) {
            o->unkBA0 |= 2;
            o->unkC58 = D_00306590.unkC ? 0x1E : 0x3C;
            o->unkC5A = (D_00306590.unkC ? 0x4B0 : 0x960) + (u16)(func_001ADEF0(1) % (u16)((D_00306590.unkC ? 0x1194 : 0x2328) - (D_00306590.unkC ? 0x4B0 : 0x960)));
            construct_context_attached_type15_effect_with_random_counter_candidate(o);
            serialize_actor_state_message_candidate(o, 0xE);
        }
        break;
    }
}

extern u8 D_006DC188[];
extern u8 D_006DC190[];
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
s16 Char_GetTurnSpeed(DrawObjFull *o);
void Char_ClearStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* match: the action-two case falls through from zero and one into the tick, like the matched action-one handlers. */


void steer_states77_78_79_and_advance_descriptor2de_candidate(DrawObjFull *o) {
    o->unk54A |= 0x14;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x77:
        break;
    case 0x78:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 0x79:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->unk54F = 0x2E;
        FIELD(o, u8, 0xD10) = 1;
        Char_ClearStart(o);
        if (o->unk520 != 0x2DE) {
            Char_StartMotionRef(o, D_006DC188, 0.0f, 20.0f);
            activate_actor_animation_track_banks(o);
        }
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

void steer_states7a_7b_7c_and_advance_descriptor2df_candidate(DrawObjFull *o) {
    o->unk54A |= 0x14;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x7A:
        break;
    case 0x7B:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    case 0x7C:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->unk54F = 0x2F;
        FIELD(o, u8, 0xD10) = 1;
        Char_ClearStart(o);
        if (o->unk520 != 0x2DF) {
            Char_StartMotionRef(o, D_006DC190, 0.0f, 20.0f);
            activate_actor_animation_track_banks(o);
        }
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

s32 Item_CanTake(u16 who, s32 item);
void ItemSlot_RemoveObj(s32 i);
void *memcpy(void *d, const void *s, u32 n);

/* match: the item arguments reach the two callees unmasked (their parameters are s32 here); `r` is preset so the original's exits share one block; the ItemSlot copies are memcpy calls (0x3C bytes). */


s32 swap_owned_resource_contents_preserving_slot_ids_and_owners_candidate(s32 item, s32 at) {
    s32 r = 0;
    u16 owner;
    u8 index;
    ItemSlot *a = &D_003967D0[(u8)item];
    ItemSlot *b = &D_003967D0[(u8)at];
    ItemSlot tmp;

    if (a->active == 0 || b->active == 0) {
        return 0;
    }
    if (a->owner != 0 && b->owner != 0) {
        if (!Item_CanTake(b->owner - 1, item)) {
            return 2;
        }
        if (!Item_CanTake(a->owner - 1, at)) {
            return 2;
        }
        ItemSlot_RemoveObj(item);
        ItemSlot_RemoveObj(at);
        memcpy(&tmp, a, 0x3C);
        memcpy(a, b, 0x3C);
        memcpy(b, &tmp, 0x3C);
        r = 1;
        owner = a->owner;
        a->owner = b->owner;
        b->owner = owner;
        index = a->index;
        a->index = b->index;
        b->index = index;
    }
    return r;
}
