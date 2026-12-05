// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -g
/* CRI file system (cvFs) functions. */
#define D_003C9D90 f2_D_00224AE0
#define D_003C9DB8 D_00224B08
#define D_003C9DE0 D_00224B30
#define func_0016A550 cvFsError
#define func_0016A8B0 getDevice
#define func_001C48E8 memset

#include "pes6/types.h"
typedef struct {
    u8 pad[0x60];
    s32 (*fn)(void *, s32, s32, s32);
} T;
extern char D_003C9D90[];
extern char D_003C9DB8[];
extern char D_003C9DE0[];
extern s32 func_0016A8B0(s32);
extern void *func_001C48E8(void *, s32, u32);
extern void func_0016A550(const char *);

// src: PES6 src/middleware/cri/cri_cvfs/func_0016C098.c func_0016C098
s32 cvFsDelVolume(s32 a, s32 b) {
    s32 v[5];
    T *t;
    if (a == 0) {
        func_0016A550(D_003C9D90);
        return -1;
    }
    if (b == 0) {
        func_0016A550(D_003C9DB8);
        return -1;
    }
    t = (T *)func_0016A8B0(a);
    if (t == 0) {
        func_0016A550(D_003C9DE0);
        return -1;
    }
    func_001C48E8(v, 0, 0x14);
    v[1] = b;
    if (t->fn != 0)
        return t->fn(v, 3, 0, 0);
    return -1;
}
