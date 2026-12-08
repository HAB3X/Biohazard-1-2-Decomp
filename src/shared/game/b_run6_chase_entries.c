/* GAME.BIN: chase entry ticks */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    f32 speed;
    f32 mult;
    f32 pad;
} ThingSpeed;

typedef struct {
    u8 pad0[0xA];
    u8 step;
} StepView;

extern ThingSpeed D_006F4DC0[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);

/* Ticks the actor's animation, turns it toward its target and routes it on when it faces the target close by or
   has lost its flag. */
void tick_direct_target_chase_entry(Thing *t) {
    StepView *v = (StepView *)t;
    s16 err;
    s16 lim;
    s8 r;
    Thing *target;
    u8 idx;

    idx = t->unkBA1;
    r = tick_actor_animation_tracks_candidate(t, FIELD(t, f32, VER(0xC40, 0xC5C)) * D_006F4DC0[idx].mult);
    target = FIELD(t, Thing *, 0x24);
    FIELD(t, Vec3, VER(0xC44, 0xC60)) = FIELD(target, Vec3, 0x38);
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), t->unkBDA);
    lim = FIELD(t, u32, VER(0xC8C, 0xCA8)) >> 1;
    err = t->unkBD8;
    if (err >= -lim && err <= lim && t->unkBD4 < 100.0f) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    if (!(t->unkC94 & 0x800)) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    if (r == 1) {
        v->step++;
        func_00678E60(t, FIELD(t, s16, VER(0xD62, 0xD7A)), 0);
        activate_actor_animation_track_banks(t);
    }
}
