/* BOTH GAMES | engine > drawing > dmaq.c */
/* Capcom's DMA queue (DMA: the PS2's way of copying memory to a chip without the main processor doing it). While the
   game builds a frame's drawing packets (blocks of commands for the GS, the PS2's drawing chip), each packet goes on a
   list; while the next frame is built, the last one is sent, one packet per DMA-end interrupt (a signal the chip gives
   when a copy has finished). There are two lists, used in turn. Image read-backs from the GS (copying a picture back
   out of its memory) go through the queue too. Packets are made of tags: an END tag ends a chain, NEXT and REF go on to
   more.
   Games: Both games.
   Versions: Japanese. */
#include "system.h"
#include "kernel.h"
#include "sce.h"
#include "ps2mem.h"
#include "engine_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "engine_drawing_decls.h"

s32 IntGsStoreImageHandler(s32 cause);

#define VIF1_STAT 0x10003C00
#define VIF1_FIFO 0x10005000
#define GS_INTC 0
void start_dma_send(void);

/* A queue entry is a DMA address with a kind in its top nibble (flPS2psAddQueue makes kind 4): 2 reads an image back
   from the GS and is never chained to; 1 is a packet that starts with a REFE tag; 0 and 3-5 start with an END tag. */
#define ENTRY_KIND(entry) (((entry) & 0xF0000000) >> 28)
#define ENTRY_READ_BACK 2
/* The id bits of a DMA tag's first word. */
#define DMA_TAG_ID_MASK 0x70000000
#define DMA_TAG_REFE 0
#define DMA_TAG_NEXT 0x20000000
#define DMA_TAG_REF 0x30000000
#define DMA_TAG_END 0x70000000

/* flPS2DmaInitControl: flPS2 stands for Capcom's PS2 hardware code, Dma for DMA copy. Sets up queue q, the list of
   drawing data the copier (DMA: the console's copier, which moves data to the graphics chip, the GS, while the
   processor gets on with other work) sends each frame: two lists of size entries (from the system memory), one being
   filled while the other is sent. It also hands the console two short tasks to run when the hardware signals (an
   interrupt: the console stops the game for a moment to run it): one when the copier's channel (its numbered lane)
   finishes a send, and one when the graphics chip finishes a drawing that is to be read back into memory (a read-back).
   Runs once at start-up (init_iop_and_graphics_hardware). Name: from Monster Hunter 1's decomp (mh1-xbox's fldma01.c
   has the same code).
   Games: Both games.
   Versions: Japanese. */
void flPS2DmaInitControl(DmaQueue *q, s32 size, s32 (*handler)(s32)) {
    s32 i;

    q->size = size;
    for (i = 0; i < 2; i++) {
        q->handle[i] = flPS2GetSystemMemoryHandle(size * 4, 1);
        q->count[i] = 0;
        q->wr[i] = 0;
        q->rd[i] = 0;
    }
    q->handlerId = AddDmacHandler(q->channel, handler, 0);
    q->flags = 0;
    EnableDmac(q->channel);
    /* D_0023BA70 keeps the handler's number, so the network settings can take it away again. */
    D_0023BA70 = AddIntcHandler(0, IntGsStoreImageHandler, 0);
}

/* match: built at optimization level 4 while the rest of the file is at level 3 (6 words differ without it). */
#pragma push
#pragma optimization_level 4
/* flPS2DmaAddQueue: flPS2 stands for Capcom's PS2 hardware code, Dma for DMA copy. Queues a packet (a block of drawing
   data with its heading) for the frame being built: the entry (the place in memory the copier reads it from, with its
   kind, 0 to 5, in the number's first hex digit) goes on the current list of queue q. Nothing may be chained onto it
   afterwards (the last-packet note is cleared). Answers 0 when it was queued, -1 when the list is full. The drawing
   code runs it for each packet it makes. Name: from Auto Modellista's symbols (the same code).
   Games: Both games.
   Versions: Japanese. */
s32 flPS2DmaAddQueue(u32 entry, DmaQueue *q) {
    u32 *list;
    s32 b = flPs2State.bufIndex;

    if (q->count[b] <= q->size - 1) {
        list = (u32 *)flPS2GetSystemBuffAdrs(q->handle[b]);
        q->count[b]++;
        list[q->wr[b]++] = entry;
        if (q->wr[b] == q->size) {
            q->wr[b] = 0;
        }
        q->lastTag = 0;
        q->lastPtr = NULL;
        return 0;
    }
    return -1;
}
#pragma pop

/* Queues a packet, or chains it onto the previous one when that one can be lengthened, so both go in one send. Each
   packet starts with a heading (a tag) whose kind says what the copier does after it: END "stop here", NEXT "go on to
   this address", REFE "send from that address, then stop", REF "send from that address, then go on". Chaining turns the
   last packet's END into a NEXT pointing at the new packet, or its REFE into a REF. Mode 2: never chain. Mode 1: when
   the new packet was chained, nothing may be chained onto it in turn; when it could not be chained, it is queued on its
   own and remembered as usual. Answers 0 when it was queued, -1 when the list is full. Name: from Monster Hunter 2's
   decomp.

   match: the plain queueing comes first and the chain tests jump back to it (goto), as in the original.

   Called every frame for each block of data sent to the graphics chip (pictures, palettes, fonts).
   Games: Both games.
   Versions: Japanese. */
s32 DmaQueue_AddChain(s32 mode, u32 entry, u32 *tag, DmaQueue *q) {
    s32 b;
    u32 *list;
    u32 *cnt;
    u32 t;
    u32 lastTag;
    u32 *last;

    if (mode != 2) {
        goto try_chain;
    }
/* Queue it as a packet of its own, and remember it as the one to chain onto next. */
add:
    b = flPs2State.bufIndex;
    cnt = (u32 *)q->count + b;
    if (*cnt <= q->size - 1) {
        list = (u32 *)flPS2GetSystemBuffAdrs(q->handle[b]);
        (*cnt)++;
        list[q->wr[b]++] = entry;
        if (q->wr[b] == q->size) {
            q->wr[b] = 0;
        }
        q->lastTag = entry;
        q->lastPtr = tag;
        return 0;
    }
    goto full;
/* Chain onto the last packet when there is one: by its kind and its first tag. */
try_chain:
    lastTag = q->lastTag;
    if (lastTag == 0) {
        goto add;
    }
    last = q->lastPtr;
    if (last == NULL) {
        goto add;
    }
    switch (ENTRY_KIND(lastTag)) {
    case 5:
    case 4:
    case 3:
    case 0:
        t = last[0];
        switch (t & DMA_TAG_ID_MASK) {
        case DMA_TAG_END:
            last[0] = (t & 0xFFFF) + DMA_TAG_NEXT;
            last[1] = entry & 0x0FFFFFFF;
            goto chained;
        default:
            goto add;
        }
    case 1:
        t = last[0];
        switch (t & DMA_TAG_ID_MASK) {
        case DMA_TAG_REFE:
            last[0] = (t & 0xFFFF) + DMA_TAG_REF;
            goto chained;
        default:
            goto add;
        }
    case 2:
        break;
    }
    goto add;
/* Chained: mode 1 lets nothing chain onto this one. */
chained:
    if (mode == 1) {
        q->lastTag = 0;
        q->lastPtr = NULL;
    } else {
        q->lastTag = entry;
        q->lastPtr = tag;
    }
    return 0;
/* The list is full. */
full:
    q->lastTag = 0;
    q->lastPtr = NULL;
    return -1;
}

/* Sending the queue: on each DMA-end interrupt the next packet of the frame being drawn goes out, until the
   queue is empty. Type 2 entries read an image back from the GS: the GS "finish" interrupt starts that
   transfer (IntGsStoreImageHandler). */

/* The graphics chip's (the GS's) "finish" signal handler: the drawing before a read-back (a picture copied from the
   graphics chip back into main memory) has ended, so start copying the picture back out. Name: from Monster Hunter 1's
   decomp (mh1-xbox's fldma01.c registers the same handler). Runs, as an interrupt (the console stops the game for a
   moment to run it), when the graphics chip has finished a drawing that is to be read back.
   Games: Both games.
   Versions: Japanese. */
s32 IntGsStoreImageHandler(s32 cause) {
    sceDmaChan *chan;

    if (gStoreImageQuadwords != 0) {
        chan = flPs2State.dmaChan[1];
        /* Turn the data gate round: from the graphics chip to main memory (VIF1_STAT's 0x800000 and GS_BUSDIR 1). */
        HW_REG32(VIF1_STAT) = 0x800000;     /* FDR: VIF1 FIFO from GS to memory */
        HW_REG64(GS_BUSDIR) = 1;
        iDisableIntc(GS_INTC);
        chan->chcr.TTE = 1;
        chan->chcr.TIE = 0;
        /* adxt: where the picture goes (only the name is a sound library's word: it holds this address). */
        sceDmaRecvN(chan, (void *)adxt, gStoreImageQuadwords);
        adxt = 0;
        gStoreImageQuadwords = 0;
    }
    SYNC_EI();
    return 0;
}

/* Sends one queued entry down the copier's lane (its DMA channel): a packet chain (kinds 0, 1, 3 to 5) goes as it is; a
   read-back (kind 2) first lets the graphics chip's "finish" signal through, so that IntGsStoreImageHandler collects
   the picture. inInterrupt picks the calls that are safe inside an interrupt (a short task the hardware runs between
   the game's steps) and skips the cache flush (writing the processor's quick copy of memory out, so the copier reads
   what was written). Runs once a frame, when start_dma_send starts the frame's sending. Name: worked out from what it
   does.

   match: the original writes these steps out again inside flPS2DmaInterrupt; here they sit in one helper that the
   compiler copies into start_dma_send.

   Games: Both games.
   Versions: Japanese. */
static inline void send_entry(DmaQueue *q, sceDmaChan *chan, u32 entry, s32 inInterrupt) {
    switch (ENTRY_KIND(entry)) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
        chan->chcr.TTE = 1;
        chan->chcr.TIE = 1;
        if (!inInterrupt) {
            FlushCache(0);
        }
        sceDmaSend(chan, (void *)(entry & 0x0FFFFFFF));
        break;
    case 2:
        /* A read-back: keep the picture's address and size, clear the GS's finish mark and let only it through. */
        adxt = ((u32 *)(entry & 0x0FFFFFFF))[0x20];
        gStoreImageQuadwords = ((u32 *)(entry & 0x0FFFFFFF))[0x21];
        HW_REG64(GS_CSR) = 2;               /* clear FINISH */
        gStoreImageSavedImr = HW_REG64(GS_IMR);
        HW_REG64(GS_IMR) = ~(u64)0x200;     /* let FINISH through */
        if (inInterrupt) {
            iEnableIntc(GS_INTC);
        } else {
            EnableIntc(GS_INTC);
        }
        q->flags |= 1;
        chan->chcr.TTE = 0;
        chan->chcr.TIE = 0;
        if (!inInterrupt) {
            FlushCache(0);
        }
        sceDmaSend(chan, (void *)(entry & 0x0FFFFFFF));
        break;
    }
}

/* flPS2DmaInterrupt: flPS2 stands for Capcom's PS2 hardware code, Dma for DMA copy. The copier's "send finished" task
   (an interrupt: the hardware stops the game for a moment to run it): once the packet just sent has finished, sends the
   next queued entry of the frame being drawn, until the list is empty. Runs each time the console says a copy ended,
   many times a frame. Name: from Monster Hunter 1's decomp (mh1-xbox's flsys02.c passes it to flPS2DmaInitControl).

   match: the handler ends with Sony's ExitHandler() (SYNC_EI), written as machine instructions; that is what makes
   the compiler lay the function out as the original does.

   Games: Both games.
   Versions: Japanese. */
// src: shaped after Monster Hunter 2's DmaQueue_Handler (mh2-decomp, CC0), src/main/dma_queue.c
s32 flPS2DmaInterrupt(s32 channel) {
    DmaQueue *q = &flPs2VIF1Control;
    u32 chcr;
    u32 entry;
    s32 b;
    u32 *list;

    switch (channel) {
    case 1:
        /* Only when the lane has stopped, and (when it follows a chain of headings) only for a heading that asked for
           the signal. The lane's control word: 0x100 is "still running"; its 0xC part says how it sends, 4 is "follow
           the chain"; 0x80 and 0x80000000 mark that the heading asked for the signal. */
        chcr = HW_REG32(gDmaChannelChcr[q->channel]);
        if (chcr & 0x100) {
            break;                          /* still running */
        }
        if ((chcr & 0xC) == 4) {            /* chain mode: only the tag that asked for an interrupt */
            if (!(chcr & 0x80)) {
                break;
            }
            if (!(chcr & 0x80000000)) {
                break;
            }
        } else if ((chcr & 0xC) != 0 || !(q->flags & 1)) {
            break;
        }
        /* Take the entry just sent off the list being drawn. */
        b = flPs2State.bufIndex ^ 1;
        list = (u32 *)flPS2GetSystemBuffAdrs(q->handle[b]);
        q->count[b]--;
        entry = list[q->rd[b]++];
        if (q->rd[b] == q->size) {
            q->rd[b] = 0;
        }
        switch (ENTRY_KIND(entry)) {
        case ENTRY_READ_BACK:
            /* A read-back has finished: put the graphics chip and its data gate (VIF1) back as they were. */
            q->flags = 0;
            HW_REG32(VIF1_STAT) = 0;
            HW_REG64(GS_BUSDIR) = 0;
            HW_REG64(GS_IMR) = gStoreImageSavedImr;
            *(volatile u128 *)VIF1_FIFO = gVifPath3UnmaskCode;
            break;
        }
        /* Send the next entry, if there is one. */
        if (q->wr[b] != q->rd[b]) {
            entry = list[q->rd[b]];
            q->current = entry;
            chcr = ENTRY_KIND(entry);
            entry &= 0x0FFFFFFF;
            if (entry != 0) {
                switch (chcr) {
                case 0:
                case 1:
                case 3:
                case 4:
                case 5:
                    flPs2State.dmaChan[q->channel]->chcr.TTE = 1;
                    flPs2State.dmaChan[q->channel]->chcr.TIE = 1;
                    sceDmaSend(flPs2State.dmaChan[q->channel], (void *)entry);
                    break;
                case 2:
                    adxt = ((u32 *)entry)[0x20];
                    gStoreImageQuadwords = ((u32 *)entry)[0x21];
                    HW_REG64(GS_CSR) = 2;               /* clear FINISH */
                    gStoreImageSavedImr = HW_REG64(GS_IMR);
                    HW_REG64(GS_IMR) = ~(u64)0x200;     /* let FINISH through */
                    iEnableIntc(GS_INTC);
                    q->flags |= 1;
                    flPs2State.dmaChan[q->channel]->chcr.TTE = 0;
                    flPs2State.dmaChan[q->channel]->chcr.TIE = 0;
                    sceDmaSend(flPs2State.dmaChan[q->channel], (void *)entry);
                    break;
                }
            }
        }
        break;
    }
    SYNC_EI();
    return 0;
}
/* start_dma_send: dma stands for DMA copy. Starts sending the frame just built, and switches to filling the other list.
   Runs once a frame, when the frame's drawing is built. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void start_dma_send(void) {
    DmaQueue *q = &flPs2VIF1Control;
    s32 b;
    u32 *list;
    u32 entry;
    sceDmaChan *chan;

    q->lastTag = 0;
    q->lastPtr = NULL;
    b = flPs2State.bufIndex;
    flPs2State.bufIndex = b ^ 1;
    if (q->count[b] == 0) {
        return;
    }
    chan = flPs2State.dmaChan[q->channel];
    list = (u32 *)flPS2GetSystemBuffAdrs(q->handle[b]);
    entry = list[q->rd[b]];
    q->current = entry;
    send_entry(q, chan, entry, 0);
}

/* flPS2DmaWait: flPS2 stands for Capcom's PS2 hardware code, Dma for DMA copy.
   Waits until the frame being drawn has been sent and the channel has stopped. Answers 1. Name: from Monster Hunter 1's
   decomp (mh1-xbox).
   Called every frame before the next frame's data is sent, and while loading screens draw.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0016EFD0
s32 flPS2DmaWait(void) {
#ifdef VERSION_F2_PAL
    s32 b = flPs2State.bufIndex ^ 1;

    while (*(volatile u32 *)&flPs2VIF1Control.count[b] != 0) {
    }
#else
    volatile u32 *count = &flPs2VIF1Control.count[flPs2State.bufIndex ^ 1];

    while (*count != 0) {
    }
#endif
    while (sceDmaSync(flPs2State.dmaChan[1], 1, 0) != 0) {
    }
    return 1;
}
#if defined(VERSION_F2) || defined(VERSION_F1_US)
#endif

/* flPS2DmaTerminate: flPS2 stands for Capcom's PS2 hardware code, Dma for DMA copy. Finishes everything queued: waits
   for the frame being drawn, then sends and waits for the one being built. Answers 0 when nothing was queued at all, or
   (after the wait) when nothing was waiting in the list being built; else 1. The game runs it before it changes memory
   the queue may still read (flCompact).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   How the games differ: File 2 also sets D_0024AC1C to 2 (what that is for is not known yet).

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0016F050
s32 flPS2DmaTerminate(void) {
    if (flPs2VIF1Control.count[0] == 0 && flPs2VIF1Control.count[1] == 0) {
        return 0;
    }
    flPS2DmaWait();
    if (flPs2VIF1Control.count[flPs2State.bufIndex] == 0) {
        return 0;
    }
    start_dma_send();
    flPS2DmaWait();
    flPS2SystemTmpBuffFlush();
#if defined(VERSION_F2) || defined(VERSION_F1_US)
    D_0024AC1C = 2;
#endif
    return 1;
}
