#include "common.h"
#include "actorf2.h"
#include "gamedecl.h"

extern s32 D_00720940[];
extern SpeedRow D_006F4DC4[];
extern void (*f2_D_00720130[])(ActorF2 *a);
f32 func_00341860(f32 x);
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void func_0065A670(ActorF2 *a, s32 x);
void activate_actor_animation_track_banks(ActorF2 *a);
s32 Thing_PickTarget(ActorF2 *a, s32 range);
f32 read_category_resource_float_at_bba_index(ActorF2 *a);
s32 is_idle(void);
s8 select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(ActorF2 *a);
s32 f2_func_00687AD0(ActorF2 *a);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 act, s32 step);
void func_00678E60(ActorF2 *a, s32 motion, s32 mode);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 act, s32 step);
s32 f2_func_00687AD0(ActorF2 *a);
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(ActorF2 *a, s32 n);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate();
void func_00679370(ActorF2 *a, s32 motion, s32 mode);
void reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(ActorF2 *a);
void func_00604750(ActorF2 *a, f32 c, s32 n, f32 d, s32 m);
s32 func_0065A590(ActorF2 *a);

/* Action handler: calls func_00604750 with the values at 0xBE4, 0xCA8 and 0xBE8, picks a target when its second state byte is 3 to 6, 0xB or 0xC, and on its first step shows the actor, sizes it from the category resource and sets its collision mask and its value from D_00720940; every call it runs the handler of the table at f2_D_00720130 that its second state byte selects, and below 7 also calls func_0065A590. */
void func_00654900(ActorF2 *a) {
    f32 size;

    func_00604750(a, a->unkBE4, a->unkCA8, a->unkBE8, 0x11);
    if ((a->act[1] >= 3 && a->act[1] <= 6) || a->act[1] == 0xB || a->act[1] == 0xC) {
        Thing_PickTarget(a, 0xFA);
    }
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unk54F = 1;
        a->unkCE7 = 0xFF;
        if (a->unk5 != 2 && a->act[1] < 0xA) {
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
    f2_D_00720130[a->act[1]](a);
    if (a->act[1] < 7) {
        func_0065A590(a);
    }
}

/* Action handler: plays its animation at the scaled chase speed and, when a pass of it ends, counts the timer down (starting the stored motion when the motion is 3); moves to the next step when it faces the goal within half the angle at 0xCA8 and is near, when the timer is spent, when the flat distance to the point at 0xC60 is 50 or less, or when flag 0x800 is gone. */
void func_00676D50(ActorF2 *a) {
    f32 dist;
    f32 dx;
    f32 dz;
    s16 limit;

    if (f2_func_00687AD0(a) == 0) {
        if ((s8)tick_actor_animation_tracks_candidate(a, a->unkC5C * D_006F4DC4[((ActorAltF2 *)a)->unkBB9].speed) == 1) {
            a->unkE = a->unkE - 1;
            if (a->unk520 == 3) {
                func_00678E60(a, a->unkC, 0);
                activate_actor_animation_track_banks(a);
            }
        }
        if (a->unkC57 != 0) {
            dx = a->unkC60[0] - a->pos[0];
            dz = a->unkC60[2] - a->pos[2];
            dist = func_00341860(dx * dx + dz * dz);
        } else {
            dist = 51.0f;
        }
        limit = (u32)a->unkCA8 >> 1;
        if ((a->unkBF4 >= -limit && a->unkBF4 <= limit && a->unkBEC < 100.0f) || a->unkE <= 0 || dist <= 50.0f) {
            a->act[2]++;
        } else if (!(a->unkCB0 & 0x800)) {
            a->act[2]++;
        }
    }
}

/* Action handler: step 0 builds the attached effect, starts motion 0x14 and resets the four target selection bytes; steps 1 and 2 play the animation and start motion 3 and then 0x37 as each ends; step 3 enters state 4 step 0xC when the animation ends. */
void func_006847D0(ActorF2 *a) {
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
        func_00679370(a, 0x14, 0);
        a->unkC55 = 0;
        reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(a);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            func_00678E60(a, 3, 0);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            func_00678E60(a, 0x37, 0);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 4, 0xC);
        }
        break;
    }
}
