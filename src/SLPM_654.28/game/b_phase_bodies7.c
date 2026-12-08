/* GAME.BIN (File 1 only): the first phase bodies of the phase dispatchers (seventh pass: chase and walk starts) */

#include "common.h"
#include "thing.h"

extern f32 D_006F4DC4[];
extern s8 D_006E5230[];

void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 restart);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s32 step);

typedef struct {
    u8 pad0[0xC40];
    f32 rate;
    f32 next[3];
    u8 pad1[0xD62 - 0xC50];
    s16 motion;
} MotionView;

/* Picks the actor's next motion from a table and starts it, or keeps chasing at a faster rate when it came from
   the chase state. */
void func_00666140(Thing *t) {
    MotionView *m = (MotionView *)t;
    s8 v;
    u8 k;

    m->rate = 1.5f;
    if (FIELD(t, u8, 0xBE8) == 1 && FIELD(t, u8, 0xBE9) == 4) {
        t->act[2] = 2;
        k = t->unkBA1;
        tick_actor_animation_tracks_candidate(t, m->rate * D_006F4DC4[k * 3]);
        FIELD(t, u8, 0xC9D) = 0;
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
        turn_actor_toward_world_position_with_bounded_step_candidate(t, m->next, t->unkBDA);
        return;
    }
    v = D_006E5230[FIELD(t, u8, 0xBAC) * 8 + FIELD(t, s16, 0xC)];
    m->motion = v;
    if (v == 5) {
        t->act[2] = 2;
        func_00678E60(t, m->motion, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 0;
    } else {
        t->act[2]++;
        func_00678E60(t, 8, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 1;
    }
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
}

/* Picks the actor's next motion from a table and starts it, or keeps chasing at a faster rate when it came from
   the chase state. */
void func_006685A0(Thing *t) {
    MotionView *m = (MotionView *)t;
    s8 v;
    u8 k;
    u8 *p;

    m->rate = 1.5f;
    if (FIELD(t, u8, 0xBE8) == 1 && FIELD(t, u8, 0xBE9) == 0x13) {
        t->act[2] = 2;
        k = t->unkBA1;
        tick_actor_animation_tracks_candidate(t, m->rate * D_006F4DC4[k * 3]);
        p = FIELD(t, u8 *, 0x24);
        *(Vec3 *)m->next = *(Vec3 *)(p + 0x38);
        turn_actor_toward_world_position_with_bounded_step_candidate(t, m->next, t->unkBDA);
        return;
    }
    v = D_006E5230[FIELD(t, u8, 0xBAC) * 8 + FIELD(t, s16, 0xC)];
    m->motion = v;
    if (v == 5) {
        t->act[2] = 2;
        func_00678E60(t, m->motion, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 0;
    } else {
        t->act[2]++;
        func_00678E60(t, 8, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 1;
    }
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
}
