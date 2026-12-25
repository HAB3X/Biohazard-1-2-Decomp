// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BFBE98_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: mixing 8 bytes into 8 others. File 2's copy of netdnas's func_0072E540; the
   matching C came from Pro Evolution Soccer 6's decomp (the // src: tag).
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

/* Mixes 8 bytes into 8 others with "exclusive or": each bit of the destination flips where the source's bit is set
   (doing it twice gives the bytes back). Out: the destination. Runs during the DNAS check: the DES one-call set-ups
   (func_006D3A08, func_006D3C48 and the others) use it.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BFBE98.c func_00BFBE98
u8 *func_006D39C8(const u8 *source, u8 *destination) {
    s32 i;

    for (i = 0; i < 8; ++i) {
        destination[i] ^= source[i];
    }
    return destination;
}
