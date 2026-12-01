/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/image_decode.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Png_FinishRow _png_read_finish_row
#define Png_StartRows _png_read_start_row
#define Png_FreeAll _png_free_all
#define Mem_GetAddr flPS2GetSystemBuffAdrs
#define Mem_Free flPS2ReleaseSystemMemory

#include "mh2/common.h"
#include "mh2/html.h"
#include "mh2/texture.h"
#include "mh2/heap.h"
#include "mh2/arena.h"

void Arena_Free(Arena *h, void *p);
s32 memcmp(const void *a, const void *b, u32 n);
s32 Debug_Sprintf(const char *fmt, ...);
u8 *Bmp_GetPixels(u8 *bmp);
void *Mem_Alloc(u32 size, s32 flag);
void *Mem_GetAddr(void *handle);
void Mem_Free(void *handle);
void *memcpy(void *dst, const void *src, u32 n);
void *memset(void *dst, s32 c, u32 n);
extern Arena gImgHeap;
void Img_InitHeap(void);
void Png_ReadRow(u8 *dst);
s32 Img_TexWidth(s32 w, s32 h);
s32 plPNGSetContextFromImage(Image *img, u8 *data);
s32 Img_TexSize(s32 n);
u32 Png_CreatePalette(s32 mode);
void Png_ReadImage(Image *img, u8 *dst);

extern const char gPngIHDR[];
extern const char gPngIDAT[];
extern const char gPngIEND[];
extern const char gPngtRNS[];
extern const u8 gPngSignature[8];
extern const char gPngPLTE[];

extern u8 gClutOrder[];

void zcfree(void *opaque, void *ptr);

void *Png_Alloc(u32 n);


/* Frees everything on the image heap (sets it up again). */
// src: MH2 0x007513E0
// src: MH1-SYM lobby 0x005ED940
void Png_FreeAll(void) {
    Img_InitHeap();
}

s32 Png_ReadInto(PngState *s, u8 *dst, s32 n);

s32 Png_Read(PngState *s, s32 n);

void Png_FilterRow(PngRowInfo *info, u8 *row, u8 *prev, s32 filter);

void Png_StartRows(void);

void Png_FinishRow(void);

#define PNG_U32(p) (((p)[0] << 24) + ((p)[1] << 16) + ((p)[2] << 8) + (p)[3])

void Png_ReadRow(u8 *dst);

s32 Img_TexWidth(s32 w, s32 h);

s32 plPNGSetContextFromImage(Image *img, u8 *data);

s32 Img_TexSize(s32 n);

u32 Png_CreatePalette(s32 mode);

void Png_ReadImage(Image *img, u8 *dst);

s32 Png_CreateTexture(u8 *data, s32 size, s32 mode, u16 *w, u16 *h);

typedef struct BmpHeader {
    u16 type;       /* 0x00: "BM" */
    u8 pad02[0x10];
    u16 widthLo;    /* 0x12 */
    u16 widthHi;    /* 0x14 */
    u16 heightLo;   /* 0x16 */
    u16 heightHi;   /* 0x18 */
    u8 pad1A[2];
    u16 bitCount;   /* 0x1C: 8 or 24 */
} BmpHeader;

s32 plBMPSetContextFromImage(Image *img, BmpHeader *bmp);

void Bmp_ReadImage(Image *img, u8 *dst, u8 *bits, s32 depth, u16 w, u16 h, BmpHeader *bmp);

u32 Bmp_CreatePalette(s32 mode, u8 *bmp);

s32 Bmp_CreateTexture(u8 *bmp, s32 mode, u16 *w, u16 *h);

extern u8 gClutOrder[32];
