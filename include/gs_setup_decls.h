/* BOTH GAMES | include > gs_setup_decls.h */
#ifndef GS_SETUP_DECLS_H
#define GS_SETUP_DECLS_H

#include "common.h"
#include "capcom/dma.h"
#include "capcom/image.h"
#include "capcom/hw_regs.h"

extern s32 flHeight;
extern s32 flWidth;
extern Image gFrameImage;
extern u64 gDrawEnv[2][20];
void sceDmaSend(DmaChan *chan, void *tag);
typedef struct ClearPacket {
    u64 dmaTag;
    u32 vifFlush;
    u32 vifDirect;
    u64 gifTag;
    u64 gifRegs;
    GsAd fba;
    GsAd scissor;
    GsAd test;
    GsAd prim;
    GsAd rgbaq;
    GsAd xyz[2];
    GsAd scissor1;
    GsAd scissor2;
    GsAd test1;
    GsAd test2;
    GsAd zbuf1;
    GsAd zbuf2;
    GsAd fba1;
    GsAd fba2;
    GsAd pabe;
    GsAd prmodecont;
    GsAd dimx;
} ClearPacket;
extern ClearPacket flPs2DrawStart;

#endif
