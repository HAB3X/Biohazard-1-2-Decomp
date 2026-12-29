/* BOTH GAMES | engine > pictures and textures > fltex01.c */
/* Capcom's flPS2 textures (a texture is a picture the console's drawing chip, the GS, paints onto models and the
   screen): filling in a texture's entry in the texture table from a description of the picture.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/main/fl/fltex01.c. */
#include "fltex.h"

/* A texture as it is handed in. */
typedef struct TEXCTX {
    int x0;             /* 0x00 */
    int w;              /* 0x04 */
    int h;              /* 0x08 */
    int x0C;            /* 0x0C */
    int cache;          /* 0x10 */
    int fmt;            /* 0x14: 0 4-bit, 1 8-bit, 2 16-bit, 3 24-bit, 4 32-bit */
} TEXCTX;

/* MH1's names for the two messages "Not supported width...%d" and "Not supported height...%d". */
extern char lit_401_0035BEB0[], lit_402_0035BEF0[];

int flPS2GetTextureBuffWidth();

s16 flPS2GetTextureVramBlock(FlTexture *t);

int flPS2GetTextureSize(int pix, int w, int h, int mips);

s32 flLogOut(char *fmt, ...);

/* Fills in texture handle's entry in the texture table from the picture's description c, when the game makes a texture
   from a picture file (a BMP or TIM2 file, or a new empty texture): its size, its colour format, how many sizes of the
   picture it has, the full one included (mips), when its pixels go to graphics memory (mode: TEX_MODE_* in
   capcom/texture.h), and the sizes the GS works with. Width and height must each be 32, 64, 128, 256,
   512 or 1024 pixels; any other gets a debug message ("Not supported width...%d" or the height one) and 0. Returns 1
   when the entry is filled in.
   Name: from Monster Hunter 1's decomp (mh1-xbox). */
// src: MH1 0x00187DF0
int flPS2GetTextureInfoFromContext(TEXCTX *c, int mips, int handle, int mode) {
    FlTexture *t = &flTexture[(handle & 0xFFFF) - 1];
    int n;

    /* The entry is in use; take the mode, the size and the count of sizes; nothing loaded or locked yet. */
    t->be_flag = 1;
    t->flag = mode;
    t->desc = c->x0;
    t->width = c->w;
    t->height = c->h;
    t->dma_type = 0;
    t->mem_handle = 0;
    t->lock_ptr = 0;
    t->lock_flag = 0;
    t->tex_num = mips;
    /* The colour format: 0 4 bits a pixel (16 colours from a palette), 1 8 bits (256), 2 16 bits, 3 24 bits, 4 32 bits.
       */
    switch (c->fmt) {
    case 0:
        t->format = PSMT4;
        t->bitdepth = 0;
        break;
    case 1:
        t->format = PSMT8;
        t->bitdepth = 1;
        break;
    case 2:
        t->format = PSMCT16;
        t->bitdepth = 2;
        break;
    case 3:
        t->format = PSMCT24;
        t->bitdepth = 3;
        break;
    case 4:
        t->format = PSMCT32;
        t->bitdepth = 4;
        break;
    }
    /* The width: refused unless it is one of the sizes above; then its width as the GS stores it. */
    n = c->w;
    switch (n) {
    case 0x400:
    case 0x200:
    case 0x100:
    case 0x80:
    case 0x40:
    case 0x20:
        break;
    default:
        flLogOut(lit_401_0035BEB0, n);
        return 0;
    }
    t->tw = flPS2GetTextureBuffWidth(t->width, n);
    /* The same for the height. */
    n = c->h;
    switch (n) {
    case 0x400:
    case 0x200:
    case 0x100:
    case 0x80:
    case 0x40:
    case 0x20:
        break;
    default:
        flLogOut(lit_402_0035BEF0, n);
        return 0;
    }
    t->th = flPS2GetTextureBuffWidth(t->height, n);
    /* How many blocks of the GS's picture memory (VRAM) it needs (block_align set to 0x20), and its size in bytes. */
    t->block_size = flPS2GetTextureVramBlock(t);
    t->block_align = 0x20;
    t->size = flPS2GetTextureSize(t->format, t->width, t->height, t->tex_num);
    return 1;
}
