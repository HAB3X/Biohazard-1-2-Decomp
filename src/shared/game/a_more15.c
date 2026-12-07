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
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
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
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC188);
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
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC190);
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

extern u8 *D_006D71F0[];
extern u32 D_0048AD90[];
void EvFlag_PutAsOurs(s32 id, s32 on);

/* match: `goto done` for the out-of-range return: the original returns the register that holds r (a plain `return r` folds to the constant 0). */


u8 lookup_route_point_progress_byte_and_latch_node_five_flags(DrawObjFull *o, s8 node) {
    u8 *tbl;
    u16 idx;
    u8 r;
    u32 f;

    tbl = D_006D71F0[node];
    if (tbl != NULL) {
        idx = FIELD(o, u16, 0x10);
        if (idx >= tbl[0]) {
            r = 0;
            goto done;
        }
        r = tbl[idx + 1];
        if (node == 5 && idx == 3) {
            f = D_0048AD90[0];
            if ((f & 8) && !(f & 0x10) && !(f & 0x10000) && !(f & 0x20000)) {
                EvFlag_PutAsOurs(4, 1);
                EvFlag_PutAsOurs(0x10, 1);
                EvFlag_PutAsOurs(0x11, 1);
            }
        }
    } else {
        r = 0;
    }
done:
    return r;
}

extern DrawObjFull D_00476DD0[];
extern s8 D_006FC010[];
s8 reject_room_1b_or_nonvariant_two_room20_in_mode_zero_candidate(u8 variant, u16 room);

/* match: the original compares the signed byte with 0xFF (never true) and tests the other range ends separately; the three failures share one `return 0`. */
s8 return_cached_actor_slot_plus_one_for_admitted_other_room_with_route_points(DrawObjFull *o) {
    s8 slot = FIELD(o, s8, 0xD32);
    DrawObjFull *p;

    if (slot == 0xFF || slot < 0 || slot >= 4) {
        return 0;
    }
    p = &D_00476DD0[slot];
    if (p == NULL) {
        return 0;
    }
    if (p->active != 0 && p->unk1E2 != o->unk1E2 && D_006FC010[p->unk1E2] > 0 &&
        reject_room_1b_or_nonvariant_two_room20_in_mode_zero_candidate(FIELD(o, u8, 0xBA9), p->unk1E2) == 0) {
        return slot + 1;
    }
    return 0;
}

typedef struct {
    u8 v;
    u8 pad1[0x5F];
} ByteRow60;

typedef struct {
    s16 v;
    u8 pad2[0x5E];
} HalfRow60;

extern ByteRow60 D_0071A073[];
extern ByteRow60 D_0071A054[];
extern ByteRow60 D_0071A071[];
extern HalfRow60 D_0071A06E[];
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(DrawObjFull *o, s32 a);
s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(u8 *route, u8 node);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(DrawObjFull *o, s32 a);

/* match: `switch (act[2]) { default: return; case 0: ... }` gives the original's early-return layout (branch over a jump with the epilogue load in its delay slot). */


void func_005E30B0(DrawObjFull *o) {
    FIELD(o, u16, 0x54A) = 5;
    FIELD(o, u8, 0xBA5) = 1;
    FIELD(o, u8, 0x32) = 0xFF;
    FIELD(o, u32, 0xC94) |= 0x209;
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++;
        FIELD(o, u8, 0xBA3) = 0;
        FIELD(o, u8, 1) = 0;
        D_0071A054[FIELD(o, u8, 0xB98)].v = D_0071A073[FIELD(o, u8, 0xB98)].v;
        D_0071A06E[FIELD(o, u8, 0xB98)].v = D_0071A071[FIELD(o, u8, 0xB98)].v % 8;
        request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(o, 0);
        activate_actor_animation_track_banks(o);
        FIELD(o, u8, 0xC2B) = 0;
        Nav_GetNodePos((u8 *)o + 0xC44, flGetHierarchySI((f32 *)((u8 *)o + 0x38), -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x1E);
        FIELD(o, u8, 0xCCE) = 0xFF;
        FIELD(o, u8, 0xCCD) = 0xFF;
        FIELD(o, u8, 0xCCC) = 0xFF;
        FIELD(o, u8, 0xCCF) = 0xFF;
        o->act[0] = 7;
        o->act[1] = 3;
        o->act[2] = 0;
        o->act[3] = 0;
        break;
    }
}

extern u8 D_00306659[];
extern u8 D_0030665B[];
extern u8 *D_0023AAD4;
s32 get_session_mode_byte(void);
void func_005D2390(void);
void clear_float_overlay_state_and_status_candidate(void);
void cancel_profile_fade_and_clear_fullscreen_fade_candidate(void);
void start_letterbox_alpha_ramp_with_selected_direction_candidate(s32 a, s32 b);
void func_1CFC50(void);
void func_836F70(void);
s32 func_837040(void);
void func_005D21E0(void);
void func_1BA7A0(s32 a);
void func_1C0940(s32 a, s32 b);
void func_005D2270(void);
s32 func_1C0C20(void);
void func_005D2240(void);
s32 func_34CA70(void);
s32 func_34B0C0(s32 a);
void set_scenario_primary_and_clear_three_subphases_and_timer_candidate(s8 state);

/* match: `p` is the step byte's address, taken before the switch (the original keeps it in a3) and used by case three's increment. */


void func_005D25D0(void) {
    u8 *g;
    s8 *p;

    if (get_session_mode_byte() == 1) {
        func_005D2390();
        return;
    }
    g = D_0023AAD4;
    p = (s8 *)g + 1;
    switch (*p) {
    case 0:
        clear_float_overlay_state_and_status_candidate();
        cancel_profile_fade_and_clear_fullscreen_fade_candidate();
        initialize_cutscene_keyed_fullscreen_color_and_clear_track_pointer_candidate(0);
        start_letterbox_alpha_ramp_with_selected_direction_candidate(1, 1);
        func_1CFC50();
        FIELD(D_0023AAD4, s8, 1)++;
        break;
    case 1:
        func_836F70();
        FIELD(D_0023AAD4, s8, 1)++;
    case 2:
        if (func_837040() != 0) {
            FIELD(D_0023AAD4, s8, 1)++;
        }
        break;
    case 3:
        (*p)++;
    case 4:
        FIELD(D_0023AAD4, s8, 1)++;
        FIELD(D_0023AAD4, s8, 2) = 1;
        break;
    case 5:
        if (--FIELD(g, s8, 2) == 0) {
            func_005D21E0();
            func_1BA7A0(0xA);
            FIELD(D_0023AAD4, s8, 2) = 0xA;
            FIELD(D_0023AAD4, s8, 1)++;
        }
        break;
    case 6:
        if (--FIELD(g, s8, 2) == 0) {
            cancel_profile_fade_and_clear_fullscreen_fade_candidate();
            func_1C0940(2, 1);
            FIELD(D_0023AAD4, s8, 1)++;
        }
        func_005D2270();
        break;
    case 7:
        if (func_1C0C20() == 0) {
            FIELD(D_0023AAD4, s8, 1)++;
            func_1BA7A0(9);
            FIELD(D_0023AAD4, s8, 2) = 0xA;
        }
        func_005D2270();
        break;
    case 8:
        if (--FIELD(g, s8, 2) == 0) {
            cancel_profile_fade_and_clear_fullscreen_fade_candidate();
            func_005D2240();
            FIELD(D_0023AAD4, s8, 2) = 0xA;
            FIELD(D_0023AAD4, s8, 1)++;
        } else {
            func_005D2270();
        }
        break;
    case 9:
        if (func_34CA70() == 0) {
            D_00306659[0] = 0;
            D_0030665B[0] = func_34B0C0(0);
        } else {
            D_0030665B[0] = D_003065AA[0];
        }
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xF);
        break;
    }
}

extern u8 *D_0023BEA0;
extern s32 D_0023BE9C;
extern u8 D_0023C290;
extern s8 D_0048C029[];
extern u8 D_825400[];
void func_822300(void);
s32 func_822330(void);
u8 func_822940(void);
s32 func_8219A0(void);
void func_8219F0(s32 a);
void func_1B9140(s32 a);
void route_fixed_eight_byte_scenario_roster_state_message_candidate(void);
void select_font_six_then_reset_text_render_workspace_and_register_draw_callback(void);
void route_scenario_rng_seed_reply_message_when_session_admitted_candidate(void);

extern u8 *D_0023BEA0;
extern s32 D_0023BE9C;
extern u8 D_0023C290;
extern s8 D_0048C029[];
extern u8 D_825400[];
void func_822300(void);
s32 func_822330(void);
u8 func_822940(void);
s32 func_8219A0(void);
void func_8219F0(s32 a);
void func_1B9140(s32 a);
void route_fixed_eight_byte_scenario_roster_state_message_candidate(void);
void select_font_six_then_reset_text_render_workspace_and_register_draw_callback(void);
void route_scenario_rng_seed_reply_message_when_session_admitted_candidate(void);

/* match: case four reads the state pointer through a volatile read after the call (a plain read reuses the pointer cached before it; the original reloads it and keeps it in a0). */


void func_005CE900(void) {
    u8 *g;
    s8 *p;
    s32 i;
    s32 j;
    s32 r;
    u8 *q;

    D_0023BEA0 = (u8 *)&D_0048BF60;
    g = D_0023BEA0;
    p = (s8 *)g + 1;
    switch (*p) {
    case 0:
        func_822300();
        FIELD(D_0023BEA0, s8, 1)++;
        FIELD(D_0023BEA0, s8, 2) = 0;
        break;
    case 1:
        if (func_822330() != 0) {
            D_0023BE9C = 0;
            FIELD(D_0023BEA0, s8, 1)++;
            FIELD(D_0023BEA0, u8, 0xB6) = 0;
            FIELD(D_0023BEA0, u8, 0x62) = 0xFF;
            for (i = 0; i < 4; i++) {
                for (j = 2; j >= 0; j--) {
                    D_825400[i * 3 + j] = 0xFF;
                }
            }
        }
        break;
    case 2:
        FIELD(D_0023BEA0, u8, 0x62) = func_822940();
        if (FIELD(D_0023BEA0, u8, 0x62) != 0) {
            FIELD(D_0023BEA0, s8, 1)++;
        }
        break;
    case 3:
        (*p)++;
        route_fixed_eight_byte_scenario_roster_state_message_candidate();
        select_font_six_then_reset_text_render_workspace_and_register_draw_callback();
        break;
    case 4:
        r = func_8219A0();
        q = *(u8 * volatile *)&D_0023BEA0;
        if (r == FIELD(q, u8, 0x62)) {
            FIELD(q, s8, 1)++;
        } else {
            FIELD(q, s16, 0xA)++;
            if ((FIELD(D_0023BEA0, s16, 0xA) & 0x1F) == 0) {
                route_fixed_eight_byte_scenario_roster_state_message_candidate();
            }
        }
        break;
    case 5:
        route_scenario_rng_seed_reply_message_when_session_admitted_candidate();
        FIELD(D_0023BEA0, s8, 1)++;
        break;
    case 6:
        if (FIELD(g, s8, 2) != 0) {
            (*p)++;
        }
        break;
    case 7:
        func_8219F0(FIELD(g, u8, 0x62));
        func_1B9140(3);
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xE);
        break;
    }
    if (FIELD(D_0023BEA0, s8, 1) >= 2 && FIELD(D_0023BEA0, s8, 1) < 7) {
        D_0023BE9C++;
        if (D_0023BE9C >= 0xE10) {
            D_0048C029[0] = -2;
        }
    }
    if (D_0048C029[0] < 0) {
        D_0048C029[0] = -2;
        D_0023C290 = 1;
        route_session_operation_to_overlay_entry_810AC0_or_812B80();
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xC);
    }
}

/* match: `q >= bestq` for the maximum search (the compare lands in v1, not $at); the quantity is read as lhu through a cast (ItemSlot.unk24 is declared s16). */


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
        slot = FIELD((u8 *)o + i, u8, 0xC84);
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

extern u8 D_006DC130[];
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void or_primary_animation_track_flags_82(DrawObjFull *o);

void snap_saved_target_and_loop_descriptor2d4_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u8, 0x54F) = 0;
        FIELD(o, s16, 0x548) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x2B;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        FIELD(o, f32, 0x38) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, 0x40) = FIELD(o, f32, 0xAC4);
        o->unk92 = FIELD(o, s32, 0xAC8);
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC130);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

extern u8 D_006DC3B0[];
extern u8 D_006DC3B8[];

void play_visual36_descriptors125_126_then_return_base_candidate(DrawObjFull *o) {
    o->unk54A |= 7;
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u8, 0x54F) = 0;
        FIELD(o, s16, 0x548) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x36;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC3B0);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC3B8);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 5:
        FIELD(o, u8, 0x54F) = 0;
        FIELD(o, s16, 0x548) &= ~1;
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

extern u8 D_006DC270[];
void actor_interaction_completion_dispatch_candidate(DrawObjFull *o);

/* match: the second halfword at +0xC is read and written through an integer address in two of its four uses (a repeated FIELD gives an address register); Char_StartMotionRef is declared with the descriptor last, so the float arguments are evaluated before the descriptor index. */


void complete_interaction_and_wait_timed_visual33_descriptor_before94_95_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u8, 0x54F) = 0;
        FIELD(o, s16, 0x548) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    actor_interaction_completion_dispatch_candidate(o);
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x33;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        (*(s16 *)((s32)o + 0xC)) = D_00306590.unkC ? 0x708U : 0xE10U;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC270 + (u16)(o->act[1] == 0x90 ? 1 : 6) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (FIELD(o, s16, 0xC) != 0) {
            (*(s16 *)((s32)o + 0xC))--;
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            if ((*(s16 *)((s32)o + 0xC)) == 0) {
                o->act[0] = 1;
                o->act[1] = o->act[1] == 0x90 ? 0x94 : 0x95;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            }
        }
        break;
    }
}

extern u8 D_006DC220[];
void finish_actor_interaction_adapter_candidate(void *o);
void func_00540750(DrawObjFull *o);

/* match: Char_StartMotionRef is declared with the descriptor last (see complete_interaction_and_wait...), which fixes the evaluation order of the float arguments and the table index. */


void finish_interaction_then_loop_ab9_pair_descriptor_plus_one_candidate(DrawObjFull *o) {
    u8 base;

    base = FIELD(o, u8, 0xAB9) == 0x18 ? 0 : 5;
    o->unk54A |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u8, 0x54F) = 0;
        FIELD(o, s16, 0x548) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    finish_actor_interaction_adapter_candidate(o);
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x32;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC220 + (base + 1) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

void clear_interaction_flags_play_ab9_pair_descriptor_plus_two_and_return_candidate(DrawObjFull *o) {
    u8 base;

    base = FIELD(o, u8, 0xAB9) == 0x18 ? 0 : 5;
    o->unk54A |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x32;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        func_00540750(o);
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC220 + (base + 2) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        FIELD(o, u8, 0x54F) = 0;
        FIELD(o, s16, 0x548) &= ~1;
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

void loop_ab9_pair_descriptor_plus_three_candidate(DrawObjFull *o) {
    u8 base;

    base = FIELD(o, u8, 0xAB9) == 0x18 ? 0 : 5;
    o->unk54A |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u8, 0x54F) = 0;
        FIELD(o, s16, 0x548) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x32;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC220 + (base + 3) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

void play_ab9_pair_descriptor_plus_four_then_return_base_candidate(DrawObjFull *o) {
    u8 base;

    base = FIELD(o, u8, 0xAB9) == 0x18 ? 0 : 5;
    o->unk54A |= 0x1C;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x32;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC220 + (base + 4) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        FIELD(o, u8, 0x54F) = 0;
        FIELD(o, s16, 0x548) &= ~1;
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

extern u8 D_006DC378[];
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, s32 a, u8 b);

void send_object_action4_play_descriptor21d_and_release_shared_flag_candidate(DrawObjFull *o) {
    o->unk54A |= 0xD;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u32, 0xBA0) &= ~0x4000000;
        FIELD(o, u8, 0x54F) = 0;
        FIELD(o, s16, 0x548) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 8;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 4, FIELD(o, u8, 0xCB0));
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC378);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        FIELD(o, u32, 0xBA0) &= ~0x4000000;
        FIELD(o, u8, 0x54F) = 0;
        FIELD(o, s16, 0x548) &= ~1;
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

typedef struct {
    s8 v;
    u8 pad1[0x3B];
} ObjByte60;

typedef struct {
    u32 v;
    u8 pad4[0x38];
} ObjWord60;

extern ObjByte60 D_00395720[];
extern ObjWord60 D_00395744[];
extern ObjWord60 D_00395748[];
extern u8 D_006DC388[];
void decay_room_grid_object_request_and_clear_transition_direction_candidate(u8 slot);
void publish_room_grid_object_center_for_masked_slot_adapter_candidate(u8 slot);

/* match: the three room-object fields are read through views of the same stride at their own symbols (each gets its own lui/addiu); the slot byte is read with FIELD once and as o->unkCB0 later (all three FIELD reads share one address register). */


void finish_shared_room_object_request_then_loop_descriptor21b_candidate(DrawObjFull *o) {
    u8 slot;

    o->unk54A |= 0xD;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u32, 0xBA0) &= ~0x4000000;
        FIELD(o, u8, 0x54F) = 0;
        FIELD(o, s16, 0x548) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    slot = FIELD(o, u8, 0xCB0);
    if (D_00395720[slot].v == 0 || !(D_00395744[slot].v & 1) || D_00395748[slot].v == 0) {
        FIELD(o, u32, 0xBA0) &= ~0x4000000;
        FIELD(o, u8, 0x54F) = 0;
        FIELD(o, s16, 0x548) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 8;
        FIELD(o, u8, 0xD10) = 1;
        Char_ClearStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        if (FIELD(o, u32, 0xBA0) & 0x4000000) {
            decay_room_grid_object_request_and_clear_transition_direction_candidate(o->unkCB0);
            publish_room_grid_object_center_for_masked_slot_adapter_candidate(o->unkCB0);
            serialize_actor_state_message_candidate(o, 9);
        }
    case 1:
        o->act[2]++;
        o->unk92 = (o->unk92 + 0x2000) & 0xC000;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC388);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        break;
    }
}

extern u8 D_006DC368[];

/* match: same room-object field views and slot reads as finish_shared_room_object_request... */


void validate_room_object_play_descriptor21c_then_continue_phase3_candidate(DrawObjFull *o) {
    u8 slot;

    o->unk54A |= 0xC;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u32, 0xBA0) &= ~0x4000000;
        FIELD(o, u8, 0x54F) = 0;
        FIELD(o, s16, 0x548) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    slot = FIELD(o, u8, 0xCB0);
    if (D_00395720[slot].v == 0 || !(D_00395744[slot].v & 1) || D_00395748[slot].v == 0) {
        FIELD(o, u32, 0xBA0) &= ~0x4000000;
        FIELD(o, u8, 0x54F) = 0;
        FIELD(o, s16, 0x548) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 8;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC368);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

extern u8 D_006DC360[];

void validate_room_object_then_snap_cardinal_yaw_and_loop_descriptor64_candidate(DrawObjFull *o) {
    u8 slot;

    o->unk54A |= 0xC;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u8, 0x54F) = 0;
        FIELD(o, s16, 0x548) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    slot = FIELD(o, u8, 0xCB0);
    if (D_00395720[slot].v == 0 || !(D_00395744[slot].v & 1) || D_00395748[slot].v == 0) {
        FIELD(o, u8, 0x54F) = 0;
        FIELD(o, s16, 0x548) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 8;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        o->unk92 = (o->unk92 + 0x2000) & 0xC000;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC360);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

extern u8 D_006DC370[];
s32 get_room_grid_object_type_unsigned_parameter5_candidate(u8 slot);
void request_unremapped_bank_two_sound_with_optional_position_and_tag_candidate(f32 *pos, s32 bank, s32 tag);

void request_room_object_sound_and_action4_play_descriptor21e_then_exit_candidate(DrawObjFull *o) {
    u8 slot;
    s32 param;

    o->unk54A |= 0xC;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u32, 0xBA0) &= ~0x4000000;
        FIELD(o, u8, 0x54F) = 0;
        FIELD(o, s16, 0x548) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    slot = FIELD(o, u8, 0xCB0);
    if (D_00395720[slot].v == 0 || !(D_00395744[slot].v & 1) || D_00395748[slot].v == 0) {
        FIELD(o, u32, 0xBA0) &= ~0x4000000;
        FIELD(o, u8, 0x54F) = 0;
        FIELD(o, s16, 0x548) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 8;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        param = get_room_grid_object_type_unsigned_parameter5_candidate(o->unkCB0);
        request_unremapped_bank_two_sound_with_optional_position_and_tag_candidate((f32 *)((u8 *)&D_00395720[o->unkCB0] + 8), 0x1C, (u8)param);
    case 1:
        o->act[2]++;
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 4, o->unkCB0);
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC370);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
        FIELD(o, u32, 0xBA0) &= ~0x4000000;
        FIELD(o, u8, 0x54F) = 0;
        FIELD(o, s16, 0x548) &= ~1;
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

extern u8 D_006DC390[];
extern u8 D_006DC3A0[];
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
/* match: the turn of half a circle is `+= -0x8000` (the plain `-= 0x8000` splits into two adds). */


void align_state64_play_two_descriptors_turn_and_enter34_candidate(DrawObjFull *o) {
    o->unk54A |= 0xF;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x1A;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        FIELD(o, f32, 0xC34) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, 0xC3C) = FIELD(o, f32, 0xAC4);
        FIELD(o, f32, 0xC38) = FIELD(o, f32, 0x3C);
        FIELD(o, s16, 0xC4C) = FIELD(o, s32, 0xAC8);
        Char_StepToDoorSpot(o, 2);
        break;
    default:
        if (Char_StepToDoorSpot(o, 2)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC390);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        o->unk92 += -0x8000;
    case 4:
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC3A0);
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 6:
        o->act[0] = 1;
        o->act[1] = 0x34;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        break;
    }
}
