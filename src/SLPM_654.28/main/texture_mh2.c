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

extern s32 gSysTexBlock;

u128 *Dma_BuildLoadImage(u128 *pkt, u32 irq, u32 src, u32 size, s16 dbp, s16 dbw, s16 psm, s16 dx,
                         s16 dy, s16 w, s16 h);
extern DmaQueue gDmaQueue;

u16 Vram_AllocBlock(u32 size);

void Vram_FreeBlock(u32 addr);

u32 flCreateTextureHandle(Image *img, s32 mode);

s32 Tex_SetupRec(Image *img, u32 levels, u32 handle, s32 mode);

s32 Tex_Upload(u32 handle, s32 mode);

void Tex_SendLevels(TexRec *rec);

s32 Tex_LevelVram(TexRec *rec, u32 level);

u32 Tex_FindFree(void);

u32 flCreatePaletteHandle(Image *img, s32 mode);

s32 Pal_SetupRec(Image *img, u32 handle, s32 mode);

s32 Pal_Upload(u32 handle, s32 mode);

u32 Pal_FindFree(void);

s32 flReleaseTextureHandle(u32 handle);

s32 Tex_ReleaseKeep(u32 handle);

s32 flReleasePaletteHandle(u32 handle);


/* As flReleasePaletteHandle, without flushing the DMA queue first. */
// src: MH2 0x0017C000
s32 Pal_ReleaseKeep(u32 handle) {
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

s32 flLockTexture(void *rect, u32 handle, Image *img, s32 flag);

s32 flLockPalette(void *rect, u32 handle, Image *img, s32 flag);

s32 Tex_Lock(void *rect, TexRec *rec, Image *img, s32 flag, s32 isPalette);

s32 flUnlockTexture(u32 handle);

s32 flUnlockPalette(u32 handle);

s32 Tex_Unlock(TexRec *rec);

s32 Tex_Use(s32 n, u32 *handles);

s32 Tex_MakeResident(s32 handleCount, u32 *handles);
