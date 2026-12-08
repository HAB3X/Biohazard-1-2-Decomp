#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

extern u8 D_0023BF7C;
extern s8 D_006D8030[][3];
extern s16 D_0023B3D0[4];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

void rotate_variant_e_followup_state_using_category_cycle_candidate(Thing *t);
void func_005B9B90(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 a);
u8 func_005BCD40(Thing *t);

void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);

void func_006BBB60(Thing *t, s32 act, s32 step);
s32 func_006D4380(Thing *t);
void initialize_related_actor_default_or_action_four_motion_candidate(Thing *t);
u8 refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(Thing *t);
void reset_variant_f_base_motion_with_action4_special_case_candidate(Thing *t);
void rotate_variant_e_followup_state_using_category_cycle_candidate(Thing *t);

void select_related_actor_motion_or_tick_when_already_selected_candidate(Thing *t, s32 motion, f32 start);
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(Thing *t, s32 motion);

s32 func_006DE5A0(Thing *t);

/* Saves the actor's action and moves it to the given action and substate with fresh counters. */
void func_006BBB60(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_006CBA10(t);
    t->unkC36 = 1;
}

/* When the actor's check passes, puts it in action 5 with a random wait and returns 1. */
s32 func_006D4380(Thing *t) {
    if ((u8)func_006DE5A0(t) == 0) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->unkE = D_0023B3D0[func_001ADEF0(1) & 3];
        t->unkE = t->unkE / D_0023BF7C;
        return 1;
    }
    return 0;
}

/* Starts motion 0x11 when the actor is in action 4, otherwise motion 0. */
void initialize_related_actor_default_or_action_four_motion_candidate(Thing *t) {
    if (t->act[0] == 4) {
        func_0057CC60(t, 0x11, 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    } else {
        func_0057CC60(t, 0, 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    }
}

/* Picks the actor's target and checks its contact; returns 1 when either finds something. */
u8 refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(Thing *t) {
    u8 a = Thing_PickTarget(t, 0xFA);
    u8 b = func_005BCD40(t);

    return a || b;
}

/* Starts motion 0xB at speed 50 in action 4, or motion 0 otherwise. */
void reset_variant_f_base_motion_with_action4_special_case_candidate(Thing *t) {
    if (t->act[0] == 4) {
        func_0057CC60(t, 0xB, 50.0f, 0.0f);
    } else {
        func_0057CC60(t, 0, 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    }
}

/* Picks the actor's next substate by cycling through its table at random and puts it in action 1. */
void rotate_variant_e_followup_state_using_category_cycle_candidate(Thing *t) {
    s8 i;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[1] < 7) {
        switch ((u8)t->unkB9F & 3) {
        case 0:
        case 1:
        case 2:
        case 3:
            for (i = 0; i < 3; i++) {
                if (t->act[1] == D_006D8030[(u8)t->unkB9F & 3][i]) {
                    break;
                }
            }
            if (i >= 3) {
                i = 2;
            }
            t->unkBA0 = D_006D8030[(u8)t->unkB9F & 3][(s8)((i + (func_001ADEF0(1) & 1) + 1) % 3)];
            break;
        }
    } else {
        t->unkBA0 = 9;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_005B9B90(t);
    t->unkC36 = 1;
}

/* Starts the given motion on the related actor with a blend that fits its action, or ticks its animation when the
   motion is already playing. */
void select_related_actor_motion_or_tick_when_already_selected_candidate(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (motion == 6) {
            blend = -16.0f;
        } else if (t->act[0] == 1) {
            blend = 10.0f;
        }
        func_0057CC60(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Starts the given motion with a blend that fits the actor's action, or ticks its animation when the motion is
   already playing. */
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(Thing *t, s32 motion) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 1) {
            if (cur != 7 && cur != 0xC && cur != 0xF) {
                blend = 10.0f;
            }
        } else if (t->act[0] == 2) {
            if (cur == 8) {
                blend = 10.0f;
            }
        }
        func_0057CC60(t, motion, 0.0f, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

