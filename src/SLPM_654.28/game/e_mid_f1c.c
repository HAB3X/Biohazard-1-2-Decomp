/* GAME.BIN (File 1): per-frame updates of two enemy kinds. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "gamedecl.h"

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    s16 v[4];
} Rot4;

/* The members of this enemy kind that thing.h does not name yet. */
typedef struct {
    u8 pad0[0xC0];
    f32 speed[3];
    u8 padCC[0xC26 - 0xCC];
    u8 unkC26;
    u8 padC27[0xC38 - 0xC27];
    u8 unkC38;
    u8 padC39[0xCD8 - 0xC39];
    u8 keys[0x10];
} KeyView;

extern void (*D_006DACB0[])(Thing *t);
extern void (*D_006DA8A0[])(Thing *t);
extern u8 D_006DA968[];
extern u8 D_006DAD40[];

void build_rotated_actor_displacement_candidate_0062CA30(Thing *t);
void clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);
void decrement_actor_c2e_timer(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void func_00577870(Thing *t, void *defs, void *ks);
s32 func_005D8920(Thing *t);
void func_005D9380(Thing *t);
void func_005DD730(Thing *t);
s32 func_005DD8A0(Thing *t);
void Thing_UpdateTargetRelation(Thing *t, void *target);
void accumulate_root_translation(Thing *t);

/* One frame of this enemy kind: keeps the previous position and angles, runs the bookkeeping, the handler of its action and the movement, and reports the action change. */
void tick_enemy_updated_by_action(Thing *t) {
    s32 result;

    *(Vec3f *)t->prevPos = *(Vec3f *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x14;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC94 &= ~0x100;
    Thing_UpdateTargetRelation(t, t->target);
    decrement_actor_c2e_timer(t);
    if (t->parts[0x13F - 0xF4] != 0) {
        result = func_005DD8A0(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                func_005DD730(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    t->unkC29 = t->unkBA3;
    D_006DACB0[t->act[0]](t);
    if (t->unkC82 == 0) {
        build_rotated_actor_displacement_candidate_0062CA30(t);
    }
    func_00577870(t, D_006DAD40, ((KeyView *)t)->keys);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
}

/* One frame of this enemy kind: keeps the previous position and angles, runs the bookkeeping, the handler of its action, the animation-driven movement and the draw queueing, and reports the action change. */
void tick_enemy_with_animated_move(Thing *t) {
    KeyView *v = (KeyView *)t;
    s32 result;

    *(Vec3f *)t->prevPos = *(Vec3f *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x10;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    v->unkC38 = v->unkC26;
    t->unkC94 &= ~0x100;
    Thing_UpdateTargetRelation(t, t->target);
    decrement_actor_c2e_timer(t);
    if (t->parts[0x13F - 0xF4] != 0) {
        result = func_005D8920(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    t->unkC29 = t->unkBA3;
    D_006DA8A0[t->act[0]](t);
    if (t->unkC82 == 0) {
        accumulate_root_translation(t);
    } else {
        memset(v->speed, 0, 0xC);
    }
    func_005D9380(t);
    enqueue_work_pointer_with_tags2_7(t);
    func_00577870(t, D_006DA968, v->keys);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
}
