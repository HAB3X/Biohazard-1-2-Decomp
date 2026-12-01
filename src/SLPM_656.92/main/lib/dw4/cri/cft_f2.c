// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cft.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define cft_max_alpha cftlibwork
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

void CFT_Init(void);

void CFT_Finish(void);


// src: DW4 src/cri/cft.c CFT_GetVersionStr
int *CFT_GetVersionStr(void) {
    return &cft_max_alpha;
}

void CFT_SetMaxAlpha(int max);


// src: DW4 src/cri/cft.c CFT_GetMaxAlpha
int CFT_GetMaxAlpha(void) {
    return *CFT_GetVersionStr();
}

void CFT_Ycc420rgbToArgb8888(void);

void CFT_Ycc420plnToYcc422pix2(void);

void CFT_Ycc420plnToY84C44(void);

void CFT_InitYcc420mbToArgb8888(void);

void CFT_Ycc420mbToYcc422pix2(void);

void CFT_Argb420ToArgb8(void);

void CFT_Ycc420plnToA3V(void);

void CFT_Ycc420plnToA256V(void);

void CFT_Ycc420plnToZ16(CftYccPln *src, CftImage *img, int *table);

void CFT_Ycc420plnToZ32(CftYccPln *src, CftImage *img, int *table);

void CFT_Ycc420mbToZ32(void);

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

void CFT_Argb8888mbToZ32(unsigned char **src, CftImage *img, int *table);

void cft_MakeYccTbl(int mode, int lo, int hi, CftEntry *t);

void cft_MakeAlpha3Tbl(CftEntry *t, unsigned char alpha0, unsigned char alpha1, unsigned char alpha2);

void cft_MakeAlpha3TblBlack(CftEntry *t, unsigned char alpha0, unsigned char alpha1, unsigned char alpha2);

void CFT_MakeYcc422ColAdjTbl(void *dst);

void CFT_MakeArgb8888ColAdjTbl(void *dstp);

void cft_MergeArgb8888mbAlpha(CftPlane *plane);

void cft_CopyMbAlphaToArgb8888(CftPlane *plane, CftArgbBuf *dest, unsigned char *table);

void cft_CopyMbAlphaToArgb8888mb(CftPlane *plane, CftArgbBuf *dest, unsigned char *table);
