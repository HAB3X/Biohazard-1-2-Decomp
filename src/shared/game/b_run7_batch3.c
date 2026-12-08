/* GAME.BIN (both games) */

#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

typedef struct {
    f32 speed;
    u8 pad[8];
} Speed12;

extern Speed12 D_006F4DC8[];
extern Vec3 D_006FD158;
extern Vec3 D_006FD168;
extern u8 D_0023BF7C;
void activate_actor_animation_track_banks(Thing *t);
void flvecApplyMat33_2(f32 *v, f32 *m);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void func_005524F0(Thing *t, f32 *m, f32 *pos, s16 *rot, s32 a, s32 b);
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
void choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(Thing *t);
void choose_actor_6d_random_primary_one_substate_candidate(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 range);

/* While the actor has a target, plays motion 9, then chooses its next peer interaction; at frame 16 spawns an
   effect from the model. */
void func_0069DEA0(Thing *t) {
    Vec3 v;
    u8 step;
    u8 row;

    if (t->target != NULL) {
        step = t->act[2];
        switch (step) {
        case 0:
            t->act[2] = step + 1;
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 9, 0.0f);
            t->parts[33] &= 0xFE;
            break;
        case 1:
            row = t->unkBA1;
            if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[row].speed) > 0) {
                choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
                t->unk12 = 0x12C / D_0023BF7C;
            }
            if (t->layers[0].unk0 == 16.0f) {
                v = D_006FD158;
                flvecApplyMat33_2(&v.x, t->mtx);
                func_003404F0(&v.x, &v.x, (f32 *)(FIELD(t->model, s32, 0x860) + 0x30));
                func_005524F0(t, t->mtx, &v.x, t->rot, VER(0xC, 7), 0);
            }
            break;
        }
    }
}

/* While the actor has a target, plays motion 0xB, then chooses its next peer interaction; at frame 30 spawns an
   effect from the model. */
void advance_actor_6d_descriptor_eleven(Thing *t) {
    Vec3 v;
    u8 step;
    u8 row;

    if (t->target != NULL) {
        step = t->act[2];
        switch (step) {
        case 0:
            t->act[2] = step + 1;
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0xB, 0.0f);
            t->parts[33] &= 0xFE;
            break;
        case 1:
            row = t->unkBA1;
            if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[row].speed) > 0) {
                choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
                t->unk12 = 0x12C / D_0023BF7C;
            }
            if (t->layers[0].unk0 == 30.0f) {
                v = D_006FD168;
                flvecApplyMat33_2(&v.x, t->mtx);
                func_003404F0(&v.x, &v.x, (f32 *)(FIELD(t->model, s32, 0x860) + 0x30));
                func_005524F0(t, t->mtx, &v.x, t->rot, VER(0xC, 7), 0);
            }
            break;
        }
    }
}

/* Plays the idle motion, counts down the actor's wait and reacts when a target appears. */
void advance_actor_6cf0c0_idle_wait(Thing *t) {
    u8 step;
    s16 n;

    step = t->act[2];
    switch (step) {
    case 0:
        t->act[2] = step + 1;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = t->unkE - 1;
            t->unkE = n;
            if (n <= 0) {
                choose_actor_6d_random_primary_one_substate_candidate(t);
            }
        } else {
            if (t->unk12 == 0 && Thing_PickTarget(t, 0xFA) != 0) {
                choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
            }
        }
        break;
    }
}

/* Plays a turning motion and turns the actor a fixed step each frame, then chooses its next state when the wait
   ends. */
void advance_actor_6cf0c0_random_direction(Thing *t) {
    u8 step;
    s16 n;

    step = t->act[2];
    switch (step) {
    case 0:
        t->act[2] = step + 1;
        if (t->act[3] != 0) {
            FIELD(t, s16, 0x9A) = D_0023BF7C * -0xCC;
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 7, 0.0f);
        } else {
            FIELD(t, s16, 0x9A) = D_0023BF7C * 0xCC;
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 8, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        t->rot[1] = t->rot[1] + FIELD(t, s16, 0x9A);
        n = t->unkE - 1;
        t->unkE = n;
        if (n < 0) {
            choose_actor_6d_random_primary_one_substate_candidate(t);
        } else if (t->unk12 == 0 && Thing_PickTarget(t, 0xFA) != 0) {
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

