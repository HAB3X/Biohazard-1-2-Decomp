// cc: ee-gcc2.96 -O2 -G0
/* main: Sony and C runtime library code (lib). */
#include "syphon/types.h"

extern int sceMc2Sync2(int, int, int);

// src: SYPHON src/lib/func_002B5F48.c sceMc2CheckAsync
int sceMc2CheckAsync(int a0, int a1) {
    return sceMc2Sync2(1, a0, a1);
}

int sceMc2WaitAsync(int a0, int a1) {
    return sceMc2Sync2(0, a0, a1);
}
