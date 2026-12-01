// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cft.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/cft.h"

typedef struct CftPlane {
    unsigned char *base;
    int height;
    int width;
} CftPlane;

typedef struct CftArgbBuf {
    unsigned char *base;
    int f4;
    int f8;
    int stride;
} CftArgbBuf;

typedef struct CftGifPacket {
    int w[0x600];
} CftGifPacket;

extern char *cftcom_function_name;
extern int cftcom_optimize_speed;
extern int cft_max_alpha;
extern CftGifPacket cftcoladjtbl;
extern char *volatile cft_version_ptr;

int *CFT_GetVersionStr(void);
void CFT_SetMaxAlpha(int max);

void CFT_SetFunctionName(char *name);

char *CFT_GetFunctionName(void);

void CFT_SetOptimizeSpeed(int value);

int CFT_GetOptimizeSpeed(void);


extern char cft_ver_str[];
// src: DW4 src/cri/cft.c CFT_Init
void CFT_Init(void) {
    cft_version_ptr = cft_ver_str /* "\nCRI CFT/PS2EE Ver.1.57 Build:Oct  6 2004 11:36:30\n" */;
    *CFT_GetVersionStr() = 0;
    CFT_SetMaxAlpha(128);
}


// src: DW4 src/cri/cft.c CFT_Finish
void CFT_Finish(void) {
}


// src: DW4 src/cri/cft.c CFT_GetVersionStr
int *CFT_GetVersionStr(void) {
    return &cft_max_alpha;
}


// src: DW4 src/cri/cft.c CFT_SetMaxAlpha
void CFT_SetMaxAlpha(int max) {
    *CFT_GetVersionStr() = max;
}


// src: DW4 src/cri/cft.c CFT_GetMaxAlpha
int CFT_GetMaxAlpha(void) {
    return *CFT_GetVersionStr();
}


// src: DW4 src/cri/cft.c CFT_Ycc420rgbToArgb8888
void CFT_Ycc420rgbToArgb8888(void) {
}


// src: DW4 src/cri/cft.c CFT_Ycc420plnToYcc422pix2
void CFT_Ycc420plnToYcc422pix2(void) {
}


// src: DW4 src/cri/cft.c CFT_Ycc420plnToY84C44
void CFT_Ycc420plnToY84C44(void) {
}


// src: DW4 src/cri/cft.c CFT_InitYcc420mbToArgb8888
void CFT_InitYcc420mbToArgb8888(void) {
}

void CFT_Ycc420mbToYcc422pix2(void);

void CFT_Argb420ToArgb8(void);

void CFT_Ycc420plnToA3V(void);


// src: DW4 src/cri/cft.c CFT_Ycc420plnToA256V
void CFT_Ycc420plnToA256V(void) {
}


// src: DW4 src/cri/cft.c CFT_Ycc420plnToZ16
void CFT_Ycc420plnToZ16(CftYccPln *src, CftImage *img, int *table) {
}


// src: DW4 src/cri/cft.c CFT_Ycc420plnToZ32
void CFT_Ycc420plnToZ32(CftYccPln *src, CftImage *img, int *table) {
}


// src: DW4 src/cri/cft.c CFT_Ycc420mbToZ32
void CFT_Ycc420mbToZ32(void) {
}

#define CFT_ROW(o, s, t)            \
    (o)[0] = (t)[(s)[0]];           \
    (o)[1] = (t)[(s)[4]];           \
    (o)[2] = (t)[(s)[8]];           \
    (o)[3] = (t)[(s)[12]];          \
    (o)[4] = (t)[(s)[16]];          \
    (o)[5] = (t)[(s)[20]];          \
    (o)[6] = (t)[(s)[24]];          \
    (o)[7] = (t)[(s)[28]];          \
    (o)[8] = (t)[(s)[32]];          \
    (o)[9] = (t)[(s)[36]];          \
    (o)[10] = (t)[(s)[40]];         \
    (o)[11] = (t)[(s)[44]];         \
    (o)[12] = (t)[(s)[48]];         \
    (o)[13] = (t)[(s)[52]];         \
    (o)[14] = (t)[(s)[56]];         \
    (o)[15] = (t)[(s)[60]];         \
    (s) += 64;                      \
    (o) += img->stride;


// src: DW4 src/cri/cft.c CFT_Argb8888mbToZ32
void CFT_Argb8888mbToZ32(unsigned char **src, CftImage *img, int *table) {
    int rows = img->height / 16;
    int cols = img->width / 16;
    unsigned char *s = *src;
    int *column = img->base;
    int y, x;
    int *o;

    for (y = 0; y < rows; y++) {
        o = column;
        s += cols * 1024;
        for (x = 0; x < cols; x++) {
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
            CFT_ROW(o, s, table)
        }
        column += 16;
    }
}

void cft_MakeYccTbl(int mode, int lo, int hi, CftEntry *t);

void cft_MakeAlpha3Tbl(CftEntry *t, unsigned char alpha0, unsigned char alpha1, unsigned char alpha2);

void cft_MakeAlpha3TblBlack(CftEntry *t, unsigned char alpha0, unsigned char alpha1, unsigned char alpha2);


// src: DW4 src/cri/cft.c CFT_MakeYcc422ColAdjTbl
void CFT_MakeYcc422ColAdjTbl(void *dst) {
}


// src: DW4 src/cri/cft.c CFT_MakeArgb8888ColAdjTbl
void CFT_MakeArgb8888ColAdjTbl(void *dstp) {
    CftGifPacket *dst = dstp;
    *dst = cftcoladjtbl;
}


// src: DW4 src/cri/cft.c cft_MergeArgb8888mbAlpha
void cft_MergeArgb8888mbAlpha(CftPlane *plane) {
    int rows = plane->height / 16;
    int cols = plane->width / 32;
    unsigned char *row = plane->base;
    unsigned char *d, *s;
    int y, x, r, c;

    for (y = 0; y < rows; y++) {
        d = row + 3;
        s = d + cols * 1024 - 1;
        for (x = 0; x < cols; x++) {
            for (r = 0; r < 16; r++) {
                for (c = 0; c < 16; c++) {
                    *d = (*s >> 1) + 1;
                    s += 4;
                    d += 4;
                }
            }
        }
        row += cols * 2048;
    }
}


/* Writes the alpha plane of each 16x16 macroblock (the second 384 bytes of a 768-byte block)
 * through table into byte 3 of every ARGB8888 pixel of a dest line image. s is set for the first
 * row before the loop as well: retail's gcse then keeps plane->base and cols * 2 out of the row
 * loop (the row loop's mult survives because that loop is no longer seen by loop.c). */
// src: DW4 src/cri/cft.c cft_CopyMbAlphaToArgb8888
void cft_CopyMbAlphaToArgb8888(CftPlane *plane, CftArgbBuf *dest, unsigned char *table) {
    int rows = plane->height / 16;
    int cols = plane->width / 32;
    unsigned char *s = plane->base + cols * 384;
    int stride = dest->stride;
    unsigned char *d;
    int y, x, r, c;

    for (y = 0; y < rows; y++) {
        s = plane->base + cols * y * 768 + cols * 384;
        for (x = 0; x < cols; x++) {
            d = dest->base + y * 64 + x * stride * 16 + 3;
            for (r = 0; r < 16; r++) {
                for (c = 0; c < 16; c++) {
                    *d = table[*s];
                    s++;
                    d += 4;
                }
                d += stride - 64;
            }
            s += 128;
        }
    }
}


/* The same alpha copy into a macroblock-ordered ARGB8888 buffer (1024 bytes per macroblock). */
// src: DW4 src/cri/cft.c cft_CopyMbAlphaToArgb8888mb
void cft_CopyMbAlphaToArgb8888mb(CftPlane *plane, CftArgbBuf *dest, unsigned char *table) {
    int rows = plane->height / 16;
    int cols = plane->width / 32;
    unsigned char *s = plane->base + cols * 384;
    unsigned char *d = dest->base + 3;
    int y, x, i;

    for (y = 0; y < rows; y++) {
        s = plane->base + cols * y * 768 + cols * 384;
        d = dest->base + cols * y * 1024 + 3;
        for (x = 0; x < cols; x++) {
            for (i = 0; i < 256; i++) {
                *d = table[*s];
                s++;
                d += 4;
            }
            s += 128;
        }
    }
}
