#include "common.h"
#include "actorf2.h"
#include "gamedecl.h"

typedef struct {
    u8 val; /* 0x00 */
    u8 pad1[0x5F];
} ByteRow;

typedef struct {
    s16 val; /* 0x00 */
    u8 pad2[0x5E];
} HalfRow;

extern u8 D_0071A05A[];
extern u8 D_0071A075[];
extern u8 D_00386310[];
extern s32 D_00720940[];
extern ActorF2 *D_24AFAC;
extern ActorF2 *D_24B1F4;
extern u8 D_007267C8[];
extern HalfRow D_0071A06E[];
extern ByteRow D_0071A054[];
extern s16 D_00726CF0[];
extern f32 D_2492E0;
extern Vec3 D_00726B98;
extern Vec3 D_00726A48;
extern Vec3 D_00726AA0;
extern Vec3 D_00726B08;
extern SpeedRow D_006F4DC8[];
extern void (*D_007201D0[])(ActorF2 *a);
extern Vec3 D_00726A80;
extern Vec3 D_00726AD0;
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void activate_actor_animation_track_banks(ActorF2 *a);
void func_006590A0(ActorF2 *a, s32 x, s32 y);
f32 read_category_resource_float_at_bba_index(ActorF2 *a);
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out);
s32 is_idle(void);
s8 select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(ActorF2 *a);
u16 func_001ADEF0(s32 n);
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(ActorF2 *a, s32 motion, f32 start);
void func_0069F480(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void request_spatial_actor_sound_in_bank_twelve_candidate(ActorF2 *a, s32 bank, s32 id);
s32 f2_func_00687AD0(ActorF2 *a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(ActorF2 *a);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(ActorF2 *a, Vec3 *off, s16 ang, Vec3 *hit, Vec3 *normal);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 act, s32 step);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(ActorF2 *a, s16 turn, s16 step);
void func_00678E60(ActorF2 *a, s32 motion, s32 mode);
s32 Thing_IsInView(ActorF2 *a, f32 *pos, s32 range);
void or_primary_animation_track_flags_82(ActorF2 *a);
void func_00615DB0(ActorF2 *a, f32 x, f32 *pos, void *table);
void func_00679280(ActorF2 *a, s32 motion, s8 mode, f32 frame);
void attach_contact_descriptor_from_three_banks_to_owner_packet(ActorF2 *a, s32 id, s32 kind);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(ActorF2 *a, u8 first);
void refresh_actor_control_and_store_explicit_substate_candidate(ActorF2 *a, s32 step);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 act, s32 step);
f32 flvecCalcDistance(const f32 *a, const f32 *b);
void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
void func_00340560(Vec3 *out, Vec3 *a, Vec3 *b);
void select_actor_action_one_variant_from_session_mode_zero_candidate(ActorF2 *a);
void emit_type_one_visual_effect_at_variant_model_node_plus_rotated_forward_offset(ActorF2 *a);
s32 test_and_apply_related_actor_interaction_admission_candidate(ActorF2 *a, void *p, u32 range, s32 n, f32 far);
s32 func_0057E600(ActorF2 *a);
void request_spatial_actor_sound_in_bank_twelve_candidate(ActorF2 *a, s32 bank, s32 id);
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(u8 id, u8 *bank, u8 *out, u8 *unused);
void func_00687650(ActorF2 *a, u8 node, void *rec);
/* match: no prototype, the callers pass two or three of its arguments. */
s32 conditionally_encode_actor_action_and_flush_changed_record_candidate();

/* When the actor's byte at 5 is 0, its byte at 4 is not 1 and an item pickup is in reach, enters state 1 step 7, 8 or 9 by the distance to it (over 200, over 50, or closer) and returns 1; otherwise returns 0. */
s32 func_0065A590(ActorF2 *a) {
    f32 dist;

    if (a->unk5 != 0) {
        return 0;
    }
    if (a->unk4 == 1) {
        return 0;
    }
    if (ItemObj_FindNearestPickup(a->pos, a->unkC60) != 0) {
        dist = flvecCalcDistance(a->pos, a->unkC60);
        if (dist > 200.0f) {
            func_006590A0(a, 1, 7);
        } else if (dist > 50.0f) {
            func_006590A0(a, 1, 8);
        } else {
            func_006590A0(a, 1, 9);
        }
        return 1;
    }
    return 0;
}

/* Action handler: on its first step it marks the actor, sizes it from the category resource and sets its collision mask and its value from D_00720940; every call it runs the handler of the table at D_007201D0 that its second state byte selects. */
void func_00658000(ActorF2 *a) {
    f32 size;

    a->unk32 = 0xFF;
    a->unkBBD = 1;
    a->unkCB0 |= 0x301;
    if (a->act[2] == 0) {
        a->unk54F = 1;
        a->unk520 = -1;
        a->unkCE7 = 0xFF;
        size = read_category_resource_float_at_bba_index(a);
        a->unkB4 = a->unkB8 = a->unkBC = size;
        if (is_idle() == 1 && a->unk5 != 2) {
            a->unk199 = select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(a);
        }
        if (a->unk5 == 0) {
            a->unk1A8 = D_00720940[a->unk5];
        }
    }
    D_007201D0[a->act[1]](a);
}

/* Picks the actor's next state: 2 when the interaction test admits it, otherwise state 1 with step 4 when it faces too far off its heading, 3 when the distance at 0xBEC is under the limit at 0xBD4, 6 one time in three and 4 the rest. */
void func_00658CF0(ActorF2 *a, void *p) {
    if (test_and_apply_related_actor_interaction_admission_candidate(a, p, 0x8000, 0x11, a->unkBD4) != 0) {
        a->act[0] = 2;
        a->act[1] = 0;
        return;
    }
    if (a->unkBF4 < -0x4000 || a->unkBF4 > 0x4000) {
        a->act[0] = 1;
        a->act[1] = 4;
    } else if (a->unkBEC < a->unkBD4) {
        a->act[0] = 1;
        a->act[1] = 3;
    } else if (func_001ADEF0(1) % 3 == 0) {
        a->act[0] = 1;
        a->act[1] = 6;
    } else {
        a->act[0] = 1;
        a->act[1] = 4;
    }
}

/* When the caller's byte at 5 is 2, finds the first live kind 0x12 actor in state 1 at 0xBD2 and 4 at 0xC48 whose player slot is unreserved, and moves it to state 5 (told to the network) and into state 5 step 4. */
void func_0065AA20(ActorF2 *a) {
    ActorF2 *n;
    u8 slot;

    n = D_24AFAC;
    if (a->unk5 != 2) {
        return;
    }
    for (; n != NULL; n = n->next) {
        if (n->active != 0 && n->kind == 0x12 && n->unkBD2 == 1 && n->unkC48 == 4 && D_00386310[n->unkBB0] == 0xFF) {
            n->unkC48 = 5;
            slot = n->unkBB0;
            D_0071A05A[slot * 0x60] = 5;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(n, 0x32, slot, 5);
            func_006590A0(n, 5, 4);
            return;
        }
    }
}

/* Action handler: follows its target with func_00615DB0 while turning toward the heading at 0x9A, and moves to the next step with motion 0x32 once the turn is done; routes the actor's authority when the target is gone or no longer has flag 0x800. */
void func_00678580(ActorF2 *a) {
    ActorF2 *target;

    target = a->target;
    tick_actor_animation_tracks_candidate(a, 1.0f);
    if (target == NULL) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        return;
    }
    if (!(target->unkBB8 & 0x800)) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        return;
    }
    func_00615DB0(a, 10.0f, a->unkC60, D_007267C8);
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk9A - a->rot[1], 0x400) != 0) {
        a->act[2]++;
        func_00678E60(a, 0x32, 0);
    }
}

/* Action handler: unless its animation ended and f2_func_00687AD0 took over, probes the point (0, 110, 150) from the actor's heading; when the probe hits it follows the target with func_00615DB0, otherwise it starts motion 0x34 on the next step. */
void func_006775C0(ActorF2 *a) {
    Vec3 hit;
    Vec3 normal;
    Vec3 off;

    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) != 2 || f2_func_00687AD0(a) == 0) {
        off.x = 0.0f;
        off.y = 110.0f;
        off.z = 150.0f;
        if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(a, &off, a->rot[1], &hit, &normal) != 1) {
            a->act[2]++;
            a->unk115 |= 1;
            func_00678E60(a, 0x34, 0);
            activate_actor_animation_track_banks(a);
            return;
        }
        func_00615DB0(a, 40.0f, a->unkC60, D_007267C8);
    }
}

/* Action handler: waits for the animation to end, then starts motion 0x33; when the actor's target is gone or no longer has flag 0x800 it routes the actor's authority, otherwise it calls func_00615DB0 with the vector at 0xC60. */
void func_00678650(ActorF2 *a) {
    ActorF2 *target;

    target = a->target;
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        a->act[2]++;
        a->unk115 &= 1;
        func_00678E60(a, 0x33, 0);
        activate_actor_animation_track_banks(a);
    }
    if (target == NULL) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        return;
    }
    if (!(target->unkBB8 & 0x800)) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        return;
    }
    func_00615DB0(a, 10.0f, a->unkC60, D_007267C8);
}

/* Action handler: once its target reaches state 0xB0 it starts motion 0x1D, works out the speed that carries it to a point offset from the target and marks the target 0x62; until then it counts a timer down and picks the next action when it runs out. */
void func_00679520(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;

    target = a->target;
    a->unkC9E = 1;
    if (target->unk54B == 0xB0) {
        a->act[2]++;
        func_00678E60(a, 0x1D, 0);
        off = D_00726A48;
        flvecRotY(&off.x, D_2492E0 * (f32)(s32)(u16)a->rot[1] / 65536.0f);
        func_003404F0(&off, (Vec3 *)target->pos, &off);
        func_00340560((Vec3 *)((ActorAltF2 *)a)->unkCC, &off, (Vec3 *)a->pos);
        a->unkC = 5;
        target->unkB36 = 0x62;
        a->unkD05 = 0;
        return;
    }
    if (--a->unk10 <= 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(a);
        a->unkCB0 &= ~0x2000;
    }
}

/* Action handler: while its timer runs it slides along the horizontal speed at 0xCC and 0xD4, goes to step 6 with motion 0x20 when the flag at 0xB36 is 6, and otherwise starts motion 0x1F once its animation ends. */
void func_00679640(ActorF2 *a) {
    s16 left;

    left = a->unkC;
    if (left > 0) {
        a->unkC = left - 1;
        a->pos[0] += ((ActorAltF2 *)a)->unkCC[0] / 5.0f;
        a->pos[2] += ((ActorAltF2 *)a)->unkCC[2] / 5.0f;
    }
    a->unkC9E = 1;
    if (a->unkB36 == 6) {
        a->act[2] = 6;
        func_00678E60(a, 0x20, 0);
        return;
    }
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        a->act[2]++;
        a->unkE = 4;
        a->unk10 = 0;
        func_00678E60(a, 0x1F, 0);
        activate_actor_animation_track_banks(a);
    }
}

/* Action handler: when its animation ends it enters state 4 step 1 if the flag at 0xB36 is 5, otherwise picks the next action; before that, once the animation reaches the frame at 0x10 it takes 500 off its health (at least 1 is left) and emits a visual effect. */
void func_00679B60(ActorF2 *a) {
    a->unk546 &= 0xFFDF;
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        if (a->unkB36 == 5) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 1);
            return;
        }
        select_actor_action_one_variant_from_session_mode_zero_candidate(a);
        a->unkCB0 &= ~0x2000;
        return;
    }
    if (a->unk10 != 0 && !(a->unk1E4 < (f32)a->unk10)) {
        a->unk10 = 0;
        a->unk540 -= 0x1F4;
        if (a->unk540 <= 0) {
            a->unk540 = 1;
        }
        emit_type_one_visual_effect_at_variant_model_node_plus_rotated_forward_offset(a);
    }
}

/* Action handler: moves the actor by an offset turned to its heading while its animation plays, and when the animation ends refreshes its control, marks its player row and enters state 4 step 8. */
void func_0067BBD0(ActorF2 *a) {
    Vec3 off;
    u8 row;

    a->unkC9E = 0;
    a->unk32 = 0xFF;
    off = D_00726B98;
    flvecRotY(&off.x, D_2492E0 * (f32)(s32)(u16)a->rot[1] / 65536.0f);
    a->pos[0] += off.x;
    a->pos[2] += off.z;
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        refresh_actor_control_and_store_explicit_substate_candidate(a, 8);
        row = a->unkBB0;
        D_0071A075[row * 0x60] = 1;
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 8);
        a->unkCB0 &= ~0x2000;
    }
}

/* When the actor can see the player's position within 0x71C, enters state 1 step 2 with motion 3 (starting 16 frames in for motion 0x6E) and returns 1; otherwise returns 0. */
s32 func_0069E920(ActorF2 *a) {
    if (Thing_IsInView(a, D_24B1F4->pos, 0x71C)) {
        a->act[0] = 1;
        a->act[1] = 2;
        a->act[2] = 0xFF;
        a->act[3] = 0;
        or_primary_animation_track_flags_82(a);
        if (a->unk1F2 == 0x6E) {
            func_0069F480(a, 3, 0, 16.0f, 10.0f);
        } else {
            func_0069F480(a, 3, 0, 0.0f, 10.0f);
        }
        return 1;
    }
    return 0;
}

/* Action handler: once its target reaches state 0xB0 it starts motion 0x24, places itself at an offset from the target turned to its own heading and marks the target 0x62; until then it counts a timer down and enters state 1 step 0x19 when it runs out. */
void func_0067A7E0(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;

    target = a->target;
    off = D_00726B08;
    if (target->unk54B == 0xB0) {
        a->act[2]++;
        func_00678E60(a, 0x24, 0);
        flvecRotY(&off.x, D_2492E0 * (f32)(s32)(u16)a->rot[1] / 65536.0f);
        a->pos[0] = target->pos[0] + off.x;
        a->pos[2] = target->pos[2] + off.z;
        target->unkB36 = 0x62;
        a->unkD05 = 0;
        return;
    }
    if (--a->unk10 <= 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 0x19);
        a->unkCB0 &= ~0x2000;
    }
}

/* Action handler: once its target reaches state 0xB0 it starts motion 0x1D, works out the speed that carries it to a point offset from the target and marks the target 0x62; until then it counts a timer down and picks the next action when it runs out. */
void func_00679E00(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;

    target = a->target;
    a->unkC9E = 1;
    if (target->unk54B == 0xB0) {
        a->act[2]++;
        func_00678E60(a, 0x1D, 0);
        off = D_00726AA0;
        flvecRotY(&off.x, D_2492E0 * (f32)(s32)(u16)a->rot[1] / 65536.0f);
        func_003404F0(&off, (Vec3 *)target->pos, &off);
        func_00340560((Vec3 *)((ActorAltF2 *)a)->unkCC, &off, (Vec3 *)a->pos);
        a->unkC = 5;
        target->unkB36 = 0x62;
        a->unkD05 = 0;
        return;
    }
    if (--a->unk10 <= 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(a);
        a->unkCB0 &= ~0x2000;
    }
}

/* Action handler: while its timer runs it slides along the horizontal speed at 0xCC and 0xD4, goes to step 6 with motion 0x20 when the flag at 0xB36 is 6, and otherwise starts motion 0x1F once its animation ends. */
void func_00679F20(ActorF2 *a) {
    s16 left;

    left = a->unkC;
    if (left > 0) {
        a->unkC = left - 1;
        a->pos[0] += ((ActorAltF2 *)a)->unkCC[0] / 5.0f;
        a->pos[2] += ((ActorAltF2 *)a)->unkCC[2] / 5.0f;
    }
    a->unkC9E = 1;
    if (a->unkB36 == 6) {
        a->act[2] = 6;
        func_00678E60(a, 0x20, 0);
        return;
    }
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        a->act[2]++;
        a->unkE = 4;
        a->unk10 = 0;
        func_00678E60(a, 0x1F, 0);
        activate_actor_animation_track_banks(a);
    }
}

/* Action handler: while the flag at 0xB36 is 1 it waits for func_0057E600, then plays a sound and enters state 2 step 0 or 1 by the flag at 0xB37; otherwise it enters state 1 step 6 when its animation ends, or turns toward the heading at 0x10 and takes the next step once it faces it. */
void func_0067AF20(ActorF2 *a) {
    if (a->unkB36 == 1) {
        if (func_0057E600(a) != 0) {
            request_spatial_actor_sound_in_bank_twelve_candidate(a, 0xE, 0);
            a->unkC9E = 1;
            a->unkCB0 |= 0x2000;
            if (a->unkB37 == 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 2, 0);
            } else {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 2, 1);
            }
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        return;
    }
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 6);
        return;
    }
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk10 - a->rot[1], 0x800) != 0) {
        a->act[2]++;
    }
}

/* Action handler: while the flag at 0xB36 is 1 it waits for func_0057E600, then plays a sound and enters state 2 step 0 or 1 by the flag at 0xB37; otherwise it plays its animation and picks the next action when it ends. */
void func_0067B030(ActorF2 *a) {
    if (a->unkB36 == 1) {
        if (func_0057E600(a) != 0) {
            request_spatial_actor_sound_in_bank_twelve_candidate(a, 0xE, 0);
            a->unkC9E = 1;
            a->unkCB0 |= 0x2000;
            if (a->unkB37 == 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 2, 0);
            } else {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 2, 1);
            }
        }
        tick_actor_animation_tracks_candidate(a, D_006F4DC8[((ActorAltF2 *)a)->unkBB9].speed);
        return;
    }
    if ((s8)tick_actor_animation_tracks_candidate(a, D_006F4DC8[((ActorAltF2 *)a)->unkBB9].speed) > 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(a);
    }
}

/* Action handler: waits out its timer, then looks up the linked interaction endpoint for its proxy id; with none it enters state 7 step 2, with a zero bank it routes the actor's authority, otherwise it calls func_00687650. */
void func_00683670(ActorF2 *a) {
    u8 bank;
    u8 node;
    u8 unused;

    a->unk546 = 0xF;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    tick_actor_animation_tracks_candidate(a, 1.0f);
    if (--a->unkE <= 0) {
        if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(a->unkAD0 + 0x10, &bank, &node, &unused) == 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 7, 2);
            return;
        }
        if (bank == 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
            return;
        }
        func_00687650(a, node, (void *)(u8)(a->unkAD0 + 0x10));
    }
}

/* Action handler step: moves to the next step with a timer taken from the player row's value, starts func_00679280 with 0x1B, attaches contact descriptor 0x93 and picks the scene program for the row's descriptor byte. */
void func_00684150(ActorF2 *a) {
    a->act[2]++;
    a->unk54F = 1;
    a->unkD92 = 1;
    a->unkE = D_00726CF0[D_0071A06E[a->unkBB0].val];
    func_00679280(a, 0x1B, 0, 22.0f);
    a->unk115 &= 0xFE;
    attach_contact_descriptor_from_three_banks_to_owner_packet(a, 0x93, 1);
    choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(a, D_0071A054[a->unkBB0].val);
}

/* Action handler: when its animation ends it enters state 4 step 1 if the flag at 0xB36 is 5, otherwise picks the next action; before that, once the animation reaches the frame at 0x10 it takes 500 off its health (at least 1 is left) and emits a visual effect. */
void func_0067A440(ActorF2 *a) {
    a->unk546 &= 0xFFDF;
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        if (a->unkB36 == 5) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 1);
            return;
        }
        select_actor_action_one_variant_from_session_mode_zero_candidate(a);
        a->unkCB0 &= ~0x2000;
        return;
    }
    if (a->unk10 != 0 && !(a->unk1E4 < (f32)a->unk10)) {
        a->unk10 = 0;
        a->unk540 -= 0x1F4;
        if (a->unk540 <= 0) {
            a->unk540 = 1;
        }
        emit_type_one_visual_effect_at_variant_model_node_plus_rotated_forward_offset(a);
    }
}

/* Action handler: keeps the actor at an offset from its target turned to its own heading and reacts to the target's flag at 0xB36: 5 enters state 3 step 5 with timers, 4 and 6 start motion 0x2B or 0x2E, otherwise it plays its animation, counts a timer down by the animation end and alternates motions 0x29 and 0x2A until it enters step 7 with motion 0x2D. */
void func_00679990(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;
    s16 left;

    target = a->target;
    off = D_00726A80;
    flvecRotY(&off.x, D_2492E0 * (f32)(s32)(u16)a->rot[1] / 65536.0f);
    a->pos[0] = target->pos[0] + off.x;
    a->pos[2] = target->pos[2] + off.z;
    if (a->unkB36 == 5) {
        a->act[0] = 3;
        a->act[1] = 5;
        a->act[2] = 0;
        a->act[3] = 0;
        a->unk10 = 0x64;
        a->unkE = 1;
    } else if (a->unkB36 == 4) {
        a->act[2] = 6;
        func_00678E60(a, 0x2B, 0);
        return;
    } else if (a->unkB36 == 6) {
        a->act[2] = 6;
        func_00678E60(a, 0x2E, 0);
    } else if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 2) {
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            a->act[2] = 7;
            target->unkB36 = 2;
            func_00678E60(a, 0x2D, 0);
            return;
        }
        if (a->unkE & 1) {
            func_00678E60(a, 0x29, 0);
        } else {
            func_00678E60(a, 0x2A, 0);
        }
        activate_actor_animation_track_banks(a);
    }
}

/* Action handler: step 0 starts motion 0x12 and marks the actor's player row; step 1 starts motion 0x14 when the animation ends; step 2 plays the animation; step 5 goes back to step 2 with motion 0x14. */
void func_006AF070(ActorF2 *a) {
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x301;
    a->unk546 |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk540 = 0;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(a, 0x12, 0.0f);
        D_0071A075[a->unkBB0 * 0x60] = 1;
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(a, 0x14, 0.0f);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 5:
        a->act[2] = 2;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(a, 0x14, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Action handler: step 0 starts motion 0x13 and marks the actor's player row; step 1 starts motion 0x15 when the animation ends; step 2 plays the animation; step 5 goes back to step 2 with motion 0x15. */
void func_006AEDB0(ActorF2 *a) {
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x301;
    a->unk546 |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk540 = 0;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(a, 0x13, 0.0f);
        D_0071A075[a->unkBB0 * 0x60] = 1;
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(a, 0x15, 0.0f);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 5:
        a->act[2] = 2;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(a, 0x15, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Action handler: keeps the actor at an offset from its target turned to its own heading and reacts to the target's flag at 0xB36: 5 enters state 3 step 5 with timers, 4 and 6 start motion 0x2B or 0x2E, otherwise it plays its animation, counts a timer down by the animation end and alternates motions 0x29 and 0x2A until it enters step 7 with motion 0x2D. */
void func_0067A270(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;
    s16 left;

    target = a->target;
    off = D_00726AD0;
    flvecRotY(&off.x, D_2492E0 * (f32)(s32)(u16)a->rot[1] / 65536.0f);
    a->pos[0] = target->pos[0] + off.x;
    a->pos[2] = target->pos[2] + off.z;
    if (a->unkB36 == 5) {
        a->act[0] = 3;
        a->act[1] = 5;
        a->act[2] = 0;
        a->act[3] = 0;
        a->unk10 = 0x64;
        a->unkE = 1;
    } else if (a->unkB36 == 4) {
        a->act[2] = 6;
        func_00678E60(a, 0x2B, 0);
        return;
    } else if (a->unkB36 == 6) {
        a->act[2] = 6;
        func_00678E60(a, 0x2E, 0);
    } else if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 2) {
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            a->act[2] = 7;
            target->unkB36 = 2;
            func_00678E60(a, 0x2D, 0);
            return;
        }
        if (a->unkE & 1) {
            func_00678E60(a, 0x29, 0);
        } else {
            func_00678E60(a, 0x2A, 0);
        }
        activate_actor_animation_track_banks(a);
    }
}
