/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/packet_tim2.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Tim2_GetClut plTIM2GetPaletteAddressFromImage
#define Packet_Alloc flPS2GetSystemTmpBuff
#define Mem_GetAddr flPS2GetSystemBuffAdrs
#define Mem_Copy flMemcpy
#define Pal_SetupRec flPS2GetPaletteInfoFromContext
#define Pal_Upload flPS2CreatePaletteHandle
#define Tex_SetupRec flPS2GetTextureInfoFromContext
#define Tex_Swizzle flPS2Conv4_8_32
#define Tex_Upload flPS2CreateTextureHandle
#define Tim2_DescribeClut plTIM2SetPaletteContextFromImage
#define Tim2_DescribeLevels plTIM2SetContextFromImage
#define Tim2_GetLevel plTIM2GetPixelAddressFromImage
#define Tim2_LastLevel plTIM2GetMipmapTextureNum
#define gTexRecs flTexture

#include "mh2/common.h"
#include "mh2/texture.h"
#include "mh2/dma.h"
#include "mh2/pad.h"
#include "mh2/syswork.h"
#include "mh2/packet_tim2.h"
#include "mh2/mem_util.h"
#include "mh2/tim2_file.h"

extern s32 gPacketMode;
extern s32 gPacketBufIdx;
extern u8 *gPacketBuf;
extern u8 *gPacketEnd;
extern u8 *gPacketCur;
extern void *gPacketBlocks[2];

void Packet_InitBuffers(void);

void Packet_Reset(void);

void *Packet_Alloc(u32 size, s32 align);


/*
 * Makes a texture (and, for 4- and 8-bit pictures, a palette) from
 * picture 0 of the TIM2 file tim2 with all its mip levels: copies the
 * pixels into a heap block (swizzled when the record asks), turns
 * 32-bit alpha into the GS range, and uploads them. mode is passed to
 * Tex_SetupRec, Tex_Upload and the palette calls. Returns the texture
 * handle in the low 16 bits and the palette handle (0 if none) in the
 * high 16; 0 when the file is not TIM2.
 */
// src: MH2 0x00180210
u32 Tex_CreateFromTim2(u8 *file, s32 mode) {
    Image levels[7];
    Image pal;
    u32 texHandle;
    u32 palHandle;
    s32 lastLevel;
    TexRec *texRec;
    TexRec *palRec;
    u8 *dst;
    u8 *src;
    s32 i;
    s32 levelWidth;
    s32 levelHeight;
    u32 size;

    palHandle = 0;
    texHandle = Tex_FindFree();
    texRec = &gTexRecs[(texHandle & 0xFFFF) - 1];
    lastLevel = Tim2_LastLevel(file);
    if (Tim2_DescribeLevels(levels, file) == 0) {
        return 0;
    }
    Tex_SetupRec(levels, lastLevel + 1, texHandle, mode);
    texRec->mem = Mem_Alloc(texRec->size, 2);
    dst = Mem_GetAddr(texRec->mem);
    levelWidth = texRec->width;
    levelHeight = texRec->height;
    for (i = 0; i <= lastLevel; i++) {
        switch (levels[i].bpp) { /* bytes per pixel */
        case 0: /* 4 bits */
            size = (levelWidth * levelHeight) >> 1;
            src = Tim2_GetLevel(file, i);
            if (texRec->swizzled == 0) {
                Mem_Copy(dst, src, size);
            } else {
                Tex_Swizzle(levelWidth, levelHeight, src, dst, 0);
            }
            break;
        case 1:
            size = levelWidth * levelHeight;
            src = Tim2_GetLevel(file, i);
            if (texRec->swizzled == 0) {
                Mem_Copy(dst, src, size);
            } else {
                Tex_Swizzle(levelWidth, levelHeight, src, dst, 1);
            }
            break;
        case 2:
            size = levelWidth * levelHeight * 2;
            Mem_Copy(dst, Tim2_GetLevel(file, i), size);
            break;
        case 3:
            size = levelWidth * levelHeight * 4;
            Mem_Copy(dst, Tim2_GetLevel(file, i), size);
            break;
        case 4:
            size = levelWidth * levelHeight * 4;
            Mem_Copy(dst, Tim2_GetLevel(file, i), size);
            Tex_AlphaToGs(dst, levelWidth, levelHeight);
            break;
        }
        levelWidth >>= 1;
        levelHeight >>= 1;
        dst += size;
    }
    Tex_Upload(texHandle, mode);
    if (texRec->psm == GS_PSMT4 || texRec->psm == GS_PSMT8) {
        palHandle = Pal_FindFree();
        palRec = &gPalRecs[((palHandle & 0xFFFF0000) >> 16) - 1];
        Tim2_DescribeClut(&pal, file);
        Pal_SetupRec(&pal, palHandle, mode);
        palRec->mem = Mem_Alloc(palRec->size, 2);
        dst = Mem_GetAddr(palRec->mem);
        Mem_Copy(dst, Tim2_GetClut(file), palRec->size);
        if (pal.bpp == 4) {
            Tex_AlphaToGs(dst, palRec->width, palRec->height);
        }
        Pal_Upload(palHandle, mode);
    }
    return texHandle | palHandle;
}

void Tex_AlphaToGs(u8 *pixels, s32 width, s32 height);
