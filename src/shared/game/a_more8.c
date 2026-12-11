/* GAME.BIN: category nine (room set-piece) actor states and their services: the idle and sequence states of the scripted creature set. */

#include "common.h"
#include "thing.h"

extern u8 D_0023BE68;
extern u8 D_0023BF7C;
extern s16 D_0023A8D8[4];
extern u8 D_006D74B0[];
extern u8 D_006D74C0[];
extern u8 D_006D74C1[];
extern u8 D_006D74C3[];
extern u8 D_006D7500[];
extern u8 D_006D7501[];
extern u8 D_006D7503[];
s32 force_category_nine_idle_state_when_room_authority_is_denied(Thing *t);
u16 func_001ADEF0(s32 n);

/* Picks the actor's next idle state at random from a table, with a random wait, unless its room authority is
   denied. */
void func_005A32B0(Thing *t) {
    if (force_category_nine_idle_state_when_room_authority_is_denied(t) == 0) {
        D_0023BE68 = (u16)func_001ADEF0(1) & 0xF;
        t->act[0] = 1;
        t->act[1] = D_006D74B0[D_0023BE68];
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->unkE = D_0023A8D8[(u16)func_001ADEF0(1) & 3];
        t->unkE /= D_0023BF7C;
        if (t->act[1] == 1) {
            FIELD(t, u8, 0xCE7) = (u16)func_001ADEF0(1) % 2;
        }
    }
}

/* Picks the actor's next action at random from a table, with a random wait, unless its room authority is denied. */
void func_005A3390(Thing *t) {
    if (force_category_nine_idle_state_when_room_authority_is_denied(t) == 0) {
        D_0023BE68 = (u16)func_001ADEF0(1) & 0xF;
        t->act[0] = D_006D74C0[D_0023BE68 * 4];
        t->act[1] = D_006D74C1[D_0023BE68 * 4];
        t->act[2] = 0xFF;
        t->act[3] = 0;
        FIELD(t, u8, 0xCE6) = D_006D74C3[D_0023BE68 * 4];
        t->unkE = D_0023A8D8[(u16)func_001ADEF0(1) & 3];
        t->unkE /= D_0023BF7C;
    }
}

/* Picks the actor's next action at random from a second table, with a random wait, unless its room authority is
   denied. */
void func_005A3470(Thing *t) {
    if (force_category_nine_idle_state_when_room_authority_is_denied(t) == 0) {
        D_0023BE68 = (u16)func_001ADEF0(1) & 0xF;
        t->act[0] = D_006D7500[D_0023BE68 * 4];
        t->act[1] = D_006D7501[D_0023BE68 * 4];
        t->act[2] = 0xFF;
        t->act[3] = 0;
        FIELD(t, u8, 0xCE6) = D_006D7503[D_0023BE68 * 4];
        t->unkE = D_0023A8D8[(u16)func_001ADEF0(1) & 3];
        t->unkE /= D_0023BF7C;
    }
}

extern s16 D_006D6434[];
extern u8 D_006D74A0[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_005A3160(Thing *t, s32 motion, s32 unused, f32 start, f32 blend);
void func_005A3200(Thing *t);
s32 tick_animation_and_report_timer_expiry(Thing *t);

/* Plays the idle motion, counts down the actor's wait and moves it on when the wait ends. */
void service_category_nine_idle_motion(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x3D;
    case 0:
        t->act[2] = 1;
        if (D_006D6434[0] != FIELD(t, u16, 0x1F2)) {
            func_005A3160(t, 0, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        n = t->unkE - 1;
        t->unkE = n;
        if (n <= 0) {
            func_005A3200(t);
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Plays a chain of motions from a table row, one after the other, then moves the actor on. */
void service_category_nine_ce7_selected(Thing *t) {
    s32 m;
    u8 *row;

    switch (t->act[2]) {
    case 0xFF:
        t->unkE = 90 / D_0023BF7C;
        t->unkC36 = 0x3D;
        func_005A3160(t, D_006D74A0[FIELD(t, u8, 0xCE7) * 4], 0, 0.0f, 10.0f);
        t->act[2] = 1;
        break;
    default:
        if (tick_animation_and_report_timer_expiry(t)) {
            row = D_006D74A0 + FIELD(t, u8, 0xCE7) * 4;
            m = row[t->act[2]];
            t->act[2]++;
            if (m == 0xFF) {
                func_005A3200(t);
            } else {
                func_005A3160(t, m, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}

void func_005524F0(Thing *t, f32 *m, f32 *pos, s16 *rot, s32 a, s32 b);

/* Starts motion 5, then at frame 70 spawns an effect from the actor's model and moves on when the animation ends. */
void func_005A27C0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        t->unkC36 = 0x41;
    case 0:
        t->act[2]++;
        func_005A3160(t, 5, 0, 0.0f, 10.0f);
        return;
    case 1:
        if (!(t->layers[0].unk0 < 70.0f)) {
            t->act[2]++;
            func_005524F0(t, (f32 *)((u8 *)t + 0x50), (f32 *)(*(u8 **)((u8 *)t->model + 0x830) + 0x30), (s16 *)((u8 *)t + 0x90), 10, 0);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_005A3200(t);
            return;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

extern s16 D_006D644C[];
extern void *D_0023BE64;
s32 Thing_PickTarget(Thing *t, s32 range);
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);
void func_005A3470(Thing *t);
s32 periodically_recompute_target_heading_and_return_limited_turn_step_candidate(Thing *t, void *pos, s32 a, u16 view, s8 frames);

/* Turns the actor toward its target while its chase animation plays, and moves it on when the target is close. */
void func_005A2900(Thing *t) {
    s32 r;

    Thing_PickTarget(t, 0xFA);
    if (((s16 *)((u8 *)t + 0xBF8))[FIELD(t, u8, 0xC26)] < 0xFA) {
        func_005A3200(t);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x40;
    case 0:
        t->act[2] = 1;
        if (D_006D644C[0] != FIELD(t, u16, 0x1F2)) {
            func_005A3160(t, 4, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (gate_related_actor_admission_by_room_owner_authority_candidate(t, D_0023BE64, 0x2AA8, 0, 200.0f)) {
            func_005A3470(t);
            return;
        }
        break;
    }
    if (FIELD(t, u8, 0xC83) != 0) {
        r = periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, (u8 *)t + 0xC44, FIELD(t, s16, 0xBDC), 0xE38, 0);
        t->rot[1] = t->rot[1] + r;
    } else {
        r = periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, (u8 *)t + 0xC44, FIELD(t, s16, 0xBDA), 0x6AA4, FIELD(t, s8, 0xC84));
        t->rot[1] = t->rot[1] + r;
    }
}

void func_005B4600(Thing *t, s32 motion, f32 start);
void activate_actor_animation_track_banks(Thing *t);
void set_variant_e_action_and_initialize_transition_candidate(Thing *t, s32 act, s32 step);
void choose_variant_e_state7_or_rotate_followup_candidate(Thing *t);
void rotate_variant_e_followup_state_using_category_cycle_candidate(Thing *t);
s16 func_00603480(void);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);

/* Starts motion 7 and, at frame 20, moves the actor to action 1, substate 8. */
void variant_e_motion7_frame20_pause(Thing *t) {
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B4600(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].unk0 < 20.0f)) {
            t->unkC82 = 0;
            set_variant_e_action_and_initialize_transition_candidate(t, 1, 8);
        }
        break;
    }
}

void apply_root_translation(Thing *t);

/* Slides the actor up to a height limit while its rotation eases back, then moves to action 5, substate 3. */
void func_005B1600(Thing *t);
#ifdef NON_MATCHING   /* 1 word: c.eq.s compares the zero and the sum in the other operand order (c.eq.s f0,f1 instead of f1,f0); everything else is identical */
void func_005B1600(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA5 = 1;
        t->unkCC = 0.0f;
        t->unkD4 = 0.0f;
        t->unkD0 = 2.5f;
        break;
    case 1:
        t->unkC82 = 1;
        if (!(t->pos[1] < (f32)0x5DC + t->pushB.unk6)) {
            t->act[0] = 5;
            t->act[1] = 3;
            t->act[2] = 0;
            t->act[3] = 0;
            return;
        }
        apply_root_translation(t);
        if ((f32)0x6A4 + t->pushB.unk6 != 0.0f) {
            t->pos[1] += t->unkD0;
            n = t->rot[0] - 0x400;
            t->rot[0] = n;
            if (n < -0xFFF) {
                t->rot[0] = -0x1000;
            }
        } else {
            n = t->rot[0] + 0x400;
            t->rot[0] = n;
            if (n >= 0) {
                t->rot[0] = 0;
            }
        }
        n = t->rot[2];
        if (n > 0) {
            n -= 0x400;
            t->rot[2] = n;
            if (n <= 0) {
                t->rot[2] = 0;
            }
        } else {
            n += 0x400;
            t->rot[2] = n;
            if (n >= 0) {
                t->rot[2] = 0;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
#endif

void variant_e_motion1_boundary(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B4600(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->unk12 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            rotate_variant_e_followup_state_using_category_cycle_candidate(t);
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, 0xC86));
        }
        break;
    case 2:
        if (t->unk12 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(t);
        } else {
            n = FIELD(t, s16, 0xC) - 1;
            FIELD(t, s16, 0xC) = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    choose_variant_e_state7_or_rotate_followup_candidate(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

void variant_e_motion2_boundary(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B4600(t, 2, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->unk12 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            rotate_variant_e_followup_state_using_category_cycle_candidate(t);
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, 0xC86));
        }
        break;
    case 2:
        if (t->unk12 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(t);
        } else {
            n = FIELD(t, s16, 0xC) - 1;
            FIELD(t, s16, 0xC) = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    choose_variant_e_state7_or_rotate_followup_candidate(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

void variant_e_idle_motion0(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603480();
        func_005B4600(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->unk12 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = t->unkE - 1;
            t->unkE = n;
            if (n < 0) {
                rotate_variant_e_followup_state_using_category_cycle_candidate(t);
            }
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, 0xC86));
        }
        break;
    case 2:
        if (t->unk12 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(t);
        } else {
            n = FIELD(t, s16, 0xC) - 1;
            FIELD(t, s16, 0xC) = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    choose_variant_e_state7_or_rotate_followup_candidate(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

void variant_e_motion6(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603480();
        func_005B4600(t, 6, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->unk12 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = t->unkE - 1;
            t->unkE = n;
            if (n < 0) {
                rotate_variant_e_followup_state_using_category_cycle_candidate(t);
            }
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, 0xC86));
        }
        break;
    case 2:
        if (t->unk12 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(t);
        } else {
            n = FIELD(t, s16, 0xC) - 1;
            FIELD(t, s16, 0xC) = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    choose_variant_e_state7_or_rotate_followup_candidate(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}


extern u8 D_0071A05A[];
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void set_variant_f_action_state_and_initialize_counters_candidate(Thing *t, s32 act, s32 step);

/* Keeps the actor hidden until its target is close, then sends it to action 5, substate 7. */
void variant_f_hidden_wait(Thing *t) {
    t->unk54A |= 1;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        break;
    case 1:
        if (FIELD(t, s32, 0x24) != 0 && FIELD(t, f32, 0xBD4) < 200.0f) {
            FIELD(t, u8, 0xC2B) = 8;
            D_0071A05A[t->set * 0x60] = 8;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            set_variant_f_action_state_and_initialize_counters_candidate(t, 5, 7);
        }
        break;
    }
}

extern u8 D_386310[];
void func_006050D0(Thing *t);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion, f32 start);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 a, s32 b);

void tick_actor_61c3e0_primary_four_motion2c(Thing *t) {
    s16 n;

    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x2C, 0.0f);
        activate_actor_animation_track_banks(t);
        func_006050D0(t);
        if (t->unkE < 0 || t->hp <= 0) {
            refresh_actor_control_and_snapshot_current_substate_candidate(t);
            t->act[2] = 2;
            t->hp = 0;
        }
        break;
    case 1:
        n = t->unkE - 1;
        t->unkE = n;
        if (n < 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 1);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (D_386310[t->set] == 0xFF) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 1);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x2C, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

void tick_actor_61c3e0_primary_four_motion30(Thing *t) {
    s16 n;

    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x30, 0.0f);
        activate_actor_animation_track_banks(t);
        func_006050D0(t);
        if (t->unkE < 0 || t->hp <= 0) {
            refresh_actor_control_and_snapshot_current_substate_candidate(t);
            t->act[2] = 2;
            t->hp = 0;
        }
        break;
    case 1:
        n = t->unkE - 1;
        t->unkE = n;
        if (n < 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 5);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (D_386310[t->set] == 0xFF) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 5);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x30, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}
