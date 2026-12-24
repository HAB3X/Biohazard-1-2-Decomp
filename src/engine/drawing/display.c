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


/* flPS2VramFullClear: Capcom's PS2 hardware code, graphics memory full clear.
   Wipes all of the graphics chip's memory to black, so nothing left over can flash up. The game
   does this as the picture is set up. It borrows a 256 KB block, fills it with zeros and sends it to video memory 16
   times, one 1024 by 64 strip after another, then gives the block back.
   Games: Both games.
   Versions: Japanese. */
void flPS2VramFullClear(void) {
    sceGsLoadImage gp;
    s32 handle;
    void *zero;
    u32 i = 0;

    handle = flPS2GetSystemMemoryHandle(0x40000, 0);
    zero = (void *)flPS2GetSystemBuffAdrs(handle);

    flPS2_Clear_Mem16_16A(zero, 0x4000);
    for (; i < 16; i++) {
        sceGsSetDefLoadImage(&gp, 0, 16, 0, 0, i * 64, 1024, 64);
        FlushCache(0);
        sceGsExecLoadImage(&gp, zero);
        sceGsSyncPath(0, 0);
    }
    flPS2ReleaseSystemMemory(handle);
}

/* flPS2DmaAddEndTag: Capcom's PS2 hardware code, DMA copy add end tag.
   Starts a list of drawing commands by writing its heading (a "DMA tag"). The heading tells the
   hardware how long the list is and that nothing follows it. In: tag, where to write; qwc, the list's length in
   16-byte units; irq, 1 to have the hardware signal when it has finished the list; one unused value. Out: the place
   just after the heading.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0016DB90
u32 *flPS2DmaAddEndTag(u32 *tag, s32 qwc, s32 irq, s32 unused) {
    *(u128 *)tag = U128_ZERO;
    tag[0] = qwc + 0x70000000;
    if (irq == 1) {
        tag[0] |= 0x80000000;
    }
    return tag + 4;
}

/* flPS2VSyncCallback: runs 60 times a second, each time the TV finishes drawing a picture.

   It counts the pictures. When the game has a new frame ready and has waited the set number of pictures, it swaps
   which of the two frame buffers the TV shows, so the finished frame appears all at once. It also gives the sound
   streaming code its regular turn.

   Games: Both games.
   Versions: Japanese. */
/* match: typed s32 as the handler type sceGsSyncVCallback takes; it returns no value, as in the original. */
// src: MH1-SYM 0x0018C110
s32 flPS2VSyncCallback(s32 cause) {
    flPs2State.vcount++;
    ps2_v_counter++;
    if (flPs2State.vcount > flPs2State.swapWait && flPs2State.swapRequest == 1) {
        flPs2State.swapRequest = 0;
        flPs2State.swapWait = flPs2State.nextSwapWait;
        flPs2State.dispBuffer ^= 1;
        Gs_ShowFrame(flPs2State.dispBuffer, 0);
    }
    service_adx_vblank();
    SYNC_EI();
}
