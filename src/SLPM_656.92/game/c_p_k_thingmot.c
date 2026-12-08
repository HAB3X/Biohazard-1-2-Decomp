#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

void func_006F6CE0(Thing *t);
void func_006F70D0(Thing *t);
void func_006F6E50(Thing *t);

/* When the actor has a target, saves its state and picks a route action from a table, or sends it to action 1,
   substate 7. */
void func_006F6E50(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    if (t->unk12 == 0 && t->unkBF8[(u8)t->unkC25][t->unkC26] <= 249) {
        func_006F6CE0(t);
        return;
    }
    t->unkBA0 = 7;
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    t->act[3] = 0;
    t->act[2] = 0;
    func_006F70D0(t);
    t->unkC36 = 1;
}
