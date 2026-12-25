// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > sendipu.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libmpeg/sendipu.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libmpeg.h"
#include "sdk/libkernl.h"
#define D4_CHCR (*(volatile unsigned int *)0x1000B400)
#define D4_QWC (*(volatile unsigned int *)0x1000B420)
#define D4_TADR (*(volatile unsigned int *)0x1000B430)
#define DMA_TAG_REF 3
#define DMA_CHCR_CHAIN_START 0x105
#define MAX_TRANSFER_BYTES 0xFFF40

/* Feeds a stretch of movie data, as read from the disc, to the movie chip (IPU). Copy channel 4 (the console's copy
   hardware lane into the chip) can take at most 0xFFF40 bytes (about 1 MB) at a time, so the data is cut into pieces
   that size, a short list of the pieces is written, and one copy that works through the whole list is started. In:
   `dec`, the decoder; `data`, `size`, the data (in bytes).
   Name: from Sony's library names (Digimon World 4's decomp).
   Only sceMpegAddBs calls it, and nothing in the game calls sceMpegAddBs, so this does not run in the game.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/sendipu.c _sendDataToIPU
void _sendDataToIPU(_sceMpegDecoder *dec, unsigned char *data, int size)  {
    /* The list must start at an address that is a multiple of 16 bytes for the copy hardware: round up to the next
       one. */
    unsigned long long *tag = (unsigned long long *)(((unsigned int)dec->ipu_tags + 15) >> 4 << 4);
    unsigned long long *first = tag;
    int intr;

    /* Step 1. Write one list entry (16 bytes, of which the first 8 are used) for each piece. Each entry holds three
       values side by side in one 8-byte number: the piece's address, the entry's kind (3, "copy from this address and
       go on to the next entry"; 0, "copy and stop", for the last), and the length in 16-byte units. The "sync"
       instruction makes the processor finish writing the entry before it goes on. */
    while (size > 0) {
        int chunk = size < MAX_TRANSFER_BYTES ? size : MAX_TRANSFER_BYTES;
        unsigned long long addr = (unsigned int)data & 0x0FFFFFFF;
        unsigned long long ref = DMA_TAG_REF;
        int qwc = (chunk + 15) / 16;
        unsigned long long id;

        size -= chunk;
        id = size ? ref : 0;
        *tag = (addr << 32) | (id << 28) | (unsigned int)qwc;
        __asm__("sync");
        data += chunk;
        tag += 2;
    }
    /* Step 2. Write the processor's cache (its small fast copy of recent memory) back to memory, so the copy hardware
       sees the list and the data. Then, with interruptions off (the hardware signals that break into the program's
       work), point channel 4 at the list, clear its count, and start it working through the list. */
    FlushCache(0);
    intr = DIntr();
    D4_TADR = (unsigned int)first & 0x0FFFFFFF;
    D4_QWC = 0;
    D4_CHCR = DMA_CHCR_CHAIN_START;
    if (intr) {
        EIntr();
    }
}
