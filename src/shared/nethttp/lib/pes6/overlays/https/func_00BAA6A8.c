// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA6A8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAA5E0 BUF_MEM_grow
#define func_00BAA6A8 BUF_MEM_append
#include "pes6/types.h"
#include "pes6/https/ssleay_091b_types.h"
extern s32 func_00BAA5E0(BUF_MEM *buffer, s32 length);
extern void *memcpy(void *, const void *, u32);

// src: PES6 src/overlays/https/func_00BAA6A8.c func_00BAA6A8
s32 func_00BAA6A8(BUF_MEM *buffer, const void *data, u32 size) {
    s32 previous = buffer->length;
    s32 requested = previous + size;
    s32 result = func_00BAA5E0(buffer, requested);
    if (result == requested)
        memcpy(buffer->data + previous, data, size);
    return result;
}
