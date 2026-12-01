// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -g
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/middleware/cri/cri_cvfs/func_0016C098.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0016A550 cvFsError
#define func_0016A8B0 getDevice
#define func_0016C098 cvFsDelVolume
#include "pes6/types.h"
typedef struct {
    u8 pad[0x60];
    s32 (*fn)(void *, s32, s32, s32);
} T;
void * func_001C48E8__as_memset(void *, s32, u32) __asm__("memset");
extern char D_0021DEE0[];
extern char D_0021DF08[];
extern char D_0021DF30[];
extern s32 func_0016A8B0(s32);
extern void *func_001C48E8__as_memset(void *, s32, u32);
extern void func_0016A550(const char *);


// src: PES6 src/middleware/cri/cri_cvfs/func_0016C098.c func_0016C098
s32 func_0016C098(s32 a, s32 b) {
    s32 v[5];
    T *t;
    if (a == 0) {
        func_0016A550(D_0021DEE0);
        return -1;
    }
    if (b == 0) {
        func_0016A550(D_0021DF08);
        return -1;
    }
    t = (T *)func_0016A8B0(a);
    if (t == 0) {
        func_0016A550(D_0021DF30);
        return -1;
    }
    func_001C48E8__as_memset(v, 0, 0x14);
    v[1] = b;
    if (t->fn != 0)
        return t->fn(v, 3, 0, 0);
    return -1;
}
