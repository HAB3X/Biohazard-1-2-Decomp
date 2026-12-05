// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BC0358 func_006F0310
#define func_00BC0A38 func_006F09F0
#define func_00BC0A88 func_006F0A40
#include "pes6/https/time_callbacks.h"

extern char *func_00BC0A38(s32 size);
extern void func_00BC0A88(void *memory);

// src: PES6 src/overlays/https/func_00BC1228.c func_00BC1228
HttpsTime *func_006F11E0(void) {
    HttpsTime *storage = (HttpsTime *)func_00BC0A38(sizeof(HttpsTime));
    HttpsTime *result = 0;

    if (storage) {
        HttpsTime *time = func_00BC0358(storage);
        result = time;
        if (!time) {
            func_00BC0A88(storage);
            result = time;
        }
    }
    return result;
}
