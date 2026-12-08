#include "common.h"
#include "object.h"

extern DrawObjFull D_00476DD0[];
extern u8 D_0048BF7D[];
s32 func_00671DE0(u32 *args);

/* Script command: flags a player's actor (or the local one for 4); returns 0. */
s32 func_00671DE0(u32 *args) {
    u32 n = args[0];

    if (n == 4) {
        n = D_0048BF7D[0];
    }
    if (n < 4) {
        D_00476DD0[n].unkBA4 |= 0x80000;
    }
    return 0;
}
