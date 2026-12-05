// cc: ee-gcc2.96 -O2 -G0
/* main: Sony and C runtime library code (libkernl). */
#define D_00486190 rna_crs_lvl
#define sceResetttyinit func_0013EEC8

extern unsigned int D_00486190[1];

// src: SYPHON src/lib/libkernl/libkernl.c sceResetttyinit
void sceResetttyinit(void) {
    (*(int*)D_00486190) = 0;
}

#include "syphon/types.h"
