/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/netwk/network_wrapper_small.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* NETWK.BIN: small functions of the network wrapper. */
#include "mh1/types.h"
extern s32 D_0068C61C[];

void func_0058DD00(void);

void func_0058DD00(void) {
    D_0068C61C[0] |= 0x04000000;
}
