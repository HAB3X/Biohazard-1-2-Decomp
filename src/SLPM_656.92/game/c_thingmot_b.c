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
void func_005F0DD0(Thing *t);
void or_primary_animation_track_flags_82(Thing *t);
void rotate_variant_e_followup_state_using_category_cycle_candidate(Thing *t);
void func_005B9B90(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 a);
u8 func_005BCD40(Thing *t);
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(Thing *t, s32 motion, f32 start, f32 blend);
void func_0057CB50(Thing *t, s16 motion, f32 start, f32 blend);
void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion, f32 start);
void blend_motion_when_requested_differs_but_write_current_id_to520_candidate(Thing *t, s32 motion);
void func_006290E0(Thing *t, s32 act, s32 step);
void func_006BBB60(Thing *t, s32 act, s32 step);
s32 func_006D4380(Thing *t);
void initialize_related_actor_default_or_action_four_motion_candidate(Thing *t);
u8 refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(Thing *t);
void reset_variant_f_base_motion_with_action4_special_case_candidate(Thing *t);
void rotate_variant_e_followup_state_using_category_cycle_candidate(Thing *t);
void save_actor_60f710_state_transition_and_select_event_code_candidate(Thing *t, s32 act, s32 step);
void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);
void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(Thing *t, s32 motion, f32 start);
void select_related_actor_motion_or_tick_when_already_selected_candidate(Thing *t, s32 motion, f32 start);
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(Thing *t, s32 motion);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(Thing *t);
s32 func_006DE5A0(Thing *t);

void blend_motion_when_requested_differs_but_write_current_id_to520_candidate(Thing *t, s32 motion) {
    if (motion != (u16)t->layers[0].frame) {
        t->unk520 = (u16)t->layers[0].frame;
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(t, motion, 0.0f, 10.0f);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

void func_006290E0(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_0062E560(t);
    t->unkC36 = 7;
}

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

void initialize_related_actor_default_or_action_four_motion_candidate(Thing *t) {
    if (t->act[0] == 4) {
        func_0057CC60(t, 0x11, 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    } else {
        func_0057CC60(t, 0, 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    }
}

u8 refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(Thing *t) {
    u8 a = Thing_PickTarget(t, 0xFA);
    u8 b = func_005BCD40(t);

    return a || b;
}

void reset_variant_f_base_motion_with_action4_special_case_candidate(Thing *t) {
    if (t->act[0] == 4) {
        func_0057CC60(t, 0xB, 50.0f, 0.0f);
    } else {
        func_0057CC60(t, 0, 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    }
}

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

void save_actor_60f710_state_transition_and_select_event_code_candidate(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005F0DD0(t);
    if ((u8)act == 10) {
        t->unkC36 = 0x20;
    } else {
        t->unkC36 = 1;
    }
}

void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start) {
    f32 blend = 10.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == 1) {
            if (cur == 9 || cur == 10) {
                blend = 0.0f;
            } else if (cur == 5) {
                blend = 0.0f;
            } else if (motion == 3) {
                blend = 0.0f;
            }
        }
        func_0057CB50(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 1) {
            if (cur == 14 && motion == 3) {
                blend = -10.0f;
            } else if (cur == 5 && motion == 3) {
                blend = -20.0f;
            } else if (motion == 3 && (cur == 9 || cur == 10)) {
                blend = 20.0f;
            } else if (cur == 3 && (motion == 9 || motion == 10)) {
                blend = 20.0f;
            } else if (cur == 3 && motion == 11) {
                blend = -10.0f;
            } else if (motion != 13 && motion != 14) {
                blend = 10.0f;
            }
        } else if (t->act[0] == 2) {
            if (motion == 0x1B || motion == 0x16 || motion == 0x17 || motion == 0x1C) {
                blend = -4.0f;
            } else if (motion == 0x11) {
                blend = -14.0f;
                or_primary_animation_track_flags_82(t);
            } else if (motion == 0x12) {
                blend = -16.0f;
                or_primary_animation_track_flags_82(t);
            }
        } else if (t->act[0] == 3 && t->act[1] == 3) {
            if (motion == 0x2B) {
                blend = -16.0f;
                or_primary_animation_track_flags_82(t);
            } else if (cur == 0x29 && motion == 0x33) {
                blend = 10.0f;
            }
        }
        func_0057CC60(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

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

void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(Thing *t) {
    switch (t->act[2]) {
    case 10:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 0x15, 0.0f);
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    case 12:
        t->act[2]++;
        switch (t->unkBA3) {
        case 0:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 0x16, 0.0f);
            break;
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 0x16, 0.0f);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 0x17, 0.0f);
            break;
        }
        break;
    case 13:
        if (t->layers[0].unk0 == 22.0f) {
            t->act[2] = 0;
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
