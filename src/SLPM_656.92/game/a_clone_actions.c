/* GAME.BIN, File 2 only: functions that File 1 has once, in src/shared/game/a_actions.c, and File 2 has again at other addresses
   under its own names (same code, other data addresses and offsets). */

#include "common.h"
#include "object.h"
extern u8 D_007173A0[];
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void select_related_actor_motion_or_tick_when_already_selected_candidate(DrawObjFull *o, s32 motion, f32 start);
void func_005D9DB0(DrawObjFull *o, s32 motion, f32 start);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(DrawObjFull *o, s32 motion, f32 start);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(DrawObjFull *o, s32 motion, f32 start);
void finish_related_actor_reaction_by_health_candidate(DrawObjFull *o);
void func_005D8CF0(DrawObjFull *o);
void func_005DE500(DrawObjFull *o);
void route_actor_61c3e0_health_or_motion_completion_candidate(DrawObjFull *o);
void select_health_and_runtime_slot_flag_terminal_transition_candidate(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(DrawObjFull *o);
#include "effect.h"
extern u8 D_006DC170[];
#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
void func_00606390(DrawObjFull *o);
void Char_TidyItems(DrawObjFull *o);
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(DrawObjFull *o);
s32 configure_actor_animation_track_candidate(DrawObjFull *o, void *ms, s32 motion, u16 layer, f32 start, f32 blend);
void integrate_slider_velocity(DrawObjFull *o);
void apply_x_displacement_to_bound_pose_and_linked_entity_candidate(DrawObjFull *o);
extern u8 D_0071A05A[];
void set_variant_f_action_state_and_initialize_counters_candidate(DrawObjFull *o, s32 act, s32 step);
void func_00346AD0(DrawObjFull *o);
s32 is_locally_controlled_actor(DrawObjFull *o);
void initialize_related_actor_transition_counter_or_random_variant_candidate(DrawObjFull *o);
s32 is_idle(void);
extern void (*D_006D5300[])(DrawObjFull *o);
extern void (*D_00717870[])(DrawObjFull *o);
extern void (*D_006D52D0[])(DrawObjFull *o);
extern void (*D_00717830[])(DrawObjFull *o);
extern void (*D_006D6600[])(DrawObjFull *o);
extern void (*D_006D65A0[])(DrawObjFull *o);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(DrawObjFull *o, s32 motion, f32 start);
void func_006050D0(DrawObjFull *o);
void spawn_linked_effects_72_73_74(DrawObjFull *o);
void request_spatial_actor_sound_bank12(DrawObjFull *o, s32 a, s32 b);

void func_0054DA80(DrawObjFull *o);
s32 func_00555A60(DrawObjFull *o);
s32 func_00556590(DrawObjFull *o);
void func_00559620(DrawObjFull *o);
void func_0055E5E0(DrawObjFull *o, s32 motion, u16 layer, f32 start, f32 blend);
void func_0055E640(DrawObjFull *o, s32 motion, u16 layer, f32 start, f32 blend);
void func_00584D10(DrawObjFull *o);
void func_00584D90(DrawObjFull *o);
void func_005B9640(DrawObjFull *o);
void func_005BBA40(DrawObjFull *o);
void func_005BBAF0(DrawObjFull *o);
void func_005D5510(DrawObjFull *o);
void func_005DCC90(DrawObjFull *o);
void func_005DCD10(DrawObjFull *o);
void func_005FAC20(DrawObjFull *o);

void func_0054DA80(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54b) = 0x25;
        FIELD(o, u8, 0xd14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_007173A0, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        FIELD(o, u8, 0x54b) = 0;
        o->unk548 &= ~1;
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

/* Tells whether the actor may break off its action: when it is idle in a zone, or when a control in mask 0xB3F is
   pressed and its policy allows it. */
s32 func_00555A60(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    if (o->unkCE2 & 0x80) {
        if (FIELD(o, u32, 0xf90) & 0xB3F) {
            if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Tells whether the actor may break off its action: when it is idle in a zone, or when a control in mask 0xB3F is
   pressed and its policy allows it. */
s32 func_00556590(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    if (o->unkCE2 & 0x80) {
        if (FIELD(o, u32, 0xf90) & 0xB3F) {
            if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Runs the callback for the actor's class: one table when the game is idle and the actor is flagged, another
   otherwise. */
void func_00559620(DrawObjFull *o) {
    if (is_idle() == 1 && FIELD(o, u8, 0x100) != 0) {
        D_00717870[o->type](o);
    } else {
        D_00717830[o->type](o);
    }
}

/* Sets an animation track of the actor from its resource and records the chosen motion on that layer. */
void func_0055E5E0(DrawObjFull *o, s32 motion, u16 layer, f32 start, f32 blend) {
    configure_actor_animation_track_candidate(o, FIELD(o, void *, 0x518), motion, layer, start, blend);
    FIELD((u8 *)(layer << 5) + (s32)o, s16, 0x1F2) = motion;
}

/* Sets an animation track of the actor from its second resource and records the chosen motion on that layer. */
void func_0055E640(DrawObjFull *o, s32 motion, u16 layer, f32 start, f32 blend) {
    configure_actor_animation_track_candidate(o, FIELD(o, void *, 0x51c), motion, layer, start, blend);
    FIELD((u8 *)(layer << 5) + (s32)o, s16, 0x1F2) = motion;
}

/* Starts the related actor's motion 0xE, then finishes its reaction by its health when the animation ends. */
void func_00584D10(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(o, 0xE, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            finish_related_actor_reaction_by_health_candidate(o);
        }
        break;
    }
}

/* Starts the related actor's motion 0xF, then finishes its reaction by its health when the animation ends. */
void func_00584D90(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(o, 0xf, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            finish_related_actor_reaction_by_health_candidate(o);
        }
        break;
    }
}

/* Hides the actor and sets its flags and opacity for the hidden state. */
void func_005B9640(DrawObjFull *o) {
    o->visible = 0;
    o->unk54A = 0x1F;
    o->unk31[1] = 0xFF;
    FIELD(o, u8, 0xbbd) = 1;
    FIELD(o, u32, 0xcb0) |= 0x209;
    FIELD(o, u8, 0xc48) = 3;
    D_0071A05A[o->unkB98 * 96] = 3;
}

/* Starts motion 0xA with linked effects and a sound, then sends the actor to action 4 when the animation ends. */
void func_005BBA40(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(o, 0xA, 0.0f);
        func_006050D0(o);
        spawn_linked_effects_72_73_74(o);
        request_spatial_actor_sound_bank12(o, 0xC, 0);
        o->unk544 = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            set_variant_f_action_state_and_initialize_counters_candidate(o, 4, 3);
        }
        break;
    }
}

/* Starts motion 0xB with linked effects and a sound, then sends the actor to action 4 when the animation ends. */
void func_005BBAF0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(o, 0xb, 0.0f);
        func_006050D0(o);
        spawn_linked_effects_72_73_74(o);
        request_spatial_actor_sound_bank12(o, 0xC, 0);
        o->unk544 = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            set_variant_f_action_state_and_initialize_counters_candidate(o, 4, 3);
        }
        break;
    }
}

/* Starts motion 2, then runs the actor's next step when the animation ends. */
void func_005D5510(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        func_005D9DB0(o, 0x2, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            func_005D8CF0(o);
        }
        break;
    }
}

/* Starts motion 0x1B, then runs the actor's next step when the animation ends. */
void func_005DCC90(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(o, 0x1b, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            func_005DE500(o);
        }
        break;
    }
}

/* Starts motion 0x1C, then takes the health-based exit when the animation ends. */
void func_005DCD10(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(o, 0x1c, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            select_health_and_runtime_slot_flag_terminal_transition_candidate(o);
        }
        break;
    }
}

/* Starts motion 0x22, then routes the actor by its health when the animation ends. */
void func_005FAC20(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(o, 0x22, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            route_actor_61c3e0_health_or_motion_completion_candidate(o);
        }
        break;
    }
}

/* Plays the looping motion of action 0x2D and ticks its animation. */
void func_00606390(DrawObjFull *o) {
    FIELD(o, u16, 0x546) |= 0x14;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54b) = 0x2d;
        FIELD(o, u8, 0xd14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC170, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}
