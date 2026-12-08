#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "gamedecl.h"

void func_006F7430(Thing *t, u8 k);

/* Puts the actor in action 3 and picks its substate from the given kind and whether it has a flag set. */
void func_006F7430(Thing *t, u8 k) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (k) {
    case 0:
        if (t->unkBA5 != 0) {
            t->act[1] = 3;
        } else {
            t->act[1] = 0;
        }
        break;
    case 1:
        if (t->unkBA5 != 0) {
            t->act[1] = 4;
        } else {
            t->act[1] = 1;
        }
        break;
    case 2:
        if (t->unkBA5 != 0) {
            t->act[1] = 5;
        } else {
            t->act[1] = 2;
        }
        break;
    }
}
