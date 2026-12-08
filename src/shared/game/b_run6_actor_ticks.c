/* GAME.BIN: interaction turn, motion cycle and rotate steps */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern f32 D_00239E18;
extern Vec3 D_006E56B8;

void flvecRotY(f32 angle, f32 *v);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s16 turn, s16 step);

/* Rotates a 40-unit sideways offset by the actor's interaction facing and stores it in the actor's vector. */
void rotate_local_forty_unit_x_offset(Thing *t) {
    Vec3 off = D_006E56B8;

    flvecRotY(D_00239E18 * (f32)(s32)FIELD(t, u16, 0xAC8) / 65536.0f, &off.x);
    FIELD(t, Vec3, 0xCC) = off;
}

/* Turns the actor toward its interaction facing and, when it is there, moves to the next phase. */
void turn_to_interaction_yaw(Thing *t) {
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, FIELD(t, s32, 0xAC8) - t->rot[1], VER(0x80, 0x800)) != 0) {
        t->act[2]++;
        FIELD(t, Vec3, 0x38) = FIELD(t, Vec3, VER(0xD48, 0xD60));
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}
