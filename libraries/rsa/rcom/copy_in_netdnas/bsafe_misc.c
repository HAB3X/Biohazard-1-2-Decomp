// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > bsafe_misc.c */
/* netdnas: small routines of the BSAFE object layer: its memory pools, the callback that can stop a calculation, and
   bits of its ciphers.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define T_free func_007143C0
#define D_0075EF80 f2_D_0074AD20
#define func_00721B98 f2_func_007110A0
#define func_00723E58 f2_func_00713360
#define func_00732710 f2_func_0071E650
#endif

#include "http/types_5.h"

/* the callback a caller can stop a long calculation with */
typedef struct { s32 (*fn)(void *); void *arg; } Cb;
typedef struct { s32 n; s32 pad; void *entries; } Pool;

extern u8 D_0075EF80[];
extern s32 func_00724048(void *pool, u32 size, void *data, void *destructor);
extern s32 func_00732710(void *a, s32 b, s32 c, void *d, s32 e, s32 f, void *g);
extern void func_00723E58(void *p, s32 wipe);
extern void T_free(void *p);
extern s32 U_MemPoolMalloc(void *pool, s32 size, void **out);
extern void T_memset(void *p, s32 c, u32 n);
extern void func_00721B98(void *a, void *b, void *c);

/* Puts a block of memory under a pool's care, to be wiped and freed with the pool.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00724030(void *pool, u32 size, void *data) {
    return func_00724048(pool, size, data, 0);
}

/* Puts a record under a pool's care, to be handed to its own clean-up function with the pool.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00724378(void *pool, void *data, void *destructor) {
    return func_00724048(pool, 0, data, destructor);
}

/* Frees a memory pool and everything in it, and sets the caller's pointer to nothing. Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00723DC8(Pool **pp) {
    func_00723E58(*pp, 0);
    T_free((*pp)->entries);
    T_free(*pp);
    *pp = 0;
    return 0;
}

/* Frees a memory pool as func_00723DC8 does, but wipes every block first. Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00723E10(Pool **pp) {
    func_00723E58(*pp, 1);
    T_free((*pp)->entries);
    T_free(*pp);
    *pp = 0;
    return 0;
}

/* Takes a block from a memory pool and clears it. Out: 0, or the pool's error.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00723F90(void *pool, s32 size, void **out) {
    s32 r = U_MemPoolMalloc(pool, size, out);

    if (r != 0) {
        return r;
    }
    T_memset(*out, 0, size);
    return 0;
}

/* Does triple DES on one 8-byte block: three DES passes, one with each of the three sets of round keys. This is a
   second copy: the game's network programs each carry their own copy of the library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void func_00721EE0(u8 *p, void *k, void *c) {
    func_00721B98(p, k, c);
    func_00721B98(p + 0x80, k, k);
    func_00721B98(p + 0x100, k, k);
}

/* A thin wrapper around func_00732710 that fixes two sizes at 1,024 and names a table. What the function underneath
   does has not been worked out yet; this comment says only what can be seen here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *func_00731960(void *a, s32 b, s32 c, s32 d) {
    return (void *)func_00732710((void *)c, 0x400, d, (u8 *)a + 0xF800, 0x400, b, D_0075EF80);
}

/* Calls a "may I carry on" function, if one is given. Long sums call it now and then so a caller can stop them. Out:
   1 when it asks to stop.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007286F0(Cb *p) {
    if (p == 0) {
        return 0;
    }
    return (*p->fn)(p->arg) != 0;
}

/* Mixes 8 bytes into 8 others with "exclusive or"; the chaining rules use it. Out: the second address.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
u8 *func_00740CB8(u8 *a, u8 *b) {
    s32 i;

    for (i = 0; i < 8; i++) {
        b[i] ^= a[i];
    }
    return b;
}
