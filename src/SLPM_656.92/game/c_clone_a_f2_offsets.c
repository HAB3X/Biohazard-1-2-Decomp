#include "common.h"
#include "thing.h"

void func_005B9B90(Thing *t);
void func_006F7030(Thing *t, s32 act, s32 step);

void func_006F7030(Thing *t, s32 act, s32 step) {
    FIELD(t, u8, 0xBFC) = t->act[0];
    FIELD(t, u8, 0xBFD) = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_006F70D0(t);
    if ((u8)act == 10) {
        FIELD(t, s8, 0xC54) = 0x20;
    } else {
        FIELD(t, s8, 0xC54) = 1;
    }
}
