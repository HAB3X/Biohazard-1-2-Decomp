/* GAME.BIN (File 1 only): actor routines near-misses closed in run 11 (0x68BAF0 to 0x6D3800) */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    Vec3 v[5];
} Pos5;
typedef struct {
    u8 pad[0xFB7];
    u8 held;
    s8 heldB;
} HeldView;
typedef struct {
    u8 pad[0x1124];
    Vec3 goal;
} GoalView;

extern Pos5 D_006FB800;
extern Vec3 D_00708320[];
extern s16 D_00708390[];
extern s32 D_007083B0[];
extern s16 D_0070950A[];

void Npc_WalkTo(Thing *t, f32 *pos);
f32 Char_GetDistance(void *a, void *b);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Thing *t, u8 kind);
void advance_class64_script_phase_and_clear_local_subphase_state_candidate(Thing *t);
void spawn_yaw_pair_and_surface_adjusted_effect3e_candidate(Vec3 *pos, s32 yaw, s32 arg);
void Job_Clear(void *j);
void flmatInit33(f32 *m, s32 a);

/* Walks to one of five fixed script positions chosen by idx; when within 100 units, publishes the
   transition message and advances the class 64 script phase. */
void steer_motion_seven_to_indexed_class64_script_position_and_advance_candidate(Thing *t, s32 idx) {
    Pos5 p = D_006FB800;
    HeldView *v = (HeldView *)t;
    GoalView *g = (GoalView *)t;

    g->goal.x = p.v[idx].x;
    g->goal.y = p.v[idx].y;
    g->goal.z = p.v[idx].z;
    Npc_WalkTo(t, (f32 *)&p.v[idx]);
    if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
        if (v->held != 7) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->heldB = 0;
        }
        v->held = 7;
        t->visible = 1;
    }
    /* match: the guard is written `100.0f > distance` (c.le.s with the constant first, branch over the calls); `distance < 100.0f` makes c.lt.s/bc1f. */
    if (100.0f > Char_GetDistance(t, &g->goal)) {
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(t, 1);
        advance_class64_script_phase_and_clear_local_subphase_state_candidate(t);
        return;
    }
}

/* Spawns the effect for each of the five optional slot indices (1-based) a job carries, then clears the job. */
void emit_actor_category_seven_five_optional_positioned_effects_candidate(s32 *j) {
    s32 i;
    s32 n;
    s32 k;

    for (i = 0; i < 5; i++) {
        n = j[0x60 / 4 + i];
        if (n != 0) {
            k = n - 1;
            spawn_yaw_pair_and_surface_adjusted_effect3e_candidate(&D_00708320[k], D_00708390[k], D_007083B0[k]);
        }
    }
    Job_Clear(j);
}

/* Turns the actor a quarter turn and re-initialises the matrix when its motion time is between
   240 and 770 frames and the motion matches D_0070950A[0]. */
void adjust_actor_6f18a0_yaw_during_motion_65_frame_window_candidate(Thing *t) {
    f32 f;

    if (D_0070950A[0] == FIELD(t, u16, 0x1F2)) {
        f = FIELD(t, f32, 0x1E4);
        if (!(f < 240.0f) && f <= (f32)0x302) {
            t->rot[1] += 0x4000;
            flmatInit33((f32 *)(FIELD(FIELD(t, u8 *, 0x34), u8 *, 0x824) + 0x40), D_0070950A[0]);
            return;
        }
    }
}

/* The same body as adjust_actor_6f18a0_yaw_during_motion_65_frame_window_candidate, for another actor kind. */
void func_006D3800(Thing *t) {
    f32 f;

    if (D_0070950A[0] == FIELD(t, u16, 0x1F2)) {
        f = FIELD(t, f32, 0x1E4);
        if (!(f < 240.0f) && f <= (f32)0x302) {
            t->rot[1] += 0x4000;
            flmatInit33((f32 *)(FIELD(FIELD(t, u8 *, 0x34), u8 *, 0x824) + 0x40), D_0070950A[0]);
            return;
        }
    }
}
