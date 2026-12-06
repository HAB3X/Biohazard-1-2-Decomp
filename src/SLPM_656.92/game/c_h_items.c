#include "common.h"
#include "item.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"

extern u8 *D_0023BDB8;

u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out) {
    /* match: the loop is written with gotos because that form compiles to the original. */
    f32 best = 10000;
    u8 r = 0;
    u8 *p;
    u8 *hit = NULL;
    f32 d;

    p = D_0023BDB8;
    goto test;
loop:
    if ((s8)p[0] != 0 && (s8)p[1] != 0 && FIELD(p, u16, 0x36) == 0x2B01 && *(s8 *)&D_003967D0[p[0x240]] != 0 &&
        flAbs(pos[1] - FIELD(p, f32, 0x204)) < 200.0f) {
        d = flvecCalcDistance(pos, (f32 *)(p + 0x200));
        if (d < best) {
            best = d;
            hit = p;
        }
    }
    p = FIELD(p, u8 *, 0x1C);
test:
    if (p != NULL) {
        goto loop;
    }
    if (hit != NULL) {
        *(Vec3 *)out = *(Vec3 *)(hit + 0x200);
        r = hit[0x240];
    }
    return r;
}
