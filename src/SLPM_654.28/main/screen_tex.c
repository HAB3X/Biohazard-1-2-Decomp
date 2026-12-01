/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/screen_tex.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gDmaQueue flPs2VIF1Control
#define gDispWidth flWidth
#define gDispHeight flHeight
#define File_Write flFileWrite
#define gCdromPrefix lit_269_0035BE00
#define gCdromSuffix lit_270_0035BE08

#include "mh2/common.h"
#include "mh2/dma.h"
#include "mh2/texture.h"
#include "mh2/render_state.h"
#include "mh2/hw_regs.h"
#include "mh2/prim.h"
#include "mh2/padio.h"
#include "mh2/packet_tim2.h"

extern TexRec gScreenTex;
extern s32 gScreenTexState;
extern s32 gScreenTexVram;
extern DmaQueue gDmaQueue;
extern s32 gRenderFlags;

typedef struct ScreenTexPacket {
    u64 dmaTag[2];      /* 0x00 END, 7 quadwords */
    u64 gifTag[2];      /* 0x10 6 registers, A+D */
    GsAd texa;       /* 0x20 */
    GsAd tex1;       /* 0x30 TEX1_1 */
    GsAd tex0;       /* 0x40 TEX0_1 */
    GsAd clamp;      /* 0x50 CLAMP_1 */
    GsAd miptbp1;    /* 0x60 MIPTBP1_1 */
    GsAd miptbp2;    /* 0x70 MIPTBP2_1 */
} ScreenTexPacket;

extern ScreenTexPacket gScreenTexPacket;

extern char gIopLoadErrorFmt[];
extern char gCdromPrefix[];
extern char gCdromSuffix[];

u128 *Dma_BuildLoadImage(u128 *pkt, u32 irq, u32 src, u32 size, s16 dbp, s16 dbw, s16 psm, s16 dx,
                         s16 dy, s16 w, s16 h);
s32 FlushCache(s32 op);
s32 sceSifLoadModule(const char *path, s32 argSize, const char *args);
s32 printf(const char *fmt, ...);
char *strcpy(char *dst, const char *src);
char *strcat(char *dst, const char *src);
u32 strlen(const char *s);
char *strupr(char *s);

void MWSFD_GetCcirFx(void);
void MWSFD_CnvFrmUpHalfARGB8888(void);
s32 sceOpen(const char *path, s32 flags);
s32 sceClose(s32 fd);
s32 sceRead(s32 fd, void *buf, s32 size);
s32 sceWrite(s32 fd, const void *buf, s32 size);
s32 sceLseek(s32 fd, s32 offset, s32 whence);
extern s32 gDispHeight;
extern s32 gDispWidth;
extern s32 gFlipCountdown;
extern s32 gSysCurBuf;
extern s32 gSysFbBlock0;
extern s32 gSysFbBlock1;
extern s32 gSysFbDepth;
extern s32 gSysFbPsm;
extern s32 gSysNoDraw;

void Dma_QueueStoreImage(void *dst, u32 size, s16 sbp, s16 sbw, s16 psm, s16 sx, s16 sy, s16 w, s16 h,
                         u32 wait);

#define IO_READ 1
#define IO_WRITE 2
#define IO_CREATE 0x200
#define IO_TRUNCATE 0x400
#define IO_SEEK_END 2

#define CAPTURE_W 512
#define CAPTURE_H 448

#define PIXEL_ALPHA_MASK 0xFF000000
#define PIXEL_ALPHA_ONE 0x80000000
#define PIXEL_RGB_MASK 0xFFFFFF

void ScreenTex_Init(void *buf);

s32 ScreenTex_Capture(s32 fromTex);

s32 ScreenTex_Upload(void);

void ScreenTex_Release(void);

void ScreenTex_Send(TexRec *tex);

void ScreenTex_SetRegs(void);

s32 ScreenTex_Reserve(u32 *pixels);

void Iop_LoadModule(const char *path, s32 argSize, const char *args, s32 retries);

s32 File_Read(const char *name, void *buf, s32 size);


/*
 * Creates or truncates cdrom0:NAME;1 (NAME upper-cased) and writes size
 * bytes of buf to it. Returns 1, or 0 when the file cannot be opened.
 * Debug_Printf uses it to start the debug log.
 */
// src: MH2 0x0017FBA0
// src: MH1 0x0016F370
s32 File_Write(const char *name, const void *buf, s32 size) {
    char path[2048];
    char *nameStart;
    s32 fileDesc;

    strcpy(path, gCdromPrefix);
    nameStart = path + strlen(path);
    strcat(path, name);
    strupr(nameStart);
    strcat(path, gCdromSuffix);
    MWSFD_GetCcirFx();
    if ((fileDesc = sceOpen(path, IO_WRITE | IO_CREATE | IO_TRUNCATE)) < 0) {
        MWSFD_CnvFrmUpHalfARGB8888();
        return 0;
    }
    sceWrite(fileDesc, buf, size);
    sceClose(fileDesc);
    MWSFD_CnvFrmUpHalfARGB8888();
    return 1;
}

s32 File_Append(const char *name, const void *buf, s32 size);

s32 File_GetSize(const char *name);

extern ScreenTexPacket gScreenTexPacket;

#pragma rodata on
extern char gIopLoadErrorFmt[24];
extern char gCdromPrefix[8];
extern char gCdromSuffix[16];
extern PadConfig gPadConfigDefault;
extern u32 gPadBit[24];
#pragma explicit_zero_data on
extern u32 D_001C7CF0[2];
#pragma explicit_zero_data reset
#pragma rodata off
