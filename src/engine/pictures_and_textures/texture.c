/* BOTH GAMES | engine > pictures and textures > texture.c */
/* Texture and palette handles. A texture is a picture the graphics chip (the GS) draws onto shapes; a palette is a
   picture's list of colours. To draw a picture the game copies it into the GS's own 4 MiB of memory ("GS memory"). A
   handle is the number the rest of the game keeps for a loaded picture: a record number + 1 (a texture's in the low 16
   bits, a palette's in the high 16), in the tables gTexRecs and gPalRecs of 256 records each. flCreateTextureHandle
   makes a texture handle from an Image, Tex_Upload sends its pixels to GS memory, and the release functions free the
   record (fltex.c has the others). A texture can have mip levels: smaller copies (half the width and height each) for
   drawing it far away. From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/texture.c.
   Games: Both games.
   Versions: Japanese. */
/* The donor's names for symbols the game's lists name otherwise. */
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

#include "capcom/common_9.h"
#include "capcom/dma.h"
#include "capcom/texture.h"
#include "capcom/heap.h"
#include "capcom/gs_setup.h"
#include "capcom/mem_util.h"
#include "capcom/packet_tim2.h"

u128 *Dma_BuildLoadImage(u128 *pkt, u32 irq, u32 src, u32 size, s16 dbp, s16 dbw, s16 psm, s16 dx, s16 dy, s16 w,
                         s16 h);

extern DmaQueue gDmaQueue;

extern char gPaletteNotOneRowMsg[];
extern char gPaletteBitDepthMsg[];

/* flCreateTextureHandle: fl stands for Capcom's low-level library.
   Makes a texture handle from img (one mip level) with mode, which says when its pixels go to GS memory: modes 1 and
   4 (TEX_MODE_DEFERRED and TEX_MODE_ON_DEMAND) wait until the picture is first drawn; the others go now. Without
   pixels, GS memory is set aside and an empty block of main memory made for them; otherwise the pixels are put in the
   GS's order and sent (Tex_Upload). Answers the handle (record number + 1), 0 when no record is free. Runs when a
   movie starts, for the picture its frames are drawn into (Movie_CreateTexture).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   @bug: Tex_FindFree gives 257 (0x101) when all 256 records are in use, not 0, so the test below never catches it
   and record 257, one past the end of the 256 texture records, is overwritten. packet_tim2.c does not test at all.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x0017B330
// src: MH1 0x00187D10
u32 flCreateTextureHandle(Image *img, s32 mode) {
    u32 handle;
    TexRec *texRec;

    /* A free record, or stop. */
    handle = Tex_FindFree();
    if (handle == 0) {
        return 0;
    }
    /* Fill the record from the picture: its size, pixel format and mode. */
    texRec = &gTexRecs[(handle & 0xFFFF) - 1];
    Tex_SetupRec(img, 1, handle, mode);
    /* No pixels yet: set GS memory aside and make an empty block of main memory for them; count one more texture in
       use (gTexCount). */
    if (img->pixels == NULL) {
        Tex_Reserve(&handle, 1);
        texRec->mem = flPS2GetSystemMemoryHandle(texRec->size, 2);
        gTexCount++;
    } else {
        /* Pixels: reorder them for the GS and send them. */
        flPS2ConvertTextureFromContext(img, texRec, 0);
        Tex_Upload(handle, mode);
    }
    return handle;
}

/* Sends the texture of handle to GS memory, unless mode is 1 or 4 (TEX_MODE_DEFERRED or TEX_MODE_ON_DEMAND: the
   texture goes up when it is first drawn). Modes 2, 3 and 5 go now. With no GS memory free it becomes mode 4 and waits
   too. Then it counts one more texture in use (gTexCount). Answers 1. Runs when a picture is loaded
   (flCreateTextureHandle, packet_tim2.c).
   Name: from Monster Hunter 2's decomp; the symbol lists call it flPS2CreateTextureHandle, from Monster Hunter 1's
   decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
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
        /* No room in GS memory: keep it for later and try again as on-demand. */
        if (Tex_Reserve(&handle, 1) == 0) {
            mode = TEX_MODE_ON_DEMAND;
            texRec->mode = TEX_MODE_ON_DEMAND;
            goto retry;
        }
        /* Queue the pixels, then a closing block of commands (a "packet") that tells the GS the copy has ended. */
        Tex_SendLevels(texRec);
        endPkt = Packet_Alloc(Dma_EndPacketSize(texRec->size), 16);
        Dma_BuildEndPacket(endPkt, 1);
        DmaQueue_AddChain(0, (u32)endPkt & 0x0FFFFFFF, (u32 *)endPkt, &gDmaQueue);
        break;
    }
    gTexCount++;
    return 1;
}

/* Tex_SendLevels: Tex_ stands for textures.
   Queues the copy of every mip level of rec from its pixels in main memory (mem) to its place in GS memory
   (Tex_LevelVram), one list of copy jobs per level for the DMA (the hardware that copies memory while the main chip
   does other work). A record whose pixels are already in the GS's own order ("swizzled") is sent as plain 32-bit
   pixels, its copy width and height (xferW by xferH). What the player sees: a picture appears on a model or menu once
   its copy is done. Runs when a texture or palette is sent (Tex_Upload, Pal_Upload).
   Name: from Monster Hunter 2's decomp; the symbol lists call it flPS2VramTrans, from Monster Hunter 1's decomp
   (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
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
        /* This level's size in bytes, from its pixel format: 4 or 8 bits, 16, 24 or 32 bits a pixel. A 24-bit pixel
           takes 4 bytes, as the GS keeps it in a 32-bit word. */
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
        /* The copy packet: as its format, or as 32-bit pixels when swizzled. */
        if (rec->swizzled == 0) {
            last =
                Dma_BuildLoadImage(pkt, 1, src, size, vram, levelWidth / 64, rec->psm, 0, 0, levelWidth, levelHeight);
        } else {
            last = Dma_BuildLoadImage(pkt, 1, src, size, vram, rec->xferW / 64, 0, 0, 0, rec->xferW, rec->xferH);
        }
        /* Queue the level's copy. Its address goes with 0x10000000 in its top bits (the closing packet's has none);
           what that mark is for is not known yet. */
        DmaQueue_AddChain(0, ((u32)pkt & 0x0FFFFFFF) | 0x10000000, (u32 *)last, &gDmaQueue);
        /* The next level is half as wide and half as tall. */
        levelWidth >>= 1;
        levelHeight >>= 1;
        src += size;
    }
}

/* Tex_LevelVram: Tex_ stands for textures, Vram for graphics memory.
   Answers where mip level level of rec starts in GS memory (in 256-byte blocks): its start plus the sizes of the levels
   before it. -1 when level is past the last level, or, for level 1 and up, when the pixel format is not known (level 0
   answers the start whatever the format). Runs when a texture's levels are sent (Tex_SendLevels) and when the GS is
   told where a texture to draw is (Gs_BuildTexRegisters).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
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
    /* Add each earlier level's size, rounded up to whole 256-byte blocks. */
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

/* Fills the palette (colour list) record of handle from img: its format (16, 24 or 32 bits a colour), mode, size as a
   picture (16 by 16 for 256 colours, 8 by 2 for any other count), one level, its GS memory blocks and bytes. Answers
   1, or 0 with a debug message when img is more than one row or of another depth. Runs when a picture with a palette
   is loaded (packet_tim2.c, png_and_bmp.c).
   Name: from Monster Hunter 2's decomp; the symbol lists call it flPS2GetPaletteInfoFromContext, from Monster Hunter
   1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x0017BAD0
// src: MH1 0x00188570
s32 Pal_SetupRec(Image *img, u32 handle, s32 mode) {
    TexRec *palRec = &gPalRecs[((handle & 0xFFFF0000) >> 16) - 1];

    if (img->height != 1) {
        Debug_Printf(gPaletteNotOneRowMsg /* "Supported only 1 palette. Unallocatable. @flCreatePaletteHandle" */);
        return 0;
    }
    /* The colour format, from bytes a colour (2, 3 or 4). */
    switch (img->bpp) {
    default:
        Debug_Printf(gPaletteBitDepthMsg /* "Not supported texture bit depth @flCreatePaletteHandle" */);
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
    /* The palette's shape as a picture. */
    if (img->width == 256) {
        palRec->width = 16;
        palRec->height = 16;
    } else {
        palRec->width = 8;
        palRec->height = 2;
    }
    /* The rest of the record: its mode, in use, the width and height as powers of 2 (tw, th), not swizzled, no main
       memory block, not locked, one level, its GS memory blocks and alignment, and its size in bytes. */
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

/* Sends the palette (colour list) of handle to GS memory unless mode is 1 or 4 (TEX_MODE_DEFERRED or
   TEX_MODE_ON_DEMAND: it goes up when first drawn; it becomes 4 when no GS memory is free), as Tex_Upload does for
   textures; modes 2, 3 and 5 go now. Then it counts one more palette in use (gPalCount). Answers 1. Runs when a
   picture with a palette is loaded (packet_tim2.c, png_and_bmp.c).
   Name: from Monster Hunter 2's decomp; the symbol lists call it flPS2CreatePaletteHandle, from Monster Hunter 1's
   decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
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
        /* No room in GS memory: keep it for later and try again as on-demand. */
        if (Tex_Reserve(&handle, 1) == 0) {
            mode = TEX_MODE_ON_DEMAND;
            palRec->mode = TEX_MODE_ON_DEMAND;
            goto retry;
        }
        /* Queue the colours, then the closing block of commands that tells the GS the copy has ended. */
        Tex_SendLevels(palRec);
        endPkt = Packet_Alloc(Dma_EndPacketSize(palRec->size), 16);
        Dma_BuildEndPacket(endPkt, 1);
        DmaQueue_AddChain(0, (u32)endPkt & 0x0FFFFFFF, (u32 *)endPkt, &gDmaQueue);
        break;
    }
    gPalCount++;
    return 1;
}
