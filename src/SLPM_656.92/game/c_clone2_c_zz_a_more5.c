#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "gamedecl.h"

s32 func_0058EBD0(void);
extern void (*D_00750FA0[])(u8 *o, DrawObjFull *p);
extern DrawObjFull D_00476DD0[];
extern u8 D_0048C019[];
void func_00714160(u8 *o);

/* Switches the player's record to state 2 when its check passes, then runs the handler for its state. */
void func_00714160(u8 *o) {
    DrawObjFull *p = &D_00476DD0[o[0x100]];

    if (func_0058EBD0()) {
        o[4] = 2;
        *(s16 *)(o + 0xC) = 0;
    }
    if (p->isNpc == 0) {
        D_0048C019[0] = 3;
    }
    D_00750FA0[(s8)o[4]](o, p);
}
