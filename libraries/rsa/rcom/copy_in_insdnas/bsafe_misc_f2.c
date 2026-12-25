// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_misc_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: small routines of RSA's crypto library (memory pools, triple DES on one
   block, the cancel check, mixing 8 bytes); the same code as netdnas's bsafe_misc.c. The DNAS check (Sony's disc and
   network check, run before File 2 goes online) uses the library to scramble, unscramble and check its data; the
   player sees only the check's progress. Words such as pool, block and round keys are explained in
   libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#include "http/types_5.h"

/* A callback and its argument. */
typedef struct {
    s32 (*fn)(void *);
    void *arg;
} Cb;

/* A pool of memory blocks. */
typedef struct {
    s32 n;
    s32 pad;
    void *entries;
} Pool;

extern s32 func_006C4A20(void *a, s32 b, s32 c, s32 d);
extern void U_MemPoolReset(void *p, s32 wipe);
extern void func_006C8E58(void *p);
extern s32 U_MemPoolMalloc(void *pool, s32 size, void **out);
extern void T_memset(void *p, s32 c, u32 n);
extern void DES(void *a, void *b, void *c);

/* Notes a block of memory in a pool's list with no clean-up function: it calls the pool's "note a block" step
   (func_006C4A20, in rcom_extra_nsa_f2.c) with the pool, the size and the block, and 0 for the clean-up function.
   Out: 0, or 600 when the list cannot grow. Runs during the DNAS check, when the library hands a block to a pool.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006C4A08(void *a, void *b, s32 c) {
    return func_006C4A20(a, b, c, 0);
}

/* Notes a block of memory and its clean-up function in a pool's list, with the size given as 0: it calls the pool's
   "note a block" step (func_006C4A20, in rcom_extra_nsa_f2.c). Out: 0, or 600 when the list cannot grow. Runs during
   the DNAS check, when the library hands a record that cleans itself up to a pool.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006C4D50(void *a, s32 b, s32 c) {
    return func_006C4A20(a, 0, b, c);
}

/* Frees every block of a memory pool without wiping them first (the 0 passed to the reset), then the pool's list and
   the pool itself, and sets the caller's pointer to nothing. Out: 0. Runs during the DNAS check, when a pool is no
   longer needed.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
s32 U_MemPoolDestroy(Pool **pp) {
    U_MemPoolReset(*pp, 0);
    func_006C8E58((*pp)->entries);
    func_006C8E58(*pp);
    *pp = 0;
    return 0;
}

/* Frees a memory pool as U_MemPoolDestroy does, but wipes every block with zeros first (the 1 passed to the reset),
   so no key data is left in memory. Out: 0. Runs during the DNAS check, when a pool that held keys is no longer
   needed.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006C47E8(Pool **pp) {
    U_MemPoolReset(*pp, 1);
    func_006C8E58((*pp)->entries);
    func_006C8E58(*pp);
    *pp = 0;
    return 0;
}

/* Takes a block of the given size from a memory pool and clears it to zeros. Out: 0, or the pool's error. Runs
   during the DNAS check, when the library needs a cleared block.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006C4968(void *pool, s32 size, void **out) {
    s32 r = U_MemPoolMalloc(pool, size, out);

    if (r != 0) {
        return r;
    }
    T_memset(*out, 0, size);
    return 0;
}

/* Does triple DES on one 8-byte block: three DES passes, one with each of the three sets of round keys. The sets sit
   128 bytes apart in the working memory (at 0, 0x80 = 128 and 0x100 = 256 bytes in); the first pass writes the
   answer, and the other two work on it in place. Runs during the DNAS check, once for each triple DES block.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void DES_EDE(u8 *p, void *k, void *c) {
    DES(p, k, c);
    DES(p + 0x80, k, k);
    DES(p + 0x100, k, k);
}

/* The cancel check (RSA's CheckSurrender, the name rcom_extra_plain_f2.c gives it): calls a "may I carry on"
   function, if one is given. Long sums call it now and then, so a caller can stop them. Out: 1 when it asks to stop,
   else 0. Runs during the DNAS check, inside long RSA sums.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006C90C8(Cb *p) {
    if (p == 0) {
        return 0;
    }
    return (*p->fn)(p->arg) != 0;
}

/* Mixes 8 bytes into 8 others with "exclusive or": each bit of the second flips where the first's bit is set. Out:
   the second. Runs during the DNAS check: the one-call scramblers of bsafe_thunks_f2.c (func_006D5E48) call it three
   times on each run.
   Games: File 2 only.
   Versions: Japanese. */
u8 *func_006D5E08(u8 *a, u8 *b) {
    s32 i;

    for (i = 0; i < 8; i++) {
        b[i] ^= a[i];
    }
    return b;
}
