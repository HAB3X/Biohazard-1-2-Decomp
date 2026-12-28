/* BOTH GAMES | engine > drawing > display.c */
/* Video helpers: clearing the GS's memory, the DMA end tag and the v-blank handler.
   Games: Both games.
   Versions: Japanese. */
#include "system.h"
#include "libgraph.h"
#include "sce.h"
#include "kernel.h"
#include "engine_decls.h"
#include "engine_starting_up_decls.h"
#include "capcom/gs_setup.h"
#include "engine_memory_decls.h"
#include "display_decls.h"

/* Used by the US and PAL code below only. */
extern s32 D_0027E578;   /* not 0: leave the sound library's v-blank work out */


/* flPS2VramFullClear: Capcom's PS2 hardware code, graphics memory full clear.
   Wipes all of the graphics chip's memory to black, so nothing left over can flash up. The game
   does this as the picture is set up. It borrows a block of 256 KB (262,144 bytes) from the game's own memory, fills
   it with zeros and sends it to the graphics chip's memory 16 times, one 1024 by 64 strip after another, then gives
   the block back.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void flPS2VramFullClear(void) {
    sceGsLoadImage gp;
    s32 handle;
    void *zero;
    u32 i = 0;

    /* Borrow the block (0x40000 bytes: 256 KB) and fill it with zeros. */
    handle = flPS2GetSystemMemoryHandle(0x40000, 0);
    zero = (void *)flPS2GetSystemBuffAdrs(handle);

    flPS2_Clear_Mem16_16A(zero, 0x4000);
    /* Send it 16 times, one strip of 64 lines lower each time. Before each send, FlushCache makes the processor
       write out the zeros it still holds in its own fast memory, so the copy takes real zeros. Then wait for the
       send to finish. */
    for (; i < 16; i++) {
        sceGsSetDefLoadImage(&gp, 0, 16, 0, 0, i * 64, 1024, 64);
        FlushCache(0);
        sceGsExecLoadImage(&gp, zero);
        sceGsSyncPath(0, 0);
    }
    /* Give the block back. */
    flPS2ReleaseSystemMemory(handle);
}

/* flPS2DmaAddEndTag: Capcom's PS2 hardware code, DMA copy add end tag. Starts a list of drawing commands by writing its
   heading (a "DMA tag"). DMA is the console's copier, which moves data to the graphics chip while the processor gets on
   with other work; the heading tells it how long the list is and that nothing follows it. In: tag, where to write; qwc,
   the list's length in 16-byte units (blocks of 16 bytes, the size the copier moves at once); irq, 1 to have the copier
   signal when it has finished the list; one unused value. Out: the place just after the heading. Used when the screen
   is set up (Gs_SetupDisplay), when a model's parts are packed for drawing (Model_BuildPartPackets) and when new
   pictures are loaded (flPS2VIF1MakeEndLoadImage).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0016DB90
u32 *flPS2DmaAddEndTag(u32 *tag, s32 qwc, s32 irq, s32 unused) {
    *(u128 *)tag = U128_ZERO;
    /* The length, plus the kind of heading: 0x70000000 is "end: nothing follows this list". */
    tag[0] = qwc + 0x70000000;
    /* 0x80000000 asks the copier to signal when it reaches the end. */
    if (irq == 1) {
        tag[0] |= 0x80000000;
    }
    return tag + 4;
}

/* flPS2VSyncCallback: runs 60 times a second, each time the TV finishes drawing a picture.

   It counts the pictures. When the game has a new frame ready and has waited the set number of pictures, it swaps
   which of the two frame buffers the TV shows (two pictures in the graphics chip's memory: the game draws in one
   while the TV shows the other), so the finished frame appears all at once. It also gives the sound streaming code
   its regular turn.
   Name: from Monster Hunter 1's symbols.

   match: declared to give back a number, as Sony's code that calls it expects, though it gives back nothing (as in
   the original).

   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x0018C110
s32 flPS2VSyncCallback(s32 cause) {
    /* Two counts: vcount, the pictures since the last swap (the frame code sets it back to 0), and ps2_v_counter,
       which never goes back, for timers elsewhere (the title screen, the network settings). */
    flPs2State.vcount++;
    ps2_v_counter++;
    /* A finished frame is waiting and enough pictures have gone by: show it, and take the next wait. */
    if (flPs2State.vcount > flPs2State.swapWait && flPs2State.swapRequest == 1) {
        flPs2State.swapRequest = 0;
        flPs2State.swapWait = flPs2State.nextSwapWait;
#ifdef VERSION_F2_PAL
        if (flPs2State.videoMode != 1)
#endif
        flPs2State.dispBuffer ^= 1;
        Gs_ShowFrame(flPs2State.dispBuffer, 0);
    }
#ifdef VERSION_F2_PAL
    if (D_0027E578 == 0)
#endif
    /* The sound streaming's turn. Then switch interrupts back on before leaving (SYNC_EI: an interrupt is the console
       stopping the game for a moment to run a short task like this one; they are held off while it runs). */
    service_adx_vblank();
    SYNC_EI();
}
