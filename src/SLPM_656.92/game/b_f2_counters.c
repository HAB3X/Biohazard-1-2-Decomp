/* GAME.BIN (File 2 only): the four scene counter bytes at D_0048AC10 + 0x29C (cleared, and summed into a script counter). */

#include "common.h"

extern u8 D_0048AC10[];
extern s32 D_0048BF38[];

/* Clears four bytes of a counter table. */
s32 func_006720D0(void) {
    s32 i;

    for (i = 3; i >= 0; i--) {
        D_0048AC10[0x29C + i] = 0;
    }
    return 0;
}

/* Script command: sums four counters into a session variable. */
s32 func_00672100(u32 *args) {
    u32 i;
    s32 n = args[0];
    s32 sum = 0;

    for (i = 0; i < 4; i++) {
        sum += D_0048AC10[0x29C + i];
    }
    D_0048BF38[n] = sum;
    return 0;
}
