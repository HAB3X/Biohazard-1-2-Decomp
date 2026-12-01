/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/fl/fltex01.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#include "mh1/types.h"

typedef struct TEXH {
    int x0;             /* 0x00 */
    int x4;             /* 0x04 */
    int size;           /* 0x08 total byte size */
    int x0C;            /* 0x0C */
    s16 x10, x12, x14, x16, x18;
    s16 w;              /* 0x1A */
    s16 h;              /* 0x1C */
    u8 _pad1E[2];
    int pix;            /* 0x20 pixel storage format */
    int sysmem;         /* 0x24 system memory handle of the pixel data */
    s16 x28;            /* 0x28 */
    s16 x2A;            /* 0x2A */
    int x2C;            /* 0x2C */
    u32 mips;           /* 0x30 */
    s8 used;            /* 0x34 */
    s8 resident;        /* 0x35 */
    s8 x36;             /* 0x36 */
    s8 x37;             /* 0x37 */
} TEXH;

typedef struct TEXCTX {
    int x0;             /* 0x00 */
    int w;              /* 0x04 */
    int h;              /* 0x08 */
    int x0C;            /* 0x0C */
    int cache;          /* 0x10 */
    int fmt;            /* 0x14 */
} TEXCTX;

extern TEXH flTexture[0x100];
extern TEXH flPalette[0x100];
extern int flPTNum;
extern int flCTNum;
extern u8 flPs2VIF1Control[];
extern char lit_401_0035BEB0[], lit_402_0035BEF0[], lit_554_0035BF30[], lit_555_0035BF70[];

int flPS2GetTextureHandle(void);

int flPS2GetTextureInfoFromContext(TEXCTX *c, int a, int h, int b);
int flPS2GetVramFreeArea();
int flPS2GetSystemMemoryHandle(int size, int a);
int flPS2GetSystemBuffAdrs(int h);
void flPS2ConvertTextureFromContext(TEXCTX *c, TEXH *t, int a);
int flPS2CreateTextureHandle(int h, int mode);
void flPS2VramTrans(TEXH *t);
int flPS2VIF1CalcEndLoadImageSize(int size);
int flPS2VIF1CalcLoadImageSize(int size);
long flPS2GetSystemTmpBuff(int size, int align);
void flPS2VIF1MakeEndLoadImage(long p, int a);
long flPS2VIF1MakeLoadImage(long p, int a, int adrs, int size, long vram, long bw, long fmt, long z, long a0, long w, long h);
int flPS2DmaAddQueue2(int mode, unsigned long tag, long x, void *c);
int flPS2GetTextureBuffWidth();
int flPS2GetTextureVramBlock(TEXH *t);
int flPS2GetTextureSize(int pix, int w, int h, int mips);
void flLogOut();
int flPS2GetVramTransAdrs(TEXH *t, u32 level);
int flPS2GetPaletteHandle(void);
int flPS2GetPaletteInfoFromContext();
int flPS2CreatePaletteHandle(int h, int mode);
int flPS2GetPaletteVramBlock(TEXH *t);

int flCreateTextureHandle(TEXCTX *c, int b);


/* flPS2GetTextureInfoFromContext: matches (format 3 sets x0C = 3; the old near-match had 2) */
// src: MH1 0x00187DF0
int flPS2GetTextureInfoFromContext(TEXCTX *c, int a, int h, int b) {
    TEXH *t = &flTexture[(h & 0xFFFF) - 1];
    int n;

    t->used = 1;
    t->x0 = b;
    t->x4 = c->x0;
    t->w = c->w;
    t->h = c->h;
    t->x36 = 0;
    t->sysmem = 0;
    t->x2C = 0;
    t->x37 = 0;
    t->mips = a;
    switch (c->fmt) {
    case 0:
        t->pix = 0x14;
        t->x0C = 0;
        break;
    case 1:
        t->pix = 0x13;
        t->x0C = 1;
        break;
    case 2:
        t->pix = 2;
        t->x0C = 2;
        break;
    case 3:
        t->pix = 1;
        t->x0C = 3;
        break;
    case 4:
        t->pix = 0;
        t->x0C = 4;
        break;
    }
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
    t->x16 = flPS2GetTextureBuffWidth(t->w, n);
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
    t->x18 = flPS2GetTextureBuffWidth(t->h, n);
    t->x10 = flPS2GetTextureVramBlock(t);
    t->x12 = 0x20;
    t->size = flPS2GetTextureSize(t->pix, t->w, t->h, t->mips);
    return 1;
}

int flPS2CreateTextureHandle(int h, int mode);

void flPS2VramTrans(TEXH *t);

int flPS2GetVramTransAdrs(TEXH *t, u32 level);

int flPS2GetTextureHandle(void);

u32 flCreatePaletteHandle(TEXCTX *c, int b);

int flPS2GetPaletteInfoFromContext(TEXCTX *c, u32 h, int b);

int flPS2CreatePaletteHandle(int h, int mode);
