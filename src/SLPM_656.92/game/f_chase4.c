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

typedef struct {
    s32 val; /* 0x00 */
    u8 pad4[0x5C];
} WordRow;

extern u8 D_0071A075[];
extern u8 D_0048BF7D[];
extern u8 D_24B1D0;
extern s32 D_00720940[];
extern HalfRow D_0071A06E[];
extern ByteRow D_0071A054[];
extern s16 D_00726CF0[];
extern f32 D_2492E0;
extern s16 D_24B200;
extern SpeedRow D_006F4DC4[];
extern void (*D_00720170[])(ActorF2 *a);
extern void (*D_007201B0[])(ActorF2 *a);
extern void (*D_00720190[])(ActorF2 *a);
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern s8 D_006E5230[];
extern WordRow D_0071A040[];
extern WordRow D_0071A048[];
extern Vec3 D_006E5568;
extern s16 D_0073C524[];
extern u8 D_0073C928[];
extern s16 D_00726D80[];
extern f32 D_249280;
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void func_00659EA0(ActorF2 *a, s32 motion, f32 start);
void func_0065A670(ActorF2 *a, s32 x);
void activate_actor_animation_track_banks(ActorF2 *a);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(ActorF2 *a, s32 flag);
void func_006590A0(ActorF2 *a, s32 x, s32 y);
f32 read_category_resource_float_at_bba_index(ActorF2 *a);
s32 get_first_room_owner(u16 room);
s32 is_idle(void);
s8 select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(ActorF2 *a);
void func_0069F480(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
s32 f2_func_00687AD0(ActorF2 *a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(ActorF2 *a);
void func_006782F0(ActorF2 *a);
void publish_actor_category_dependent_c36_event_selector_candidate(ActorF2 *a, s32 n);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 act, s32 step);
void func_00678E60(ActorF2 *a, s32 motion, s32 mode);
void or_primary_animation_track_flags_82(ActorF2 *a);
void func_00679280(ActorF2 *a, s32 motion, s8 mode, f32 frame);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 act, s32 step);
s32 test_and_apply_related_actor_interaction_admission_candidate(ActorF2 *a, void *p, u32 range, s32 n, f32 far);
s32 func_00615C30(f32 *a, f32 *b, f32 dist);
s32 f2_func_00687AD0(ActorF2 *a);
void turn_actor_toward_world_position_with_bounded_step_candidate(ActorF2 *a, f32 *pos, s16 step);
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(ActorF2 *a, s32 n);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate();
void func_00679370(ActorF2 *a, s32 motion, s32 mode);
void reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(ActorF2 *a);
s8 func_0065AC00(ActorF2 *a);
s32 dispatch_interaction_update_mode_zero_through_five_adapter_candidate(s32 mode, s32 id, ActorF2 *a);
void create_three_model_works(ActorF2 *a, s32 n);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(ActorF2 *a);
void func_0057CC60(ActorF2 *a, s16 motion, f32 start, f32 blend);
s32 f2_func_00688010(ActorF2 *a);
void func_00687210(ActorF2 *a, s32 x, s32 y);
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(ActorF2 *a, s16 motion, s32 blend, f32 start);
s32 Thing_Notices(ActorF2 *a, ActorF2 *other, u32 range, s32 n, f32 far);
s32 func_00687720(ActorF2 *a);

static inline s32 IdS32(s32 v) {
    return v;
}

/* Action handler: on its first step it shows the actor, sizes it from the category resource and sets its collision mask and its value from D_00720940; every call it runs the handler of the table at D_00720170 that its second state byte selects. */
void func_00656420(ActorF2 *a) {
    f32 size;

    if (a->act[2] == 0) {
        a->visible = 1;
        a->unk54F = 1;
        a->unkCE7 = 0xFF;
        if (a->unk5 != 2) {
            if (((ActorAltF2 *)a)->unkBBB >= a->unkBC4 + 1) {
                func_0065A670(a, 1);
            } else {
                func_0065A670(a, 0);
            }
            size = read_category_resource_float_at_bba_index(a);
            a->unkB4 = a->unkB8 = a->unkBC = size;
        }
        if (is_idle() == 1 && a->unk5 != 2) {
            a->unk199 = select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(a);
        }
        if (a->unk5 == 0) {
            a->unk1A8 = D_00720940[a->unk5];
        }
    }
    D_00720170[a->act[1]](a);
}

/* Action handler: marks the actor when its health is gone and its player row 0x10; on its first step it shows the actor, sizes it from the category resource and sets its collision mask and its value from D_00720940; every call it runs the handler of the table at D_00720190 that its second state byte selects. */
void func_00656FE0(ActorF2 *a) {
    f32 size;

    if (a->unk540 <= 0) {
        a->unk32 = 0xFF;
    }
    D_0071A075[a->unkBB0 * 0x60] |= 0x10;
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unk54F = 1;
        a->unkCE7 = 0xFF;
        if (a->unk5 != 2) {
            if (((ActorAltF2 *)a)->unkBBB >= a->unkBC4 + 1) {
                func_0065A670(a, 1);
            } else {
                func_0065A670(a, 0);
            }
            size = read_category_resource_float_at_bba_index(a);
            a->unkB4 = a->unkB8 = a->unkBC = size;
        }
        if (is_idle() == 1 && a->unk5 != 2) {
            a->unk199 = select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(a);
        }
        if (a->unk5 == 0) {
            a->unk1A8 = D_00720940[a->unk5];
        }
    }
    D_00720190[a->act[1]](a);
}

/* Action handler: marks the actor when its health is gone; on its first step it shows the actor, sizes it from the category resource and sets its collision mask and its value from D_00720940; every call it runs the handler of the table at D_007201B0 that its second state byte selects. */
void func_00657680(ActorF2 *a) {
    f32 size;

    if (a->unk540 <= 0) {
        a->unk32 = 0xFF;
    }
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unk54F = 1;
        a->unkCE7 = 0xFF;
        if (a->unk5 != 2 && a->act[1] < 4) {
            if (((ActorAltF2 *)a)->unkBBB >= a->unkBC4 + 1) {
                func_0065A670(a, 1);
            } else {
                func_0065A670(a, 0);
            }
            size = read_category_resource_float_at_bba_index(a);
            a->unkB4 = a->unkB8 = a->unkBC = size;
        }
        if (is_idle() == 1 && a->unk5 != 2) {
            a->unk199 = select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(a);
        }
        if (a->unk5 == 0) {
            a->unk1A8 = D_00720940[a->unk5];
        }
    }
    D_007201B0[a->act[1]](a);
}

/* Action handler: step 0 starts motion 0x13 (turning the actor round when it came from motion 0x18); step 1 counts a timer down once the animation ends and then picks motion 0x14 or 0x15 by its byte at 5; step 2 enters state 4 step 3 when the animation ends. */
void func_00657A80(ActorF2 *a) {
    s16 left;

    a->unk32 = 0xFF;
    a->unkCB0 |= 0x301;
    a->unk546 |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk540 = 0;
        if (a->unk520 == 0x18) {
            a->rot[1] += -0x8000;
        }
        func_00659EA0(a, 0x13, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 2) {
            left = a->unkE - 1;
            a->unkE = left;
            if (left < 0) {
                a->act[2]++;
                if (a->unk5 == 0) {
                    func_00659EA0(a, 0x14, 0.0f);
                    return;
                }
                func_00659EA0(a, 0x15, 0.0f);
                return;
            }
        }
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            func_006590A0(a, 4, 3);
        }
        break;
    }
}

/* Picks the actor's next state: 1 step 0xD when it has run past the x limit 11488 by more than 50, 2 step 5 when the interaction test admits it, 2 step 6 when its value at 0xD26 is spent and the distance at 0xBEC is under the limit at 0xBD8, 1 step 3 when func_0065AC00 declines; a state 2 actor whose room is not the local player's drops back to 1 step 3. */
void func_00658F80(ActorF2 *a, void *p) {
    if (!((f32)0x2CE0 - a->pos[0] <= 50.0f)) {
        a->act[0] = 1;
        a->act[1] = 0xD;
    } else if (test_and_apply_related_actor_interaction_admission_candidate(a, p, 0x3FFC, 0x11, a->unkBD4) != 0) {
        a->act[0] = 2;
        a->act[1] = 5;
    } else if (((ActorAltF2 *)a)->unkD26 <= 0 && a->unkBEC < a->unkBD8) {
        a->act[0] = 2;
        a->act[1] = 6;
    } else if (func_0065AC00(a) == 0) {
        a->act[0] = 1;
        a->act[1] = 3;
    }
    if (D_0048BF7D[0] != get_first_room_owner(a->unk1E2) && a->act[0] == 2) {
        a->act[0] = 1;
        a->act[1] = 3;
    }
}

/* Starts the given motion on the actor with the given start frame and a blend picked by the motion it comes from and goes to (20 into or out of 0x1F or from 0x19, none out of 0x18, 0xA or 0xB, otherwise 10 for motions 6 to 9 and 0x1C or when its first state byte is 1); when the motion is already playing it just plays the animation. */
void func_00659EA0(ActorF2 *a, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 current = a->unk520;

    if (current != motion) {
        if (current == 0x1F || motion == 0x1F || current == 0x19) {
            blend = 20.0f;
        } else if (current == 0x18 || current == 0xA || current == 0xB) {
            blend = 0.0f;
        } else if (motion >= 6 && motion < 0xA) {
            or_primary_animation_track_flags_82(a);
            blend = 10.0f;
        } else if (motion == 0x1C) {
            or_primary_animation_track_flags_82(a);
            blend = 10.0f;
        } else if (a->act[0] == 1) {
            blend = 10.0f;
        }
        func_0057CC60(a, (s16)motion, start, blend);
        return;
    }
    tick_actor_animation_tracks_candidate(a, 1.0f);
}

/* Action handler: sets the chase speed from D_249280; when the actor came from state 1 step 4 it moves on to step 2, playing its animation, chasing its goal and turning toward it; otherwise it picks its motion from the table at D_006E5230, starting it at once for motion 2 and on the next step otherwise. */
void func_00675CC0(ActorF2 *a) {
    s8 motion;

    a->unkC5C = D_249280;
    if (a->unkBFC == 1 && a->unkBFD == 4) {
        a->act[2] = 2;
        tick_actor_animation_tracks_candidate(a, a->unkC5C * D_006F4DC4[((ActorAltF2 *)a)->unkBB9].speed);
        a->unkCB9 = 0;
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 1);
        turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
        return;
    }
    motion = D_006E5230[a->unkBC4 * 8 + a->unkC];
    a->unkD7A = motion;
    if (motion == 2) {
        a->act[2] = 2;
        func_00678E60(a, a->unkD7A, 0);
        activate_actor_animation_track_banks(a);
        a->unkC55 = 0;
    } else {
        a->act[2]++;
        func_00678E60(a, 3, 0);
        activate_actor_animation_track_banks(a);
        a->unkC55 = 1;
    }
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 0);
}

/* Action handler: plays its animation at the scaled chase speed, keeps chasing its goal and turning toward the point at 0xC60; routes the actor's authority when it faces the goal within half the angle at 0xCA8 and is within 100 of it, or when flag 0x800 is gone, and takes the next step with the stored motion once the animation ends. */
void func_00675DF0(ActorF2 *a) {
    s8 ended;
    s16 limit;

    ended = tick_actor_animation_tracks_candidate(a, a->unkC5C * D_006F4DC4[((ActorAltF2 *)a)->unkBB9].speed);
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 1);
    turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
    if (f2_func_00687AD0(a) == 0) {
        limit = (u32)a->unkCA8 >> 1;
        if (a->unkBF4 >= -limit && a->unkBF4 <= limit && a->unkBEC < 100.0f) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
            return;
        }
        if (!(a->unkCB0 & 0x800)) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
            return;
        }
        if (ended == 1) {
            a->act[2]++;
            func_00678E60(a, a->unkD7A, 0);
            activate_actor_animation_track_banks(a);
        }
    }
}

/* Action handler: plays its animation at the scaled chase speed, keeps chasing its goal and turning toward the point at 0xC60; routes the actor's authority when it faces the goal within half the angle at 0xCA8 and is within 100 of it; when flag 0x800 is gone it enters state 1 step 5 (step 0 when the stored motion is 2), and it routes once the timer runs out after the animation ends. */
void func_00675F30(ActorF2 *a) {
    s8 ended;
    s16 limit;
    s16 left;

    ended = tick_actor_animation_tracks_candidate(a, a->unkC5C * D_006F4DC4[((ActorAltF2 *)a)->unkBB9].speed);
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 1);
    turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
    if (f2_func_00687AD0(a) == 0) {
        limit = (u32)a->unkCA8 >> 1;
        if (a->unkBF4 >= -limit && a->unkBF4 <= limit && a->unkBEC < 100.0f) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
            return;
        }
        if (!(a->unkCB0 & 0x800)) {
            if (a->unkD7A != 2) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 5);
                return;
            }
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 0);
            return;
        }
        if (ended == 1) {
            left = a->unkE - 1;
            a->unkE = left;
            if (left <= 0) {
                route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
            }
        }
    }
}

/* Action handler: sets the chase speed to 1.5; when the actor came from state 1 step 0x13 it moves on to step 2, keeping its goal at its target's position and turning toward it; otherwise it picks its motion from the table at D_006E5230, starting it at once for motion 2 and on the next step otherwise. */
void func_00677710(ActorF2 *a) {
    s8 motion;

    a->unkC5C = 1.5f;
    if (a->unkBFC == 1 && a->unkBFD == 0x13) {
        a->act[2] = 2;
        tick_actor_animation_tracks_candidate(a, a->unkC5C * D_006F4DC4[((ActorAltF2 *)a)->unkBB9].speed);
        *(Vec3 *)a->unkC60 = *(Vec3 *)((ActorF2 *)a->target)->pos;
        turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
        return;
    }
    motion = D_006E5230[a->unkBC4 * 8 + a->unkC];
    a->unkD7A = motion;
    if (motion == 2) {
        a->act[2] = 2;
        func_00678E60(a, a->unkD7A, 0);
        activate_actor_animation_track_banks(a);
        a->unkC55 = 0;
    } else {
        a->act[2]++;
        func_00678E60(a, 3, 0);
        activate_actor_animation_track_banks(a);
        a->unkC55 = 1;
    }
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 0);
}

/* Action handler: plays its animation, keeps chasing its goal and turns toward the point at 0xC60 by a quarter of its turn limit; when its first timer has run down and f2_func_00687AD0 does not take over it counts the second timer to route the actor's authority, entering state 1 step 0 instead once flag 0x800 is gone. */
void func_00678A10(ActorF2 *a) {
    s16 left;

    tick_actor_animation_tracks_candidate(a, D_006F4DC4[((ActorAltF2 *)a)->unkBB9].speed);
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(a, 1);
    turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6 / 4);
    if (a->unkC <= 0) {
        if (f2_func_00687AD0(a) != 0) {
            return;
        }
    } else {
        left = a->unkC - 1;
        a->unkC = left;
        if (left <= 0) {
            a->unkC = 0;
        }
    }
    if (!(a->unkCB0 & 0x800)) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 0);
        return;
    }
    left = a->unkE - 1;
    a->unkE = left;
    if (left <= 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
    }
}

/* Action handler: once its target reaches state 0xB0 it starts motion 0x3B, places itself at the offset from the target turned to its own heading plus the position kept in its player row and marks the target 0x62; until then it counts a timer down and enters state 2 step 7 when it runs out. */
void func_0067B6B0(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;

    target = a->target;
    if (target->unk54B == 0xB0) {
        a->act[2]++;
        func_00678E60(a, 0x3B, 0);
        off = D_006E5568;
        flvecRotY(&off.x, D_2492E0 * (f32)(s32)(u16)a->rot[1] / 65536.0f);
        a->pos[0] = off.x + (f32)D_0071A040[a->unkBB0].val;
        a->pos[2] = off.z + (f32)D_0071A048[a->unkBB0].val;
        target->unkB36 = 0x62;
        return;
    }
    if (--a->unk10 <= 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 2, 7);
        a->unkCB0 &= ~0x2000;
    }
}

/* Action handler: clears bit 8 of the actor's player row and, once its health is gone, makes it solid; step 0 starts motion 0x11 over 16 frames, step 1 plays the animation and enters state 4 step 0xB or 2 (by f2_func_00688010) when it ends, calling func_00687210 while the animation is past frame 100. */
void func_0067C5D0(ActorF2 *a) {
    u8 slot;

    if (a->unk540 <= 0) {
        a->unkCB0 |= 0x201;
        a->unk32 = 0xFF;
    }
    slot = a->unkBB0;
    D_0071A075[slot * 0x60] &= 0xF7;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        func_00679280(a, 0x11, 0, 16.0f);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            if (f2_func_00688010(a) != 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 0xB);
            } else {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 2);
            }
        } else if (((ActorAltF2 *)a)->unkD5D != 0 && !(a->unk1E4 <= 100.0f)) {
            func_00687210(a, 1, 0);
        }
        break;
    }
}

/* Action handler: clears bit 8 of the actor's player row and, once its health is gone, makes it solid; step 0 starts motion 0x11, step 1 plays the animation and enters state 4 step 0xB or 2 (by f2_func_00688010) when it ends, calling func_00687210 while the animation is past frame 100. */
void func_0067C710(ActorF2 *a) {
    u8 slot;

    if (a->unk540 <= 0) {
        a->unkCB0 |= 0x201;
        a->unk32 = 0xFF;
    }
    slot = a->unkBB0;
    D_0071A075[slot * 0x60] &= 0xF7;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        func_00678E60(a, 0x11, 0);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            if (f2_func_00688010(a) != 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 0xB);
            } else {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 2);
            }
        } else if (((ActorAltF2 *)a)->unkD5D != 0 && !(a->unk1E4 <= 100.0f)) {
            func_00687210(a, 1, 0);
        }
        break;
    }
}

/* Action handler: step 0 waits for the actor's player row to be flagged, then sets a timer from the row's seconds value and publishes the action record; step 1 counts it down and routes the actor's authority when it runs out. */
void func_00680080(ActorF2 *a) {
    s16 left;
    s16 secs;
    u8 slot;

    a->visible = 0;
    a->unk546 = 5;
    a->unk32 = 0xFF;
    a->unkBBD = 1;
    a->unkCB0 |= 0x201;
    a->unkCB0 |= 8;
    switch (a->act[2]) {
    case 0:
        if (D_0071A05E[a->unkBB0 * 0x60] != 0) {
            a->act[2]++;
            slot = a->unkBB0;
            secs = D_0071A071[slot * 0x60];
            a->unkE = secs * 60 / D_24B1D0;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 0, secs, slot);
        }
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            a->visible = 1;
            construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
            save_actor_prior_state_then_route_initial_authority_bank_candidate(a);
        }
        break;
    }
}

/* Action handler step: shows the actor, builds the attached effect, updates the interaction for its player row's descriptor byte, puts the actor back at the position and heading saved at 0xABC and 0xAC8, starts motion 3 and sets its timer from the row's value. */
void func_00684390(ActorF2 *a) {
    a->act[2]++;
    a->visible = 1;
    construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
    if (D_0071A075[a->unkBB0 * 0x60] & 8) {
        create_three_model_works(a, 3);
    }
    dispatch_interaction_update_mode_zero_through_five_adapter_candidate(2, (u8)(D_0071A054[a->unkBB0].val - 0x10), a);
    a->rot[1] = a->unkAC8;
    *(Vec3 *)a->pos = *(Vec3 *)a->unkABC;
    a->unkD94 = 0;
    func_00678E60(a, 3, 0);
    activate_actor_animation_track_banks(a);
    a->unkE = D_00726CF0[D_0071A06E[a->unkBB0].val];
}

/* Action handler: step 0 builds the attached effect, starts motion 3, sets the player row's value from its byte at 0x13 and the timer from it, and resets the four target selection bytes; step 1 plays the animation and routes the actor's authority when the timer runs out. */
void func_00684680(ActorF2 *a) {
    s16 left;
    s32 row;

    a->unk546 = 0xD;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->unkCB0 |= 8;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
        func_00679370(a, 3, 0);
        activate_actor_animation_track_banks(a);
        row = a->unkBB0 * 0x60;
        *(s16 *)((u8 *)D_0071A06E + row) = D_0071A071[row] % 8;
        a->unkE = D_00726D80[D_0071A06E[a->unkBB0].val];
        reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(a);
        }
        break;
    }
}

/* Action handler: step 0 builds the attached effect, starts motion 6 and resets the four target selection bytes; step 1 plays the animation and enters state 4 step 0xC when it ends and the timer is spent. */
void func_00684B40(ActorF2 *a) {
    s16 left;

    a->unk546 = 5;
    a->unkBBD = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->unkCB0 |= 8;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
        clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 1);
        a->unkE = 4;
        func_00679370(a, 6, 0);
        activate_actor_animation_track_banks(a);
        reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(a);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            left = a->unkE - 1;
            a->unkE = left;
            if (left <= 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 0xC);
            }
        }
        break;
    }
}

/* Picks the actor's next state when it has a target: state 2 step 0xC if func_00687720 allows it and the target is noticed within 150; otherwise state 1 step 4 (with func_00615C30 run on the two positions) when its entry in the table at 0xC00 is at least 4000, else state 1 step 0; then starts it. */
void func_006854E0(ActorF2 *a) {
    ActorF2 *target;

    target = a->target;
    if (target != NULL) {
        a->unkBFC = a->act[0];
        a->unkBFD = a->act[1];
        a->act[2] = 0;
        a->act[3] = 0;
        if (func_00687720(a) != 0 && Thing_Notices(a, target, 0x10000, a->unkD6D, 150.0f) != 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 2, 0xC);
            return;
        }
        /* match: integer sum with an identity inline, for the original's operand order */
        if (target != NULL && *(s16 *)(a->unkC43 * 2 + (a->unkC42 * 0x14 + IdS32((s32)a)) + 0xC00) >= 0xFA0) {
            func_00615C30(target->pos, a->pos, 150.0f);
            a->act[0] = 1;
            a->act[1] = 4;
        } else {
            a->act[0] = 1;
            a->act[1] = 0;
        }
        func_006782F0(a);
        publish_actor_category_dependent_c36_event_selector_candidate(a, 0);
    }
}

/* Starts the given motion on the actor with a start frame and blend; when the actor already plays that motion it just plays the animation. A motion change first copies the set's per-bank settings into the actor's banks. */
void func_0069F480(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend) {
    s16 id;
    u8 *row;
    s32 i;

    id = D_0073C524[motion * 3];
    if (a->unk1F2 != id) {
        row = D_0073C928 + set * 5;
        D_24B200 = 0;
        while ((i = D_24B200) < ((u8 *)a->unk51C)[1]) {
            ((u8 *)a)[(i << 5) + 0x1FF] = row[i];
            D_24B200++;
        }
        if (a->unkD69 != 0) {
            if (id == 0x64) {
                start = 60.0f;
            }
            initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(a, (s16)motion, 0, start);
            activate_actor_animation_track_banks(a);
            return;
        }
        initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(a, (s16)motion, (s32)blend, start);
        activate_actor_animation_track_banks(a);
    } else {
        tick_actor_animation_tracks_candidate(a, 1.0f);
    }
}

/* Returns a value for the actor's second motion 0x6E by its animation frame and the given kind (5 or 6): frame limits 26, 54 and 126 pick one of four values; 0 for any other motion or kind. */
s32 func_0069F940(ActorF2 *a, s32 kind) {
    f32 frame;

    if (a->unk1F2 != 0x6E) {
        return 0;
    }
    if (kind == 5) {
        frame = a->unk1E4;
        if (frame <= 26.0f) {
            return 0x60;
        }
        if (frame <= 54.0f) {
            return 0x6C;
        }
        if (frame <= 126.0f) {
            return 0;
        }
        return 0x60;
    }
    if (kind == 6) {
        frame = a->unk1E4;
        if (frame <= 26.0f) {
            return 0x1E;
        }
        if (frame <= 54.0f) {
            return 0x36;
        }
        if (frame <= 126.0f) {
            return 0x6E;
        }
        return 0x1E;
    }
    return 0;
}
