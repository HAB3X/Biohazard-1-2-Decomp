// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > csc_1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libmpeg/csc.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libmpeg.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#define D9_CHCR (*(volatile unsigned int *)0x1000D400)
#define D9_QWC (*(volatile unsigned int *)0x1000D420)
#define D9_TADR (*(volatile unsigned int *)0x1000D430)
#define D9_SADR (*(volatile unsigned int *)0x1000D480)

/* Fetches, for one block, the areas of the earlier and later pictures it is built from into the processor's fast
   scratch memory. It writes a short list saying which areas to fetch and starts one fast memory copy that follows the
   list. In: `dec`, the decoder.
   _motionCompensation calls it for each block built from other pictures while a film plays.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/csc.c dmaRefImage
void dmaRefImage(_sceMpegDecoder *dec)  {
    extern unsigned long long _sprtagdata[64] __asm__("D_00246F00");  /* the list of areas, kept in the game's data */
    unsigned long long *tag = (unsigned long long *)(((unsigned int)_sprtagdata & 0x0FFFFFFF) | 0x20000000);
    int count = dec->spr[dec->mb_buffer].pred_count;
    int intr = 0;
    int i;

    /* Step 1. Write two list entries for each area: its left part and its right part, 48 units of 16 bytes each. The
       last entry is marked as the end. */
    for (i = 0; i < count; i++) {
        unsigned long long addr;
        unsigned long long id;

        tag[0] = ((unsigned long long)((unsigned int)dec->spr[dec->mb_buffer].block[i] & 0x0FFFFFFF) << 32) | 0x30000030;
        addr = (unsigned int)dec->spr[dec->mb_buffer].block_right[i] & 0x0FFFFFFF;
        id = i == count - 1 ? 0 : 3;
        tag[2] = (addr << 32) | (id << 28) | 48;
        tag += 4;
    }
    /* Step 2. With interruptions off, point the copier at the list and the scratch memory, and start it. */
    intr = DIntr();
    __asm__("sync");
    D9_SADR = dec->spr[dec->mb_buffer].src;
    D9_TADR = (unsigned int)_sprtagdata;
    D9_QWC = 0;
    D9_CHCR = 0x105;
    if (intr) {
        EIntr();
    }
}
