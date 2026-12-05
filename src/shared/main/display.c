/* Video set-up: clearing GS memory, the two frame buffers and Z buffer, the DMA end tag and the v-blank handler. */
#include "system.h"
#include "libgraph.h"
#include "sce.h"
#include "ps2mem.h"
#include "kernel.h"

void func_00189740(void *dst, s32 qwords);   /* asm: clear 16-byte units */
s32 flPS2ReleaseSystemMemory(s32 handle);

/* Clear all of GS memory (16 strips of 1024x64 32-bit pixels) from a zeroed 256 KiB block. */
/* likely: flPS2VramFullClear (high; identical steps to mh1-xbox flsys02.c: 256 KiB zero block, 16 loads) */
void func_0019ED40(void) {
    sceGsLoadImage gp;
    s32 handle;
    void *zero;
    u32 i = 0;

    handle = Mem_Alloc(0x40000, 0);
    zero = (void *)flPS2GetSystemBuffAdrs(handle);

    func_00189740(zero, 0x4000);
    for (; i < 16; i++) {
        sceGsSetDefLoadImage(&gp, 0, 16, 0, 0, i * 64, 1024, 64);
        FlushCache(0);
        sceGsExecLoadImage(&gp, zero);
        sceGsSyncPath(0, 0);
    }
    flPS2ReleaseSystemMemory(handle);
}

/* Start a DMA packet: an "end" tag for qwc quadwords (with an interrupt when irq is 1). */
// src: MH1 0x0016DB90
u32 *flPS2DmaAddEndTag(u32 *tag, s32 qwc, s32 irq, s32 unused) {
    *(u128 *)tag = U128_ZERO;
    tag[0] = qwc + 0x70000000;
    if (irq == 1) {
        tag[0] |= 0x80000000;
    }
    return tag + 4;
}

extern s32 flHeight;      /* frame buffer height */
extern s32 flWidth;      /* frame buffer width */
u32 Vram_AllocBlock(u32 size);
void Gs_ResetState(void);
s32 flPS2VSyncCallback(s32 cause);


#define GS_SET_FRAME(fbp, fbw, psm, fbmsk) \
    ((u64)(fbp) | ((u64)(fbw) << 16) | ((u64)(psm) << 24) | ((u64)(fbmsk) << 32))
#define GS_SET_ZBUF(zbp, psm, zmsk) ((u64)(zbp) | ((u64)(psm) << 24) | ((u64)(zmsk) << 32))
#define GS_SET_XYOFFSET(x, y) ((u64)(x) | ((u64)(y) << 32))
#define GIF_TAG_LO(nloop, eop, nreg) ((u64)(nloop) | ((u64)(eop) << 15) | ((u64)(nreg) << 60))

/* Set up video output, the two frame buffers and the Z buffer in GS memory, and the packets that
   select them. fbDepth/zDepth: bytes per pixel; field: interlace mode; videoMode: 0 NTSC, 1-2 PAL;
   narrow: 1 for a 512-pixel-wide frame buffer, else 640. */
extern s32 ps2_v_counter;
void Gs_ShowFrame(s32 buffer, s32 inInterrupt);
s32 func_001A8470(void);

/* V-blank handler: flips to the finished frame buffer once the frame's wait has passed. */
// src: MH1-SYM 0x0018C110
s32 flPS2VSyncCallback(s32 cause) {
    flPs2State.vcount++;
    ps2_v_counter++;
    if (flPs2State.vcount > flPs2State.swapWait && flPs2State.swapRequest == 1) {
        flPs2State.swapRequest = 0;
        flPs2State.swapWait = flPs2State.nextSwapWait;
        flPs2State.dispBuffer ^= 1;
        Gs_ShowFrame(flPs2State.dispBuffer, 0);
    }
    func_001A8470();
    SYNC_EI();
}

s32 flPS2DmaWait(void);

#define DISPFB(fbp, fbw, psm) ((u64)((fbp) >> 5) | ((u64)(fbw) << 9) | ((u64)(psm) << 15))
#define DISPLAY(dx, dy, magh, dw, dh) \
    ((u64)(dx) | ((u64)(dy) << 12) | ((u64)(magh) << 23) | ((u64)(dw) << 32) | ((u64)(dh) << 44))

