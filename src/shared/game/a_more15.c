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
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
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
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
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
s32 count_nonempty_peer_roster_slots(void);
void publish_peer_roster_prefix_and_count(s32 a);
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
s32 count_nonempty_peer_roster_slots(void);
void publish_peer_roster_prefix_and_count(s32 a);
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
        r = count_nonempty_peer_roster_slots();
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
        publish_peer_roster_prefix_and_count(FIELD(g, u8, 0x62));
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
        slot = FIELD((u8 *)o + i, u8, VER(0xC84, 0xC94));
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
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0;
        FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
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
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0x36;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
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
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0;
        FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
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
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0x32;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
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
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0;
        FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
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
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0;
        FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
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
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0x32;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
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
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0x32;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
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
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0;
        FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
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
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0x1A;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
        Char_SaveStart(o);
        FIELD(o, f32, VER(0xC34, 0xC44)) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, VER(0xC3C, 0xC4C)) = FIELD(o, f32, 0xAC4);
        FIELD(o, f32, VER(0xC38, 0xC48)) = FIELD(o, f32, 0x3C);
        FIELD(o, s16, VER(0xC4C, 0xC5C)) = FIELD(o, s32, 0xAC8);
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

extern u8 D_006DC118[];
extern u8 D_006DC138[];
void create_actor_bound_callback_task_candidate(DrawObjFull *o, u8 a, s32 b);
void set_resource_instance_high_flag_from_signed_byte_switch_candidate(u8 a, s32 b);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void func_0034B7D0(s32 a, s32 b, s32 c);


void play_resource_flagged_descriptor2d5_then_enter_state6d_and_turn_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    FIELD(o, u8, 0x32) = 0xFF;
    FIELD(o, u32, 0xBA0) |= 0x20000000;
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
        set_resource_instance_high_flag_from_signed_byte_switch_candidate(FIELD(o, u8, 0xC7C), 0);
        if (is_locally_controlled_actor_candidate(o) == 1) {
            func_0034B7D0(0x10, 0, 0);
        }
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC118);
        activate_actor_animation_track_banks(o);
        create_actor_bound_callback_task_candidate(o, FIELD(o, u8, 0xABB), 4);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[0] = 1;
            o->act[1] = 0x6D;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            o->unk92 += -0x8000;
            serialize_actor_state_message_candidate(o, 1);
            FIELD(o, u32, 0x4E4) = 0;
            FIELD(o, u32, 0x4E8) = 0;
            FIELD(o, u32, 0x4EC) = 0;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC138);
        }
        break;
    }
}

extern u8 D_006DC1F0[];
extern u8 D_006DC200[];


void play_descriptors39c_39e_clear_mask2_and_return_base_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    FIELD(o, u32, 0xBA0) |= 0x800000;
    FIELD(o, u8, 0x32) = 0xFF;
    FIELD(o, u8, 0x553) = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x31;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC1F0);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 5;
        }
        break;
    case 5:
        o->unk54A &= ~2;
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC200);
        activate_actor_animation_track_banks(o);
        break;
    case 6:
        o->unk54A &= ~2;
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk54A &= ~2;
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

extern u8 D_006DC118[];
extern u8 D_006DC138[];
void create_actor_bound_callback_task_candidate(DrawObjFull *o, u8 a, s32 b);
void set_resource_instance_high_flag_from_signed_byte_switch_candidate(u8 a, s32 b);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void func_0034B7D0(s32 a, s32 b, s32 c);
extern u8 D_006DC120[];
extern u8 D_006DC140[];
void request_matching_category_three_callback_phase_seven_candidate(DrawObjFull *o);
/* match: the second 0xBA0 flag word access goes through an integer address (a repeated FIELD gives an address register). */


void play_resource_release_descriptors2d7_26e_then_cleanup_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    FIELD(o, u32, 0xBA4) |= 0x40;
    FIELD(o, u8, 0x32) = 0xFF;
    FIELD(o, u32, 0xBA0) |= 0x20000000;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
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
        (*(u32 *)((s32)o + 0xBA0)) |= 0x20000;
        set_resource_instance_high_flag_from_signed_byte_switch_candidate(FIELD(o, u8, 0xC7C), 1);
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC120);
        create_actor_bound_callback_task_candidate(o, FIELD(o, u8, 0xABB), 5);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC140);
        o->unk92 += -0x8000;
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        request_matching_category_three_callback_phase_seven_candidate(o);
        if (is_locally_controlled_actor_candidate(o) == 1) {
            FIELD(o, u8, 0xFAA) = 0;
        }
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

extern u8 D_006DC118[];
extern u8 D_006DC138[];
void create_actor_bound_callback_task_candidate(DrawObjFull *o, u8 a, s32 b);
void set_resource_instance_high_flag_from_signed_byte_switch_candidate(u8 a, s32 b);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void func_0034B7D0(s32 a, s32 b, s32 c);
extern u8 D_006DC1D0[];
u8 classify_rotated_side_offset_forward_probe_surface_bits_candidate(DrawObjFull *o, s16 angle);
s32 lookup_actor_current_descriptor_motion_variant_entry_candidate(DrawObjFull *o, s32 id);


void play_side_motion_and_classify_collision_before_state80_candidate(DrawObjFull *o) {
    s32 angle;

    o->unk54A |= 0x17;
    FIELD(o, u8, 0x553) = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x31;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC1D0 + (o->act[1] == 0x82 ? 2 : 3) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        angle = o->act[1] == 0x82 ? 0xC000 : 0x4000;
        switch (classify_rotated_side_offset_forward_probe_surface_bits_candidate(o, angle)) {
        case 0:
            break;
        case 1:
        case 3:
            FIELD(o, u32, 0x4E4) = 0;
            FIELD(o, u32, 0x4E8) = 0;
            FIELD(o, u32, 0x4EC) = 0;
            break;
        case 2:
            if (lookup_actor_current_descriptor_motion_variant_entry_candidate(o, 0x304)) {
                FIELD(o, u32, 0x4E4) = 0;
                FIELD(o, u32, 0x4E8) = 0;
                FIELD(o, u32, 0x4EC) = 0;
            } else {
                o->act[0] = 1;
                o->act[1] = 0x80;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                serialize_actor_state_message_candidate(o, 1);
            }
            break;
        }
        break;
    }
}

extern u8 D_006DC118[];
extern u8 D_006DC138[];
void create_actor_bound_callback_task_candidate(DrawObjFull *o, u8 a, s32 b);
void set_resource_instance_high_flag_from_signed_byte_switch_candidate(u8 a, s32 b);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void func_0034B7D0(s32 a, s32 b, s32 c);
extern u8 D_006DC110[];
extern f32 D_006E78F4[][4];
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
/* match: the two blend values come from a two-label switch (the original tests 0x201C, then 0x201B, and shares the -10.0 call). */


void align_actor_then_play_descriptor2d3_and_enter_state70_candidate(DrawObjFull *o) {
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
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        FIELD(o, f32, 0xC34) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, 0xC3C) = FIELD(o, f32, 0xAC4);
        FIELD(o, f32, 0xC38) = FIELD(o, f32, 0x3C);
        FIELD(o, s16, 0xC4C) = FIELD(o, s32, 0xAC8);
        Char_StepToDoorSpot(o, 1);
    default:
        if (Char_StepToDoorSpot(o, 1)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        switch (o->unk520) {
        case 0x201B:
        case 0x201C:
            Char_StartMotionRef(o, 0.0f, -10.0f, D_006DC110);
            break;
        default:
            Char_StartMotionRef(o, 0.0f, 2.0f, D_006DC110);
            break;
        }
        break;
    case 2:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, D_006E78F4[o->unkAB9][FIELD(o, u8, 0xB99)], 1.0f)) {
            create_actor_bound_callback_task_candidate(o, FIELD(o, u8, 0xABB), 1);
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[0] = 1;
            o->act[1] = 0x70;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            FIELD(o, f32, 0xABC) = FIELD(o, f32, 0x38);
            FIELD(o, f32, 0xAC4) = FIELD(o, f32, 0x40);
            FIELD(o, s32, 0xAC8) = o->unk92;
        }
        break;
    }
}

extern u8 D_0023AC48;


void func_005FABC0(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0x1D;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, &D_0023AC48);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0;
        FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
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

extern u8 D_006D5960[];


void play_hidden_flag_action30_descriptor709290_then_enter_secondary_c8(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    FIELD(o, u8, 0x32) = 0xFF;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0;
        FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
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
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0x30;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5960);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0xC8;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

extern u8 D_006D5988[];
void route_matching_actor_event_record_to_request_completion_candidate_00571C80(DrawObjFull *o);

void play_ba0_flagged_action30_descriptor7092b8_then_complete_event_and_restore_idle(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    FIELD(o, u32, 0xBA0) |= 0x800000;
    o->unkBA4 |= 0x40;
    FIELD(o, u8, 0x32) = 0xFF;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x30;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006D5988);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        route_matching_actor_event_record_to_request_completion_candidate_00571C80(o);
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

extern u8 D_0023AC50;


void actor_action_two_state1b_descriptor710378_completion_candidate(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0;
        FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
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
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0x41;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        FIELD(o, s16, VER(0xBC8, 0xBE0)) = 0;
        FIELD(o, u8, 0x32) = D_00306590.unkC ? 0x1EU : 0x3CU;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0023AC50);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0;
        FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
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

extern u8 D_0023AC50;
extern u8 D_0023AC60[];


void actor_action_two_state11_descriptor710388_completion_candidate(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0;
        FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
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
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0x80;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        FIELD(o, s16, VER(0xBC8, 0xBE0)) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_0023AC60);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0;
        FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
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

extern u8 D_0023AC50;
extern u8 D_006DC4D0[];


void actor_action_two_state19_short_descriptor_completion_candidate(DrawObjFull *o) {
    o->unk54A |= 0x10;
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0;
        FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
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
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0x41;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        FIELD(o, s16, VER(0xBC8, 0xBE0)) = 0;
        FIELD(o, u8, 0x32) = D_00306590.unkC ? VER(5U, 12U) : VER(0xAU, 24U);
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4D0);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0;
        FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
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

extern u8 D_006D57D0[];
void func_00558440(DrawObjFull *o);


void initialize_numeric_action27_contact_alignment_then_tick_selected_motion(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0x27;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        func_00558440(o);
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void request_class_zero_actor_sound_from_identity_bank_candidate(DrawObjFull *o, s32 a);
void clear_active_byte_zero_for_both_actor_animation_track_banks(DrawObjFull *o);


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
        o->unkBA0 |= VER(0x120, 0x140);
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
        FIELD(o, s16, VER(0x544, 0x540)) = 0;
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

extern u8 D_0023A7D0;


void actor_motion02f8_zero_blend_phase_sequence_and_return_base_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x26;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0023A7D0);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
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

extern u8 D_006D5818[];
void request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(DrawObjFull *o);


void tick_secondary_three_motion_30C_then_enter_action_one_substate_81_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    FIELD(o, u32, 0xBA0) |= 0x800000;
    o->unkBA4 |= 0x40;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(o);
    case 1:
        o->act[2]++;
        FIELD(o, u8, 0x54F) = 0x27;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 2:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5818);
        activate_actor_animation_track_banks(o);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 4:
        o->act[0] = 1;
        o->act[1] = 0x81;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

extern u8 D_006DC390[];
extern u8 D_006DC3A0[];
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
extern u8 D_0023A7D8;


void func_0054F1C0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x35;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        FIELD(o, f32, 0xC34) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, 0xC3C) = FIELD(o, f32, 0xAC4);
        FIELD(o, f32, 0xC38) = FIELD(o, f32, 0x3C);
        FIELD(o, s16, 0xC4C) = FIELD(o, s32, 0xAC8);
        Char_StepToDoorSpot(o, 0);
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0023A7D8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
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

extern u8 D_0023AC58;


void play_visual42_descriptore3_at_unit_rate_then_return_base_candidate(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0;
        FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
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
        o->act[2]++;
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0x42;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
        Char_SaveStart(o);
    case 1:
        o->act[2]++;
        FIELD(o, f32, VER(0xBA8, 0xBC0)) = 1.0f;
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0023AC58);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0;
        FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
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

extern u8 D_006DC4B0[];
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void consume_actor_content_one_nine_eight_with_parameterized_instance_paths_candidate(DrawObjFull *o, s32 a);


void actor_action_two_state18_frame16_resource_request_candidate(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0;
        FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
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
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0x41;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        FIELD(o, s16, VER(0xBC8, 0xBE0)) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4B0);
        break;
    case 2:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, 16.0f, 1.0f)) {
            consume_actor_content_one_nine_eight_with_parameterized_instance_paths_candidate(o, 0);
            o->act[2] = 0xA;
        }
    case 0xA:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 0xB:
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0;
        FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

extern u8 D_006D6E30[];
void *Char_Get(u8 type, u8 n);
s32 func_00346C50(const f32 *a, const f32 *b);
void request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(DrawObjFull *o);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o);


void tick_related_actor_148_149_reverse_heading_response_then_substate_4A_candidate(DrawObjFull *o) {
    u8 *p;

    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        p = Char_Get(FIELD(o, u8, 0x148), FIELD(o, u8, 0x149));
        if (p == NULL) {
            o->unk54F = 0;
            FIELD(o, s16, 0x548) &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        } else {
            o->unk92 = (s16)func_00346C50((f32 *)((u8 *)o + 0x38), (f32 *)(p + 0x38)) + 0x8000;
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006D6E30 + FIELD(o, u8, 0xB99) * 8);
            request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(o);
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        FIELD(o, u8, 0x32) = D_00306590.unkC ? 0x1EU : 0x3CU;
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        or_primary_animation_track_flags_82(o);
        break;
    }
}

void play_d2_d3_recovery_motion_then_undo_quarter_turn_and_enter_cd(DrawObjFull *o) {
    s32 angle;

    o->unk54A |= 0x1F;
    FIELD(o, u32, 0xBA0) |= 0x800000;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x27;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0 + (o->act[1] == 0xD2 ? 5 : 6) * 8);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006D57D0);
        angle = o->act[1] == 0xD2 ? 0x4000 : 0xC000;
        o->unk92 += (s16)angle;
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

extern u16 D_0023A7F8;
extern u8 D_006D5980[];
void route_matching_actor_event_record_to_request_completion_candidate_00571C80(DrawObjFull *o);


#ifdef VERSION_F2
void func_00590380(DrawObjFull *o);
void func_00590380(DrawObjFull *o);
#endif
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
#ifdef VERSION_F2
        FIELD(o, u8, 0xD14) = 1;
#else
        FIELD(o, u8, 0xD10) = 1;
#endif
        Char_SaveStart(o);
#ifdef VERSION_F2
        FIELD(o, u32, 0xBB8) |= 0x8000000;
#else
        FIELD(o, u32, 0xBA0) |= 0x80000;
#endif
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
#ifdef VERSION_F2
        FIELD(o, u32, 0xBB8) &= ~0x8000000;
        func_00590380(o);
#else
        FIELD(o, u32, 0xBA0) &= ~0x80000;
        route_matching_actor_event_record_to_request_completion_candidate_00571C80(o);
#endif
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        o->unk54F = 0;
#ifdef VERSION_F2
        FIELD(o, s16, 0x544) &= ~1;
#else
        FIELD(o, s16, 0x548) &= ~1;
#endif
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

extern u8 D_006DC440[];
extern u8 D_006DC448[];
extern u8 D_006DC450[];


void actor_action_two_state15_descriptor_hold_and_exit_candidate(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0x41;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC440);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xA;
        }
        break;
    case 0xA:
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0x41;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        FIELD(o, s16, VER(0xBC8, 0xBE0)) = 0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC448);
        activate_actor_animation_track_banks(o);
        break;
    case 0xB:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 0xFF:
        o->act[2] = 5;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC450);
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 6:
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0;
        FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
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
    u16 id;
    u16 id2;
    u8 pad[0x1C];
} MotionEntry32;

extern u8 D_006E5945[];
extern MotionEntry32 D_006F17C0[];
f32 Char_GetMotionLoopFrame(DrawObjFull *o, s32 id, u16 which);
s16 Char_GetTurnSpeed(DrawObjFull *o);


void actor_action_two_state5_turn_negative_resource_motion_candidate(DrawObjFull *o) {
    u16 k;

    k = D_006E5945[(u16)FIELD(o, u16, 0xCA8) * 0x44];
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
        o->act[2] = 0x32;
        FIELD(o, u8, 0x54F) = 0x80;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        FIELD(o, f32, 0xBA8) = 1.0f;
        FIELD(o, s16, 0xBC8) = 0;
        FIELD(o, u8, 0xBCD) = 1;
    case 0x32:
        o->act[2]++;
        FIELD(o, f32, 0xBA8) = 1.0f;
        switch (k) {
        case 1:
        case 0:
        case 6:
            Char_StartMotion(o, D_006F17C0[k].id, Char_GetMotionLoopFrame(o, D_006F17C0[k].id, 0), 10.0f);
            FIELD(o, u32, 0x4E4) = 0;
            FIELD(o, u32, 0x4E8) = 0;
            FIELD(o, u32, 0x4EC) = 0;
            break;
        default:
            Char_StartMotion(o, D_006F17C0[k].id, 0.0f, 10.0f);
            break;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 0x33:
        o->unk92 -= Char_GetTurnSpeed(o);
        tick_actor_animation_tracks_candidate(o, FIELD(o, f32, 0xBA8));
        switch (k) {
        case 1:
        case 0:
        case 6:
            FIELD(o, u32, 0x4E4) = 0;
            FIELD(o, u32, 0x4E8) = 0;
            FIELD(o, u32, 0x4EC) = 0;
            break;
        }
        break;
    }
}

void actor_action_two_state6_turn_positive_resource_motion_candidate(DrawObjFull *o) {
    u16 k;

    k = D_006E5945[(u16)FIELD(o, u16, 0xCA8) * 0x44];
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
        o->act[2] = 0x3C;
        FIELD(o, u8, 0x54F) = 0x80;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        FIELD(o, f32, 0xBA8) = 1.0f;
        FIELD(o, s16, 0xBC8) = 0;
        FIELD(o, u8, 0xBCD) = 1;
    case 0x3C:
        o->act[2]++;
        FIELD(o, f32, 0xBA8) = 1.0f;
        switch (k) {
        case 1:
        case 0:
        case 6:
            Char_StartMotion(o, D_006F17C0[k].id2, Char_GetMotionLoopFrame(o, D_006F17C0[k].id2, 0), 10.0f);
            FIELD(o, u32, 0x4E4) = 0;
            FIELD(o, u32, 0x4E8) = 0;
            FIELD(o, u32, 0x4EC) = 0;
            break;
        default:
            Char_StartMotion(o, D_006F17C0[k].id2, 0.0f, 10.0f);
            break;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 0x3D:
        o->unk92 += Char_GetTurnSpeed(o);
        tick_actor_animation_tracks_candidate(o, FIELD(o, f32, 0xBA8));
        switch (k) {
        case 1:
        case 0:
        case 6:
            FIELD(o, u32, 0x4E4) = 0;
            FIELD(o, u32, 0x4E8) = 0;
            FIELD(o, u32, 0x4EC) = 0;
            break;
        }
        break;
    }
}

extern u8 D_006DC118[];
extern u8 D_006DC138[];
void create_actor_bound_callback_task_candidate(DrawObjFull *o, u8 a, s32 b);
void set_resource_instance_high_flag_from_signed_byte_switch_candidate(u8 a, s32 b);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void func_0034B7D0(s32 a, s32 b, s32 c);
extern u8 D_006D6E30[];
void *Char_Get(u8 type, u8 n);
s32 func_00346C50(const f32 *a, const f32 *b);
void request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(DrawObjFull *o);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o);
extern u8 D_006D6E40[];
f32 flAbs(f32 x);
void Char_DropHeldItems(DrawObjFull *o, s32 a);
/* match: the yaw index is computed before the yaw store in the near branch and after it in the far branch, as in the original; the +0x8000 stays a plain add. */


void tick_related_actor_facing_motion_then_zero_health_action_four_substate_four_candidate(DrawObjFull *o) {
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
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        p = Char_Get(FIELD(o, u8, 0x148), FIELD(o, u8, 0x149));
        if (p == NULL) {
            o->unk54F = 0;
            FIELD(o, s16, 0x548) &= ~1;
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
                idx = FIELD(o, u8, 0xB99) * 2;
                o->unk92 = yaw;
            } else {
                idx = FIELD(o, u8, 0xB99) * 2 + 1;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006D6E40 + idx * 8);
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
        FIELD(o, u32, 0xBA0) |= 0x120;
        FIELD(o, s16, 0x544) = 0;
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

extern u8 D_006DC118[];
extern u8 D_006DC138[];
void create_actor_bound_callback_task_candidate(DrawObjFull *o, u8 a, s32 b);
void set_resource_instance_high_flag_from_signed_byte_switch_candidate(u8 a, s32 b);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void func_0034B7D0(s32 a, s32 b, s32 c);
extern u8 D_006D6E30[];
void *Char_Get(u8 type, u8 n);
s32 func_00346C50(const f32 *a, const f32 *b);
void request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(DrawObjFull *o);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o);
extern u8 D_006D6E40[];
extern u8 D_006D6E00[];
f32 flAbs(f32 x);
void Char_DropHeldItems(DrawObjFull *o, s32 a);


void tick_related_actor_14A_14B_facing_response_then_restore_base_candidate(DrawObjFull *o) {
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
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        p = Char_Get(FIELD(o, u8, 0x14A), FIELD(o, u8, 0x14B));
        if (p == NULL) {
            o->unk54F = 0;
            FIELD(o, s16, 0x548) &= ~1;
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
                idx = FIELD(o, u8, 0xB99) * 3 + 1;
                o->unk92 = yaw;
            } else {
                idx = FIELD(o, u8, 0xB99) * 3 + 2;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006D6E00 + idx * 8);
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
        o->unk54F = 0;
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

extern u8 D_006DC118[];
extern u8 D_006DC138[];
void create_actor_bound_callback_task_candidate(DrawObjFull *o, u8 a, s32 b);
void set_resource_instance_high_flag_from_signed_byte_switch_candidate(u8 a, s32 b);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void func_0034B7D0(s32 a, s32 b, s32 c);
extern u8 D_006D6E30[];
void *Char_Get(u8 type, u8 n);
s32 func_00346C50(const f32 *a, const f32 *b);
void request_randomized_actor_sound_variant_for_class_zero_or_one_candidate(DrawObjFull *o);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o);
extern u8 D_006D6EB0[];
f32 flAbs(f32 x);
void Char_DropHeldItems(DrawObjFull *o, s32 a);


void tick_related_actor_facing_alternate_motion_bank_then_zero_health_substate_four_candidate(DrawObjFull *o) {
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
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        p = Char_Get(FIELD(o, u8, 0x148), FIELD(o, u8, 0x149));
        if (p == NULL) {
            o->unk54F = 0;
            FIELD(o, s16, 0x548) &= ~1;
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
                idx = FIELD(o, u8, 0xB99) * 2;
                o->unk92 = yaw;
            } else {
                idx = FIELD(o, u8, 0xB99) * 2 + 1;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006D6EB0 + idx * 8);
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
        FIELD(o, u32, 0xBA0) |= 0x120;
        FIELD(o, s16, 0x544) = 0;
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

extern u8 D_006DC410[];
extern u8 D_006DC418[];
/* match: the saved condition byte is written back through the natural member o->unkB9B (repeated FIELD accesses at one offset make an address register); the base-return blocks are written out as in the other action states. */


void hold_visual1e_secondary_descriptor_then_external_ff_release_candidate(DrawObjFull *o) {
    u8 saved = FIELD(o, u8, VER(0xB9B, 0xBB2));

    if (Char_TakeMotionChange(o)) {
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0;
        FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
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
        o->act[2]++;
        FIELD(o, u8, VER(0x54F, 0x54B)) = 0x1E;
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1;
        Char_SaveStart(o);
    case 1:
        o->act[2]++;
        FIELD(o, f32, VER(0xBA8, 0xBC0)) = 1.0f;
        o->unkB9B = 0;
        Char_StartMotion(o, 0x2051, 0.0f, -12.0f);
        o->unkB9B = saved;
        Char_StartMotionRef(o, 0.0f, -12.0f, D_006DC410);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
    case 3:
        tick_actor_animation_tracks_candidate(o, FIELD(o, f32, VER(0xBA8, 0xBC0)));
        break;
    case 0xFF:
        o->act[2] = 4;
        FIELD(o, f32, VER(0xBA8, 0xBC0)) = 1.0f;
        o->unkB9B = 0;
        Char_StartMotion(o, 0x2051, 0.0f, 0.0f);
        o->unkB9B = saved;
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC418);
        break;
    case 4:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (FIELD(o, s8, 0x211) & 0x40) {
            o->act[2]++;
        }
        break;
    case 5:
        o->act[2]++;
        Char_StartMotion(o, 0x2051, 0.0f, -18.0f);
        activate_actor_animation_track_banks(o);
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

extern u8 D_006DC428[];
extern u8 D_006DC430[];
extern s32 D_00389660[];
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);


void actor_action_two_state14_event_followup_descriptors_candidate(DrawObjFull *o) {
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
        FIELD(o, u8, 0x54F) = 0x41;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        FIELD(o, s16, 0xBC8) = 0;
        if (is_locally_controlled_actor_candidate(o) == 1) {
            D_00389660[0]++;
        }
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC428);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            FIELD(o, u8, 0x54F) = 0;
            FIELD(o, s16, 0x548) &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        if (FIELD(o, u8, 0x116) != 0) {
            *(u8 *)((s32)o + 0x116) = 0;
            FIELD(o, u8, 0x115) |= 1;
            o->act[2] = 3;
        }
        break;
    case 3:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC430);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            FIELD(o, u8, 0x54F) = 0;
            FIELD(o, s16, 0x548) &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    }
}

extern u8 D_006DC148[];
void set_resource_instance_high_flag_from_signed_byte_switch_candidate(u8 a, s32 b);
void func_0034B7D0(s32 a, s32 b, s32 c);
void request_class_zero_actor_sound_from_identity_bank_candidate(DrawObjFull *o, s32 a);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 id, s32 a);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
/* match: the shared halfword at +0xC and the flag word at +0xBA0 use the natural/integer-address forms that avoid an address register. */


void delay_resource_release_then_descriptor348_frame16_effect_and_cleanup_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    o->unkBA0 |= 0x20000000;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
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
        o->unkBA0 |= 0x20000;
        FIELD(o, s16, 0xC) = D_00306590.unkC ? 0xFU : 0x1EU;
        set_resource_instance_high_flag_from_signed_byte_switch_candidate(FIELD(o, u8, 0xC7C), 1);
        if (is_locally_controlled_actor_candidate(o) == 1) {
            func_0034B7D0(0x11, 0, 0);
        }
    case 1:
        if (FIELD(o, s16, 0xC) != 0) {
            (*(s16 *)((s32)o + 0xC))--;
            tick_actor_animation_tracks_candidate(o, 1.0f);
        } else {
            o->act[2]++;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC148);
            request_class_zero_actor_sound_from_identity_bank_candidate(o, 1);
        }
        break;
    case 2:
        if (!(FIELD(o, f32, 0x1E4) < 40.0f)) {
            o->unk54A &= ~1;
        }
        if (animation_event_crosses_frame_candidate_00543460(o, 1, 16.0f, FIELD(o, f32, 0xBA8))) {
            FIELD(o, u8, 0x115) &= ~1;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x7A, 0);
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk54A &= ~1;
        if (is_locally_controlled_actor_candidate(o) == 1) {
            FIELD(o, u8, 0xFAA) = 0;
        }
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
extern u8 D_006DC150[];
void create_class_zero_actor_bound_model_slot_curve_task(DrawObjFull *o, u8 a, s32 b);
void create_actor_bound_callback_task_candidate(DrawObjFull *o, u8 a, s32 b);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
/* match: k is left unset for the other values of act[1] (the original reads an unset register there too). */


void align_states71_72_then_select_descriptor365_or368_and_return_base_candidate(DrawObjFull *o) {
    u16 k;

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
        FIELD(o, u8, 0x54F) = 0x2C;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        FIELD(o, f32, 0xC34) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, 0xC3C) = FIELD(o, f32, 0xAC4);
        FIELD(o, f32, 0xC38) = FIELD(o, f32, 0x3C);
        FIELD(o, s16, 0xC4C) = FIELD(o, s32, 0xAC8);
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        switch (o->act[1]) {
        case 0x71:
            k = 0;
            create_class_zero_actor_bound_model_slot_curve_task(o, FIELD(o, u8, 0xABB), 0);
            break;
        case 0x72:
            k = 1;
            create_actor_bound_callback_task_candidate(o, FIELD(o, u8, 0xABB), 0);
            break;
        }
        switch (o->unk520) {
        case 0x201B:
        case 0x201C:
            Char_StartMotionRef(o, 0.0f, -10.0f, D_006DC150 + k * 8);
            break;
        default:
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC150 + k * 8);
            break;
        }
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

extern u8 D_006DC1D0[];
s32 lookup_actor_current_descriptor_motion_variant_entry_candidate(DrawObjFull *o, s32 id);


void align_then_play_descriptor399_and_enter_state81_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    FIELD(o, u32, 0xBA0) |= 0x800000;
    FIELD(o, u8, 0x32) = 0xFF;
    FIELD(o, u8, 0x553) = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54F) = 0x31;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        FIELD(o, f32, 0xC34) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, 0xC3C) = FIELD(o, f32, 0xAC4);
        FIELD(o, f32, 0xC38) = FIELD(o, f32, 0x3C);
        FIELD(o, s16, 0xC4C) = FIELD(o, s32, 0xAC8);
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        FIELD(o, u8, 0x54F) = 0x31;
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -10.0f, D_006DC1D0);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0x81;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}
