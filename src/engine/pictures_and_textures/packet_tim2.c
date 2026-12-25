/* BOTH GAMES | engine > pictures and textures > packet_tim2.c */
/* Making a texture (a picture the graphics chip paints onto models and menus) and its palette (its table of colours)
   from a TIM2 file, Sony's picture file format. A TIM2 picture can hold mip levels: smaller copies, each half the width
   and height of the last, drawn when the thing is far away.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/packet_tim2.c. The defines below give the donor's names to
   symbols the game's lists name otherwise.

   Games: Both games.
   Versions: Japanese. */
/* The donor's names for symbols the game's lists name otherwise. */
#define Tim2_GetClut plTIM2GetPaletteAddressFromImage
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

#include "capcom/common_9.h"
#include "capcom/texture.h"
#include "capcom/dma.h"
#include "capcom/pad_2.h"
#include "capcom/syswork.h"
#include "capcom/packet_tim2.h"
#include "capcom/mem_util.h"
#include "capcom/tim2_file.h"


/* Makes a texture from picture 0 of TIM2 file `file`, with all its mip levels, and for a 4- or 8-bit picture its
   palette too. Answers the texture's handle (its number) in the low 16 bits and the palette's (0 if none) in the high
   16; 0 when the file is not TIM2. mode goes to the texture and palette set-up calls. Runs when a picture file is
   loaded into the resource cache (rescache_alloc_load_variantA).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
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
    /* Take a free texture record and describe the picture's levels from the file. */
    texHandle = Tex_FindFree();
    texRec = &gTexRecs[(texHandle & 0xFFFF) - 1];
    lastLevel = Tim2_LastLevel(file);
    if (Tim2_DescribeLevels(levels, file) == 0) {
        return 0;
    }
    Tex_SetupRec(levels, lastLevel + 1, texHandle, mode);
    /* A block of memory for all the levels' pixels. */
    texRec->mem = flPS2GetSystemMemoryHandle(texRec->size, 2);
    dst = Mem_GetAddr(texRec->mem);
    levelWidth = texRec->width;
    levelHeight = texRec->height;
    for (i = 0; i <= lastLevel; i++) {
        /* Each level by its pixel format: 0 4-bit, 1 8-bit (both reordered into the chip's layout when the record asks,
           "swizzled"), 2 16-bit, 3 and 4 32-bit (4 with its see-through values changed to the chip's range). */
        switch (levels[i].bpp) {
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
        /* The next level is half as wide and half as tall. */
        levelWidth >>= 1;
        levelHeight >>= 1;
        dst += size;
    }
    /* Hand the texture to the graphics side. */
    Tex_Upload(texHandle, mode);
    /* A 4- or 8-bit picture: its colours come from a palette, made the same way. */
    if (texRec->psm == GS_PSMT4 || texRec->psm == GS_PSMT8) {
        palHandle = Pal_FindFree();
        palRec = &gPalRecs[((palHandle & 0xFFFF0000) >> 16) - 1];
        Tim2_DescribeClut(&pal, file);
        Pal_SetupRec(&pal, palHandle, mode);
        palRec->mem = flPS2GetSystemMemoryHandle(palRec->size, 2);
        dst = Mem_GetAddr(palRec->mem);
        Mem_Copy(dst, Tim2_GetClut(file), palRec->size);
        if (pal.bpp == 4) {
            Tex_AlphaToGs(dst, palRec->width, palRec->height);
        }
        Pal_Upload(palHandle, mode);
    }
    return texHandle | palHandle;
}
