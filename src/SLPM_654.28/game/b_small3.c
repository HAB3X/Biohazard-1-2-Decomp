/* GAME.BIN (File 1 only): small functions of the actors, jobs and the text bank (third pass) */

#include "common.h"
#include "options.h"
#include "thing.h"
#include "gamedecl.h"
#include "job.h"

extern u32 D_0048AD90[];
extern void (*D_006E4CF0[])(Thing *t);
extern void (*D_0023B240[2])(Thing *t);
extern void (*D_0023B3A0[2])(Thing *t);
extern u8 *D_0023C028;

void func_00604750(Thing *t, f32 c, s32 a, f32 d, u8 b);
s32 Thing_PickTarget(Thing *t, s32 range);
void request_bank1_sound_no_owner(s32 pos, s32 id);
void Job_Clear(void *j);
void func_006D3980(void);
s32 func_006D3B60(Thing *t);

extern void (*D_00709240[])(Thing *t);

s32 build_up_alignment_quaternion_for_one_or_two_modes_candidate(u8 *a, u8 *b, s8 mode);
s32 consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0069FC90(u8 *o);

typedef struct {
    u8 pad0[0xFB7];
    u8 unkFB7;
    u8 unkFB8;
    u8 pad1[0xFCF - 0xFB9];
    u8 unkFCF;
    u8 unkFD0;
    u8 unkFD1;
    u8 unkFD2;
    u8 unkFD3;
} RouteView;

/* Picks the actor's target and runs the handler for its current substate. */
void func_00664D00(Thing *t) {
    if (t->unkB9C != 1) {
        func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, t->unkD55);
    }
    Thing_PickTarget(t, 0xFA0);
    D_006E4CF0[t->unk4](t);
}

/* Tracks the actor's target and runs the handler for its current substate. */
void tick_actor_6edec0_primary_one_tracking(Thing *t) {
    if (t->unkB9C != 1) {
        func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, t->unkD55);
    }
    Thing_PickTarget(t, 0xFA0);
    D_0023B240[t->act[1]](t);
}

/* Job step: waits for scene flag 0x8000, plays sound 0x38 once and ends the job. */
void wait_actor_category_twenty_scene_flag(Job *j) {
    switch (j->step) {
    case 0:
        if (D_0048AD90[0] & 0x8000) {
            request_bank1_sound_no_owner(0, 0x38);
            j->step = 1;
        }
        break;
    case 1:
        Job_Clear(j);
        break;
    }
}

/* Copies the target's position into the actor and runs the handler for its substate; ends the actor's task when it
   has no target. */
void func_006D20F0(Thing *t) {
    if ((D_0023C028 = FIELD(t, u8 *, 0x24)) == NULL) {
        func_006D3980();
        return;
    }
    *(Vec3 *)&FIELD(t, f32, 0xC44) = *(Vec3 *)(D_0023C028 + 0x38);
    D_0023B3A0[t->act[1]](t);
}

/* Picks the actor's target and, when found, ends it; otherwise sets the stop bit and runs the handler for the
   actor's substate. */
void func_006D1150(Thing *t) {
    if (Thing_PickTarget(t, 0xFA) != 0) {
        func_006D3B60(t);
        return;
    }
    t->parts[33] |= 1;
    D_00709240[t->act[1]](t);
}

/* Copies the actor's position into its matrix when it is in action 1, substate 7, and rebuilds its up-direction
   alignment. */
void refresh_actor_6d_alignment_quaternion_and_commit_movement_candidate(Thing *t) {
    if (t->act[0] == 1 && t->act[1] == 7) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate((u8 *)t + 0xD18, (u8 *)t + 0xD00, FIELD(t, s8, 0xBA3));
    consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0069FC90((u8 *)t);
}

/* Clears the actor's counters and command bytes, puts it in action 0 and shows it. */
void initialize_room_route_command_state_one(Thing *t) {
    RouteView *v = (RouteView *)t;

    v->unkFD3 = 0;
    v->unkFD2 = 0;
    v->unkFD1 = 0;
    v->unkFD0 = 0;
    t->act[0] = 0;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    v->unkFB8 = 0;
    v->unkFB7 = 0;
    v->unkFCF = 1;
    if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
        if (v->unkFB7 != 0) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->unkFB8 = 0;
        }
        v->unkFB7 = 0;
        t->visible = 1;
    }
}

/* Clears the actor's counters and command bytes, puts it in action 0 and shows it. */
void initialize_room_route_command_reset(Thing *t) {
    RouteView *v = (RouteView *)t;

    v->unkFD3 = 0;
    v->unkFD2 = 0;
    v->unkFD1 = 0;
    v->unkFD0 = 0;
    t->act[0] = 0;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    v->unkFB8 = 0;
    v->unkFB7 = 0;
    v->unkFCF = 1;
    if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
        if (v->unkFB7 != 0) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->unkFB8 = 0;
        }
        v->unkFB7 = 0;
        t->visible = 1;
    }
}

/* Clears the actor's counters and command bytes, puts it in action 0 and shows it. */
void initialize_room_route_reset(Thing *t) {
    RouteView *v = (RouteView *)t;

    v->unkFD3 = 0;
    v->unkFD2 = 0;
    v->unkFD1 = 0;
    v->unkFD0 = 0;
    t->act[0] = 0;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    v->unkFB8 = 0;
    v->unkFB7 = 0;
    v->unkFCF = 1;
    if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
        if (v->unkFB7 != 0) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->unkFB8 = 0;
        }
        v->unkFB7 = 0;
        t->visible = 1;
    }
}
