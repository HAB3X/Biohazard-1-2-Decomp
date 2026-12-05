/* File 2: releasing a palette handle without waiting for the DMA queue, as File 1's texture_mh2.c.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/texture.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define Mem_Free flPS2ReleaseSystemMemory
#define Tex_Evict flPS2DeleteVramList
#define gPalCount gTexCount
#define gPalRecs flTexture
#include "mh2/common.h"
#include "mh2/dma.h"
#include "mh2/texture.h"
#include "mh2/heap.h"
#include "mh2/gs_setup.h"
#include "mh2/mem_util.h"
#include "mh2/packet_tim2.h"

s32 func_0019D230(u32 handle);

/* As flReleasePaletteHandle, without flushing the DMA queue first. */
/* likely: Pal_ReleaseKeep (high; same code as File 1's function of that name) */
// src: MH2 0x0017C000
s32 func_0019D230(u32 handle) {
    TexRec *palRec = &gPalRecs[handle - 1];

    if (handle == 0) {
        return 0;
    }
    if (handle > TEX_MAX) {
        return 0;
    }
    if (palRec->used == 0) {
        return 0;
    }
    Tex_Evict(palRec);
    if (palRec->mem != 0) {
        Mem_Free(palRec->mem);
    }
    Mem_Fill(palRec, 0, sizeof(TexRec));
    gPalCount--;
    return 1;
}
