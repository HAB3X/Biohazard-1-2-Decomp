#include "common.h"
#include "ver.h"
#include "thing.h"
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
extern Vec3 D_00726A90;
extern Vec3 D_00726AE0;
extern f32 D_2492E0;
void flvecRotY(f32 angle, f32 *dst, f32 *src);
void func_00678E60(Thing *t, s32 motion, s8 mode);
typedef struct {
    u8 pad[0xBB0];
    u8 slot;
} SlotView;
extern u8 D_00386310[];
void func_00678E60(Thing *t, s32 motion, s8 mode);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void decay_two_actor_incline_response_halves_toward_zero_by_sign_mode_candidate(Thing *t);

void f2_func_0067D8B0(Thing *t);
void func_0067E430(Thing *t);
void func_00679C40(Thing *t);
void func_0067A520(Thing *t);

/* Starts motion 0x14 and clears the actor's owner mark, then returns it to action 1 when the animation ends. */
void f2_func_0067D8B0(Thing *t) {
    SlotView *v = (SlotView *)t;

    FIELD(t, s16, 0x546) = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_00679370(t, 0x14, 0);
        tick_actor_animation_tracks_candidate(t, 0.0f);
        D_00386310[v->slot] = 0xFF;
        t->unkC2E = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkBA3 = 0;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
        } else if (t->unkD45 != 0 && !(t->layers[0].unk0 <= 90.0f)) {
            decay_two_actor_incline_response_halves_toward_zero_by_sign_mode_candidate(t);
        }
        break;
    }
}

/* Starts motion 0x14 and clears the actor's owner mark, then returns it to action 1 when the animation ends. */
void func_0067E430(Thing *t) {
    SlotView *v = (SlotView *)t;

    FIELD(t, s16, 0x546) = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_00678E60(t, 0x14, 0);
        tick_actor_animation_tracks_candidate(t, 0.0f);
        D_00386310[v->slot] = 0xFF;
        t->unkC2E = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkBA3 = 0;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
        } else if (t->unkD45 != 0 && !(t->layers[0].unk0 <= 90.0f)) {
            decay_two_actor_incline_response_halves_toward_zero_by_sign_mode_candidate(t);
        }
        break;
    }
}

/* Snaps the actor to a spot beside its target while its animation plays, then starts motion 0x2E. */
void func_00679C40(Thing *t) {
    Thing *other = t->target;
    Vec3 off = D_00726A90;

    flvecRotY(D_2492E0 * (f32)(s32)FIELD(t, u16, 0x92) / 65536.0f, &off.x, &off.x);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2] = 6;
        func_00678E60(t, 0x2E, 0);
    }
}

/* Snaps the actor to a spot beside its target while its animation plays, then starts motion 0x2E. */
void func_0067A520(Thing *t) {
    Thing *other = t->target;
    Vec3 off = D_00726AE0;

    flvecRotY(D_2492E0 * (f32)(s32)FIELD(t, u16, 0x92) / 65536.0f, &off.x, &off.x);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2] = 6;
        func_00678E60(t, 0x2E, 0);
    }
}
