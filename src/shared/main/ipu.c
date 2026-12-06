/* Pictures decoded by the IPU (the PS2's MPEG decoder) frame by frame. */
#ifdef VERSION_F2   /* File 2's names for these */
#define func_349E20 func_00349E20
#endif
#include "common.h"
#include "options.h"
#include "ps2mem.h"


extern u8 D_003209B0[];
extern u8 *D_0023BC70;
void func_001CF890(u8 *dec);

typedef struct {
    s32 unk0;
    u32 stream;     /* 0x04 */
    s32 size;       /* 0x08 */
    u32 unkC;       /* the picture's size in pixels */
    u32 unk10;
    u32 frames;     /* 0x14 */
    u32 frame;      /* 0x18 */
    s32 width;      /* 0x1C */
    s32 height;     /* 0x20 */
    u8 unk24[4];
    u32 chain;      /* 0x28 */
    u32 out;        /* 0x2C */
    u32 unk30;
    u32 unk34;
    u32 unk38;
    u32 unk3C;
    u32 env[1];     /* 0x40 */
} IpuMovie;

extern IpuMovie *D_0023BC78;
s32 sceIpuSync(s32 mode, u16 timeout);
void sceIpuStopDMA(void *env);
void sceIpuRestartDMA(void *env);
void func_001CFA00(u32 tag, u32 addr, s32 size);
void func_001CFAA0(u32 addr);
void func_001CFAC0(u32 addr, s32 size);
u32 func_001CFAF0(void);
void func_001CFB60(IpuMovie *m);
extern s32 D_0023BCB8;
extern char D_00234E60[];
s32 sprintf(char *s, const char *fmt, ...);
s32 file_size_query(const char *name);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);

void func_00349E20(void);       /* SUBMAIN.BIN: the movie stops */
void func_001D0300(s32 first, s32 n);
void *memset(void *p, s32 c, u32 n);

void func_001CF840(void) {
    D_0023BC70 = D_003209B0;
    if (D_0023BC70 != NULL && *(s32 *)D_0023BC70 != 0 && *(s32 *)(D_0023BC70 + 0x84) != 0) {
        func_001CF890(D_0023BC70);
    }
}

/* Decodes the movie's next picture through the IPU (first feeding the whole stream), waits for the picture's DMA,
   hands it on (func_001CFB60) and counts frames round. */
void func_001CF890(u8 *dec) {
    u32 r;

    if (D_0023BC78 != NULL) {
        if (D_0023BC78->frame == 0) {
            func_001CFA00(D_0023BC78->chain, D_0023BC78->stream + 0x10, D_0023BC78->size);
            HW_REG32(0x10002010) = 0x40000000;
            sceIpuSync(0, 0);
            HW_REG32(0x10002000) = 0;
            sceIpuSync(0, 0);
            func_001CFAA0(D_0023BC78->chain);
            HW_REG32(0x10002010) = 0;
            sceIpuStopDMA(&D_0023BC78->env);
        }
        sceIpuRestartDMA(&D_0023BC78->env);
        func_001CFAC0(D_0023BC78->out, D_0023BC78->width * D_0023BC78->height);
        r = func_001CFAF0();
        HW_REG32(0x10002010) = (r & ~4) << 16;
        HW_REG32(0x10002000) = (((r >> 2) & 1) << 24) | 0x10010000;
        sceIpuSync(0, 0);
        while ((HW_REG32(0x1000B000) >> 8) & 1) {
        }
        HW_REG32(0x10002000) = 0x40000020;
        sceIpuSync(0, 0);
        sceIpuStopDMA(&D_0023BC78->env);
        func_001CFB60(D_0023BC78);
        if (++D_0023BC78->frame >= D_0023BC78->frames) {
            D_0023BC78->frame = 0;
        }
    }
}

/* Loads picture id's file (D_00234E60) into the work area and lays out the movie's buffers after it. */
#ifdef NON_MATCHING /* registers: the movie pointer and the alignment mask swap */
void func_001CF620(s32 id) {
    char path[0x100];
    u8 *file;
    u32 chain;
    u32 out;
    s32 size;
    u32 n;
    u32 work;
    u32 b, c, d;

    D_0023BC70 = D_003209B0;
    *(s32 *)(D_0023BC70 + 0x84) = D_0023BCB8;
    D_0023BC78 = (IpuMovie *)(work = D_00306590.unk4C);
    memset(D_0023BC78, 0, 0x64);
    file = (u8 *)((work + 0xA3) & ~0x3F);
    sprintf(path, D_00234E60, id);
    size = file_size_query(path);
    gfx_decode_image_dispatch(path, file, 1, size);
    chain = ((u32)file + size + 0x3F) & ~0x3F;
    out = (chain + 0x7F) & ~0x3F;
    D_0023BC78->stream = (u32)file;
    D_0023BC78->size = *(u32 *)(file + 4) - 8;
    D_0023BC78->unkC = *(s16 *)(file + 8);
    D_0023BC78->unk10 = *(s16 *)(file + 0xA);
    D_0023BC78->frames = *(u32 *)(file + 0xC);
    D_0023BC78->frame = 0;
    D_0023BC78->width = D_0023BC78->unkC >> 4;
    D_0023BC78->height = D_0023BC78->unk10 >> 4;
    D_0023BC78->chain = chain;
    D_0023BC78->out = out;
    n = D_0023BC78->unkC * D_0023BC78->unk10 * 4;
    D_0023BC78->unk0 = 0;
    b = (out + n + 0x3F) & ~0x3F;
    D_0023BC78->unk30 = b;
    c = (b + n + 0x3F) & ~0x3F;
    d = (c + n + 0x3F) & ~0x3F;
    D_0023BC78->unk34 = c;
    D_0023BC78->unk3C = d;
    *(s32 *)D_003209B0 = 1;
}
#endif

/* Starts DMA channel 4 (to the IPU) in chain mode from the tag at addr. */
void func_001CFAA0(u32 addr) {
    HW_REG32(0x1000B430) = addr;
    HW_REG32(0x1000B420) = 0;
    HW_REG32(0x1000B400) = 0x105;
}

/* The movie (or picture) is let go: its texture slot freed and its state cleared. */
void func_001CF7B0(void) {
    D_0023BC70 = D_003209B0;
    if (D_00306590.unk15 != 0) {
        func_00349E20();
        return;
    }
    if (*(s32 *)D_0023BC70 != 0) {
        if (*(s32 *)(D_0023BC70 + 0x84) != 0) {
            func_001D0300(0xFF0, 1);
            *(s32 *)(D_0023BC70 + 0x84) = 0;
        }
        *(s32 *)D_0023BC70 = 0;
        memset(D_003209B0, 0, 0x98);
    }
}

/* A DMA chain at tag (written uncached) that sends size bytes from addr, at most 0xFFFF0 a link. */
void func_001CFA00(u32 tag, u32 addr, s32 size) {
    u64 *p = (u64 *)(tag | 0x20000000);
    s32 n;
    u32 id;

    while (size > 0) {
        n = size < 0xFFFF0 ? size : 0xFFFF0;
        size -= n;
        id = size != 0 ? 3 : 0;
        *p = (u64)(u32)(((n + 15) / 16 * 16) / 16) | (((u64)addr << 32) | ((u64)id << 28));
        addr += n;
        p += 2;
    }
}

/* Starts DMA channel 3 (from the IPU) into addr for size bytes (counted in 16-byte quadwords). */
void func_001CFAC0(u32 addr, s32 size) {
    HW_REG32(0x1000B010) = addr;
    HW_REG32(0x1000B020) = (u32)(size << 10) >> 4;
    HW_REG32(0x1000B000) = 0x100;
}
