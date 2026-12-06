/* GAME.BIN: small character action helpers: fades of the colour at 0xCE8, the push target, action entries that save
   the start and tell the others, interaction checks and the bearing of a target relative to a character's heading. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"

void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
s32 Thing_GetPlayerDirection(DrawObjFull *t, s8 p);
extern u8 D_0030659C[];
extern s32 D_0023BE94;
extern s16 D_0023BE90;
u8 *func_006AEF10(void *s);
void copy_fixed_scene_text_and_set_clock_scaled_counter_candidate(void *src, s32 v);
extern u8 D_003967D0[];
void func_00346DE0(DrawObjFull *o, DrawObjFull *p, s16 *ang);
s32 actor_primary_transition_disabled_zero_stub_fb70(DrawObjFull *o);
void Char_TouchZones(DrawObjFull *o, s32 a, s32 b);
s32 Char_DoZoneAction(DrawObjFull *p, s32 a);
void cScriptBase_sm_printf(const char *fmt, ...);
s32 select_nearby_eligible_related_actor_and_record_request_candidate(DrawObjFull *o);
void start_substate_a1_and_publish_related_actor_request_candidate(DrawObjFull *o, s32 a);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what);
s32 handle_selected_resource_self_or_near_actor_use_with_slot_cleanup_candidate(DrawObjFull *o, s32 a);
void sample_effect_children_until_signed_lifetime_expires_with_optional_random_yaw(Obj250L *e);
extern s16 D_0023BDBC;
extern char D_0070B570[];

void advance_actor_ce8_highbyte_increase_candidate(DrawObjFull *o) {
    if (--o->unkCF0 != 0) {
        o->unkCE8 = (s32)o->unkCE8 + o->unkCEC; /* match: signed add gives the original's operand order */
    } else {
        o->unkBA4 &= ~0x4000;
        o->unkCE8 = -1;
        o->unkCEC = 0;
    }
}

void advance_actor_ce8_highbyte_decrease_candidate(DrawObjFull *o) {
    if (--o->unkCF0 != 0) {
        o->unkCE8 = o->unkCE8 - o->unkCEC;
    } else {
        o->unkBA4 &= ~0x8000;
        o->unkCE8 = 0xFFFFFF;
        o->unkCEC = 0;
    }
}

void start_actor_ce8_highbyte_increase_candidate(DrawObjFull *o, s32 a, s32 b) {
    u8 k = a;

    o->unkBA4 |= 0x4000;
    o->unkCE8 = (k << 24) | 0xFFFFFF;
    o->unkCF0 = b;
    o->unkCEC = ((0xFF - k) / (u32)o->unkCF0) << 24;
}

/* match: the target is copied as a Vec3 (three loads, then three stores) */
void set_actor_d90_target_xyz_and_clear_delta_fields(DrawObjFull *o, f32 *p, u16 n) {
    o->unkD90 = n ? n : 1;
    *(Vec3 *)o->unkD74 = *(Vec3 *)p;
    o->unkD80[0] = 0;
    o->unkD80[1] = 0;
    o->unkD80[2] = 0;
    o->unkD8E = 0;
}

s32 test_actor_action_code_byte54f_is_21_through_24(DrawObjFull *o) {
    switch (o->unk54F) {
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
        return 1;
    }
    return 0;
}

void set_actor_action_one_secondary_0_snapshot_and_publish_selector_1_005F53B0(DrawObjFull *o) {
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 1);
}

void set_actor_action_one_snapshot_then_command_bit_and_publish_selector_one_candidate(DrawObjFull *o) {
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    o->unkBA0 |= 0x200000;
    o->unkBD0 = 1;
    serialize_actor_state_message_candidate(o, 1);
}

/* match: a one-case switch gives the original's branch over the return */
s32 seed_actor_cdd_and_edge_timer_on_phase_zero_then_return_zero(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkCDD = 10;
        FIELD(o, s16, 0x12) = D_0030659C[0] ? 0xF : 0x1E;
        break;
    }
    return 0;
}

s32 func_005C35C0(void *unused, u8 *p) {
    D_0023BE94 = (s32)func_006AEF10(&D_003967D0[p[0] * 60]);
    D_0023BE90 = 0x78;
    copy_fixed_scene_text_and_set_clock_scaled_counter_candidate((void *)D_0023BE94, 0x78);
    return 1;
}

/* match: Thing_GetPlayerDirection is declared s32 here (the original masks its result with andi) */
u16 return_cached_target_bearing_relative_to_source_yaw_minus4000_candidate(DrawObjFull *o, u8 *t) {
    return (s16)(u16)Thing_GetPlayerDirection(o, (s8)t[3]) - (o->unk92 - 0x4000);
}

u16 return_cached_target_bearing_relative_to_source_yaw_minus2000_candidate(DrawObjFull *o, u8 *t) {
    s16 a = Thing_GetPlayerDirection(o, (s8)t[3]);
    s16 b = o->unk92 - 0x2000;
    return (s16)(a - b);
}

u16 return_geometric_target_bearing_relative_to_source_yaw_minus4000_candidate(DrawObjFull *o, DrawObjFull *t) {
    s16 ang[3];

    func_00346DE0(o, t, ang);
    return ang[1] - (o->unk92 - 0x4000);
}

s32 actor_action_one_primary_state19_transition_adapter(DrawObjFull *o) {
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_fb70(o)) {
        return 1;
    }
    return 0;
}

s32 publish_action_cancel_marker_on_f78_bit10_candidate(DrawObjFull *o) {
    if (FIELD(o, u32, VER(0xF78, 0xF88)) & 0x10) {
        o->act[3] = 0xFF;
        serialize_actor_state_message_candidate(o, 1);
        return 1;
    }
    return 0;
}

s32 refresh_and_consume_interaction_request_with_notify3_candidate(DrawObjFull *o) {
    Char_TouchZones(o, 0, 0);
    if (Char_DoZoneAction(o, 0)) {
        serialize_actor_state_message_candidate(o, 3);
        return 1;
    }
    return 0;
}

void func_00620670(s8 *p) {
    if (p != NULL && *p != 0) {
        *p = 0;
        D_0023BDBC++;
        if (D_0023BDBC > 0x100) {
            cScriptBase_sm_printf(D_0070B570);
        }
    }
}

void initialize_render_work_resource_and_unit_parameters(void *w, s16 v) {
    FIELD(w, s16, 0x23A) = v;
    FIELD(w, f32, 0xBC) = 1.0f;
    FIELD(w, f32, 0xB8) = 1.0f;
    FIELD(w, f32, 0xB4) = 1.0f;
    FIELD(w, f32, 0x214) = 1.0f;
    FIELD(w, f32, 0x210) = 1.0f;
    FIELD(w, f32, 0x20C) = 1.0f;
    FIELD(w, f32, 0x208) = 1.0f;
    FIELD(w, f32, 0x224) = 1.0f;
    FIELD(w, f32, 0x220) = 1.0f;
}

void count_down_effect_callback_delay_then_install_and_run_standard_sampler(Obj250L *e) {
    /* match: the s16 temporary gives the original's sign re-extension of the decremented halfword */
    s16 t = e->unkC - 1;

    e->unkC = t;
    if (t < 0) {
        e->unkC = 0;
        e->update = sample_effect_children_until_signed_lifetime_expires_with_optional_random_yaw;
        sample_effect_children_until_signed_lifetime_expires_with_optional_random_yaw(e);
    }
}

s32 start_nearby_related_actor_request_and_clear_interaction_bytes_candidate(DrawObjFull *o) {
    s32 a = select_nearby_eligible_related_actor_and_record_request_candidate(o);

    if (a == 0) {
        return 1;
    }
    start_substate_a1_and_publish_related_actor_request_candidate(o, a);
    o->unkAB8 = 0;
    o->unkC78 = 0;
    o->unkC74 = 0;
    return 0;
}

s32 guard_mode_seven_then_delegate_selected_resource_use_command_candidate(DrawObjFull *o, s32 a) {
    if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(o, 7)) {
        return 1;
    }
    return handle_selected_resource_self_or_near_actor_use_with_slot_cleanup_candidate(o, a);
}
