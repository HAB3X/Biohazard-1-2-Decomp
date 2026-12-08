#include "common.h"
#include "ver.h"
#include "thing.h"
#include "job.h"

extern s8 D_0023BF64;
void *memset(void *dst, s32 c, u32 n);
s32 func_0068E550(u8 *p);

/* Clears one 0x38-byte record and counts it off, when it exists and is in use. */
s32 func_0068E550(u8 *p) {
    if (D_0023BF64 <= 0) {
        return 0;
    }
    if (p != NULL && *p != 0) {
        memset(p, 0, 0x38);
        D_0023BF64--;
        return 1;
    }
    return 0;
}
