// cc: ee-gcc2.96 -O2 -G0
/* Small routines of the BSAFE object layer. */

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define D_0075EF80 f2_D_0074AD20
#define T_free func_007143C0
#define T_memset f2_func_00714288
#define U_MemPoolMalloc f2_func_00713418
#define func_00721B98 f2_func_007110A0
#define func_00723E58 f2_func_00713360
#define func_00724048 f2_func_00713550
#define func_00732710 f2_func_0071E650
#endif

#include "pes6/types.h"

typedef struct { s32 (*fn)(void *); void *arg; } Cb;
typedef struct { s32 n; s32 pad; void *entries; } Pool;

extern s32 func_00724048(void *a, s32 b, s32 c, s32 d);
extern u8 D_0075EF80[];
extern s32 func_00732710(void *a, s32 b, s32 c, void *d, s32 e, s32 f, void *g);
extern void func_00723E58(void *p, s32 wipe);
extern void T_free(void *p);
extern s32 U_MemPoolMalloc(void *pool, s32 size, void **out);
extern void T_memset(void *p, s32 c, u32 n);
extern void func_00721B98(void *a, void *b, void *c);

s32 func_00724030(void *a, void *b, s32 c) {
    return func_00724048(a, b, c, 0);
}

s32 func_00724378(void *a, s32 b, s32 c) {
    return func_00724048(a, 0, b, c);
}

s32 func_00723DC8(Pool **pp) {
    func_00723E58(*pp, 0);
    T_free((*pp)->entries);
    T_free(*pp);
    *pp = 0;
    return 0;
}

s32 func_00723E10(Pool **pp) {
    func_00723E58(*pp, 1);
    T_free((*pp)->entries);
    T_free(*pp);
    *pp = 0;
    return 0;
}

s32 func_00723F90(void *pool, s32 size, void **out) {
    s32 r = U_MemPoolMalloc(pool, size, out);
    if (r != 0) return r;
    T_memset(*out, 0, size);
    return 0;
}

void func_00721EE0(u8 *p, void *k, void *c) {
    func_00721B98(p, k, c);
    func_00721B98(p + 0x80, k, k);
    func_00721B98(p + 0x100, k, k);
}

void *func_00731960(void *a, s32 b, s32 c, s32 d) {
    return (void *)func_00732710((void *)c, 0x400, d, (u8 *)a + 0xF800, 0x400, b, D_0075EF80);
}

s32 func_007286F0(Cb *p) {
    if (p == 0) return 0;
    return (*p->fn)(p->arg) != 0;
}

u8 *func_00740CB8(u8 *a, u8 *b) {
    s32 i;
    for (i = 0; i < 8; i++) b[i] ^= a[i];
    return b;
}

s32 func_00729150(s32 key, s32 n, s32 *list) {
    s32 i;
    for (i = 0; i < n; i++) if (key == list[i]) return 0;
    return 1;
}

#ifdef VERSION_F1
s32 func_0073ADE8(s32 key, s32 n, s32 *list) {
    s32 i;
    for (i = 0; i < n; i++) if (key == list[i]) return 0;
    return 1;
}

s32 func_00742928(s32 key, s32 n, s32 *list) {
    s32 i;
    for (i = 0; i < n; i++) if (key == list[i]) return 0;
    return 1;
}
#endif /* VERSION_F1 */
