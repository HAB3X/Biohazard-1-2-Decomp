/* GAME.BIN, File 2 only: copies of File 1 helpers whose structs sit at other offsets in File 2, so the fields are
   read by offset. */

#include "common.h"
#include "thing.h"

void func_0057A4D0(Thing *t);
void func_005B9B90(Thing *t);
void func_005E9140(Thing *t);

/* File 2's Thing, as far as the pushes go (File 1 has them 0x20 bytes earlier). */
typedef struct {
    u8 unk0[0xD18];
    ThingPush pushA; /* 0xD18 */
    ThingPush pushB; /* 0xD2A */
    u8 unkD3C;
    s8 unkD3D;
} ThingPushes;

void compose_actor_model_node_basis_from_signed16_angle_triple_candidate(ThingPushes *t, u8 arg, ThingPush *k);

/* Applies t's two pushes; they last only one frame unless 0xD3D is set. */
void func_005E96C0(ThingPushes *t) {
    if (t->pushA.v != 0) {
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(t, t->pushA.arg, &t->pushA);
    }
    if (t->pushB.v != 0) {
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(t, t->pushB.arg, &t->pushB);
    }
    if (t->unkD3D == 0) {
        t->pushA.v = 0;
        t->pushB.v = 0;
    }
}

void f2_func_0057A480(Thing *t, s32 act, s32 step) {
    FIELD(t, u8, 0xBFC) = t->act[0];
    FIELD(t, u8, 0xBFD) = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_0057A4D0(t);
    FIELD(t, s8, 0xC54) = 24;
}

void func_005B9AF0(Thing *t, s32 act, s32 step) {
    FIELD(t, u8, 0xBFC) = t->act[0];
    FIELD(t, u8, 0xBFD) = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005B9B90(t);
    if ((u8)act == 10) {
        FIELD(t, s8, 0xC54) = 0x20;
    } else {
        FIELD(t, s8, 0xC54) = 1;
    }
}

void func_005E90D0(Thing *t, s32 act, s32 step) {
    FIELD(t, u8, 0xBFC) = t->act[0];
    FIELD(t, u8, 0xBFD) = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005E9140(t);
    if ((u8)act == 10) {
        FIELD(t, s8, 0xC54) = 0x20;
    } else {
        FIELD(t, s8, 0xC54) = 1;
    }
}

typedef s16 ThingScoreRow[10];

void func_005B97A0(Thing *t);

void func_005B9910(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    FIELD(t, u8, 0xBFC) = t->act[0];
    FIELD(t, u8, 0xBFD) = t->act[1];
    if (t->unk12 == 0 && ((ThingScoreRow *)((u8 *)t + 0xC00))[(u8)FIELD(t, s8, 0xC42)][FIELD(t, u8, 0xC43)] <= 249) {
        func_005B97A0(t);
        return;
    }
    FIELD(t, u8, 0xBB8) = 7;
    t->act[0] = 1;
    t->act[1] = FIELD(t, u8, 0xBB8);
    t->act[3] = 0;
    t->act[2] = 0;
    func_005B9B90(t);
    FIELD(t, s8, 0xC54) = 1;
}
