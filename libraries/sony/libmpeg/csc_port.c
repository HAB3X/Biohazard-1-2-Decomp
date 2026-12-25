// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > csc_port.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libmpeg/csc.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libmpeg.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"

typedef struct {
    volatile int count;
    int done;
    int remain;
    unsigned int addr;
    int total;
} CscDmaState;

typedef struct {
    unsigned int qwc;
    unsigned int addr;
} DmaChunk;

#define D_STAT (*(volatile unsigned int *)0x1000E010)
#define D3_CHCR (*(volatile unsigned int *)0x1000B000)
#define D3_MADR (*(volatile unsigned int *)0x1000B010)
#define D3_QWC (*(volatile unsigned int *)0x1000B020)
#define D4_CHCR (*(volatile unsigned int *)0x1000B400)
#define D4_MADR (*(volatile unsigned int *)0x1000B410)
#define D4_QWC (*(volatile unsigned int *)0x1000B420)
#define IPU_CMD (*(volatile unsigned int *)0x10002000)

/* Runs each time a piece of converted movie picture has left the movie chip (see _doCSC2, the function that starts
   the conversion). The chip converts the picture's blocks from brightness-and-colour into screen colours (CSC,
   "colour space conversion"); each converted block is 16 by 16 dots of 4 bytes, 1,024 bytes or 64 units of 16 bytes.
   Copy channel 3 carries the converted blocks out. This starts the next piece, or marks a fault.
   It is an interruption handler: the console stops the game's normal work to run it when the copy ends.
   In: `channel`, the copy channel (not used); `state`, the progress record. Out: 0.
   _doCSC2 sets it as copy channel 3's handler while it converts a large film picture.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/csc.c _ch3dmaCSC
int _ch3dmaCSC(int channel, CscDmaState *state)  {
    /* Step 1. Clear channel 3's "copy finished" mark in the copy hardware's status setting (writing 8 there clears
       it) and count the piece. */
    D_STAT = 8;
    state->count++;
    /* Step 2. If the copy did not really finish (16-byte units are left, or the channel's "running" switch, 0x100, is
       on), mark a fault and stop. */
    if (D3_QWC != 0 || (D3_CHCR & 0x100)) {
        state->done = 1;
        __asm__("sync");
        __asm__ volatile("ei");
        return 0;
    }
    /* Step 3. A full piece of 1,023 blocks is next: copy 1,023 x 64 = 0xFFC0 units out, give the chip command 7
       (convert) for 0x3FF (1,023) blocks, and move the address on by 1,023 x 1,024 = 0xFFC00 bytes (& 0xFFFFFFF keeps
       it a plain memory address). */
    if (state->count < state->total - 1) {
        D3_MADR = state->addr;
        D3_QWC = 0xFFC0;
        D3_CHCR = 0x100;
        IPU_CMD = 0x700003FF;
        state->addr = (state->addr + 0xFFC00) & 0xFFFFFFF;
    /* The last piece: start it with whatever is left (<< 6 turns blocks into units: times 64). */
    } else if (state->count == state->total - 1) {
        state->remain -= state->count * 1023;
        D3_MADR = state->addr;
        D3_QWC = state->remain << 6;
        D3_CHCR = 0x100;
        IPU_CMD = state->remain | 0x70000000;
    }
    /* An interruption handler ends with two of the processor's own instructions: wait until every memory write has
       landed, then allow interruptions again. */
    __asm__("sync");
    __asm__ volatile("ei");
    return 0;
}

/* Runs each time a piece of a decoded picture has been fed into the movie chip (see _cscStoreImage). Feeds the next
   piece until none is left. In: `chunk`, where the rest is and how much. Out: 1 when there was nothing left, 0
   otherwise. It is an interruption handler, like _ch3dmaCSC, for copy channel 4 (into the chip).
   _cscStoreImage sets it as copy channel 4's handler while it feeds a film picture in.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/csc.c _ch4dma
int _ch4dma(int channel, DmaChunk *chunk)  {
    /* Clear channel 4's "copy finished" mark (writing 0x10 to the status setting clears it). Nothing left: end the
       handler (wait for writes, allow interruptions) and say so. */
    D_STAT = 0x10;
    if (chunk->qwc == 0) {
        __asm__("sync");
        __asm__ volatile("ei");
        return 1;
    }
    /* More than one copy's worth left: feed a full piece, 65,535 units of 16 bytes (the most one copy takes, just
       under 1 MB), start the channel (0x101: start, in the "from memory" direction) and move on. */
    if (chunk->qwc > 0xFFFF) {
        D4_MADR = chunk->addr;
        D4_QWC = 0xFFFF;
        D4_CHCR = 0x101;
        chunk->addr = (chunk->addr + 0xFFFF0) & 0xFFFFFFF;
        chunk->qwc -= 0xFFFF;
    /* The rest fits in one copy: feed it all. */
    } else {
        D4_MADR = chunk->addr;
        D4_QWC = chunk->qwc;
        D4_CHCR = 0x101;
        chunk->qwc = 0;
    }
    /* End the handler: wait until every write has landed, then allow interruptions again. */
    __asm__("sync");
    __asm__ volatile("ei");
    return 0;
}
