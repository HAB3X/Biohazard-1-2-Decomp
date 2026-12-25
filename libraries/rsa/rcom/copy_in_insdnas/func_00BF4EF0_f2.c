// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BF4EF0_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: taking a block from a memory pool and copying data into it. The DNAS check
   (Sony's disc and network check, run before File 2 goes online) uses the library to scramble, unscramble and check
   its data; the player sees only the check's progress. File 2's copy of netdnas's code; the matching C came from Pro
   Evolution Soccer 6's decomp (the // src: tag). Words such as pool are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

/* Takes a block of the given size from a memory pool and copies data into it. Out: 0, or the pool's error. No caller
   was found in the C or the asm. Probably RSA's U_MemPoolMallocAndCopy: netdnas's copy has that name, and the same C
   builds these bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BF4EF0.c func_00BF4EF0
s32 func_006C49B0(MemPool *pool, u32 size, const void *source, void **out) {
    s32 status = U_MemPoolMalloc(pool, size, out);

    if (status) {
        return status;
    }
    T_memcpy(*out, source, size);
    return 0;
}
