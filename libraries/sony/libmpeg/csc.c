// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > csc.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libmpeg/csc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libmpeg.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"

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
#define IPU_CMD (*(volatile unsigned int *)0x10002000)
#define IPU_CTRL (*(volatile int *)0x10002010)
#define DMA_CHAN_IPU_TO 4
#define IPU_CTRL_ECD 0x4000
#define IPU_CTRL_RST 0x40000000

/* Starts a fast memory copy of the movie chip's output into the processor's fast scratch memory. In: `addr`, where in
   that memory; `size`, how many bytes.
   _skipMB0 calls it while a film picture is decoded.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/csc.c receiveDataFromIPU
void receiveDataFromIPU(unsigned int addr, int size)  {
    /* With interruptions off, set up copy channel 3 (out of the movie chip): where to (marked as the fast scratch
       memory with 0x80000000), how much in 16-byte units, then 0x100 to start it. */
    int intr = DIntr();
    *(volatile unsigned int *)0x1000B010 = (addr & 0x0FFFFFFF) | 0x80000000;
    *(volatile int *)0x1000B020 = size >> 4;
    *(volatile int *)0x1000B000 = 0x100;
    if (intr) {
        EIntr();
    }
}

/* Turns a decoded movie picture into colours the screen can show, in one go. (A movie stores brightness and colour
   separately; the screen wants red, green and blue.) Used for pictures of fewer than 1,024 blocks. In: `dec`, the
   decoder; `addr`, where the finished picture goes; `count`, how many blocks.
   _cscStoreImage calls it for small film pictures.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/csc.c _doCSC
void _doCSC(_sceMpegDecoder *dec, unsigned int addr, int count)  {
    sceMpegCbData cbdata;
    int intr;

    /* Step 1. Wait for the movie chip to be free. */
    while (*(volatile int *)0x10002010 < 0);
    /* Step 2. Start the copy that carries the chip's output to the picture's memory. */
    intr = DIntr();
    *(volatile unsigned int *)0x1000B010 = addr & 0x0FFFFFFF;
    *(volatile unsigned int *)0x1000B020 = count << 6;
    *(volatile unsigned int *)0x1000B000 = 0x100;
    if (intr) {
        EIntr();
    }
    /* Step 3. Tell the chip to convert that many blocks. */
    _ipuCommand(dec, count | 0x70000000);
    /* Step 4. Give the game a turn to do other work while the chip is busy. */
    cbdata.type = sceMpegCbBackground;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
    /* Step 5. Wait for the copy and the chip to finish. */
    while ((*(volatile unsigned int *)0x1000B000 >> 8) & 1);
    while (*(volatile int *)0x10002010 < 0);
}

int _ch3dmaCSC(int channel, CscDmaState *state);

/* Converts more than 1023 macroblocks: channel 3 is started on the first 1023 and its handler sends the rest. */
extern char D_0021FC70[];

/* Turns a decoded movie picture into colours the screen can show, for pictures of 1,024 blocks or more. The chip
   converts at most 1,023 blocks at a time, so the picture goes through in pieces; a small handler (_ch3dmaCSC) starts
   each next piece while this waits.
   In: `dec`, the decoder; `addr`, where the finished picture goes; `count`, how many blocks.
   _cscStoreImage calls it for large film pictures.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/csc.c _doCSC2
void _doCSC2(_sceMpegDecoder *dec, unsigned int addr, int count)  {
    sceMpegCbData cbdata;
    CscDmaState state;
    int handler;
    int intr;
    /* The first piece's size: 1,023 blocks of 64 units of 16 bytes (code note: set here, as in the original). */
    unsigned int qwc = 1023 * 64;

    /* Step 1. Work out how many pieces there are and set up the progress record. */
    state.total = count / 1023 + 1;
    state.done = 0;
    state.count = 0;
    state.remain = count;
    state.addr = (addr + 0xFFC00) & 0x0FFFFFFF;
    /* Step 2. Wait for the chip, then register the handler for "a piece has left the chip". */
    while (IPU_CTRL < 0);
    handler = AddDmacHandler2(3, _ch3dmaCSC, 0, &state);
    D_STAT = 8;
    EnableDmac(3);
    /* Step 3. Start the first piece: the copy, then the convert command. */
    intr = DIntr();
    D3_MADR = addr & 0x0FFFFFFF;
    D3_QWC = qwc;
    D3_CHCR = 0x100;
    if (intr) {
        EIntr();
    }
    IPU_CMD = 0x700003FF;
    /* Step 4. Give the game a turn to do other work, then wait until every piece is done. */
    cbdata.type = sceMpegCbBackground;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
    while (state.count < state.total);
    /* Step 5. Report a handler fault, wait for the chip, and remove the handler. */
    if (state.done) {
        _sceMpegError(dec, D_0021FC70 /* "CSC handler error\n" */);
    }
    while (IPU_CTRL < 0);
    DisableDmac(3);
    RemoveDmacHandler(3, handler);
}

int _ch4dma(int channel, DmaChunk *chunk);

/* Puts a decoded movie picture into the game's picture memory in screen colours. It feeds the picture's brightness and
   colour data to the movie chip and collects the converted result.
   In: `dec`, the decoder; `picture`, the decoded picture.
   _outputFrame and _outputFieldPair call it for every film picture that is shown.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libmpeg/csc.c _cscStoreImage
void _cscStoreImage(_sceMpegDecoder *dec, _sceMpegPicture *picture)  {
    sceMpegCbData cbdata;
    DmaChunk chunk;
    int count = picture->mb_width * picture->mb_height;
    int handler;
    int intr;

    /* Step 1. Ask the game to pause the flow of movie data into the chip, since the chip is needed for the conversion. */
    cbdata.type = sceMpegCbStopDMA;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
    /* Step 2. Reset the chip if it is showing an error, and clear its input. */
    if (IPU_CTRL & IPU_CTRL_ECD) {
        IPU_CTRL = IPU_CTRL_RST;
    }
    while (IPU_CTRL < 0);
    _ipuCommand(dec, 0);
    while (IPU_CTRL < 0);
    /* Step 3. Feed the picture to the chip. One copy carries at most about a megabyte; a bigger picture is fed in
       pieces by a handler (_ch4dma). */
    chunk.addr = (unsigned int)picture->base & 0x0FFFFFFF;
    chunk.qwc = count * 24;
    if (chunk.qwc > 0xFFFF) {
        handler = AddDmacHandler2(DMA_CHAN_IPU_TO, _ch4dma, 0, &chunk);
        D_STAT = 0x10;
        EnableDmac(DMA_CHAN_IPU_TO);
        intr = DIntr();
        D4_MADR = chunk.addr;
        D4_QWC = 0xFFFF;
        D4_CHCR = 0x101;
        if (intr) {
            EIntr();
        }
        chunk.addr = (chunk.addr + 0xFFFF0) & 0x0FFFFFFF;
        chunk.qwc -= 0xFFFF;
        /* Step 4. Convert, by the one-go routine or the piece-by-piece one, depending on the picture's size. */
        if (count < 1024) {
            _doCSC(dec, dec->image_buff, count);
        } else {
            _doCSC2(dec, dec->image_buff, count);
        }
        DisableDmac(DMA_CHAN_IPU_TO);
        RemoveDmacHandler(DMA_CHAN_IPU_TO, handler);
    } else {
        intr = DIntr();
        D4_MADR = (unsigned int)picture->base & 0x0FFFFFFF;
        D4_QWC = chunk.qwc;
        D4_CHCR = 0x101;
        if (intr) {
            EIntr();
        }
        chunk.qwc = 0;
        if (count < 1024) {
            _doCSC(dec, dec->image_buff, count);
        } else {
            _doCSC2(dec, dec->image_buff, count);
        }
    }
    /* Step 5. Ask the game to restart the flow of movie data. */
    cbdata.type = sceMpegCbRestartDMA;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
}
