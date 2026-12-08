#include "common.h"
#include "thing.h"

void func_005B9B90(Thing *t);
void func_006F7030(Thing *t, s32 act, s32 step);

/* Saves the actor's action and substate, enters a new action and substate and sets its control value (0x20 in
   action 10, 1 otherwise). */
void func_006F7030(Thing *t, s32 act, s32 step) {
    FIELD(t, u8, 0xBFC) = t->act[0];
    FIELD(t, u8, 0xBFD) = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_006F70D0(t);
    if ((u8)act == 10) {
        t->unkC36 = 0x20;
    } else {
        t->unkC36 = 1;
    }
}
