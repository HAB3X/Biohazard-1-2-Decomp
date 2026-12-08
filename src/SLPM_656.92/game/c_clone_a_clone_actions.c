#include "common.h"
#include "object.h"
#include "effect.h"

extern u8 D_0071A05A[];
void func_006F6B80(DrawObjFull *o);

/* Hides the actor and sets the flags and values that keep it out of play. */
void func_006F6B80(DrawObjFull *o) {
    o->visible = 0;
    o->unk54A = 0x1F;
    o->unk31[1] = 0xFF;
    FIELD(o, u8, 0xbbd) = 1;
    FIELD(o, u32, 0xcb0) |= 0x209;
    FIELD(o, u8, 0xc48) = 3;
    D_0071A05A[o->unkB98 * 96] = 3;
}
