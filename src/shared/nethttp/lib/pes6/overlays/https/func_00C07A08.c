// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: Sony's HTTP library (libhttp): sceHTTPIsAbsoluteURI.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C07A08.c. */

#include "pes6/types.h"

extern s32 sceHTTPLibStrcasesub(s32, s32);

extern char D_0071A338[];

// src: PES6 src/overlays/https/func_00C07A08.c func_00C07A08
s32 sceHTTPIsAbsoluteURI(s32 arg0) {
    if (arg0 == 0) {
        return 0;
    }
    return sceHTTPLibStrcasesub(arg0, (s32)((void *)D_0071A338)) == 0;
}
