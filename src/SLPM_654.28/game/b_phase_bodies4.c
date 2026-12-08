/* GAME.BIN (File 1 only): the first phase bodies of the phase dispatchers (fourth pass) */

#include "common.h"
#include "thing.h"

typedef struct {
    u8 v;
    u8 pad[0x5F];
} B60;

typedef struct {
    s16 v;
    u8 pad[0x5E];
} S60;

extern B60 D_0071A075[];
extern B60 D_0071A054[];
extern S60 D_0071A06E[];
extern s16 D_006E56E0[];

void create_three_model_works(Thing *t, s32 n);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
s32 dispatch_interaction_update_mode_zero_through_five_adapter_candidate(s32 mode, s32 a, Thing *t);

typedef struct {
    u8 pad[0xB98];
    u8 idx;
} IdxView;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad[4];
} Rec0A;

typedef struct {
    u8 pad0[0x38];
    Vec3 pos;
    u8 pad1[0xBAF - 0x44];
    u8 point;
    u8 pad1b[0xC44 - 0xBB0];
    Vec3 next;
    u8 pad2[0xC9B - 0xC50];
    s8 node;
    u8 pad2b[0xD58 - 0xC9C];
    s8 slot;
    u8 pad3[0xD6C - 0xD59];
    Vec3 goal;
} TableDestView;

extern Rec0A *D_0023AD68[2];

s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);

extern u16 D_006E5280[];

void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);

typedef struct {
    u8 pad[0xD62];
    s16 motion;
} MotionView;

/* Shows the actor at its saved position and starts the walking motion for its slope. */
void func_006759F0(Thing *t) {
    IdxView *v = (IdxView *)t;
    s8 dir;

    t->act[2]++;
    t->visible = 1;
    if (D_0071A075[v->idx].v & 8) {
        create_three_model_works(t, 3);
    }
    dispatch_interaction_update_mode_zero_through_five_adapter_candidate(2, (D_0071A054[v->idx].v - 0x10) & 0xFF, t);
    FIELD(t, s16, 0x92) = FIELD(t, s32, 0xAC8);
    *(Vec3 *)&t->pos[0] = *(Vec3 *)&FIELD(t, f32, 0xABC);
    dir = FIELD(t, s8, 0xD45);
    if (dir == 1) {
        FIELD(t, u8, 0xD7C) = 1;
        func_00678E60(t, 0xC, 0);
    } else if (dir == -1) {
        FIELD(t, u8, 0xD7C) = 2;
        func_00678E60(t, 0xE, 0);
    } else {
        FIELD(t, u8, 0xD7C) = 0;
        func_00678E60(t, 8, 0);
    }
    activate_actor_animation_track_banks(t);
    t->unkE = D_006E56E0[D_0071A06E[v->idx].v];
}

/* Takes the next point of the actor's route table as its goal, checks the path and starts the walking motion. */
void func_00668BE0(Thing *t) {
    TableDestView *v = (TableDestView *)t;
    Rec0A *r;
    s32 hit;
    Vec3 a;
    Vec3 b;

    t->act[2]++;
    if (v->slot < 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    r = D_0023AD68[v->slot];
    v->goal.x = r[v->point].x;
    v->goal.y = r[v->point].y;
    v->goal.z = r[v->point].z;
    a = v->pos;
    b = v->goal;
    a.y += 20.0f;
    b.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&a.x, &b.x, 0x20FFFF, 0, &hit) == 1) {
        v->node = Nav_NextPoint(&v->next, &v->goal, &v->pos);
    } else {
        v->next = v->goal;
    }
    func_00678E60(t, 8, 0);
    activate_actor_animation_track_banks(t);
    FIELD(t, u8, 0xC37) = 1;
}

/* Picks the actor's next motion from a table and starts it. */
void func_00666C40(Thing *t) {
    MotionView *m = (MotionView *)t;
    u16 v;

    if (FIELD(t, u8, 0xBE8) == 1 && FIELD(t, u8, 0xBE9) == 0xA) {
        t->act[2] = 2;
        func_00678E60(t, m->motion, 0);
        activate_actor_animation_track_banks(t);
    } else {
        v = D_006E5280[FIELD(t, s16, 0xC) + FIELD(t, u8, 0xBAD) * 8];
        m->motion = v;
        if ((s16)(s32)v == 5) {
            t->act[2] = 2;
            func_00678E60(t, m->motion, 0);
            activate_actor_animation_track_banks(t);
            FIELD(t, u8, 0xC37) = 0;
        } else {
            t->act[2]++;
            func_00678E60(t, 8, 0);
            activate_actor_animation_track_banks(t);
            FIELD(t, u8, 0xC37) = 1;
        }
    }
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 0, FIELD(t, s8, 0xB9D));
}
