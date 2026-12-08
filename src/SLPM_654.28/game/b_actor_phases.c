/* GAME.BIN (File 1 only): actor phase functions of the roster actors (6c, 6d, 6edec0) and the fixed scene sound tasks */

#include "common.h"
#include "thing.h"
#include "ver.h"

extern Vec3 D_006FD758;
extern Vec3 D_006FD7E0;

u16 func_001ADEF0(s32 n);
void request_bank2_sound_remapped(Vec3 *pos, s32 a);
void func_005436F0(Thing *t);

typedef struct {
    u8 pad0[8];
    u8 step;
    u8 pad9[3];
    s16 timer;
} TaskView;

typedef struct {
    Vec3 v[2];
} PosPair;

typedef struct {
    s32 id[2];
} IdPair;

extern PosPair D_006FD7A0;
extern IdPair D_0023B188;

void reserve_room_sound_record(s32 id, s32 a, s16 b, f32 *pos);

extern PosPair D_006FD770;

void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void save_actor_6c_state(Thing *t);

typedef struct {
    u8 pad[VER(0xB98, 0xBB0)];
    u8 slot;
} SlotView;

extern u8 D_00386310[];
extern u8 D_0071A075[];

void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
void save_actor_6d_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);
void choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(Thing *t);
void func_006BBB60(Thing *t, s32 a, s32 b);
void func_006BBF30(Thing *t, s32 motion);

/* Every 30 frames plays one of two sounds at a fixed position. */
void task_request_fixed_scene_sound_2e(Thing *t) {
    TaskView *v = (TaskView *)t;
    Vec3 pos = D_006FD758;

    switch (v->step) {
    case 0:
        v->timer = 0;
        v->step++;
    case 1:
        if (v->timer == 0) {
            if (func_001ADEF0(1) & 1) {
                request_bank2_sound_remapped(&pos, 0x2E);
            } else {
                request_bank2_sound_remapped(&pos, 0x2F);
            }
            v->timer = 0x1E;
        } else {
            v->timer--;
        }
        break;
    case 2:
        func_005436F0(t);
        break;
    }
}

/* Every 30 frames plays one of two sounds at a second fixed position. */
void task_request_second_fixed_scene_sound_2e(Thing *t) {
    TaskView *v = (TaskView *)t;
    Vec3 pos = D_006FD7E0;

    switch (v->step) {
    case 0:
        v->timer = 0;
        v->step++;
    case 1:
        if (v->timer == 0) {
            if (func_001ADEF0(1) & 1) {
                request_bank2_sound_remapped(&pos, 0x2E);
            } else {
                request_bank2_sound_remapped(&pos, 0x2F);
            }
            v->timer = 0x1E;
        } else {
            v->timer--;
        }
        break;
    case 2:
        func_005436F0(t);
        break;
    }
}

/* Reserves a room sound record for the actor's side (picked by its unk4 value) at that side's fixed position. */
void func_006A34B0(Thing *t) {
    PosPair pos = D_006FD7A0;
    IdPair ids = D_0023B188;

    reserve_room_sound_record(ids.id[t->unk4], 0, 0, &pos.v[t->unk4].x);
    func_005436F0(t);
}

/* Task step: plays the room sounds that go with the current flag and the actor's variant. */
void task_request_flag_variant_scene_sounds(Thing *t) {
    PosPair pos = D_006FD770;

    if (*(s32 *)0x48AD90 & 0x40000) {
        request_bank2_sound_remapped(NULL, 0x49);
    } else if (t->unk4 == 1) {
        reserve_room_sound_record(0x47, 0, 0, &pos.v[0].x);
    }
    if (t->unk4 == 2) {
        if (*(s32 *)0x48ADD0 & 0x80000) {
            reserve_room_sound_record(0x68, 0, 0, &pos.v[1].x);
        }
    }
    func_005436F0(t);
}

/* Plays motion 0x15 on the actor and, when its animation ends, saves the actor's state. */
void play_actor_6c_motion_15(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x15, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_actor_6c_state(t);
        }
        break;
    }
}

/* Starts motion 0x10 and restores the actor's health, then chooses its next state when the animation ends. */
void advance_actor_6d_descriptor_sixteen(Thing *t) {
    SlotView *v = (SlotView *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x10, 0.0f);
        D_00386310[v->slot] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->unkC2E = 0;
        D_0071A075[v->slot * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 0);
            } else {
                choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
            }
        }
        break;
    }
}

/* Starts motion 0x11 and restores the actor's health, then chooses its next state when the animation ends. */
void advance_actor_6d_descriptor_seventeen(Thing *t) {
    SlotView *v = (SlotView *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x11, 0.0f);
        D_00386310[v->slot] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->unkC2E = 0;
        D_0071A075[v->slot * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 0);
            } else {
                choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
            }
        }
        break;
    }
}

/* Waits for the actor's partner to reach state 0xB0, then starts the next motion; times out after the actor's
   wait. */
void wait_actor_6edec0_link_state_b0(Thing *t) {
    Thing *other = t->target;

    if (FIELD(other, u8, 0x54F) == 0xB0) {
        t->act[2] += 2;
        t->unkE = 3;
        if (t->unkC39 != 0) {
            func_006BBF30(t, 4);
        } else {
            func_006BBF30(t, 7);
        }
        activate_actor_animation_track_banks(t);
        FIELD(other, s8, 0xB1E) = 0x62;
        return;
    }
    if (--FIELD(t, s16, 0x10) <= 0) {
        func_006BBB60(t, 3, 0);
    }
}
