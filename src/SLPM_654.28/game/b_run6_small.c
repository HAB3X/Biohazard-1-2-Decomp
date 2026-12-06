/* GAME.BIN (File 1 only): a table slot allocator and a four-phase hold */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern s8 D_0023BF3C;
extern u8 D_00386BD0[][0x40];

s8 *func_006632D0(s8 id) {
    s8 *e;

    if (D_0023BF3C >= 0x20) {
        return NULL;
    }
    memset(D_00386BD0[D_0023BF3C], 0, 0x40);
    e = (s8 *)D_00386BD0[D_0023BF3C];
    *e = id;
    D_0023BF3C++;
    return e;
}
