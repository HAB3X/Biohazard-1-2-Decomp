// cc: ee-gcc2.96 -O2 -G0
/* insdnas: the same code as netdnas's bsafe_misc.c, at insdnas's addresses. */

#include "pes6/types.h"

typedef struct { s32 (*fn)(void *); void *arg; } Cb;
typedef struct { s32 n; s32 pad; void *entries; } Pool;
extern s32 func_006C4A20(void *a, s32 b, s32 c, s32 d);
extern void U_MemPoolReset(void *p, s32 wipe);
extern void func_006C8E58(void *p);
extern s32 U_MemPoolMalloc(void *pool, s32 size, void **out);
extern void T_memset(void *p, s32 c, u32 n);
extern void DES(void *a, void *b, void *c);

s32 func_006C4A08(void *a, void *b, s32 c) {
    return func_006C4A20(a, b, c, 0);
}

s32 func_006C4D50(void *a, s32 b, s32 c) {
    return func_006C4A20(a, 0, b, c);
}

s32 U_MemPoolDestroy(Pool **pp) {
    U_MemPoolReset(*pp, 0);
    func_006C8E58((*pp)->entries);
    func_006C8E58(*pp);
    *pp = 0;
    return 0;
}

s32 func_006C47E8(Pool **pp) {
    U_MemPoolReset(*pp, 1);
    func_006C8E58((*pp)->entries);
    func_006C8E58(*pp);
    *pp = 0;
    return 0;
}

s32 func_006C4968(void *pool, s32 size, void **out) {
    s32 r = U_MemPoolMalloc(pool, size, out);
    if (r != 0) return r;
    T_memset(*out, 0, size);
    return 0;
}

void DES_EDE(u8 *p, void *k, void *c) {
    DES(p, k, c);
    DES(p + 0x80, k, k);
    DES(p + 0x100, k, k);
}

s32 func_006C90C8(Cb *p) {
    if (p == 0) return 0;
    return (*p->fn)(p->arg) != 0;
}

u8 *func_006D5E08(u8 *a, u8 *b) {
    s32 i;
    for (i = 0; i < 8; i++) b[i] ^= a[i];
    return b;
}

s32 func_006CFF38(s32 key, s32 n, s32 *list) {
    s32 i;
    for (i = 0; i < n; i++) if (key == list[i]) return 0;
    return 1;
}

s32 func_006D7A78(s32 key, s32 n, s32 *list) {
    s32 i;
    for (i = 0; i < n; i++) if (key == list[i]) return 0;
    return 1;
}
