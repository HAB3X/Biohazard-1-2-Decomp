// cc: ee-gcc2.9-991111 -O2 -G0
/* main: Sony and C runtime library code (libkernl). */
#define iSyncDCache func_00114C58

extern void _sceSDC(int, int);

#include "syphon/types.h"
#define _sceSDC(a0, a1) (_sceSDC((unsigned int)(a0), (unsigned int)(a1)))

// src: SYPHON src/lib/libkernl/libkernl_10DA58.c iSyncDCache
void iSyncDCache(int a0, int a1) {
    _sceSDC(a0 & 0xFFFFFFC0, a1 & 0xFFFFFFC0);
}
#undef _sceSDC
