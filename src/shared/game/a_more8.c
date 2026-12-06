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
s32 tick_animation_and_report_timer_expiry_for_motion_three_else_tick_result(Thing *t);

void service_category_nine_idle_motion_and_expiring_wait(Thing *t) {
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

void service_category_nine_ce7_selected_motion_sequence_until_ff_terminator(Thing *t) {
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
        if (tick_animation_and_report_timer_expiry_for_motion_three_else_tick_result(t)) {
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
        if (!(FIELD(t, f32, 0x1E4) < 70.0f)) {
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
