// cc: ee-gcc2.96 -O2 -G0
/* insdnas: the same code as netdnas's bsafe_platform.c, at insdnas's addresses. */

#include "pes6/types.h"

extern void func_006C8F70(void *p, s32 c, u32 n);
extern s32 func_006C8FE8(void *a, void *b, u32 n);
extern s32 func_006C8FB0(void *p, void *q, u32 n);
extern u64 func_006DE950;

void T_memset(void *p, s32 c, u32 n) {
    if (n != 0) func_006C8F70(p, c, n);
}

void T_memcpy(void *p, void *q, u32 n) {
    if (n != 0) func_006C8FB0(p, q, n);
}

s32 T_memcmp(void *a, void *b, u32 n) {
    if (n == 0) return 0;
    return func_006C8FE8(a, b, n);
}

void func_006D3688(u32 v) {
    func_006DE950 = v;
}

void func_006D4F30(u32 *c) {
    c[0] = 0x67452301;
    c[1] = 0xEFCDAB89;
    c[2] = 0x98BADCFE;
    c[3] = 0x10325476;
    c[4] = 0xC3D2E1F0;
}

s32 func_006D36A0(void) {
    func_006DE950 = func_006DE950 * 0x5851F42D4C957F2DUL + 1;
    return (s32)((func_006DE950 >> 32) & 0x7FFFFFFF);
}
