// cc: ee-gcc2.9-991111 -O2 -G0
/* main: library code (overlays/https). */
#define D_00C3F138 srd_filesystem64
#include "pes6/https/time_callbacks.h"

// src: PES6 src/overlays/https/func_00BC0390.c func_00BC0390
HttpsTimeRead *func_00137F38(void) {
    return D_00C3F138;
}
