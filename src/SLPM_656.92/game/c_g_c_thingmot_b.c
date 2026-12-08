#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
extern u8 D_24B1D0;
extern s8 D_0074ECE0[][3];
extern s16 D_249FC8[4];
void func_006F70D0(Thing *t);
s32 func_0069F620(Thing *t);

void func_006F6CE0(Thing *t);
s32 func_0069F590(Thing *t);

void func_006F6CE0(Thing *t) {
    s8 i;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[1] < 7) {
        switch ((u8)t->unkB9F & 3) {
        case 0:
        case 1:
        case 2:
        case 3:
            for (i = 0; i < 3; i++) {
                if (t->act[1] == D_0074ECE0[(u8)t->unkB9F & 3][i]) {
                    break;
                }
            }
            if (i >= 3) {
                i = 2;
            }
            t->unkBA0 = D_0074ECE0[(u8)t->unkB9F & 3][(s8)((i + (func_001ADEF0(1) & 1) + 1) % 3)];
            break;
        }
    } else {
        t->unkBA0 = 9;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_006F70D0(t);
    t->unkC36 = 1;
}

/* When the actor's check passes, puts it in action 5 with a random wait and returns 1. */
s32 func_0069F590(Thing *t) {
    if ((u8)func_0069F620(t) == 0) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->unkE = D_249FC8[func_001ADEF0(1) & 3];
        t->unkE = t->unkE / D_24B1D0;
        return 1;
    }
    return 0;
}
