/* GAME.BIN: more action states of the character families and the resource, effect and route services behind them (primary four states, action five dispatchers and the like). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"

extern u8 D_386310[];
extern u8 D_0071A075[];
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(DrawObjFull *o, s32 motion, f32 start);
void set_actor_family_primary_substate_and_reinitialize_phase_timer(DrawObjFull *o, s32 a, s32 b);
void choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
void refresh_actor_control_and_snapshot_current_substate_candidate(DrawObjFull *o);
void func_006050D0(DrawObjFull *o);
void func_0057E760(DrawObjFull *o, s32 a);

void primary_four_state1_descriptor2e_restore_health_and_record_flags_candidate(DrawObjFull *o) {
    s32 r = 0;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->unk520 == 0x2C) {
            o->unk92 += -0x8000;
        }
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0x2E, 0.0f);
        D_386310[o->unkB98] = 0xFF;
        if (o->unk544 <= 0) {
            o->unk544 = o->unk546;
        }
        FIELD(o, u16, 0xC2E) = 0;
        D_0071A075[o->unkB98 * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(o);
        } else if (!(o->unk1E4 <= 80.0f)) {
            r = 2;
        }
        break;
    }
    func_0057E760(o, r);
}

void primary_four_state2_zero_health_and_descriptor2d_candidate(DrawObjFull *o) {
    FIELD(o, u32, 0xC94) |= 0x201;
    o->unk54A |= 4;
    o->unk31[1] = 0xFF;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk544 = 0;
        if (o->unk520 == 0x25 || o->unk520 == 0x2A) {
            o->unk92 += -0x8000;
        }
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0x2D, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(o, 4, 0);
        }
        break;
    }
    func_0057E760(o, 0);
}

void primary_four_state3_descriptor2f_countdown_candidate(DrawObjFull *o) {
    s16 t;

    FIELD(o, u32, 0xC94) |= 0x201;
    o->unk54A |= 4;
    if (o->unk544 <= 0) {
        o->unk31[1] = 0xFF;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0x2F, 0.0f);
        activate_actor_animation_track_banks(o);
        func_006050D0(o);
        if (o->unkE < 0) {
            refresh_actor_control_and_snapshot_current_substate_candidate(o);
            o->act[2] = 2;
            o->unk544 = 0;
        }
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(o, 4, 4);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 2:
        if (D_386310[o->unkB98] == 0xFF) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(o, 4, 4);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 5:
        o->act[2] = 2;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0x2F, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
    func_0057E760(o, 0);
}

void primary_four_state4_descriptor31_restore_health_and_flags_candidate(DrawObjFull *o) {
    s32 r = 0;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0x31, 0.0f);
        D_386310[o->unkB98] = 0xFF;
        if (o->unk544 <= 0) {
            o->unk544 = o->unk546;
        }
        FIELD(o, u16, 0xC2E) = 0;
        D_0071A075[o->unkB98 * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(o);
        } else if (!(o->unk1E4 <= 80.0f)) {
            r = 2;
        }
        break;
    }
    func_0057E760(o, r);
}

void primary_four_state6_descriptor32_countdown_without_contact_posthelper_candidate(DrawObjFull *o) {
    s16 t;

    FIELD(o, u32, 0xC94) |= 0x201;
    o->unk54A |= 4;
    if (o->unk544 <= 0) {
        o->unk31[1] = 0xFF;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->unk520 == 0x28) {
            o->unk92 += -0x8000;
        }
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0x32, 0.0f);
        activate_actor_animation_track_banks(o);
        func_006050D0(o);
        if (o->unkE < 0) {
            refresh_actor_control_and_snapshot_current_substate_candidate(o);
            o->act[2] = 2;
            o->unk544 = 0;
        }
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(o, 4, 7);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 2:
        if (D_386310[o->unkB98] == 0xFF) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(o, 4, 7);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 5:
        o->act[2] = 2;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0x32, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

void primary_four_state7_descriptor34_restore_health_and_flags_candidate(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0x34, 0.0f);
        D_386310[o->unkB98] = 0xFF;
        if (o->unk544 <= 0) {
            o->unk544 = o->unk546;
        }
        FIELD(o, u16, 0xC2E) = 0;
        D_0071A075[o->unkB98 * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(o);
        }
        break;
    }
}

extern s8 D_006E7858[];
extern s8 D_006E7860[];
extern s8 D_006E7888[];
extern s8 D_006E7890[];
extern s8 D_006E7898[];
extern u8 D_0030659C[];
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void Char_SaveStart(DrawObjFull *o);
void Char_RunAction(DrawObjFull *o);

s32 service_action_five_metric_102_and_state_three_publish_ten(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E7858[o->unkB98];
        break;
    case 2:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 3:
        if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
            /* match: a one-case switch gives the original's beq / b exit layout for this test */
            switch (o->act[2]) {
            case 3:
                if (o->unk544 > 1) {
                    o->act[2] = 10;
                    serialize_actor_state_message_candidate(o, 1);
                }
                break;
            }
        }
        break;
    case 11:
        break;
    }
    return 0;
}

s32 service_action_five_flagged_metric_branch_and_recovery_states_six_ten(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->unkCDD = D_006E7860[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if ((s8)o->unkCDD & 0x80) {
                    o->act[2] = 10;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
                if (o->unk544 > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    case 6:
    case 10:
        flags = o->unkCE2;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
            o->unkCE2 |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

s32 service_action_five_high_bit_branch_five_seven_and_six_eight_recovery(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->unkCDD = D_006E7888[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if ((s8)o->unkCDD & 0x80) {
                    o->act[2] = 7;
                    serialize_actor_state_message_candidate(o, 1);
                } else if (o->unk544 > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                }
            }
        }
        break;
    case 6:
    case 8:
        flags = o->unkCE2;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
            o->unkCE2 |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    case 9:
        o->unk544 = 0;
        break;
    }
    return 0;
}

s32 dispatch_action_five_metric_to_state_four_six_and_five_seven_recovery(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->unkCDD = D_006E7890[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 3:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if ((s8)o->unkCDD & 0x80) {
                    o->act[2] = 6;
                    serialize_actor_state_message_candidate(o, 1);
                } else if (o->unk544 > 1) {
                    o->act[2] = 4;
                    serialize_actor_state_message_candidate(o, 1);
                }
            }
        }
        break;
    case 5:
    case 7:
        flags = o->unkCE2;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
            o->unkCE2 |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    case 8:
        o->unk544 = 0;
        break;
    }
    return 0;
}

s32 service_action_five_metric_to_state_three_five_and_four_six_recovery(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->unkCDD = D_006E7898[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if ((s8)o->unkCDD & 0x80) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                } else if (o->unk544 > 1) {
                    o->act[2] = 3;
                    serialize_actor_state_message_candidate(o, 1);
                }
            }
        }
        break;
    case 4:
    case 6:
        flags = o->unkCE2;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
            o->unkCE2 |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    case 7:
        o->unk544 = 0;
        break;
    }
    return 0;
}

extern s8 D_006E78C0[];
extern s8 D_006E78D0[];
extern s8 D_006E78E0[];

s32 dispatch_action_five_twelve_states_with_ten_counter_clear_and_eleven_recovery(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E78C0[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
            /* match: a two-case switch gives the original's beq / beq / b exit layout */
            switch (o->act[2]) {
            case 5:
            case 6:
                if (o->unk544 > 1) {
                    o->act[2] = 10;
                    serialize_actor_state_message_candidate(o, 1);
                }
                break;
            }
        }
        break;
    case 10:
        if (o->unk544 == 1) {
            if (o->unkBA4 & 0x200) {
                o->unk544 = 0;
            }
        }
        break;
    case 11:
        flags = o->unkCE2;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
            o->unkCE2 |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

s32 service_action_five_metric_high_bit_to_state_seven_and_six_recovery(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->unkCDD = D_006E78D0[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if ((s8)o->unkCDD & 0x80) {
                    o->act[2] = 7;
                    serialize_actor_state_message_candidate(o, 1);
                } else if (o->unk544 > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                }
            }
        }
        break;
    case 6:
        flags = o->unkCE2;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
            o->unkCE2 |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

s32 service_action_five_metric_to_state_ten_and_eleven_recovery(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E78E0[o->unkB98];
        break;
    case 2:
        if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
            o->act[2] = 10;
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 11:
        flags = o->unkCE2;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
            o->unkCE2 |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

typedef struct {
    f32 speed;
    u8 unk4[8];
} ThingSpeed;
extern ThingSpeed D_006F4DC0[];
extern s8 *D_0023BE58;
s32 Zone_Contains(void *z, f32 *p);
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(void *t, s16 motion, u32 blend, f32 start);

u8 *return_first_matching_type_c_proxy_payload_only_when_admission_callback_returns_one(s32 key, f32 *pos) {
    ZoneRec *z;

    if (D_0023BD88 == 0x80) {
        return NULL;
    }
    for (z = D_0023BD90; z != NULL; z = z->prev) {
        if (z->kind == 0xC && z->id == 1 && z->at44.id2 == key) {
            if (Zone_Contains(z, pos) == 1) {
                return (u8 *)z + 0x48;
            }
            break;
        }
    }
    return NULL;
}

void func_0055EE70(DrawObjFull *o) {
    if (D_0023BE58[1] == 0) {
        o->act[0] = 5;
        FIELD(o, s8, 1) = 0;
    } else {
        /* match: a switch with a default gives the original's beq / b layout for the step test */
        switch (o->act[1]) {
        case 0:
            o->act[1]++;
            initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, 2, 0, 0.0f);
            activate_actor_animation_track_banks(o);
            break;
        default:
#ifdef VERSION_F2
            tick_actor_animation_tracks_candidate(o, D_006F4DC0[FIELD(o, u8, 0xBB9)].speed);
#else
            tick_actor_animation_tracks_candidate(o, D_006F4DC0[FIELD(o, u8, VER(0xBA1, 0xBB9))].speed);
#endif
            break;
        }
    }
}

extern u8 D_00472F10[];
void request_bank_one_sound_with_optional_position_and_zero_owner_candidate(void *p, s32 a);

#ifdef VERSION_F2
s32 func_00543FD0(u8 a, u8 b);
#endif
#ifdef VERSION_F2
void emit_model_node_audio_selected_by_kind_and_surface_table_candidate(DrawObjFull *o, s32 kind) {
    request_bank_one_sound_with_optional_position_and_zero_owner_candidate((u8 *)*(void **)((u8 *)o->model + 0x85C) + 0x30, func_00543FD0(FIELD(o, u8, 0xABB), kind));
#else
void emit_model_node_audio_selected_by_kind_and_surface_table_candidate(DrawObjFull *o, u16 kind) {
    s32 snd = 0;

    switch (kind) {
    case 0:
        snd = 0xB;
        break;
    case 1:
        snd = 0xD;
        break;
#endif
    }
#ifndef VERSION_F2
    switch (D_00472F10[FIELD(o, u8, 0xABB)]) {
    case 0:
        break;
    case 1:
        snd += 8;
        break;
    }
    if (snd != 0) {
        request_bank_one_sound_with_optional_position_and_zero_owner_candidate((u8 *)*(void **)((u8 *)o->model + 0x85C) + 0x30, snd);
    }
}
#endif

extern u16 D_003065B2[];
extern u8 D_0048BF50[];
extern u8 D_387670[];
extern u8 D_387890[];
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(void *j);
s32 is_idle(void);
void func_005719B0(u8 *r, DrawObjFull *o);

void resume_pose_request_or_clear_two_session_flags_candidate(u8 *j, DrawObjFull *a) {
    if ((FIELD(a, u8, 0xFF0) == 0 || FIELD(a, u16, 0x1E2) == D_003065B2[0]) && D_0048BF50[0] == 0 && (a->unkBA4 & 0x40)) {
        j[4] = j[3];
        j[3] = 3;
        return;
    }
    PlayerFlag_Put(*(s32 *)(j + 0x60), 0, j[0x100]);
    PlayerFlag_Put(*(s32 *)(j + 0x64), 0, j[0x100]);
    Job_Clear(j);
}

void route_matching_actor_event_record_to_request_completion_candidate_00571C80(u8 *o) {
    u8 *r;

    if (is_idle() == 1) {
        r = D_387670 + o[3] * 0xAA0 + 0x220;
    } else {
        r = D_387890;
    }
    if (o[3] == r[0x100] && r[0] != 0 && r[1] == 2 && r[2] == 6) {
        r[7] = 1;
        func_005719B0(r, (DrawObjFull *)o);
    }
}

void finish_pose_request_clear_two_session_flags_and_recycle_candidate(u8 *j, void *a);
extern f32 D_00239DAC;
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);
s32 test_other_active_actor_for_primary1_substate_c5_or_c8_candidate(u8 *rec, DrawObjFull *self);
void request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(u16 msg, s32 a, s32 b);
void request_or_release_timed_claim_slot_using_local_session_owner(s32 slot, s32 a, s32 b);

void route_matching_kind_c_event_record_to_pose_request_cleanup_candidate(u8 *o) {
    u8 *r;

    if (is_idle() == 1) {
        r = D_387670 + o[3] * 0xAA0;
    } else {
        r = D_387670;
    }
    if (o[3] == r[0x100] && r[0] != 0 && r[1] == 0 && r[2] == 0xC) {
        r[7] = 1;
        finish_pose_request_clear_two_session_flags_and_recycle_candidate(r, o);
    }
}

void func_005719B0(u8 *r, DrawObjFull *o) {
    if ((s8)r[7] == 0) {
        publish_actor_pending_interaction_code_candidate(o, 0);
    }
    if ((s8)r[6] != 0) {
        if (test_other_active_actor_for_primary1_substate_c5_or_c8_candidate(r, o) == 1) {
            o->unkABC[0] = D_00239DAC;
            o->unkABC[1] = 1800.0f;
            o->unkABC[2] = (f32)0x34E4;
            o->unkAC8 = 0xC000;
            publish_actor_pending_interaction_code_candidate(o, 0x15);
        } else if (FIELD(o, u8, 0xFF0) == 0) {
            request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(0x7B, 0x3C, 0);
        }
        PlayerFlag_Put(*(s32 *)(r + 0x64), 0, r[0x100]);
        Job_Clear(r);
    } else {
        if ((s8)r[8] != 0) {
            request_or_release_timed_claim_slot_using_local_session_owner(*(s32 *)(r + 0x68), 0, 0);
            r[8] = 0;
            *(s16 *)(r + 0xC) = 0x12C;
        }
        r[4] = 4;
    }
}

extern DrawObjFull *D_0023BDF4;
extern u16 D_385494[][200];
extern u16 D_3844F4[][200];
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(DrawObjFull *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(DrawObjFull *t, s32 a);
void create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 type, void *msg, s32 a, s32 b);

void str_play_sub(s32 *tbl, u16 msg, u8 n, s32 a) {
    if (n--) {
        create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(a, 0x50, 0x17C, msg, 0x18, tbl[0]);
        if (n) {
            create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(a, 0x50, 0x198, msg, 0x18, tbl[1]);
        }
    }
}

u16 read_relative_target_bearing_or_actor_override_candidate(DrawObjFull *o, s8 k) {
    if (o == NULL) {
        return 0;
    }
    if (FIELD(o, u32, VER(0xC94, 0xCB0)) & 0x80) {
        return FIELD(o, u16, VER(0xBD8, 0xBF4));
    }
    return D_385494[k & 3][FIELD(o, u8, 6) * 4] + 0x7FFF + 1 - o->unk92;
}

void route_resource_operation_message_with_xyz_candidate(u16 a, u8 b, u8 c, Vec3 *pos) {
    u8 m[0x30];         /* match: the original reserves 0x30 bytes of locals (the message is the first 0x14) */

    if (is_session_submode_1_or_2()) {
        m[0] = 9;
        m[1] = 0x14;
        *(u16 *)(m + 4) = a;
        m[6] = b;
        m[7] = c;
        *(Vec3 *)(m + 8) = *pos;
        func_001AF000(5, m, 0, 4);
    }
}

extern void (*jtbl_006D4EC0[])(u8 *a);
extern void (*jtbl_006D53B8[])(u8 *a);
extern void (*jtbl_006D5DB0[])(u8 *a);
extern void (*jtbl_006D6FB0[])(DrawObjFull *o);
extern void (*jtbl_006DAF00[])(DrawObjFull *o);
extern void (*jtbl_23A96C)(DrawObjFull *o);
extern u16 D_003065AC[];
extern u8 D_0048C019[];
extern DrawObjFull D_00476DD0[];
void func_005426E0(u8 *a);
void func_00547AA0(u8 *a);

void func_00542680(u8 *a) {
    u8 *p = *(u8 **)(a + 0x24);

    if (p == NULL || D_003065AC[0] != *(u16 *)(p + 0x1E2)) {
        a[8] = 2;
        if (p != NULL) {
            p[0xD33] = 0;
        }
    }
    jtbl_006D4EC0[a[8]](a);
}

void func_005426D0(u8 *a) {
    a[8] = 1;
    a[1] = 1;
    func_005426E0(a);
}

void func_00547A50(u8 *a) {
    jtbl_006D53B8[a[8]](a);
}

void func_00547A70(u8 *a) {
    a[1] = 1;
    a[8] = 1;
    a[0xA] = 0;
    a[0xB] = 0;
    *(s32 *)(a + 0x1F8) = *(s32 *)(*(u8 **)(a + 0x1F4) + 0x18);
    *(s32 *)(a + 0xC8) = 0;
    *(s32 *)(a + 0xC4) = 0;
    *(s32 *)(a + 0xC0) = 0;
    func_00547AA0(a);
}

void func_00571760(u8 *a) {
    DrawObjFull *p = &D_00476DD0[a[0x100]];

    if (p->unkBA0 & 0x20000) {
        a[4] = 4;
        *(s16 *)(a + 0xC) = 0;
    }
    if (FIELD(p, u8, 0xFF0) == 0) {
        D_0048C019[0] = 3;
    } else {
        D_0048C019[0] = 2;
    }
    jtbl_006D5DB0[(s8)a[4]](a);
}

void func_005717F0(u8 *a, void *b) {
    a[4] = 1;
    a[5] = 0;
    a[6] = 0;
    a[7] = 0;
    a[8] = 0;
    a[3] = 5;
    publish_actor_pending_interaction_code_candidate(b, 5);
}

void dispatch_secondary_actor_hidden_states_and_clear_root_delta_on_initial_hidden_phase_candidate(DrawObjFull *o) {
    FIELD(o, u8, 0xC37) = 0;
    FIELD(o, u8, 0xBA5) = 1;
    o->unk31[1] = 0xFF;
    FIELD(o, u32, 0xC94) |= 0x301;
    jtbl_006D6FB0[o->act[1]](o);
}

void func_0059E5A0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    FIELD(o, s8, 1) = 0;
    FIELD(o, u8, 0xC82) = 1;
    if (o->act[2] == 0) {
        o->act[2]++;
        FIELD(o, s32, 0x4EC) = 0;
        FIELD(o, s32, 0x4E8) = 0;
        FIELD(o, s32, 0x4E4) = 0;
    }
}

void func_005CBE60(DrawObjFull *o) {
    (&jtbl_23A96C)[o->act[1]](o);
}

void func_005CBE80(DrawObjFull *o) {
    FIELD(o, s8, 1) = 0;
    o->unk54A = 0x1F;
    o->unk31[1] = 0xFF;
    FIELD(o, u8, 0xBA5) = 1;
    FIELD(o, u32, 0xC94) |= 0x201;
    FIELD(o, u32, 0xC94) |= 8;
}

void dispatch_actor_60f710_primary_five_and_hide_merged_inactive_states_candidate(DrawObjFull *o) {
    jtbl_006DAF00[o->act[1]](o);
}

void func_005E1AC0(DrawObjFull *o) {
    FIELD(o, s8, 1) = 0;
    o->unk54A = 0x1F;
    o->unk31[1] = 0xFF;
    FIELD(o, u8, 0xBA5) = 1;
    FIELD(o, u32, 0xC94) |= 0x201;
    FIELD(o, u32, 0xC94) |= 8;
}

extern u8 D_003967D6[];
extern u8 D_0048C027[];
void set_actor_action_one_secondary_b6_snapshot_and_publish_selector_1(DrawObjFull *o);
void set_actor_action_one_secondary_b8_snapshot_and_publish_selector_1(DrawObjFull *o);
void request_distance_and_room_gated_bank_one_actor_sound_candidate(DrawObjFull *o, s32 a);
s16 Item_FindCombine(ItemSlot *a, ItemSlot *b, s16 *arg);
void ItemSlot_SetItem(ItemSlot *e, s16 id);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void func_0034B330(s32 type, s32 slot);
void remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, s32 slot);
void Char_TidyItems(DrawObjFull *o);
void ItemSlot_UseUp(u8 i);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 id, u16 duration);
void clear_current_notification_and_refresh_camera_view_dispatch_candidate(void);

void request_off_room_actor_numeric_channel_mode_zero_or_action_two_pair_candidate(DrawObjFull *o, u8 mode) {
    if (FIELD(o, u16, 0x1E2) != D_003065AC[0]) {
        switch (mode) {
        case 0:
            request_distance_and_room_gated_bank_one_actor_sound_candidate(o, 0);
            break;
        case 1:
            if (o->act[0] == 2 && o->act[1] == 2) {
                request_distance_and_room_gated_bank_one_actor_sound_candidate(o, 1);
            }
            break;
        }
    }
}

s32 replace_pair_content_with_reverse_type14_followup_candidate(ItemSlot *a, ItemSlot *b, s16 id) {
    s16 other;
    s32 changed = 0;

    if (id >= 0) {
        ItemSlot_SetItem(a, id);
        changed = 1;
        if (Item_FindCombine(b, a, &other) == 0x14) {
            if (other >= 0) {
                ItemSlot_SetItem(b, other);
            }
        }
    }
    return changed;
}

void tick_notification_and_wait_for_external_gate_clear_candidate(u8 *j) {
    u8 *id = j + 0x60;

    switch ((s8)j[4]) {
    case 0:
        publish_selected_notification_ID_duration_and_active_record_candidate(*id, 0xFFFF);
        j[4] = 1;
        break;
    case 1:
        D_0048C027[0] = 1;
        j[4] = 2;
    case 2:
        if (D_0048C027[0] == 0) {
            clear_current_notification_and_refresh_camera_view_dispatch_candidate();
            Job_Clear(j);
        }
        break;
    }
}

extern DrawObjFull *D_00360100[];
extern DrawObjFull *D_0023BE04;
extern u32 D_0023BE14;
extern s8 D_0048BF88[];
extern u8 D_00341EB0[];
void refresh_actor_61c3e0_surface_basis_and_commit_pose_candidate(void *a);
void refresh_actor_6c_alignment_quaternion_and_commit_movement_candidate(void *a);
void refresh_actor_6d_alignment_quaternion_and_commit_movement_candidate(void *a);
void refresh_scripted_actor_up_alignment_and_commit_local_world_motion(void *a);
void refresh_actor_up_alignment_quaternion_then_consume_local_world_motion_and_commit_matrix(void *a);
s8 test_record_byte44_equals_one(void *e);
void prepare_route_cursor(u8 *rec, u8 *o, s32 a);
Obj250L *func_00620280(Obj250L *at, u8 list, s8 where);
void func_005B9E50(void);
void Char_LinkFace(DrawObjFull *o);
void prepare_actor_transient_frame_fields_and_run_core_state_motion_helpers_candidate(DrawObjFull *o);

void dispatch_five_category_specific_entity_refresh_adapters_candidate(u8 *a) {
    switch (a[3]) {
    case 0:
        refresh_actor_61c3e0_surface_basis_and_commit_pose_candidate(a);
        break;
    case 6:
        refresh_actor_6c_alignment_quaternion_and_commit_movement_candidate(a);
        break;
    case 7:
        refresh_actor_6d_alignment_quaternion_and_commit_movement_candidate(a);
        break;
    case 0x12:
        refresh_scripted_actor_up_alignment_and_commit_local_world_motion(a);
        break;
    case 0x24:
        refresh_actor_up_alignment_quaternion_then_consume_local_world_motion_and_commit_matrix(a);
        break;
    }
}

s32 choose_record_interaction_substate_or_prepare_route_relocation(u8 *rec, u8 *o) {
    if (rec[0x2E] == 0) {
        o[0x18] = 8;
    } else if (rec[0x45] & 1) {
        if (test_record_byte44_equals_one(rec)) {
            o[0x18] = 0x14;
        } else {
            o[0x18] = 0x15;
        }
    } else if (rec[0x45] & 2) {
        o[0x18] = 0x16;
    } else {
        prepare_route_cursor(rec, o, 0);
        if (D_0048BF88[0] != 0) {
            o[0x18] = 0xA;
        }
    }
    return 0;
}

#ifdef VERSION_F2
void func_00341EB0(DrawObjFull *obj);
#endif
void construct_type17_effect_for_each_fixed_actor_candidate(void) {
    Obj250L *e;
    u32 i;

    for (i = 0; i < D_0023BE14; i++) {
        e = func_00620280(NULL, 0, 1);
        if (e != NULL) {
            e->unk0 = 1;
            e->unk1 = 0;
            e->update = func_005B9E50;
#ifdef VERSION_F2
            e->draw = func_00341EB0;
#else
            e->draw = D_00341EB0;
#endif
            e->kind = 0x17;
            e->unk4 = i;
            e->target = &D_00476DD0[i];
        }
    }
}

void update_active_transition_actors_in_fixed_and_linked_sets_candidate(void) {
    s32 i;
    DrawObjFull *p;

    p = D_00360100[0];
    if (p != NULL) {
        for (i = 0; i < 8; i++, p++) {
            if (p->active != 0) {
                Char_LinkFace(p);
                prepare_actor_transient_frame_fields_and_run_core_state_motion_helpers_candidate(p);
            }
        }
    }
    for (p = D_0023BE04; p != NULL; p = p->next) {
        if (p->active != 0) {
            Char_LinkFace(p);
            prepare_actor_transient_frame_fields_and_run_core_state_motion_helpers_candidate(p);
        }
    }
}

s32 count_matching_resource_contents_across_actor_four_and_thirty_two_slot_banks_candidate(DrawObjFull *o, u16 code) {
    s32 n = 0;
    u32 i;
    u8 id;

    for (i = 0; i < 4; i++) {
        id = ((u8 *)o)[0xC84 + i];
        if (id != 0 && code == D_003967D0[id].unk6) {
            n++;
        }
    }
    for (i = 0; i < 0x20; i++) {
        id = ((u8 *)o)[0xC88 + i];
        if (id != 0 && code == D_003967D0[id].unk6) {
            n++;
        }
    }
    return n;
}

s32 select_actor_5fa_primary_three_reaction_from_140_and_ba3_candidate(DrawObjFull *o) {
    o->act[0] = 3;
    o->act[2] = 0;
    o->act[3] = 0;
    switch (FIELD(o, u8, 0x140)) {
    case 0:
        if (FIELD(o, u8, 0xBA3) == 1) {
            o->act[1] = 3;
        } else {
            o->act[1] = 0;
        }
        break;
    case 1:
        if (FIELD(o, u8, 0xBA3) == 1) {
            o->act[1] = 4;
        } else {
            o->act[1] = 1;
        }
        break;
    case 2:
        if (FIELD(o, u8, 0xBA3) == 1) {
            o->act[1] = 5;
        } else {
            o->act[1] = 2;
        }
        break;
    }
    return 0;
}

extern u8 D_0048BF7D[];
extern u8 D_0071A05E[];
s32 get_first_room_owner_with_local_room_fallback_candidate(u16 slot);
s32 Thing_PickTarget(DrawObjFull *t, s32 range);
u8 sample_actor_category_cdd_reduction_at_global_byte_cadence_candidate(DrawObjFull *o);
ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);

s32 admit_room_owned_actor_record_flag_then_select_related_target_by_score(DrawObjFull *o) {
    u8 mine = D_0048BF7D[0];
    s32 r = 0;

    if (mine != get_first_room_owner_with_local_room_fallback_candidate(FIELD(o, u16, 0x1E2))) {
        return 0;
    }
    if (D_0071A05E[o->unkB98 * 0x60] == 0) {
        return 0;
    }
    if (Thing_PickTarget(o, 0xFA) != 0) {
        r = 1;
    }
    return r;
}

u8 calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate(DrawObjFull *o) {
    u8 n = 0;
    u32 f;

#ifdef VERSION_F2
    if (FIELD(o, u8, 2) == 0 && is_idle() == 1 && FIELD(o, u8, 0xBB4) != 0) {
#else
    if (FIELD(o, u8, 2) == 0 && is_idle() == 1 && FIELD(o, u8, 0xFF0) != 0) {
#endif
        return sample_actor_category_cdd_reduction_at_global_byte_cadence_candidate(o);
    }
#ifdef VERSION_F2
    f = FIELD(o, u32, 0xF88);
#else
    f = FIELD(o, u32, 0xF78);
#endif
    if (f & 0xF) {
#ifdef VERSION_F2
        n += 2;
#else
        n++;
#endif
    }
    if (f & 0x230) {
#ifdef VERSION_F2
        n++;
#else
        n += 2;
#endif
    }
    return n;
}

s32 merge_matching_owned_pair_unless_either_at_capacity_candidate(ItemSlot *a, ItemSlot *b) {
    s32 r = 0;
    s16 cap;
    s16 sum;

    if (a->unk6 == b->unk6) {
        cap = ItemSlot_TypeInfo(a)->max;
        if (a->unk24 == cap || b->unk24 == cap) {
            return 0;
        }
        sum = a->unk24 + b->unk24;
        if (cap < sum) {
            a->unk24 = cap;
            b->unk24 = sum - cap;
        } else {
            a->unk24 = sum;
            b->unk24 = 0;
        }
        r = 1;
        if (b->unk24 <= 0) {
            ItemSlot_UseUp(b->index);
            r = 3;
        }
    }
    return r;
}

typedef struct {
    s16 v[8];
} Delays16;
extern Delays16 D_006D66E0;
u16 func_001ADEF0(s32 a);

void tick_random_delay_then_set_flag60_except_zero_delay_skip_candidate(u8 *j) {
    Delays16 t = D_006D66E0;
    s16 n;

    if ((s8)j[4] == 0) {
        *(s16 *)(j + 0xC) = t.v[func_001ADEF0(1) & 7];
        if (*(s16 *)(j + 0xC) == 0) {
            Job_Clear(j);
            return;
        }
        j[4] = 1;
    }
    n = *(s16 *)(j + 0xC) - 1;
    *(s16 *)(j + 0xC) = n;
    if (n < 0) {
        PlayerFlag_Put(*(s32 *)(j + 0x60), 1, j[0x100]);
        Job_Clear(j);
    }
}

void update_actor_peer_flag_mask_and_last_new_flagged_slot(u8 *a) {
    s32 i;
    DrawObjFull *p = D_00476DD0;

    for (i = 0; i < *(s8 *)&D_0023BE14; i++, p++) {
        if (p->active != 0) {
            if (p->unkBA0 & 2) {
                if (!(a[0xD31] & (1 << i))) {
                    a[0xD32] = i;
                }
                a[0xD31] |= 1 << i;
            } else {
                if ((s8)a[0xD32] == i) {
                    *(s8 *)(a + 0xD32) = -1;
                }
                a[0xD31] &= ~(1 << i);
            }
        }
    }
}

extern u16 D_006DD932[][16];
extern u16 D_006DD934[][16];
extern u8 D_004747C1[];
extern u8 D_00476DC5[];
s32 gate_control_request_consumption_by_local_input_candidate(DrawObjFull *o);
u16 Char_GetNetId(DrawObjFull *o);
void clear_room_flag_slot_three_and_notify(u8 row, u8 bit);
void *Zone_FindDoor(u8 id);

s32 leave_motion2004_family_by_input_and_surface_candidate(DrawObjFull *o) {
    u32 f = FIELD(o, u32, 0xF80);

    if (!(f & 1)) {
        if (FIELD(o, u8, 0xB9B) >= 2) {
            o->act[2] = 0xFF;
            return 1;
        }
        if (FIELD(o, u8, 0x174) == 1) {
            o->act[2] = 0xFF;
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x32;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (!(f & 0x10)) {
        o->act[0] = 1;
        o->act[1] = 0x32;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 test_mode_selected_active_actor_ba4_flag_one_thousand_candidate(void) {
    u8 who;

    if (is_idle() == 1) {
        if (D_00476DD0[0].active != 0 && (D_00476DD0[0].unkBA4 & 0x1000)) {
            return 1;
        }
    } else {
        who = D_0048BF7D[0];
        if (D_00476DD0[who].active != 0 && (D_00476DD0[who].unkBA4 & 0x1000)) {
            return 1;
        }
    }
    return 0;
}

s32 transition_directional_substate_phase_one_for_flag2000(DrawObjFull *o, u8 dir) {
    u32 f;

    if (!(o->unkBA0 & 0x2000)) {
        return 0;
    }
    f = FIELD(o, u32, 0xF80);
    if (f & 8) {
        o->act[0] = 1;
        o->act[1] = D_006DD932[dir][0];
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (f & 4) {
        o->act[0] = 1;
        o->act[1] = D_006DD934[dir][0];
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 Char_TakeMotionChange(DrawObjFull *o);
s32 Char_CheckObstacle(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 Char_CheckTurn(DrawObjFull *o, u8 set);
void request_room_owner_by_session_mode_candidate(s32 id);
s32 Npc_GetLifeState(void *n);
void tick_actor_related_record_retry_sequence_candidate(void *n, void *b);
void publish_zero_actor_transition_payload_candidate(u8 slot);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(void *o, u8 kind);
void resolve_owner_resource_visual_content_delay_then_create_and_follow_joint_f_candidate(u8 *t);
s32 ItemObj_Free(void *o);
s32 func_005436F0(void *p);

void hide_zero_health_actor_without_authority_event_zero_publication_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        o->unk54F = 0xA0;
        o->unkBA0 |= 0x1120;
        FIELD(o, u8, 0xD10) = 1;
        o->unk544 = 0;
        Char_SaveStart(o);
        FIELD(o, s32, 0x4E4) = 0;
        FIELD(o, s32, 0x4E8) = 0;
        FIELD(o, s32, 0x4EC) = 0;
        if (o->type == 0) {
            request_room_owner_by_session_mode_candidate(o->kind);
        }
        break;
    case 1:
        break;
    }
}

void route_actor_command_transition_result_or_retry_related_record_candidate(Npc *o) {
    s32 r = Npc_GetLifeState(o);

    if (r == 0) {
        if (!(o->unkBA0 & 0x80000)) {
            if (o->unkFB7 != 0) {
                o->act[0] = 0;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                o->unkFB8[0] = 0;
            }
            o->unkFB7 = 0;
            o->visible = 1;
        }
        tick_actor_related_record_retry_sequence_candidate(o, (u8 *)o + 0x10A4);
        return;
    }
    if (r == 1) {
        o->unkFCF = 3;
    } else {
        o->unkFCF = 4;
        o->unk544 = 0;
        publish_zero_actor_transition_payload_candidate(o->slot);
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(o, 0);
}

s32 preempt_actor_reduced_control_chain_or_select_secondary74_when_f80_bit2_clear_candidate(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 2)) {
        return 1;
    }
    if (!(FIELD(o, u32, VER(0xF80, 0xF90)) & 2)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 adjust_actor_signed_health_with_mode_clamp_and_zero_result_candidate(DrawObjFull *o, s32 delta, s32 mode) {
    switch ((s8)mode) {
    case 0:
        if (o->unkBA0 & 0x400000) {
            return 0;
        }
        o->unk544 -= (s16)delta;
        if (o->unk544 <= 0) {
            o->unk544 = 0;
            return 1;
        }
        if (o->unk546 < o->unk544) {
            o->unk544 = o->unk546;
        }
        return 0;
    case 1:
        o->unk544 += (s16)delta;
        if (o->unk546 < o->unk544) {
            o->unk544 = o->unk546;
        }
        return 0;
    }
    return 0;
}

void expire_resource_visual_task_when_timer_or_owner_action_gate_fails_candidate(u8 *t) {
    u8 *owner = *(u8 **)(t + 0x28);
    s16 n;

    n = *(s16 *)(t + 0xC) - 1;
    *(s16 *)(t + 0xC) = n;
    if (n < 0) {
        t[8] = 0xFF;
    }
    if (owner[8] != 1 || (owner[9] != 0x3E && owner[9] != 0x3F && owner[9] != 0x38 && owner[9] != 0x40)) {
        t[8] = 0xFF;
    } else {
        resolve_owner_resource_visual_content_delay_then_create_and_follow_joint_f_candidate(t);
    }
    if (t[8] == 0xFF) {
        if (*(void **)(t + 0x2C) != NULL) {
            ItemObj_Free(*(void **)(t + 0x2C));
        }
        func_005436F0(t);
    }
}

extern u8 D_0023BF7C;
s32 actor_primary_transition_disabled_zero_stub_e950(DrawObjFull *o);
s32 transition_directional_substate_phase_one_for_flag2000(DrawObjFull *o, u8 dir);
s32 test_first_room_owner_by_session_mode_candidate(u8 player);
s32 adjust_actor_signed_health_with_mode_clamp_and_zero_result_candidate(DrawObjFull *o, s32 delta, s32 mode);
void refresh_actor_b9b_class_from_flags_and_percentage_candidate(DrawObjFull *o);
u16 func_001ADEF0(s32 n);
void func_006290E0(DrawObjFull *t, s32 act, s32 step);

s32 preempt_actor_control_or_select_secondary74_or7a_by_f80_bit2_candidate(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (!(*(u32 *)((s32)o + VER(0xF80, 0xF90)) & 2)) {   /* match: the first read of the flags is by integer address, so the later read doesn't share its address register */
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 2)) {
        return 1;
    }
    if (FIELD(o, u32, VER(0xF80, 0xF90)) & 2) {
        o->act[0] = 1;
        o->act[1] = 0x7A;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 preempt_actor_control_chain_or_select_secondary74_when_f80_bit1_clear_candidate(DrawObjFull *o) {
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 2)) {
        return 1;
    }
    if (!(FIELD(o, u32, VER(0xF80, 0xF90)) & 1)) {
        if (transition_directional_substate_phase_one_for_flag2000(o, 2)) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s8 gate_actor_health_adjustment_and_refresh_remote_class_candidate(DrawObjFull *o, s32 delta, s32 mode) {
    s8 r;

    switch (o->type) {
    case 0:
        if (o->kind != D_0048BF7D[0]) {
            return 0;
        }
        break;
    case 1:
        if (is_session_submode_1_or_2() == 1 && test_first_room_owner_by_session_mode_candidate(D_0048BF7D[0]) == 0) {
            return 0;
        }
        break;
    }
    r = adjust_actor_signed_health_with_mode_clamp_and_zero_result_candidate(o, delta, mode);
    if (FIELD(o, u16, 0x1E2) != D_003065AC[0]) {
        if (r == 1) {
            o->unkBA0 |= VER(0x18, 0x8);
        }
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
    }
    return r;
}

void hide_c37_actor_and_periodically_request_state_e_under_room_owner_gate_candidate(DrawObjFull *o) {
    s16 n;

    if (FIELD(o, u8, 0xC37) != 0) {
        if (!(o->act[0] == 1 && o->act[1] == 0xD)) {
            o->visible = 0;
            o->unk31[1] = 0xFF;
            if (D_0048BF7D[0] == get_first_room_owner_with_local_room_fallback_candidate(FIELD(o, u16, 0x1E2))) {
                /* match: integer-address access to the counter so the later store doesn't share an address register */
                n = *(s16 *)((s32)o + 0x12) - 1;
                *(s16 *)((s32)o + 0x12) = n;
                if (n < 0) {
                    if ((func_001ADEF0(1) & 1) && FIELD(o, u8, 0xC36) == 0) {
                        func_006290E0(o, 1, 0xE);
                    } else {
                        FIELD(o, s16, 0x12) = 600 / D_0023BF7C;
                    }
                }
            }
        }
    }
}

extern u32 D_006D67A0[];
extern u16 D_0048AFB2[][6];
extern u8 D_004747C2[];
s32 resource_use_flag4_admission_returns_one(ItemSlot *s);
s32 resource_use_flag1_admission_returns_one(ItemSlot *s);
s32 resource_use_flag40_admission_returns_one(ItemSlot *s);
s32 test_type3201_deployment_count_admission_candidate(u8 *rec);
void route_resource_operation_state_message_candidate(u16 a, u8 b, u8 c);
void ItemSlot_UseOne(DrawObjFull *o, s32 slot);

s8 test_owned_resource_use_by_template_flag_priority_candidate(u8 slot) {
    s8 r = 0;
    ItemSlot *s = &D_003967D0[slot];
    u32 fl;

    if (FIELD(s, s8, 0) == 0 || s->unk24 <= 0) {
        return 0;
    }
    if (FIELD(s, u16, 0x28) != 0) {
        fl = ItemSlot_TypeInfo(s)->flags;
        if (fl & 4) {
            r = resource_use_flag4_admission_returns_one(s);
        } else if (fl & 1) {
            r = resource_use_flag1_admission_returns_one(s);
        } else if (fl & 8) {
            r = test_type3201_deployment_count_admission_candidate((u8 *)s);
        } else if (fl & 0x40) {
            r = resource_use_flag40_admission_returns_one(s);
        }
    }
    return r;
}

void set_first_matching_selected_owner_callback_phase_by_category_and_exact_handler_candidate(u8 *o, s32 cat, u8 phase) {
    u8 *rec;
    s32 i;

    if (is_idle() == 1) {
        rec = D_387670 + o[3] * 0xAA0;
    } else {
        rec = D_387670;
    }
    if (o[3] == D_0048BF7D[0]) {
        for (i = 0; i < 10; rec += 0x110, i++) {
            if (rec[0] == 1 && rec[2] == cat && *(u32 *)(rec + 0x1C) == D_006D67A0[cat]) {
                rec[4] = phase;
                break;
            }
        }
    }
}

void collision_proxy_mark_kind_zero_scene_slot_and_actor_transition_flag_candidate(u8 *p) {
    u8 *z = *(u8 **)(p + 0x40);
    DrawObjFull *a = *(DrawObjFull **)(p + 0x34);

    switch (a->type) {
    case 0:
        if (is_locally_controlled_actor_candidate(a)) {
            D_0048AFB2[D_003065AC[0]][0] |= (u16)(1 << *(s32 *)(z + 0x40));
            a->unkBA4 |= 0x20000;
        }
        if (is_idle() == 1) {
            a->unkBA4 |= 0x20000;
        }
        break;
    case 1:
    case 2:
        break;
    }
    D_004747C2[*(s32 *)(z + 0x40) * 0x60] = 1;
}
