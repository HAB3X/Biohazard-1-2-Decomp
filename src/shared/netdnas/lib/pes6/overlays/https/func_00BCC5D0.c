// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BB1A28 func_006E1EF0
#define func_00BB1C98 func_006E2160
#define func_00BB1DB8 func_006E2280
#define func_00BB3380 func_006E3848
#include "pes6/types.h"

typedef struct TemporaryKey TemporaryKey;
extern TemporaryKey *func_00BB1DB8(const TemporaryKey *source);
extern s32 func_00BB1C98(TemporaryKey *key);
extern void func_00BB1A28(TemporaryKey *key);
extern void func_00BB3380(s32, s32, s32, const char *, s32);

// src: PES6 src/overlays/https/func_00BCC5D0.c func_00BCC5D0
s32 func_006FC588(TemporaryKey **slot, const TemporaryKey *key) {
    TemporaryKey *copy = func_00BB1DB8(key);

    if (!copy || !func_00BB1C98(copy)) {
        func_00BB3380(20, 214, 0x805, 0, 0);
        return 0;
    }
    if (*slot)
        func_00BB1A28(*slot);
    *slot = copy;
    return 1;
}
