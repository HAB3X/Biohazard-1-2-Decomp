/* GAME.BIN: the first phase bodies of the phase dispatchers (third pass: motion starts with positions and routes) */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern u8 D_0023BF7C;

typedef struct {
    s16 v;
    u8 pad[6];
} Rec8;

extern Rec8 D_006E5380[];
extern Rec8 D_006E5382[];
extern Rec8 D_006E5384[];

void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 frame);
u8 func_00679430(void);
void activate_actor_animation_track_banks(Thing *t);
u16 func_001ADEF0(s32 n);
s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(u8 *route, u8 node);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);

typedef struct {
    s32 v;
    u8 pad[0x5C];
} I60;

extern I60 D_0071A040[];
extern I60 D_0071A044[];
extern I60 D_0071A048[];

/* The actor's walk to a destination: its position, the next point on the way and the destination. */
typedef struct {
    u8 pad0[0x38];
    Vec3 pos;
    u8 pad1[VER(0xC44, 0xC60) - 0x44];
    Vec3 next;
    u8 pad2[VER(0xC9B, 0xCB7) - VER(0xC50, 0xC6C)];
    s8 node;
    u8 pad3[VER(0xD6C, 0xD84) - VER(0xC9C, 0xCB8)];
    Vec3 goal;
} DestView;

s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);
void blend_motion_when_requested_differs_but_write_current_id_to520_candidate(Thing *t, s32 motion);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* Starts the actor's motion (re-picking it unless it came from state 6) and a one-second wait. */
void func_006666F0(Thing *t) {
    t->act[2]++;
    if (FIELD(t, u8, VER(0xBE9, 0xBFD)) != 6) {
        FIELD(t, u8, VER(0xC38, 0xC56)) = func_00679430();
    }
    func_00678E60(t, FIELD(t, u8, VER(0xC38, 0xC56)), 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
    FIELD(t, s16, 0xC) = 0x3C / D_0023BF7C;
}

/* Starts motion 0 facing the node of the actor's target, or routes the actor on when it has no target. */
void func_00669960(Thing *t) {
    u8 *p = FIELD(t, u8 *, 0x24);

    t->act[2]++;
    if (p == NULL) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    FIELD(t, s16, 0x9A) = FIELD(t, s16, 0xC);
    Nav_GetNodePos(&FIELD(t, u8, VER(0xC44, 0xC60)), flGetHierarchySI((f32 *)(p + 0x38), 8));
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Moves to the next phase, sets a countdown from a stored value and starts a motion at a random frame. */
void func_006671B0(Thing *t) {
    t->act[2]++;
    t->unkBA3 = 6;
    t->unkE = FIELD(t, u8, VER(0xBB1, 0xBC9)) * 0x1E;
    func_00679280(t, VER(0x61, 0x2F), 0, (f32)(func_001ADEF0(1) % 70));
    activate_actor_animation_track_banks(t);
}

/* Moves to the next phase, copies a target position from a table by the actor's index and starts a motion. */
void func_00668A40(Thing *t) {
    t->act[2]++;
    FIELD(t, f32, VER(0xD6C, 0xD84)) = D_006E5380[t->unkBA7].v;
    FIELD(t, f32, VER(0xD70, 0xD88)) = D_006E5382[t->unkBA7].v;
    FIELD(t, f32, VER(0xD74, 0xD8C)) = D_006E5384[t->unkBA7].v;
    func_00678E60(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
}

/* Shows the actor at its saved position and starts motion 0. */
void func_00669250(Thing *t) {
    t->act[2]++;
    t->visible = 1;
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
    t->pos[0] = D_0071A040[t->set].v;
    t->pos[1] = D_0071A044[t->set].v;
    t->pos[2] = D_0071A048[t->set].v;
}

/* Checks whether the path to the actor's goal is blocked, picks its next point and starts its motion. */
void func_00667980(Thing *t) {
    DestView *v = (DestView *)t;
    s32 hit;
    Vec3 a;
    Vec3 b;

    t->act[2]++;
    a = v->pos;
    b = v->goal;
    a.y += 20.0f;
    b.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&a.x, &b.x, 0x20FFFF, 0, &hit) == 1) {
        v->node = Nav_NextPoint(&v->next, &v->goal, &v->pos);
    } else {
        v->next = v->goal;
    }
    func_00678E60(t, VER(8, 3), 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 1;
}

/* Plays a random idle motion with a random wait and moves the actor on when the longer timer ends. */
void func_00691C40(Thing *t) {
    switch (t->act[2]) {
    case 0:
        FIELD(t, s16, 0xC) = (func_001ADEF0(1) % 180 + 0x78) / D_0023BF7C;
    case 1:
        t->act[2] = 2;
        t->unkE = (func_001ADEF0(1) % 60 + 0x3C) / D_0023BF7C;
        blend_motion_when_requested_differs_but_write_current_id_to520_candidate(t, (func_001ADEF0(1) & 1) + 0x64);
        activate_actor_animation_track_banks(t);
        break;
    case 2:
        if (--FIELD(t, s16, 0xC) < 0) {
            t->act[1] = 1;
            t->act[2] = 0;
        }
        if (--t->unkE < 0) {
            t->act[2] = 1;
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
