#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"

extern f32 D_249198;
extern u8 D_24B1D0;
extern u8 D_0071A05A[];
extern s8 D_24B1FC;
extern s16 D_0073C536[];
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void activate_actor_animation_track_banks(ActorF2 *a);
void func_006F7500(ActorF2 *a, s32 motion, f32 start);
void func_006F7030(ActorF2 *a, s32 act, s32 step);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorF2 *a, s32 cmd, s32 slot, s32 val);
void func_006590A0(ActorF2 *a, s32 x, s32 y);
void func_0069F480(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_0069E9E0(ActorF2 *a, s32 x);
void dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(ActorF2 *a, u8 kind);
void or_primary_animation_track_flags_82(ActorF2 *a);
void clear_active_byte_zero_for_both_actor_animation_track_banks(ActorF2 *a);
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(ActorF2 *a, u8 row);
s32 func_0069F630(ActorF2 *a, s8 x);
s32 Thing_PickTarget(ActorF2 *a, s32 range);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void func_006F6E50(ActorF2 *a);
void func_006F6CE0(ActorF2 *a);
u16 func_001ADEF0(s32 n);
s32 func_0069F7A0(ActorF2 *a, f32 range);

/* Action handler: step 0 sets the fall speed from D_249198 and starts motion 0x1A, steps 1 and 2 drop the actor by its fall speed down to the floor height at 0xD28 and play the animation. */
void func_006F4440(ActorF2 *a) {
    f32 lim;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkD0 = D_249198;
        a->unkCC = 0;
        a->unkD4 = 0;
        func_006F7500(a, 0x1A, 20.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        a->pos[1] = a->pos[1] + a->unkD1C;
        a->unkD1C = a->unkD1C + a->unkD0;
        lim = a->unkD20[2];
        if (a->pos[1] <= lim) {
            a->pos[1] = lim;
        }
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            a->act[2]++;
            func_006F7500(a, 7, 20.0f);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 2:
        a->pos[1] = a->pos[1] + a->unkD1C;
        a->unkD1C = a->unkD1C + a->unkD0;
        lim = a->unkD20[2];
        if (a->pos[1] <= lim) {
            a->pos[1] = lim;
        }
        if (!(a->unkD1C < 1.0f)) {
            func_006F7030(a, 1, 8);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Action handler: step 0 sets a one second timer, step 1 counts it down while fading byte 0xCE7, then switches the player row to state 4 or 1 and calls func_006590A0. */
void func_00657BE0(ActorF2 *a) {
    s16 left;
    s32 time;
    s32 slot;

    a->unk32 = 0xFF;
    a->unk546 |= 4;
    a->unkCB0 |= 0x301;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk540 = 0;
        time = 0x3C / D_24B1D0;
        a->unk12 = time;
        a->unkE = time;
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            if (a->unkC55 != 0 && a->unk5 == 1) {
                a->unkC48 = 4;
                slot = a->unkBB0;
                D_0071A05A[slot * 0x60] = 4;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot, 4);
                func_006590A0(a, 5, 3);
            } else {
                ((ActorAltF2 *)a)->unkBBB = 0;
                a->unkC48 = 1;
                slot = a->unkBB0;
                D_0071A05A[slot * 0x60] = 1;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot, 1);
                func_006590A0(a, 5, 0);
            }
        } else {
            a->unkCE7 = (a->unkE * 0xFF) / a->unk12;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(a, 1.0f);
}

/* Action handler: steps 0xFF and 0 start the actor's motion with a timer from D_24B1D0, step 1 plays the animation and calls func_0069E9E0 when the timer ends. */
void func_0069C870(ActorF2 *a) {
    u8 ticks;
    s16 left;
    f32 start;
    f32 blend;

    a->unkD89 = 1;
    switch (a->act[2]) {
    case 0xFF:
        a->act[2] = 1;
        a->unk115 |= 1;
        ticks = D_24B1D0;
        a->unkE = 0x3C / ticks;
        if (a->unk1F2 == 0x64 || a->unk1F2 == 0x65) {
            start = 58.0f;
            blend = 10.0f;
        } else {
            start = 0.0f;
            blend = 20.0f;
            a->unkE += (s16)(0x3A / ticks);
        }
        func_0069F480(a, 0, 0, start, blend);
        a->unkC54 = 0x3D;
        break;
    case 0:
        a->act[2] = 1;
        a->unk115 |= 1;
        if (a->unk1F2 == 0x64 || a->unk1F2 == 0x65) {
            start = 58.0f;
        } else {
            start = 0.0f;
        }
        func_0069F480(a, 0, 0, start, 10.0f);
        break;
    case 1:
        D_24B1FC = tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            func_0069E9E0(a, 3);
        }
        break;
    }
}

/* Action handler: starts motion 0x1A or 0x16 by the actor's step 1, then plays the animation until its flag 0x40 is set and moves on to func_0069E9E0 or the next action. */
void func_0069DA30(ActorF2 *a) {
    switch (a->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(a, a->kind);
    case 0xFF:
        or_primary_animation_track_flags_82(a);
        if (a->act[1] == 3) {
            func_0069F480(a, 0x1A, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        } else {
            func_0069F480(a, 0x16, 0, 0.0f, 5.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        }
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x3E;
        }
        a->act[2] = 1;
        a->unk10 = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(a, a->unkC47);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (a->unk1F1 & 0x40) {
            if (a->unkD85 != 0 && func_0069F630(a, a->unkD87) != 0) {
                a->act[0] = 1;
                a->act[1] = 5;
                a->act[2] = 0xFF;
                a->act[3] = 0;
                *(Vec3 *)a->unkC60 = *(Vec3 *)((ActorAltF2 *)a)->unkD30;
                a->unkD7A = a->unk540 - 0x4B0;
            } else {
                if (a->unkCB0 & 0x20) {
                    a->unkC54 = 0x58;
                }
                func_0069E9E0(a, 0);
            }
        }
        break;
    }
}

/* Action handler like func_006F3350 that starts motion 5 or 0x1B at random. */
void func_006F3760(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (func_001ADEF0(1) & 1) {
            func_006F7500(a, 5, 0.0f);
        } else {
            func_006F7500(a, 0x1B, 0.0f);
        }
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if (a->unk12 != 0) {
            func_006F6E50(a);
            break;
        }
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 2) {
            func_006F6CE0(a);
            break;
        }
        if (Thing_PickTarget(a, 0xFA) != 0) {
            a->act[2]++;
            a->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(a->unkCA2);
        }
        break;
    case 2:
        if (a->unk12 != 0) {
            func_006F6E50(a);
        } else {
            left = a->unkC - 1;
            a->unkC = left;
            if (left < 0) {
                if (Thing_PickTarget(a, 0xFA) != 0) {
                    func_006F6E50(a);
                } else {
                    a->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Action handler: step 0 starts motion 3 unless it already plays, step 1 counts down a timer of 0x78 over D_24B1D0, step 2 waits for the animation or func_0069F7A0 and calls func_0069E9E0. */
void func_0069B9C0(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    default:
        return;
    case 0xFF:
    case 0:
        if (D_0073C536[0] != a->unk1F2) {
            or_primary_animation_track_flags_82(a);
            func_0069F480(a, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate(a, 1.0f);
        }
        a->unkC = 0x78 / D_24B1D0;
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x3B;
        }
        a->act[2] = 1;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->unkC - 1;
        a->unkC = left;
        if (left <= 0) {
            a->act[2]++;
            a->unk115 |= 1;
            func_0069F480(a, 4, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0 || func_0069F7A0(a, 34.0f) != 0) {
            func_0069E9E0(a, 0);
        }
        break;
    }
}
