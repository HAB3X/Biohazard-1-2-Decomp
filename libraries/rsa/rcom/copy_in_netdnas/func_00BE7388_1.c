// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BE7388_1.c */
/* netdnas: collects data into whole blocks before unscrambling. The words these comments use are explained in
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006C3C00(DnasBlockBuffer *buffer, u8 *output, u32 *written, u32 capacity, const u8 *input, u32 length,
                         void *operation);

/* Passes its values straight on to func_006C3C00, which collects data into whole blocks (fixed-size pieces, 8 bytes for
   DES) before it is unscrambled: bytes that do not fill a block wait for the next call. Out: what func_006C3C00 gives
   back.
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE7388.c func_00BE7388
s32 func_006C55A0(DnasBlockBuffer *buffer, u8 *output, u32 *written, u32 capacity, const u8 *input, u32 length,
                  void *operation) {
    return func_006C3C00(buffer, output, written, capacity, input, length, operation);
}
