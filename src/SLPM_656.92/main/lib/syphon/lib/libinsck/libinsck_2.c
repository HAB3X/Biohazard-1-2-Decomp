// cc: ee-gcc2.96 -O2 -G0
/* main: Sony and C runtime library code (libinsck). */
#define D_00492CE0 sfxcnv_forcesplit
#define sceInsockSetErrnoMode func_0017CEE8

extern unsigned int D_00492CE0[1];

// src: SYPHON src/lib/libinsck/libinsck_2.c sceInsockSetErrnoMode
void sceInsockSetErrnoMode(int arg0) {
    (*(int*)D_00492CE0) = arg0;
}

#include "syphon/types.h"

#pragma mpwc_relax on
