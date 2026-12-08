#include "common.h"
#include "ver.h"
#include "thing.h"

extern Vec3 D_0073CBC8;
extern Vec3 D_0073CBD8;
void Npc_WalkTo(void *n, f32 *to);
f32 Char_GetDistance(void *o, f32 *pos);
void advance_room_route_script_phase_and_clear_local_subphase_state_candidate(void *o);
typedef struct {
    u8 pad[0xFD3];
    u8 mode;
    s8 sub;
    u8 padFD5[0x113C - 0xFD5];
    Vec3 goal;
} GoalView;
void func_006A4820(Thing *t);
void func_006A4D80(Thing *t);

/* Walks the NPC to a fixed goal and, once it is within 20 units, moves the room script on. */
void func_006A4820(Thing *t) {
    GoalView *g = (GoalView *)t;
    Vec3 v;

    v = D_0073CBC8;
    g->goal.x = v.x;
    g->goal.y = v.y;
    g->goal.z = v.z;
    Npc_WalkTo(t, &g->goal.x);
    if (!(FIELD(t, s32, 0xBB8) & 0x8000000)) {
        if (g->mode != 1) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            g->sub = 0;
        }
        g->mode = 1;
        t->visible = 1;
    }
    if (20.0f <= Char_GetDistance(t, &g->goal.x)) {
        return;
    }
    advance_room_route_script_phase_and_clear_local_subphase_state_candidate(t);
}

/* Walks the NPC to a fixed goal and, once it is within 20 units, moves the room script on. */
void func_006A4D80(Thing *t) {
    GoalView *g = (GoalView *)t;
    Vec3 v;

    v = D_0073CBD8;
    g->goal.x = v.x;
    g->goal.y = v.y;
    g->goal.z = v.z;
    Npc_WalkTo(t, &g->goal.x);
    if (!(FIELD(t, s32, 0xBB8) & 0x8000000)) {
        if (g->mode != 1) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            g->sub = 0;
        }
        g->mode = 1;
        t->visible = 1;
    }
    if (20.0f <= Char_GetDistance(t, &g->goal.x)) {
        return;
    }
    advance_room_route_script_phase_and_clear_local_subphase_state_candidate(t);
}
