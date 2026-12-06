#include "common.h"
#include "object.h"
#include "game.h"
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
typedef struct {
    f32 col0;
    f32 col1;
    f32 unk8;
} SpeedRow;
extern SpeedRow D_006F4DC0[];
extern SpeedRow D_006F4DC4[];
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s16 S16_ClampAbs(s16 v, s16 lim);
s32 func_00346C50(const f32 *a, const f32 *b);
extern s32 D_24B128;
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(DrawObjFull *o, s32 a);
void run_phase_a_motion6_then_clear_phase_after_positive_completion(DrawObjFull *o);
void func_0062FA30(DrawObjFull *o);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(DrawObjFull *t, s32 motion);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(DrawObjFull *t);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s16 S16_ClampAbs(s16 v, s16 lim);
s32 func_00346C50(const f32 *a, const f32 *b);
extern s32 D_24B128;
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(DrawObjFull *o, s32 a);

void func_0062AAB0(DrawObjFull *o);
void func_0062AC70(DrawObjFull *o);

void func_0062AAB0(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 8);
        activate_actor_animation_track_banks(o);
        if (D_24B128 > 0) {
            if (FIELD(o, u8, 0xBFC) != 1 || FIELD(o, u8, 0xBFD) != 6) {
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 0);
            } else {
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 1);
            }
        }
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else if (FIELD(o, f32, 0xBEC) < FIELD(o, f32, 0xBD4)) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else {
            if (D_24B128 > 0) {
                o->unk92 += S16_ClampAbs((s16)func_00346C50(o->unk38, (f32 *)((u8 *)o + 0xC60)) - o->unk92, FIELD(o, s16, 0xBF6));
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 1);
            } else {
                o->unk92 += S16_ClampAbs(FIELD(o, s16, 0xBF4), FIELD(o, s16, 0xBF6));
            }
            func_0062FA30(o);
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[FIELD(o, u8, 0xBB9)].col0);
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(o);
        break;
    }
}

void func_0062AC70(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 9);
        activate_actor_animation_track_banks(o);
        if (D_24B128 > 0) {
            if (FIELD(o, u8, 0xBFC) != 1 || FIELD(o, u8, 0xBFD) != 7) {
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 0);
            } else {
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 1);
            }
        }
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else if (FIELD(o, f32, 0xBEC) < FIELD(o, f32, 0xBD4)) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else {
            if (D_24B128 > 0) {
                o->unk92 += S16_ClampAbs((s16)func_00346C50(o->unk38, (f32 *)((u8 *)o + 0xC60)) - o->unk92, FIELD(o, s16, 0xBF8));
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(o, 1);
            } else {
                o->unk92 += S16_ClampAbs(FIELD(o, s16, 0xBF4), FIELD(o, s16, 0xBF8));
            }
            func_0062FA30(o);
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC4[FIELD(o, u8, 0xBB9)].col0);
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(o);
        break;
    }
}
