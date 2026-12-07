#include "common.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 Thing_PickTarget(Thing *t, s32 range);
void func_005B9FC0(Thing *t, s32 motion, f32 start);
void func_006F7500(Thing *t, s32 motion, f32 start);
void activate_actor_animation_track_banks(Thing *t);
void func_005B9910(Thing *t);
void func_006F6E50(Thing *t);
void func_006F6CE0(Thing *t);
s16 func_00603480(void);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void func_005B5C60(Thing *t);
void func_005B5DE0(Thing *t);
void func_005B64D0(Thing *t);
void func_006F3080(Thing *t);
void func_006F3200(Thing *t);
void func_006F38F0(Thing *t);

void func_005B5C60(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603480();
        func_005B9FC0(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (FIELD(t, s16, 0x12) != 0) {
            func_005B9910(t);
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
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, 0xCA2));
        }
        break;
    case 2:
        if (FIELD(t, s16, 0x12) != 0) {
            func_005B9910(t);
        } else {
            n = FIELD(t, s16, 0xC) - 1;
            FIELD(t, s16, 0xC) = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    func_005B9910(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

void func_005B5DE0(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B9FC0(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (FIELD(t, s16, 0x12) != 0) {
            func_005B9910(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            rotate_variant_e_followup_state_using_category_cycle_candidate(t);
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, 0xCA2));
        }
        break;
    case 2:
        if (FIELD(t, s16, 0x12) != 0) {
            func_005B9910(t);
        } else {
            n = FIELD(t, s16, 0xC) - 1;
            FIELD(t, s16, 0xC) = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    func_005B9910(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

void func_005B64D0(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603480();
        func_005B9FC0(t, 6, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (FIELD(t, s16, 0x12) != 0) {
            func_005B9910(t);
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
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, 0xCA2));
        }
        break;
    case 2:
        if (FIELD(t, s16, 0x12) != 0) {
            func_005B9910(t);
        } else {
            n = FIELD(t, s16, 0xC) - 1;
            FIELD(t, s16, 0xC) = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    func_005B9910(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

void func_006F3080(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603480();
        func_006F7500(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (FIELD(t, s16, 0x12) != 0) {
            func_006F6E50(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = t->unkE - 1;
            t->unkE = n;
            if (n < 0) {
                func_006F6CE0(t);
            }
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, 0xCA2));
        }
        break;
    case 2:
        if (FIELD(t, s16, 0x12) != 0) {
            func_006F6E50(t);
        } else {
            n = FIELD(t, s16, 0xC) - 1;
            FIELD(t, s16, 0xC) = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    func_006F6E50(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

void func_006F3200(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006F7500(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (FIELD(t, s16, 0x12) != 0) {
            func_006F6E50(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            func_006F6CE0(t);
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, 0xCA2));
        }
        break;
    case 2:
        if (FIELD(t, s16, 0x12) != 0) {
            func_006F6E50(t);
        } else {
            n = FIELD(t, s16, 0xC) - 1;
            FIELD(t, s16, 0xC) = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    func_006F6E50(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

void func_006F38F0(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603480();
        func_006F7500(t, 6, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (FIELD(t, s16, 0x12) != 0) {
            func_006F6E50(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = t->unkE - 1;
            t->unkE = n;
            if (n < 0) {
                func_006F6CE0(t);
            }
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, 0xCA2));
        }
        break;
    case 2:
        if (FIELD(t, s16, 0x12) != 0) {
            func_006F6E50(t);
        } else {
            n = FIELD(t, s16, 0xC) - 1;
            FIELD(t, s16, 0xC) = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    func_006F6E50(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
