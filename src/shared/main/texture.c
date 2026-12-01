/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/texture.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gDmaQueue flPs2VIF1Control
#define Packet_Alloc flPS2GetSystemTmpBuff
#define Mem_GetAddr flPS2GetSystemBuffAdrs
#define Dma_BuildEndPacket flPS2VIF1MakeEndLoadImage
#define Debug_Printf flLogOut
#define Dma_EndPacketSize flPS2VIF1CalcEndLoadImageSize
#define Dma_ImagePacketSize flPS2VIF1CalcLoadImageSize
#define Pal_SetupRec flPS2GetPaletteInfoFromContext
#define Pal_Upload flPS2CreatePaletteHandle
#define Pal_VramBlocks flPS2GetPaletteVramBlock
#define Tex_Log2 flPS2GetTextureBuffWidth
#define Tex_Reserve flPS2GetVramFreeArea
#define Tex_SendLevels flPS2VramTrans
#define Tex_SetupRec flPS2GetTextureInfoFromContext
#define Tex_Size flPS2GetTextureSize
#define Tex_Upload flPS2CreateTextureHandle
#define gTexRecs flTexture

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


/*
 * Creates a texture handle from img (one mip level) with mode (the
 * TexRec mode: 1 and 4 keep it out of GS memory). Without pixels, GS
 * memory is reserved and an empty pixel block allocated; otherwise the
 * pixels are converted to the GS layout and sent (Tex_Upload). Returns the
 * handle (index + 1 of gTexRecs), 0 when none is free.
 */
// src: MH2 0x0017B330
// src: MH1 0x00187D10
u32 flCreateTextureHandle(Image *img, s32 mode) {
    u32 handle;
    TexRec *texRec;

    handle = Tex_FindFree();
    if (handle == 0) {
        return 0;
    }
    texRec = &gTexRecs[(handle & 0xFFFF) - 1];
    Tex_SetupRec(img, 1, handle, mode);
    if (img->pixels == NULL) {
        Tex_Reserve(&handle, 1);
        texRec->mem = Mem_Alloc(texRec->size, 2);
        gTexCount++;
    } else {
        flPS2ConvertTextureFromContext(img, texRec, 0);
        Tex_Upload(handle, mode);
    }
    return handle;
}

s32 Tex_SetupRec(Image *img, u32 levels, u32 handle, s32 mode);


/* Sends the texture to GS memory unless mode is TEX_MODE_DEFERRED or
 * TEX_MODE_ON_DEMAND (it becomes TEX_MODE_ON_DEMAND also when no GS memory
 * is free). */
// src: MH2 0x0017B570
// src: MH1 0x00188010
s32 Tex_Upload(u32 handle, s32 mode) {
    TexRec *texRec = &gTexRecs[(u16)handle - 1];
    u128 *endPkt;

retry:
    switch (mode) {
    case TEX_MODE_DEFERRED:
    case TEX_MODE_ON_DEMAND:
        break;
    case 5:
    case 2:
    case 3:
    default:
        if (Tex_Reserve(&handle, 1) == 0) {
            mode = TEX_MODE_ON_DEMAND;
            texRec->mode = TEX_MODE_ON_DEMAND;
            goto retry;
        }
        Tex_SendLevels(texRec);
        endPkt = Packet_Alloc(Dma_EndPacketSize(texRec->size), 16);
        Dma_BuildEndPacket(endPkt, 1);
        DmaQueue_AddChain(0, (u32)endPkt & 0x0FFFFFFF, (u32 *)endPkt, &gDmaQueue);
        break;
    }
    gTexCount++;
    return 1;
}


/*
 * Queues the upload of every mip level of rec from its heap pixels (mem)
 * to its GS address (Tex_LevelVram), one load-image chain per level. When
 * rec->swizzled is set (swizzled pixels) each level is sent as 32-bit
 * xferW x xferH.
 */
// src: MH2 0x0017B670
// src: MH1 0x00188110
void Tex_SendLevels(TexRec *rec) {
    u32 src;
    u32 i;
    s32 levelWidth;
    s32 levelHeight;

    s32 size;
    u128 *pkt;
    u128 *last;
    s32 vram;

    src = (u32)Mem_GetAddr(rec->mem);
    levelWidth = rec->width;
    levelHeight = rec->height;
    for (i = 0; i < rec->levels; i++) {
        switch (rec->psm) {
        case GS_PSMT4:
            size = (levelWidth * levelHeight) >> 1;
            break;
        case GS_PSMT8:
            size = levelWidth * levelHeight;
            break;
        case GS_PSMCT16:
            size = levelWidth * levelHeight * 2;
            break;
        case GS_PSMCT24:
            size = levelWidth * levelHeight * 4;
            break;
        case GS_PSMCT32:
            size = levelWidth * levelHeight * 4;
            break;
        }
        pkt = Packet_Alloc(Dma_ImagePacketSize(size), 16);
        vram = Tex_LevelVram(rec, i);
        if (rec->swizzled == 0) {
            last = Dma_BuildLoadImage(pkt, 1, src, size, vram, levelWidth / 64, rec->psm, 0, 0, levelWidth, levelHeight);
        } else {
            last = Dma_BuildLoadImage(pkt, 1, src, size, vram, rec->xferW / 64, 0, 0, 0, rec->xferW, rec->xferH);
        }
        DmaQueue_AddChain(0, ((u32)pkt & 0x0FFFFFFF) | 0x10000000, (u32 *)last, &gDmaQueue);
        levelWidth >>= 1;
        levelHeight >>= 1;
        src += size;
    }
}


/*
 * GS address (256-byte blocks) of mip level level of rec: its vram plus
 * the sizes of the levels before it. Returns -1 when level is past the
 * last level or the psm is unknown.
 */
// src: MH2 0x0017B890
s32 Tex_LevelVram(TexRec *rec, u32 level) {
    s32 i;
    s32 levelWidth;
    s32 levelHeight;
    s32 vram;
    s32 size;

    if (rec->levels <= level) {
        return -1;
    }
    levelWidth = rec->width;
    levelHeight = rec->height;
    vram = rec->vram;
    for (i = 0; i < (s32)level; i++) {
        switch (rec->psm) {
        default:
            return -1;
        case GS_PSMT4:
            size = (levelWidth * levelHeight) >> 1;
            break;
        case GS_PSMT8:
            size = levelWidth * levelHeight;
            break;
        case GS_PSMCT16:
            size = levelWidth * levelHeight * 2;
            break;
        case GS_PSMCT24:
            size = levelWidth * levelHeight * 4;
            break;
        case GS_PSMCT32:
            size = levelWidth * levelHeight * 4;
            break;
        }
        vram += (size + 255) / 256;
        levelWidth >>= 1;
        levelHeight >>= 1;
    }
    return vram;
}

u32 Tex_FindFree(void);

u32 flCreatePaletteHandle(Image *img, s32 mode);


/*
 * Fills the palette record of handle from img: format (16, 24 or 32 bits),
 * mode, size as a texture (16 x 16 for 256 colours, 8 x 2 for 16), one
 * level, GS memory blocks and bytes. Returns 1, 0 (with a debug message)
 * when img is more than one row or of another depth.
 */
extern char D_00223A00[];
extern char D_00223A40[];
// src: MH2 0x0017BAD0
// src: MH1 0x00188570
s32 Pal_SetupRec(Image *img, u32 handle, s32 mode) {
    TexRec *palRec = &gPalRecs[((handle & 0xFFFF0000) >> 16) - 1];

    if (img->height != 1) {
        Debug_Printf(D_00223A00 /* "Supported only 1 palette. Unallocatable. @flCreatePaletteHandle" */);
        return 0;
    }
    switch (img->bpp) {
    default:
        Debug_Printf(D_00223A40 /* "Not supported texture bit depth @flCreatePaletteHandle" */);
        return 0;
    case 2:
        palRec->psm = GS_PSMCT16;
        palRec->fmt = 2;
        break;
    case 3:
        palRec->psm = GS_PSMCT24;
        palRec->fmt = 3;
        break;
    case 4:
        palRec->psm = GS_PSMCT32;
        palRec->fmt = 4;
        break;
    }
    if (img->width == 256) {
        palRec->width = 16;
        palRec->height = 16;
    } else {
        palRec->width = 8;
        palRec->height = 2;
    }
    palRec->flags = img->flags;
    palRec->mode = mode;
    palRec->used = 1;
    palRec->tw = Tex_Log2(palRec->width);
    palRec->th = Tex_Log2(palRec->height);
    palRec->swizzled = 0;
    palRec->mem = 0;
    palRec->locked = NULL;
    palRec->lockFlag = 0;
    palRec->levels = 1;
    palRec->blocks = Pal_VramBlocks(palRec);
    palRec->align = 1;
    palRec->size = Tex_Size(palRec->psm, palRec->width, palRec->height, palRec->levels);
    return 1;
}


/*
 * Sends the palette of handle to GS memory unless mode is 1 or 4 (mode 4
 * also when no GS memory is free), as Tex_Upload does for textures.
 * Returns 1.
 */
// src: MH2 0x0017BC50
// src: MH1 0x001886F0
s32 Pal_Upload(u32 handle, s32 mode) {
    TexRec *palRec = &gPalRecs[((handle & 0xFFFF0000) >> 16) - 1];
    u128 *endPkt;

retry:
    switch (mode) {
    case TEX_MODE_DEFERRED:
    case TEX_MODE_ON_DEMAND:
        break;
    case 5:
    case 2:
    case 3:
    default:
        if (Tex_Reserve(&handle, 1) == 0) {
            mode = TEX_MODE_ON_DEMAND;
            palRec->mode = TEX_MODE_ON_DEMAND;
            goto retry;
        }
        Tex_SendLevels(palRec);
        endPkt = Packet_Alloc(Dma_EndPacketSize(palRec->size), 16);
        Dma_BuildEndPacket(endPkt, 1);
        DmaQueue_AddChain(0, (u32)endPkt & 0x0FFFFFFF, (u32 *)endPkt, &gDmaQueue);
        break;
    }
    gPalCount++;
    return 1;
}

u32 Pal_FindFree(void);

s32 flReleaseTextureHandle(u32 handle);

s32 Tex_ReleaseKeep(u32 handle);

s32 flReleasePaletteHandle(u32 handle);

s32 Pal_ReleaseKeep(u32 handle);

s32 flLockTexture(void *rect, u32 handle, Image *img, s32 flag);

s32 flLockPalette(void *rect, u32 handle, Image *img, s32 flag);

s32 Tex_Lock(void *rect, TexRec *rec, Image *img, s32 flag, s32 isPalette);

s32 flUnlockTexture(u32 handle);

s32 flUnlockPalette(u32 handle);

s32 Tex_Unlock(TexRec *rec);

s32 Tex_Use(s32 n, u32 *handles);

s32 Tex_MakeResident(s32 handleCount, u32 *handles);
