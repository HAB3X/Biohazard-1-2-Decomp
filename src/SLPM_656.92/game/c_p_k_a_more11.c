#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"

extern DrawObjFull D_00476DD0[];
extern u8 D_0048BF7D[];
s32 func_005CB7D0(TalkCond *c);

/* Compares the number of other active characters with the condition's value, by the condition's operator. */
s32 func_005CB7D0(TalkCond *c) {
    u8 mine = D_0048BF7D[0];
    u8 n = 0;
    u8 i;

    for (i = 0; i < 8; i++) {
        if (FIELD(&D_00476DD0[i], s8, 0) != 0 && FIELD(&D_00476DD0[i], u8, 3) != mine) {
            n++;
        }
    }
    switch (c->not) {
    case 0:
        return n == c->val;
    case 1:
        return n != c->val;
    case 2:
        return n < c->val;
    case 3:
        return n > c->val;
    case 4:
        return n <= c->val;
    case 5:
        return n >= c->val;
    default:
        return 0;
    }
}
