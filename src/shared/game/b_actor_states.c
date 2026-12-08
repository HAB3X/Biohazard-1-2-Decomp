/* GAME.BIN: actor state choosers and the phase loops that scan the four players */

#include "common.h"
#include "ver.h"
#include "thing.h"

u16 func_001ADEF0(s32 n);
void init_action_wait_timers(Thing *t);

typedef struct {
    u8 pad[VER(0xBA0, 0xBB8)];
    u8 mode;
    u8 padBA1[VER(0xBE8, 0xC00) - VER(0xBA1, 0xBB9)];
    u8 prev0;
    u8 prev1;
    u8 padBEA[VER(0xC36, 0xC54) - VER(0xBEA, 0xC02)];
    s8 event;
} SubstateView;

extern u8 D_00476DD0[];
extern s16 D_0023BF30;
extern f32 D_0023BF20;

s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);
void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_actor_state_one_pattern_with_health_weighted_rejection(Thing *t);

typedef struct {
    u8 pad[VER(0xD10, 0xD28)];
    s16 found;
    s16 cooldown;
    u8 padD14[VER(0xD26, 0xD3E) - VER(0xD14, 0xD2C)];
    s8 slot;
} ProbeView;

void choose_actor_6d_random_primary_one_substate_candidate(Thing *t) {
    SubstateView *v = (SubstateView *)t;

    v->prev0 = t->act[0];
    v->prev1 = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] == 2) {
        v->mode = func_001ADEF0(1) & 1;
    } else {
        v->mode = func_001ADEF0(1) % 3;
    }
    t->act[0] = 1;
    t->act[1] = v->mode;
    init_action_wait_timers(t);
    v->event = 7;
}

s8 func_00659E20(Thing *t) {
    ProbeView *v = (ProbeView *)t;
    u8 *p;

    if (v->cooldown > 0) {
        v->cooldown--;
        return -1;
    }
    p = D_00476DD0;
    t->rot[1] ^= -0x8000;
    for (D_0023BF30 = 0; D_0023BF30 < 4; D_0023BF30++) {
        if (gate_related_actor_admission_by_room_owner_authority_candidate(t, p, 0x5550, 0x35, 500.0f)) {
            v->found = 1;
            v->cooldown = 0xB4;
            v->slot = D_0023BF30;
            t->rot[1] ^= -0x8000;
            return D_0023BF30;
        }
        p += VER(0x10E0, 0x1100);
    }
    t->rot[1] ^= -0x8000;
    return -1;
}

void func_006563B0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        FIELD(t, s8, VER(0xC36, 0xC54)) = 0x43;
    case 0:
        t->act[2] = 1;
        for (D_0023BF30 = 0; D_0023BF30 < FIELD(t->anims, u8, 1); D_0023BF30++) {
            FIELD((u8 *)t + (D_0023BF30 << 5), s8, 0x1FF) = 0;
        }
        if (FIELD(t, u16, 0x1F2) != 0x6E) {
            func_00658760(t, 0, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_actor_state_one_pattern_with_health_weighted_rejection(t);
        }
        break;
    }
}

void func_00656820(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        FIELD(t, s8, VER(0xC36, 0xC54)) = 0x43;
    case 0:
        t->act[2] = 1;
        for (D_0023BF30 = 0; D_0023BF30 < FIELD(t->anims, u8, 1); D_0023BF30++) {
            FIELD((u8 *)t + (D_0023BF30 << 5), s8, 0x1FF) = 0;
        }
        if (FIELD(t, u16, 0x1F2) != 0x69) {
            func_00658760(t, 1, 0, 0.0f, 15.0f);
            break;
        }
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_0023BF20) > 0) {
            select_actor_state_one_pattern_with_health_weighted_rejection(t);
        }
        break;
    }
}

void tick_wait_then_pick_pattern_b(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        FIELD(t, s8, VER(0xC36, 0xC54)) = 0x43;
    case 0:
        t->act[2] = 1;
        for (D_0023BF30 = 0; D_0023BF30 < FIELD(t->anims, u8, 1); D_0023BF30++) {
            FIELD((u8 *)t + (D_0023BF30 << 5), s8, 0x1FF) = 0;
        }
        if (FIELD(t, u16, 0x1F2) != 0x69) {
            func_00658760(t, 1, 0, 0.0f, 15.0f);
            break;
        }
    case 1:
        if (tick_actor_animation_tracks_candidate(t, (D_0023BF20 >= 1.0f))) {
            select_actor_state_one_pattern_with_health_weighted_rejection(t);
        }
        break;
    }
}
