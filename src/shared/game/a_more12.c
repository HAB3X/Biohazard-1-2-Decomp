/* GAME.BIN: roster interrupts, control request chains, loader and list helpers. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"


typedef struct {
    u32 flags;
    u8 unk4[0x40];
} ActionWeaponRow;

extern ActionWeaponRow D_006E5940[];
extern s16 D_003967F4[][0x1E];
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(DrawObjFull *o);
extern DrawObjFull D_00476DD0[];
extern u32 D_0048AC18[];
extern u32 D_0048AD90[];
extern u8 D_47B150[];
s32 actor_primary_transition_disabled_zero_stub_f680(DrawObjFull *o);
s32 gate_control_request_consumption_by_local_input_candidate(DrawObjFull *o);
void select_linked_sequence_motion_with_signed_selector_and_zero_blend_arguments(DrawObjFull *o, s32 a);
void activate_actor_animation_track_banks(DrawObjFull *o);
void dispatch_linked_sequence_or_timed_fallback_by_secondary_byte(DrawObjFull *o);
s32 is_idle(void);
extern u8 D_0048BF9E[];
extern u8 D_0048BFC2[];
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
extern u8 D_0030659C[];
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void modelcache_bulk_clear_by_flags(s32 flags, s32 a);
void texset_bulk_clear_by_flags(s32 flags, s32 a);
void group_table_free_all(void);
void flCompact(void);
extern DrawObjFull *D_0023BDF4;
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(DrawObjFull *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(DrawObjFull *t, s32 a);
extern u8 *D_0023BEA4;
extern u8 *D_003065F4[];
extern u8 *D_003065FC[];
extern u8 *D_003065DC[];
extern u8 D_0070AA00[];
extern u8 D_0070AA30[];
extern u8 D_0070AA60[];
extern u8 D_0070AA90[];
extern s32 D_006DA2F0[];
void *memset(void *p, s32 c, u32 n);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
void set_current_asset_registry_key_candidate(s32 base);
void lz_decompress_halfwords(void *src, void *dst);
void rescache_alloc_load_variantA(s32 id, void *buf);
s32 rescache_lookup_current(s32 id);
void func_006AB4E0(s32 a);
void func_1D6CF0(void);
void func_34BBC0(s32 a);

s32 func_005C0C60(void) {
    s32 i;
    s32 cnt;
    s32 mask;
    s32 n;
    if (is_idle() == 1) {
        if (D_0048BF9E[0] != 0) {
            return 1;
        }
    } else {
        mask = D_0048BF9E[0];
        n = D_0048BFC2[0];
        cnt = 0;
        for (i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                cnt++;
            }
        }
        if (cnt == n) {
            return 1;
        }
    }
    return 0;
}

s32 func_00604690(DrawObjFull *a, s16 idx) {
    DrawObjFull *p = &D_00476DD0[idx];

    if (p->unk1E2 != a->unk1E2) {
        return -1;
    }
    if (Char_IsOutOfGame(p, 0)) {
        return -1;
    }
    if (p->unkBA0 & 8) {
        return -1;
    }
    if (test_actor_category_two_substate_forty_one_candidate(p)) {
        return -1;
    }
    if (p->unk54F == 10) {
        return -1;
    }
    return 1;
}

void func_005BB110(s32 mode, s32 a) {
    u8 flags;

    switch (mode) {
    case 1:
        flags = 1;
        break;
    case 4:
        flags = 5;
        break;
    case 2:
        flags = 7;
        break;
    default:
        return;
    }
    modelcache_bulk_clear_by_flags(flags, a);
    texset_bulk_clear_by_flags(flags, a);
    if (mode == 4 || mode == 2) {
        group_table_free_all();
    }
    flCompact();
}

void func_005758E0(void) {
    DrawObjFull *p;

    for (p = D_0023BDF4; p != NULL; p = p->next) {
        if (p->active != 0 && p->kind == 0x34) {
            if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(p)) {
                p->act[0] = 2;
                p->act[1] = 3;
                p->act[2] = 0;
                *(s16 *)((u8 *)p + 0xC) = 0x2D;
                FIELD(p, u8, 0x115) |= 1;
                FIELD(p, u8, 0xC37) = 1;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(p, 0x14);
            }
            return;
        }
    }
}

void func_005CF940(void) {
    u8 *buf;
    u8 *end;
    s32 *slot;
    s32 i;

    set_current_asset_registry_key_candidate(0x2600);
    buf = D_003065DC[0];
    end = (u8 *)((u32)buf + 0x100000);
    if (gfx_decode_image_dispatch((const char *)D_0070AA00, buf, 1, 0)) {
        lz_decompress_halfwords(buf, end);
        slot = (s32 *)(D_0023BEA4 + 0xC);
        for (i = 0; i < 6; i++, slot++) {
            rescache_alloc_load_variantA(0x2600 + i, end + D_006DA2F0[i]);
            *slot = rescache_lookup_current(0x2600 + i);
        }
        D_0048BF60.unkAE = 0;
        D_0048BF60.unkAC = 0;
        D_0048BF60.unkAD = 0;
        D_0048BF60.unk28 = 0;
        D_0048BF60.unkCA = 0;
        func_006AB4E0(0);
    }
}

void func_005CFA30(void) {
    s32 n;

    D_0023BEA4 = D_003065F4[0];
    memset(D_0023BEA4, 0, 0x540);
    func_005CF940();
    FIELD(D_0023BEA4, u8 *, 0x4C) = D_003065FC[0];
    n = gfx_decode_image_dispatch((const char *)D_0070AA30, FIELD(D_0023BEA4, u8 *, 0x4C), 1, 0);
    FIELD(D_0023BEA4, u8 *, 0x90) = FIELD(D_0023BEA4, u8 *, 0x4C) + n;
    n = gfx_decode_image_dispatch((const char *)D_0070AA60, FIELD(D_0023BEA4, u8 *, 0x90), 1, 0);
    FIELD(D_0023BEA4, u8 *, 0xB4) = FIELD(D_0023BEA4, u8 *, 0x90) + n;
    gfx_decode_image_dispatch((const char *)D_0070AA90, FIELD(D_0023BEA4, u8 *, 0xB4), 1, 0);
    func_1D6CF0();
    func_34BBC0(0);
}

s32 interrupt_resource_state_on_quantity_input_loss_or_broad_control_request(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (D_006E5940[(u16)o->unkCA8].flags & 8) {
        f = FIELD(o, u32, 0xF80);
        if (!(f & 0x20)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (!(f & 0x440)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (D_003967F4[o->unkC7C][0] == 0) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    if ((FIELD(o, u8, 0xCE2) & 0x80) != 0) {
        if ((FIELD(o, u32, 0xF80) & 0xB3F) != 0) {
            if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

s32 interrupt_resource_state_on_quantity_input_loss_or_narrow_control_request(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (D_006E5940[(u16)o->unkCA8].flags & 8) {
        f = FIELD(o, u32, 0xF80);
        if (!(f & 0x20)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (!(f & 0x440)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (D_003967F4[o->unkC7C][0] == 0) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    if ((FIELD(o, u8, 0xCE2) & 0x80) != 0) {
        if ((FIELD(o, u32, 0xF80) & 0x440) == 0) {
            return 0;
        }
        if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o) != 0) {
            return 1;
        }
    }
    return 0;
}

s32 interrupt_to_c4_on_roster_c3_phase_two_else_consume_twenty_metric_units(DrawObjFull *o) {
    u8 i;
    u8 old;

    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &D_00476DD0[i];

        if (p->act[0] == 1 && p->act[1] == 0xC3 && p->act[2] == 2) {
            o->act[0] = 1;
            o->act[1] = 0xC4;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->unkCDD = 0x14;
        break;
    case 1:
    case 2:
        old = o->unkCDD;
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        if ((s8)o->unkCDD <= 0) {
            o->act[0] = 1;
            o->act[1] = 0xC6;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else if ((s8)o->unkCDD != old) {
            o->act[2] = 1;
        }
        break;
    }
    return 0;
}

s32 interrupt_on_early_roster_c3_else_consume_metric_with_old_zero_timeout(DrawObjFull *o) {
    u8 i;
    u8 old;

    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &D_00476DD0[i];

        if (p->act[0] == 1 && p->act[1] == 0xC3 && p->act[2] < 3) {
            o->act[0] = 1;
            o->act[1] = 0xC4;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->unkCDD = 0x3C;
        FIELD(o, s16, 0x12) = D_0030659C[0] ? 0x258 : 0x4B0;
        break;
    case 1:
    case 2:
        old = o->unkCDD;
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        if ((s8)o->unkCDD <= 0) {
            o->act[0] = 1;
            o->act[1] = 0xC6;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        }
        if ((s8)o->unkCDD != old) {
            o->act[2] = 1;
        }
        if (FIELD(o, s16, 0x12)-- == 0) {
            o->act[0] = 1;
            o->act[1] = 0xCA;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    }
    return 0;
}

s32 coordinate_phase_two_against_eight_roster_actor_states_c4_c5_c8_c9(DrawObjFull *o) {
    u8 i;

    if (o->act[2] != 2) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &D_00476DD0[i];

        if (p->act[0] == 1) {
            switch (p->act[1]) {
            case 0xC4:
                o->act[2]++;
                serialize_actor_state_message_candidate(o, 1);
                return 1;
            case 0xC5:
            case 0xC8:
            case 0xC9:
                return 1;
            }
        }
    }
    o->act[2] = 0xFF;
    return 1;
}

s32 consume_control_requests_then_choose_d0_d1_or_primary_three_state14(DrawObjFull *o) {
    u32 f;

    if (actor_primary_transition_disabled_zero_stub_f680(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    f = FIELD(o, u32, 0xF80);
    if (f & 8) {
        o->act[0] = 1;
        o->act[1] = 0xD0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (f & 4) {
        o->act[0] = 1;
        o->act[1] = 0xD1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (FIELD(o, u32, 0xF78) & 0x440) {
        o->act[0] = 3;
        o->act[1] = 0x14;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
    }
    return 0;
}

void wait_for_actor_states_d7_d8_then_link_model_sequence_or_start_global_fallback(DrawObjFull *o) {
    DrawObjFull *p;

    if (D_0048AC18[0] & 0x4000000) {
        o->visible = 0;
    } else {
        o->visible = 1;
    }
    for (p = D_00476DD0; (u8 *)p < D_47B150; p++) {
        if (p->act[0] == 1 && (p->act[1] == 0xD7 || p->act[1] == 0xD8)) {
            o->visible = 1;
            FIELD(o, DrawObjFull *, 0x24) = p;
            o->act[0] = 2;
            o->act[1] = 0;
            o->act[2] = 0;
            select_linked_sequence_motion_with_signed_selector_and_zero_blend_arguments(o, 0);
            activate_actor_animation_track_banks(o);
            dispatch_linked_sequence_or_timed_fallback_by_secondary_byte(o);
            return;
        }
    }
    if (D_0048AD90[0] & 0x8000000) {
        o->act[0] = 2;
        o->act[1] = 1;
        o->act[2] = 0;
        FIELD(o, s16, 0xE) = 0x88;
        FIELD(o, s16, 0x10) = 0x41;
        select_linked_sequence_motion_with_signed_selector_and_zero_blend_arguments(o, 2);
    }
}
