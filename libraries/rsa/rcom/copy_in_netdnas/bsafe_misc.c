// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > bsafe_misc.c */
/* netdnas: small routines of RSA's BSAFE scrambling library, which the DNAS check uses (Sony's online disc check, run
   before the game goes online). To scramble is to encrypt: to turn data into bytes only the holder of the right secret
   number (the key) can turn back.
   Words used here: a memory pool is a list of the memory blocks one job has taken, so they can all be given back
   together when the job ends; a block is one piece of memory. DES is an old standard scrambler that works on 8-byte
   blocks of data; triple DES runs it three times.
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

/* Adds a block of memory (its place and size in bytes) to a memory pool's list, so it is given back when the pool is
   freed (and wiped to zeros first, when the pool is freed with wiping). Out: 0, or 600 when no memory was left to grow
   the list.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00724030(void *pool, u32 size, void *data) {
    return func_00724048(pool, size, data, 0);
}

/* Adds a record to a memory pool's list, together with the routine that frees it (its clean-up routine), so that
   routine is run on it when the pool is freed. Out: 0, or 600 when no memory was left to grow the list.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00724378(void *pool, void *data, void *destructor) {
    return func_00724048(pool, 0, data, destructor);
}

/* Frees a memory pool: runs each record's clean-up routine, gives back every other block on its list without wiping it,
   then gives back the list and the pool itself, and clears the caller's note of where the pool was. Out: 0.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00723DC8(Pool **pp) {
    func_00723E58(*pp, 0);
    T_free((*pp)->entries);
    T_free(*pp);
    *pp = 0;
    return 0;
}

/* Frees a memory pool like the routine above (func_00723DC8), but wipes each plain block to zeros before giving it
   back, so no secret is left in memory. Out: 0.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00723E10(Pool **pp) {
    func_00723E58(*pp, 1);
    T_free((*pp)->entries);
    T_free(*pp);
    *pp = 0;
    return 0;
}

/* Takes a block of the given size in bytes from a memory pool and fills it with zeros. Out: 0, or the pool's error
   number when no memory was left.
   Runs during the DNAS check.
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

/* Scrambles one 8-byte block with triple DES: three DES passes in a row. The first reads the block from the third place
   given and writes the result to the second; the next two work on that result where it lies. Each pass uses its own
   128-byte table of round keys (the key worked out ahead into one 8-byte key per round, 16 rounds), the three tables
   laid one after another. This is the second copy of the routine: this program carries its own copy of the library.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void func_00721EE0(u8 *p, void *k, void *c) {
    func_00721B98(p, k, c);
    func_00721B98(p + 0x80, k, k);
    func_00721B98(p + 0x100, k, k);
}

/* Calls func_00732710 with fixed settings: two sizes of 1,024 bytes, a place 63,488 bytes (0xF800) into the caller's
   work memory, and the table D_0075EF80. func_00732710's code is kept scrambled in the program and is only unscrambled
   when it first runs (it calls func_00728FC0 to do that), so what it does cannot be read from the disc copy yet; it
   calls the DES and triple DES routines and the random numbers. Out: what func_00732710 gives back.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *func_00731960(void *a, s32 b, s32 c, s32 d) {
    return (void *)func_00732710((void *)c, 0x400, d, (u8 *)a + 0xF800, 0x400, b, D_0075EF80);
}

/* Asks the caller's "may I carry on" routine, when one is given, whether to stop. Long sums (such as the big-number
   sums of RSA keys) call it now and then so a caller can cut them short. Out: 1 when the routine asks to stop, 0 to
   carry on (also when none is given).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007286F0(Cb *p) {
    if (p == 0) {
        return 0;
    }
    return (*p->fn)(p->arg) != 0;
}

/* Mixes 8 bytes into 8 others with "exclusive or" (each bit of the second flips where the first has a 1, so doing it
   twice gives the start back). The chaining rules use it: a chaining rule mixes each block of data with the scrambled
   block before it, so two equal blocks do not come out equal. Out: the place of the second 8 bytes, now mixed.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
u8 *func_00740CB8(u8 *a, u8 *b) {
    s32 i;

    for (i = 0; i < 8; i++) {
        b[i] ^= a[i];
    }
    return b;
}
