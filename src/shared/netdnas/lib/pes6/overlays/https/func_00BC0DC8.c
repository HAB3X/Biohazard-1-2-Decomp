// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BC0F80 func_006F0F38
#define func_00BC1088 func_006F1040
#include "pes6/https/byte_source.h"

// src: PES6 src/overlays/https/func_00BC0DC8.c func_00BC0DC8
s32 func_006F0D80(const HttpsByteSource *source) {
    HttpsByteSource *current = func_00BC1088();
    func_00BC0F80(current);
    *current = *source;
    return 0;
}
