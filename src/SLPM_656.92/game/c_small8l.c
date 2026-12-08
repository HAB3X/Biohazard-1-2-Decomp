/* GAME.BIN (File 2): picking the next action of a thing that has a target. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"

s32 Thing_Notices(Thing *t, void *p, s32 range, s32 b, f32 far);
void func_005B9B90(Thing *t);
u16 func_001ADEF0(s32 a);

/* Chooses the next action of a thing with a target: action 1 step 10 while it has a countdown; step 8 (hold) when the
   target is out of reach, in a status that blocks it, or not noticed within 800; otherwise action 2 (step 0) for a
   10 in 16 chance, or action 2 step 1. */
void func_005B99D0(Thing *t) {
    DrawObjFull *target = t->target;

    if (target != NULL) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->unk12 != 0) {
            t->act[0] = 1;
            t->act[1] = 0xA;
        } else {
            if (t->unkBF8[(u8)t->unkC25][t->unkC26] < 250 || (target->unkBA0 & 0x8DC8)) {
                t->act[0] = 1;
                t->act[1] = 8;
            } else if (Thing_Notices(t, target, 0x10000, 10, 800.0f) == 0) {
                t->act[0] = 1;
                t->act[1] = 8;
            } else if ((func_001ADEF0(1) & 0xF) < 10) {
                t->act[0] = 2;
                t->act[1] = 0;
            } else {
                t->act[0] = 2;
                t->act[1] = 1;
            }
        }
        func_005B9B90(t);
        t->unkC36 = 1;
    }
}
