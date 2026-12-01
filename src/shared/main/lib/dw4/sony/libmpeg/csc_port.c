// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libmpeg/csc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#include "dw4/sony/libmpeg.h"
#include "dw4/support/eekernel.h"
#include "dw4/sony/libkernl.h"

int AddDmacHandler2(int channel, int (*handler)(int, void *), int next, void *arg);
void _doCSC2(_sceMpegDecoder *dec, unsigned int addr, int count);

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
#define D9_CHCR (*(volatile unsigned int *)0x1000D400)
#define D9_QWC (*(volatile unsigned int *)0x1000D420)
#define D9_TADR (*(volatile unsigned int *)0x1000D430)
#define D9_SADR (*(volatile unsigned int *)0x1000D480)
#define IPU_CMD (*(volatile unsigned int *)0x10002000)
#define IPU_CTRL (*(volatile int *)0x10002010)

#define DMA_CHAN_IPU_TO 4
#define IPU_CTRL_ECD 0x4000
#define IPU_CTRL_RST 0x40000000

void _dmaRefImage(_sceMpegDecoder *dec);

void _sprClear(unsigned int addr, int size);

void _doCSC(_sceMpegDecoder *dec, unsigned int addr, int count);

// src: DW4 src/sony/libmpeg/csc.c _ch3dmaCSC
int _ch3dmaCSC(int channel, CscDmaState *state) {
    D_STAT = 8;
    state->count++;
    if (D3_QWC != 0 || (D3_CHCR & 0x100)) {
        state->done = 1;
        __asm__("sync");
        __asm__ volatile("ei");
        return 0;
    }
    if (state->count < state->total - 1) {
        D3_MADR = state->addr;
        D3_QWC = 0xFFC0;
        D3_CHCR = 0x100;
        IPU_CMD = 0x700003FF;
        state->addr = (state->addr + 0xFFC00) & 0xFFFFFFF;
    } else if (state->count == state->total - 1) {
        state->remain -= state->count * 1023;
        D3_MADR = state->addr;
        D3_QWC = state->remain << 6;
        D3_CHCR = 0x100;
        IPU_CMD = state->remain | 0x70000000;
    }
    __asm__("sync");
    __asm__ volatile("ei");
    return 0;
}

void _doCSC2(_sceMpegDecoder *dec, unsigned int addr, int count);

// src: DW4 src/sony/libmpeg/csc.c _ch4dma
int _ch4dma(int channel, DmaChunk *chunk) {
    D_STAT = 0x10;
    if (chunk->qwc == 0) {
        __asm__("sync");
        __asm__ volatile("ei");
        return 1;
    }
    if (chunk->qwc > 0xFFFF) {
        D4_MADR = chunk->addr;
        D4_QWC = 0xFFFF;
        D4_CHCR = 0x101;
        chunk->addr = (chunk->addr + 0xFFFF0) & 0xFFFFFFF;
        chunk->qwc -= 0xFFFF;
    } else {
        D4_MADR = chunk->addr;
        D4_QWC = chunk->qwc;
        D4_CHCR = 0x101;
        chunk->qwc = 0;
    }
    __asm__("sync");
    __asm__ volatile("ei");
    return 0;
}

void _cscStoreImage(_sceMpegDecoder *dec, _sceMpegPicture *picture);
