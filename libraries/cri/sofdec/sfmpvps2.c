// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpvps2.c */
/* CRI Sofdec video on the PlayStation 2 (SFMPVP): the input ring that feeds Sony's MPEG library through the IPU, as
   in Sony's own sample code.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpvps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define D_ENABLER ((volatile unsigned int *)0x1000F520)
#define D_ENABLEW ((volatile unsigned int *)0x1000F590)
#define D3_CHCR ((volatile unsigned int *)0x1000B000)
#define D4_CHCR ((volatile unsigned int *)0x1000B400)
#define D4_MADR ((volatile unsigned int *)0x1000B410)
#define D4_QWC  ((volatile unsigned int *)0x1000B420)
#define D4_TADR ((volatile unsigned int *)0x1000B430)
#define REG(a) (*(volatile int *)(a))
#define UNCACHED(address) (((address) & 0x0FFFFFFF) | 0x20000000)
#define PHYSICAL(address) ((address) & 0x0FFFFFFF)
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "sdk/libmpeg.h"
#include "sdk/libkernl/eekernel.h"
#include "cri/string_2.h"
#include "sdk/libkernl.h"
#include "cri/mps_ob.h" /* Outbreak's layout */

extern int sfmpvp_scempeg_useflag;
extern sceMpeg sfmpvp_bkup_buf;
int viBufReset(SfdIpuStream *stream);

/* Says which 2,048-byte block of the movie chip's input ring a copy address points into; the address just past the
   list of copy orders counts as block 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c getFIFOindex
int getFIFOindex(SfdIpuStream *stream, int position) {
    if (position == ((stream->sectors * 16 + (unsigned int)stream->uncached + 16) & 0x0FFFFFFF)) {
        return 0;
    }
    return (position - (int)stream->base) / 2048;
}

/* Writes the control value of the fast-copy channel that takes data out of the movie chip, with all fast copying
   held for the moment so the write is safe.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c sfmpvps2_setD3_CHCR
void sfmpvps2_setD3_CHCR(unsigned int chcr) {
    DIntr();
    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D3_CHCR = chcr;
    *D_ENABLEW = *D_ENABLER & ~0x10000;
    EIntr();
}

/* Writes the control value of the fast-copy channel that feeds data into the movie chip, with all fast copying held
   for the moment so the write is safe.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c setD4_CHCR
void setD4_CHCR(unsigned int chcr) {
    DIntr();
    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D4_CHCR = chcr;
    *D_ENABLEW = *D_ENABLER & ~0x10000;
    EIntr();
}

/* Writes one copy order for the fast-copy hardware: the address to copy from, the kind of order (carry on, or stop
   after this), and the size in 16-byte units.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c scTag2
void scTag2(long long *tag, long long addr, long long id, long long qwc) {
    *tag = (addr << 0x20) | ((unsigned long long) (id << 0x20) >> 4) | ((unsigned long long) (qwc << 0x20) >> 0x20);
}

/* Adds bytes just written into the movie chip's input ring to its counts.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c viBufEndPut
void viBufEndPut(SfdIpuStream *stream, int bytes) {
    WaitSema(stream->sema);
    stream->restBytes += bytes;
    stream->totalBytes += bytes;
    SignalSema(stream->sema);
}

/* Takes `count` bytes back off the end of the movie chip's input ring. Out: `count`. If the ring holds fewer bytes
   than that, the program halts.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c viBufUnput
int viBufUnput(SfdIpuStream *stream, int count) {
    WaitSema(stream->sema);
    stream->restBytes -= count;
    stream->totalBytes -= count;
    if (stream->restBytes < 0) {
        for (;;) {
        }
    }
    SignalSema(stream->sema);
    return count;
}

/* Stops the feeding of the movie chip and saves the fast-copy and chip register values, so viBufRestartDMA can carry
   on from exactly there. Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c viBufStopDMA
int viBufStopDMA(SfdIpuStream *stream) {
    WaitSema(stream->sema);
    stream->active = 0;
    setD4_CHCR(5);
    stream->r28 = REG(0x1000B410);
    stream->r32 = REG(0x1000B430);
    stream->r36 = REG(0x1000B420);
    stream->r40 = REG(0x1000B400);
    while (REG(0x10002010) & 0xF0) {
    }
    sfmpvps2_setD3_CHCR(0);
    stream->r44 = REG(0x1000B010);
    stream->r48 = REG(0x1000B020);
    stream->r52 = REG(0x1000B000);
    stream->r56 = REG(0x10002020);
    stream->r60 = REG(0x10002010);
    SignalSema(stream->sema);
    return 1;
}

/* Stops the feeding of the movie chip for good and frees the ring's lock. Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c viBufDelete
int viBufDelete(SfdIpuStream *stream) {
    setD4_CHCR(5);
    *D4_QWC = 0;
    *D4_MADR = 0;
    *D4_TADR = 0;
    DeleteSema(stream->sema);
    return 1;
}

/* Rounds the bytes not yet queued for the movie chip up to a whole 2,048-byte block, so the last of the data goes
   out too.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c viBufFlush
void viBufFlush(SfdIpuStream *stream) {
    WaitSema(stream->sema);
    stream->restBytes = (stream->restBytes + 2051) / 2048 * 2048;
    SignalSema(stream->sema);
}

/* Sets whether movies are decoded by Sony's movie library and the console's movie chip (1), not by CRI's own picture
   decoder (0). The game's player uses Sony's.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c SFD_SetSceMpeg
void SFD_SetSceMpeg(int enable) {
    sfmpvp_scempeg_useflag = enable;
}

/* Starts Sony's movie library, if it is in use, and clears the saved decoder state.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_Init
void SFMPVP_Init(void) {
    if (sfmpvp_scempeg_useflag != 0) {
        sceMpegInit();
        UTY_MemsetByte(&sfmpvp_bkup_buf, 0, 0x48);
    }
}

/* Writes two things one after the other (`pos` bytes from `src`, then `len` bytes from `data`) into a space that is
   itself in two parts (`buf` of `size` bytes, then `dst` of `cap` bytes), splitting wherever the join falls. Out:
   the bytes written, or 0 when they do not all fit.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c copy2area
int copy2area(char *buf, int size, char *dst, int cap, char *src, int pos, char *data, int len) {
    int end = pos + len;
    int r = 0;
    if (size + cap >= end) {
        if (pos >= size) {
            memcpy(buf, src, size);
            memcpy(dst, src + size, pos - size);
            memcpy(dst + pos - size, data, len);
        } else {
            int room = size - pos;
            if (len >= room) {
                memcpy(buf, src, pos);
                memcpy(buf + pos, data, room);
                memcpy(dst, data + size - pos, len - room);
            } else {
                memcpy(buf, src, pos);
                memcpy(buf + pos, data, len);
            }
        }
        r = end;
    }
    return r;
}

/* Sets up the movie chip's input ring: 2,048-byte blocks at `base`, a list of copy orders for the fast-copy
   hardware, a list for time stamps, and a lock. Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c viBufCreate
int viBufCreate(SfdIpuStream *stream, void *base, void *address, int sectors, SfdIpuEntry *entries, int entryCount) {
    struct SemaParam param;

    stream->base = base;
    stream->uncached = (SfdDmaTag *)UNCACHED((unsigned int)address);
    stream->sectors = sectors;
    stream->bytes = sectors * 2048;
    stream->entries = entries;
    stream->entryCount = entryCount;
    param.initCount = 1;
    param.maxCount = 1;
    stream->sema = CreateSema(&param);
    viBufReset(stream);
    stream->totalBytes = 0;
    return 1;
}

/* Empties the movie chip's input ring and writes its copy orders afresh: one for each block and one that leads back
   to the first. Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c viBufReset
int viBufReset(SfdIpuStream *stream) {
    int i;

    stream->headSct = 0;
    stream->queuedSct = 0;
    stream->restBytes = 0;
    stream->active = 1;
    stream->tsCount = 0;
    stream->tsWrite = 0;
    for (i = 0; i < stream->entryCount; i++) {
        stream->entries[i].pts = -1;
        stream->entries[i].dts = -1;
        stream->entries[i].pos = 0;
        stream->entries[i].len = 0;
    }
    for (i = 0; i < stream->sectors; i++) {
        scTag2((long long *)(stream->uncached + i), PHYSICAL(i * 2048 + (unsigned int)stream->base), 3, 128);
    }
    scTag2((long long *)(stream->uncached + i), PHYSICAL((unsigned int)stream->uncached), 2, 0);
    *D4_QWC = 0;
    *D4_MADR = PHYSICAL((unsigned int)stream->base);
    *D4_TADR = PHYSICAL((unsigned int)stream->uncached);
    setD4_CHCR(5);
    return 1;
}

/* Says where new data can be written in the movie chip's input ring, as up to two pieces. Two blocks are always kept
   spare.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c viBufBeginPut
void viBufBeginPut(SfdIpuStream *stream, char **first, int *firstSize, char **second, int *secondSize) {
    int es;
    int en;
    int fs;
    int fn;

    WaitSema(stream->sema);
    fs = (stream->headSct + stream->queuedSct) * 2048;
    fn = (stream->sectors - 2 - stream->queuedSct) * 2048;
    es = (fs + stream->restBytes) % stream->bytes;
    en = fn - stream->restBytes;
    if (stream->bytes - es >= en) {
        *first = (char *)stream->base + es;
        *firstSize = en;
        *second = 0;
        *secondSize = 0;
    } else {
        *first = (char *)stream->base + es;
        *firstSize = stream->bytes - es;
        *second = (char *)stream->base;
        *secondSize = en - (stream->bytes - es);
    }
    SignalSema(stream->sema);
}

/* Brings the feeding of the movie chip up to date. Blocks the chip has taken are released from the ring, and whole
   blocks written since are added to the queue, with the last one's order marked "stop after this". Out: 1; 0 while
   feeding is stopped.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c viBufAddDMA
int viBufAddDMA(SfdIpuStream *stream) {
    int i;
    int index;
    int id;
    int last;
    unsigned int d4chcr;
    int isNewData = 0;
    int consume;
    int readStart;
    int readN;

    WaitSema(stream->sema);
    if (!stream->active) {
        SignalSema(stream->sema);
        return 0;
    }
    /* Step 1. Pause the copy and see how far it has got; release the blocks it has passed. */
    setD4_CHCR(5);
    d4chcr = *D4_CHCR;
    index = getFIFOindex(stream, *D4_MADR);
    consume = (index + stream->sectors - stream->headSct) % stream->sectors;
    stream->headSct = (stream->headSct + consume) % stream->sectors;
    stream->queuedSct -= consume;
    /* Step 2. Count the whole blocks written since; the old last order becomes "carry on". */
    readStart = (stream->headSct + stream->queuedSct) % stream->sectors;
    readN = stream->restBytes / 2048;
    stream->restBytes %= 2048;
    if (readN > 0) {
        last = (stream->headSct + stream->queuedSct - 1 + stream->sectors) % stream->sectors;
        scTag2((long long *)(stream->uncached + last), (int)((char *)stream->base + 2048 * last), 3, 128);
        isNewData = 1;
    }
    /* Step 3. Write the new blocks' orders, the last one "stop after this". */
    index = readStart;
    for (i = 0; i < readN; i++) {
        id = (i == readN - 1) ? 0 : 3;
        scTag2((long long *)(stream->uncached + index), (int)((char *)stream->base + 2048 * index), id, 128);
        index = (index + 1) % stream->sectors;
    }
    stream->queuedSct += readN;
    /* Step 4. Start the copy again if anything is queued. */
    if (stream->queuedSct) {
        if (isNewData) {
            d4chcr = (d4chcr & 0x0FFFFFFF) | (3 << 28);
        }
        setD4_CHCR(d4chcr | 0x100);
    }
    SignalSema(stream->sema);
    return 1;
}

/* Carries on a feed that viBufStopDMA stopped. The movie chip had taken some data in but not yet used it; that data
   was lost when the chip was stopped, so the copy is stepped back to send it again, with the copy orders and the
   ring's counts repaired where stepping back crosses a block or the ring's end. The saved register values are then
   put back. Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c viBufRestartDMA
int viBufRestartDMA(SfdIpuStream *stream) {
    int bp;
    int fp;
    int ifc;
    unsigned int madr;
    unsigned int qwc;
    unsigned int tadr;
    unsigned int chcr;
    int index;
    int indexNext;
    int id;

    WaitSema(stream->sema);
    /* Step 1. Work out how far to step back from the chip's saved state. */
    bp = stream->r56 & 0x7F;
    fp = (stream->r56 >> 16) & 0x3;
    ifc = (stream->r56 >> 8) & 0xF;
    madr = stream->r28 - ((fp + ifc) << 4);
    qwc = stream->r36 + (fp + ifc);
    tadr = stream->r32;
    chcr = stream->r40 | 0x100;
    /* Step 2. Repair the orders and counts when the step back crosses the ring's start or a block boundary. */
    if (madr < (unsigned int)stream->base) {
        qwc = ((unsigned int)stream->base - madr) >> 4;
        madr += (unsigned int)(stream->sectors * 2048);
        tadr = PHYSICAL((unsigned int)stream->uncached);
        id = (stream->r28 == (unsigned int)stream->base
              || stream->r28 == (unsigned int)stream->base + 2048 * stream->sectors) ? 0 : 3;
        chcr = (stream->r40 & 0x0FFFFFFF) | (id << 28) | 0x100;
        if (!(0 <= (0 + stream->sectors - stream->headSct) % stream->sectors
              && (0 + stream->sectors - stream->headSct) % stream->sectors < stream->queuedSct)) {
            stream->headSct = stream->sectors - 1;
            stream->queuedSct++;
        }
    } else if ((index = getFIFOindex(stream, stream->r28)) != (indexNext = getFIFOindex(stream, madr))) {
        tadr = PHYSICAL(index * 16 + (unsigned int)stream->uncached);
        qwc = ((unsigned int)stream->base + 2048 * index - madr) >> 4;
        id = ((unsigned int)stream->base + (stream->r28 - (unsigned int)stream->base) % (2048 * stream->sectors)
              == (unsigned int)stream->base + 2048 * ((stream->headSct + stream->queuedSct) % stream->sectors)) ? 0 : 3;
        chcr = (stream->r40 & 0x0FFFFFFF) | (id << 28) | 0x100;
        if (!(0 <= (indexNext + stream->sectors - stream->headSct) % stream->sectors
              && (indexNext + stream->sectors - stream->headSct) % stream->sectors < stream->queuedSct)) {
            stream->headSct = indexNext;
            stream->queuedSct++;
        }
    }
    /* Step 3. Put the saved values back: the output copy, the chip's bit position, the input copy, and the chip's
       control value. */
    if (stream->r44 != 0 && stream->r48 != 0) {
        REG(0x1000B010) = stream->r44;
        REG(0x1000B020) = stream->r48;
        sfmpvps2_setD3_CHCR(stream->r52 | 0x100);
    }
    while (REG(0x10002010) < 0) {
    }
    REG(0x10002000) = bp;
    while (REG(0x10002010) < 0) {
    }
    *D4_MADR = madr;
    *D4_TADR = tadr;
    *D4_QWC = qwc;
    if (stream->queuedSct != 0) {
        setD4_CHCR(chcr);
    }
    REG(0x10002010) = stream->r60;
    stream->active = 1;
    SignalSema(stream->sema);
    return 1;
}
