#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

u8 *func_0063E0D0(u8 id);

/* Tells whether the actor's linked object is gone, or is a type 2 object with its flag set. */
s32 f2_func_00557EC0(Thing *t) {
    u8 *p = func_0063E0D0(t->color[0]);

    if (p == NULL) {
        return 1;
    }
    if ((s8)p[0] == 0) {
        return 1;
    }
    if (p[2] != 2) {
        return 0;
    }
    return (*(u32 *)(p + 0xCB0) & 1) != 0;
}
