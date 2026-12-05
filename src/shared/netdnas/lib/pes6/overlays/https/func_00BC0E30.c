// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#include "pes6/https/byte_source.h"

// src: PES6 src/overlays/https/func_00BC0E30.c func_00BC0E30
s32 func_006F0DE8(HttpsByteSource *source, const void *buffer, u32 size) {
    if (!source || !source->update)
        return -1;
    return source->update(source, buffer, size);
}
