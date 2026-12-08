#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

typedef struct {
    f32 v[3];
} V3;
extern u8 D_00395720[][0x40];
extern Thing *D_24B298;
extern void (*D_0074DAA0[])(Thing *);
void func_006D3980(Thing *t);

/* Returns a distance for a room object (50 times a value), or 0 when it is unused or flagged. */
f32 func_0068B270(u8 idx) {
    u8 *e = D_00395720[idx & 0x1F];

    if ((s8)e[0] == 0) {
        return 0.0f;
    }
    if (*(u32 *)(e + 0x20) & 4) {
        return 0.0f;
    }
    return 50.0f * (f32)(s8)e[0x1E];
}

/* match: the second read of the global goes through (*(Thing **)&D) so it is loaded again after the store, as in the original */
void func_006DC4F0(Thing *t) {
    Thing *tg = (Thing *)t->target;

    D_24B298 = tg;
    if (tg == NULL) {
        func_006D3980(t);
        return;
    }
    *(V3 *)((u8 *)t + 0xC60) = *(V3 *)(*(Thing **)&D_24B298)->pos;
    D_0074DAA0[t->act[1]](t);
}
