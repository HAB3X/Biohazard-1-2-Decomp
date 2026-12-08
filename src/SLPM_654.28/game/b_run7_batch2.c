/* GAME.BIN (File 1 only) */

#include "common.h"
#include "ver.h"
#include "thing.h"

void func_00678E60(Thing *t, s32 motion, s8 mode);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);

extern Vec3 D_006E5548;
extern Vec3 D_006E5568;
extern Vec3 D_006FBB58;
extern f32 D_00239E18;
extern u8 D_0023BF7C;
extern u32 D_0048AD90[];
typedef struct {
    s32 v;
    u8 pad[0x5C];
} I60;
extern I60 D_0071A040[];
extern I60 D_0071A048[];
void flvecRotY(f32 angle, f32 *v);
void EvFlag_PutAsOurs(s32 id, s32 on);
void Npc_WalkTo(void *n, f32 *to);
f32 Char_GetDistance(void *o, f32 *pos);
void advance_room_route_script_phase_and_clear_local_subphase_state_candidate(void *o);

/* Waits for the partner to reach state 0xB0, then starts motion 0x6F at a spot beside it; times out to action 2,
   substate 7. */
void func_0066CB30(Thing *t) {
    Vec3 v;
    Thing *p;
    s16 n;

    p = t->target;
    if (FIELD(p, u8, 0x54F) == 0xB0) {
        t->act[2]++;
        func_00678E60(t, 0x6F, 0);
        v = D_006E5568;
        flvecRotY(D_00239E18 * (f32)(s32)FIELD(t, u16, 0x92) / 65536.0f, &v.x);
        t->pos[0] = v.x + D_0071A040[t->set].v;
        t->pos[2] = v.z + D_0071A048[t->set].v;
        FIELD(p, s8, 0xB1E) = 0x62;
        return;
    }
    n = FIELD(t, s16, 0x10) - 1;
    FIELD(t, s16, 0x10) = n;
    if (n <= 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 7);
    }
}

typedef struct {
    u8 pad[0xFB7];
    u8 mode;
    s8 sub;
    u8 padFB9[0x1124 - 0xFB9];
    Vec3 goal;
} GoalView;
/* Walks the NPC to a fixed position and, once it is within 50 units, moves the room script on. */
void approach_scenario29_fixed_position(Thing *t) {
    GoalView *g = (GoalView *)t;
    Vec3 v;

    v = D_006FBB58;
    g->goal.x = v.x;
    g->goal.y = v.y;
    g->goal.z = v.z;
    Npc_WalkTo(t, &g->goal.x);
    if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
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
    if (50.0f <= Char_GetDistance(t, &g->goal.x)) {
        return;
    }
    advance_room_route_script_phase_and_clear_local_subphase_state_candidate(t);
}
