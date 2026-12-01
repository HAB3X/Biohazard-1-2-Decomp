/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/SLPM_654.28/main/texture_mh2.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/texture.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gDmaQueue flPs2VIF1Control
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
#define TEX_GS_DESC(t, img)                                         \
    switch ((t)->psm) {                                             \
    case GS_PSMT4:                                                  \
        (img)->bpp = 0;                                             \
        (img)->pitch = (img)->width / 2;                            \
        break;                                                      \
    case GS_PSMT8:                                                  \
        (img)->bpp = 1;                                             \
        IMAGE_SET_PITCH(img);                                          \
        break;                                                      \
    case GS_PSMCT16:                                                \
        (img)->bpp = 2;                                             \
        IMAGE_RGBA5551(img);                                        \
        IMAGE_GS_ORDER_16(img);                                          \
        IMAGE_SET_PITCH(img);                                          \
        break;                                                      \
    case GS_PSMCT24:                                                \
        (img)->bpp = 3;                                             \
        IMAGE_RGB888(img);                                          \
        IMAGE_GS_ORDER_32(img);                                          \
        IMAGE_SET_PITCH(img);                                          \
        break;                                                      \
    case GS_PSMCT32:                                                \
        (img)->bpp = 4;                                             \
        IMAGE_RGBA8888(img);                                        \
        IMAGE_GS_ORDER_32(img);                                          \
        IMAGE_SET_PITCH(img);                                          \
        break;                                                      \
    }

s32 func_0019D230(u32 handle);

/* As flReleasePaletteHandle, without flushing the DMA queue first. */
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
