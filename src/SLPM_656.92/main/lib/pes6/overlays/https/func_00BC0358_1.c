// cc: ee-gcc2.96 -O2 -G0
/* main: library code (overlays/https). */
#define D_00C3F138 m2vapi_Create
#include "pes6/https/time_callbacks.h"

// src: PES6 src/overlays/https/func_00BC0358.c func_00BC0358
HttpsTime *func_0014FF80(HttpsTime *out) {
    if (D_00C3F138)
        return D_00C3F138(out);
    return 0;
}
