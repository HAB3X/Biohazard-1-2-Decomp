#include "fltex.h"
#include "sce.h"

/* Capcom's flPS2 texture manager (the error messages name it): loading TIM2 pictures into
   textures and palettes, VRAM allocation and the GS upload packets. */

typedef struct DmaQueue DmaQueue;
extern DmaQueue flPs2VIF1Control;
extern s32 gTexCount;      /* textures registered */
extern s32 gPalCount;      /* palettes registered */
extern s32 D_0023BA68;      /* VRAM nodes in use */

s32 Mem_Alloc(u32 size, s32 unused);
u32 flPS2GetSystemBuffAdrs(s32 handle);
u32 flPS2GetSystemTmpBuff(u32 size, s32 align);
s32 DmaQueue_AddChain(s32 mode, u32 entry, u32 *tag, DmaQueue *q);
s32 flLogOut(const char *fmt, ...);
void flPS2Conv4_8_32(s16 w, s16 h, u8 *src, u8 *dst, s32 is8bit);

u128 *flPS2DmaAddCntTag(u128 *p, s32 qwc, s32 irq, s32 unused);
u128 *flPS2DmaAddRefTag(u128 *p, s32 qwc, u32 addr, s32 irq);
u128 *flPS2DmaAddRefeTag(u128 *p, s32 qwc, u32 addr, s32 irq);
u32 *flPS2DmaAddEndTag(u32 *tag, s32 qwc, s32 irq, s32 unused);
u128 *flPS2VIF1CodeAddDirectHL(u128 *p, s32 n);
s32 flPS2VIF1CalcLoadImageSize(u32 size);
s32 flPS2VIF1CalcEndLoadImageSize(u32 size);
u128 *Dma_BuildLoadImage(u128 *p, s32 irq, u32 src, u32 size, s16 dbp, s16 dbw, s16 psm, s16 dsax,
                    s16 dsay, s16 w, s16 h);
void flPS2VIF1MakeEndLoadImage(u128 *p, s32 irq);
void flMemcpy(s8 *dst, s8 *src, s32 size);
void Tex_AlphaToGs(u8 *p, s32 w, s32 h);
s32 Tex_FindFree(void);
s32 Pal_FindFree(void);
s16 flPS2GetTextureBuffWidth(s16 n);
s32 flPS2GetTextureSize(s32 psm, s16 w, s16 h, s32 mips);
s16 flPS2GetTextureVramBlock(FlTexture *t);
s16 flPS2GetPaletteVramBlock(FlTexture *t);
s32 flPS2GetTextureInfoFromContext(PixFormat *fmt, s32 mips, s32 handle, u32 owner);
s32 flPS2GetPaletteInfoFromContext(PixFormat *fmt, s32 handle, u32 owner);
s16 Tex_LevelVram(FlTexture *t, u32 mip);
void flPS2VramTrans(FlTexture *t);
FlVramNode *flPS2PullVramWork(void);
void flPS2ChainVramWork(FlVramNode *after, FlVramNode *node);
s32 flPS2AddVramList(FlVramNode *after, FlTexture *t);
FlVramNode *flPS2SearchVramSpace(s16 size, s16 align);
s32 flPS2GetVramFreeArea(s32 *handles, s32 n);
s32 flPS2CreateTextureHandle(s32 handle, u32 owner);
s32 flPS2CreatePaletteHandle(s32 handle, u32 owner);

/* --- DMA/VIF/GIF packet pieces --- */

/* DMA cnt tag: qwc quadwords follow. */
// src: MH1 0x0016D9C0
u128 *flPS2DmaAddCntTag(u128 *p, s32 qwc, s32 irq, s32 unused) {
    *p = U128_ZERO;
    *(u32 *)p = qwc + 0x10000000;
    if (irq == 1) {
        *(u32 *)p |= 0x80000000;
    }
    return p + 1;
}

/* DMA next tag: qwc quadwords follow, then the chain goes on at next. */
// src: MH1 0x0016D9F0
u128 *flPS2DmaAddNextTag(u128 *p, s32 qwc, u128 *next, s32 irq) {
    u32 addr = (u32)next & 0x0FFFFFFF;
    u32 spr = 0;

    if (((u32)next & 0x70000000) == 0x70000000) {
        spr = 0x80000000;
    }
    *p = U128_ZERO;
    *(u32 *)p = qwc + 0x20000000;
    ((u32 *)p)[1] = addr | spr;
    if (irq == 1) {
        *(u32 *)p |= 0x80000000;
    }
    return p + 1;
}

/* DMA call tag: qwc quadwords follow, then the chain at addr runs and comes back. */
// src: MH1 0x0016DB00
u128 *flPS2DmaAddCallTag(u128 *p, s32 qwc, u32 addr, s32 irq) {
    u32 a = addr & 0x0FFFFFFF;
    u32 spr = 0;

    if ((addr & 0x70000000) == 0x70000000) {
        spr = 0x80000000;
    }
    *p = U128_ZERO;
    *(u32 *)p = qwc + 0x50000000;
    ((u32 *)p)[1] = a | spr;
    if (irq == 1) {
        *(u32 *)p |= 0x80000000;
    }
    return p + 1;
}

/* DMA ret tag: qwc quadwords follow, then back to the caller. */
// src: MH1 0x0016DB60
u128 *flPS2DmaAddRetTag(u128 *p, s32 qwc, s32 irq, s32 unused) {
    *p = U128_ZERO;
    *(u32 *)p = qwc + 0x60000000;
    if (irq == 1) {
        *(u32 *)p |= 0x80000000;
    }
    return p + 1;
}

/* VIF MSCNT (run the VU1 program from where it stopped), after three NOPs. */
// src: MH1 0x0016DBC0
u128 *flPS2VIF1CodeAddMscnt(u128 *p) {
    ((u32 *)p)[0] = 0x17000000;
    ((u32 *)p)[1] = 0;
    ((u32 *)p)[2] = 0;
    ((u32 *)p)[3] = 0;
    return p + 1;
}

/* VIF STCYCL 4/4 and UNPACK V4-32 of qwc quadwords to VU address addr (relative to TOPS). */
// src: MH1 0x0016DBE0
u32 *flPS2VIF1CodeAddUnpackr(u128 *p, s32 qwc, s32 addr) {
    ((u32 *)p)[0] = 0;
    ((u32 *)p)[1] = 0;
    ((u32 *)p)[2] = 0x01000404;
    ((u32 *)p)[3] = addr | 0x8000 | (qwc << 16) | 0x6C000000;
    return (u32 *)(p + 1);
}

/* VIF DIRECT of n quadwords (after three NOPs). */
// src: MH1 0x0016DC20
u128 *flPS2VIF1CodeAddDirectHL(u128 *p, s32 n) {
    ((u32 *)p)[0] = 0;
    ((u32 *)p)[1] = 0;
    ((u32 *)p)[2] = 0;
    ((u32 *)p)[3] = n | 0x51000000;
    return p + 1;
}

/* Bytes of upload packet for an image of size bytes (0x70000 bytes a transfer). */
// src: MH1 0x0016DC40
s32 flPS2VIF1CalcLoadImageSize(u32 size) {
    u32 n = size / 0x70000;

    if (size % 0x70000 != 0) {
        n++;
    }
    return n << 7;
}

// src: MH1 0x0016DC90
s32 flPS2VIF1CalcEndLoadImageSize(u32 size) {
    return 0x40;
}

/* GS image upload: src (size bytes, w x h pixels of psm) to VRAM block dbp. Split into
   transfers of up to 0x70000 bytes. Returns the last DMA tag. */
#ifdef NON_MATCHING   /* first draft */
u128 *Dma_BuildLoadImage(u128 *p, s32 irq, u32 src, u32 size, s16 dbp, s16 dbw, s16 psm, s16 dsax,
                    s16 dsay, s16 w, s16 h) {
    u32 n = size / 0x70000;
    u128 *last = NULL;
    s16 rows;
    s32 bytes;
    u64 bitbltbuf;
    u64 trxpos;
    u32 i;
    s32 qwc;

    if (size % 0x70000 != 0) {
        n++;
    }
    if (n == 1) {
        rows = h;
    } else {
        switch (psm) {
        case PSMCT32:
        case PSMCT24:
            rows = 0x70000 / (w * 4);
            break;
        case PSMCT16:
        case PSMCT16S:
            rows = 0x70000 / (w * 2);
            break;
        case PSMT8:
            rows = 0x70000 / w;
            break;
        case PSMT4:
            rows = 0x70000 / (w >> 1);
            break;
        }
    }
    if (dbw == 0) {
        dbw = 1;
    }
    trxpos = (u64)dsax << 32;
    bitbltbuf = ((u64)psm << 56) | ((u64)dbp << 32) | ((u64)dbw << 48);
    for (i = 0; i < n; i++) {
        switch (psm) {
        case PSMCT32:
        case PSMCT24:
            bytes = w * rows * 4;
            break;
        case PSMCT16:
        case PSMCT16S:
            bytes = w * rows * 2;
            break;
        case PSMT8:
            bytes = w * rows;
            break;
        case PSMT4:
            bytes = w * rows / 2;
            break;
        }
        flPS2DmaAddCntTag(p, 6, 0, 0);
        ((u32 *)p)[2] = 0x13000000;
        ((u32 *)p)[3] = 0x51000006;
        ((u64 *)p)[2] = 4 | ((u64)0x10000000 << 32);
        ((u64 *)p)[3] = 0xE;
        ((u64 *)p)[4] = bitbltbuf;
        ((u64 *)p)[5] = 0x50;
        ((u64 *)p)[6] = trxpos | ((u64)dsay << 48);
        ((u64 *)p)[7] = 0x51;
        ((u64 *)p)[8] = w | ((u64)rows << 32);
        ((u64 *)p)[9] = 0x52;
        ((u64 *)p)[10] = 0;
        ((u64 *)p)[11] = 0x53;
        if (i >= n - 1) {
            qwc = size >> 4;
            last = p + 7;
            ((u64 *)p)[12] = qwc | (0x8000 | ((u64)0x08000000 << 32));
            ((u64 *)p)[13] = 0;
            flPS2DmaAddRefeTag(last, qwc, src, irq);
            ((u32 *)p)[0x1E] = 0;
            ((u32 *)p)[0x1F] = qwc | 0x51000000;
        } else {
            ((u64 *)p)[12] = 0xF000 | ((u64)0x08000000 << 32);
            ((u64 *)p)[13] = 0;
            flPS2DmaAddRefTag(p + 7, 0x7000, src, 0);
            ((u32 *)p)[0x1E] = 0;
            ((u32 *)p)[0x1F] = 0x51007000;
            src += bytes;
            dsay += rows;
            p += 8;
            if (h < dsay + rows) {
                rows = h - dsay;
            }
            size -= bytes;
        }
    }
    return last;
}
#endif

/* --- textures --- */

/* PS2 alpha is 0-128: halves 32-bit pixels' alpha (255 becomes 128, others at least 1). */
void Tex_AlphaToGs(u8 *p, s32 w, s32 h) {
    s32 x, y;
    u8 a;

    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            a = p[3];
            if (a == 0xFF) {
                a = 0x80;
            } else if (a != 0) {
                a >>= 1;
                if (a == 0) {
                    a = 1;
                }
            }
            p[3] = a;
            p += 4;
        }
    }
}

/* A free texture slot (+1; 0x101 when full). */
s32 Tex_FindFree(void) {
    s32 i;

    for (i = 0; i < 0x100; i++) {
        if (!flTexture[i].used) {
            break;
        }
    }
    return i + 1;
}

/* A free palette slot, as a handle's high half. */
s32 flPS2DeleteVramList(FlTexture *t);
s32 flPS2ReleaseSystemMemory(s32 handle);
s32 flPS2DmaTerminate(void);

/* Free texture handle tex: out of VRAM, its pixels released, its slot cleared. */
s32 func_0019CAA0(u32 tex) {
    FlTexture *t = &flTexture[tex - 1];

    if (tex == 0) {
        return 0;
    }
    if (tex > 0x100) {
        return 0;
    }
    if (t->used == 0) {
        return 0;
    }
    flPS2DmaTerminate();
    flPS2DeleteVramList(t);
    if (t->mem != 0) {
        flPS2ReleaseSystemMemory(t->mem);
    }
    Mem_Fill(t, 0, sizeof(FlTexture));
    gTexCount--;
    return 1;
}

/* Free palette slot pal (1-based), the same way. */
s32 func_0019CC00(u32 pal) {
    FlTexture *t = &gPalRecs[pal - 1];

    if (pal == 0) {
        return 0;
    }
    if (pal > 0x100) {
        return 0;
    }
    if (t->used == 0) {
        return 0;
    }
    flPS2DmaTerminate();
    flPS2DeleteVramList(t);
    if (t->mem != 0) {
        flPS2ReleaseSystemMemory(t->mem);
    }
    Mem_Fill(t, 0, sizeof(FlTexture));
    gPalCount--;
    return 1;
}

s32 Pal_FindFree(void) {
    s32 i;

    for (i = 0; i < 0x100; i++) {
        if (!gPalRecs[i].used) {
            break;
        }
    }
    return (i + 1) << 16;
}

#ifdef NON_MATCHING   /* first draft */
/* log2 of a power of two from 2 to 1024 (1 otherwise). */
s16 flPS2GetTextureBuffWidth(s16 n) {
    s32 i;

    for (i = 1; i < 11; i++) {
        if (n <= 1 << i) {
            return i;
        }
    }
    return 1;
}
#endif

/* VRAM blocks a texture needs: whole pages per mipmap level. */
// src: MH1 0x00189FF0
s16 flPS2GetTextureVramBlock(FlTexture *t) {
    s16 pw, ph;
    s16 w, h;
    s16 n;
    u32 i;

    switch (t->psm) {
    case PSMCT32:
    case PSMCT24:
        pw = 0x40;
        ph = 0x20;
        break;
    case PSMCT16:
    case PSMCT16S:
        pw = 0x40;
        ph = 0x40;
        break;
    case PSMT8:
        pw = 0x80;
        ph = 0x40;
        break;
    case PSMT4:
        pw = 0x80;
        ph = 0x80;
        break;
    }
    w = t->w;
    h = t->h;
    n = 0;
    for (i = 0; i < t->mips; i++) {
        n += (((w + pw - 1) / pw) * ((h + ph - 1) / ph)) << 5;
        w >>= 1;
        h >>= 1;
    }
    return n;
}

/* VRAM blocks a palette needs. */
// src: MH1 0x0018A490
s16 flPS2GetPaletteVramBlock(FlTexture *t) {
    if (t->h == 1) {
        return 2;
    }
    switch (t->psm) {
    case PSMCT32:
    case PSMCT24:
        return 4;
    case PSMCT16:
        return 4;
    }
}

/* --- VRAM --- */

/* Gives each handle's texture and palette VRAM if they haven't any. */
// src: MH1 0x0018B8A0
s32 flPS2GetVramFreeArea(s32 *handles, s32 n) {
    s32 h;
    s32 i;
    FlTexture *t;
    FlVramNode *at;
    u32 c;

    for (i = 0; i < n; i++) {
        h = *handles++;
        if ((h & 0xFFFF) != 0) {
            t = &flTexture[(h & 0xFFFF) - 1];
            if (!t->inVram) {
                at = flPS2SearchVramSpace(t->blocks, t->align);
                if (at == (FlVramNode *)-1) {
                    return 0;
                }
                if (flPS2AddVramList(at, t) == 0) {
                    return 0;
                }
            }
        }
        c = (u32)(h & 0xFFFF0000) >> 16;
        if (c != 0) {
            t = &gPalRecs[c - 1];
            if (!t->inVram) {
                at = flPS2SearchVramSpace(t->blocks, t->align);
                if (at == (FlVramNode *)-1) {
                    return 0;
                }
                if (flPS2AddVramList(at, t) == 0) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

/* Registers texture (handle); unless it's kept in main memory (owner 1 or 4), uploads it now
   (if VRAM is full it's kept in main memory after all). */
/* Describes a texture's pixels. */
s32 func_0019CF50(PixFormat *fmt, s32 handle) {
    FlTexture *t = &flTexture[(handle & 0xFFFF) - 1];

    fmt->width = t->w;
    fmt->height = t->h;
    fmt->bpp = t->bpp;
    fmt->pitch = fmt->width * fmt->bpp;
    switch (t->psm) {
    case PSMCT32:
        fmt->r.bits = 8; fmt->r.shift = 16; fmt->r.mask = 0xFF;
        fmt->g.bits = 8; fmt->g.shift = 8; fmt->g.mask = 0xFF;
        fmt->b.bits = 8; fmt->b.shift = 0; fmt->b.mask = 0xFF;
        fmt->a.bits = 8; fmt->a.shift = 24; fmt->a.mask = 0xFF;
        fmt->r.shift = 0; fmt->b.shift = 16;
        break;
    case PSMCT24:
        fmt->r.bits = 8; fmt->r.shift = 16; fmt->r.mask = 0xFF;
        fmt->g.bits = 8; fmt->g.shift = 8; fmt->g.mask = 0xFF;
        fmt->b.bits = 8; fmt->b.shift = 0; fmt->b.mask = 0xFF;
        fmt->a.bits = 0; fmt->a.shift = 0; fmt->a.mask = 0;
        fmt->r.shift = 0; fmt->b.shift = 16;
        break;
    case PSMCT16:
        fmt->r.bits = 5; fmt->r.shift = 10; fmt->r.mask = 0x1F;
        fmt->g.bits = 5; fmt->g.shift = 5; fmt->g.mask = 0x1F;
        fmt->b.bits = 5; fmt->b.shift = 0; fmt->b.mask = 0x1F;
        fmt->a.bits = 1; fmt->a.shift = 15; fmt->a.mask = 1;
        fmt->r.shift = 0; fmt->b.shift = 10;
        fmt->g.bits = 5; fmt->g.mask = 0x1F;
        break;
    case PSMT8:
    case PSMT4:
        fmt->r.mask = 0; fmt->r.shift = 0; fmt->r.bits = 0;
        fmt->g.mask = 0; fmt->g.shift = 0; fmt->g.bits = 0;
        fmt->b.mask = 0; fmt->b.shift = 0; fmt->b.bits = 0;
        fmt->a.mask = 0; fmt->a.shift = 0; fmt->a.bits = 0;
        break;
    }
    return 1;
}

void flPS2PushVramWork(FlVramNode *e);

#ifdef NON_MATCHING   /* only used by the non-matching VramSlot_FindVictim */
static s32 in_handles(FlVramNode *node, s32 *handles, s32 n) {
    s32 i;
    s32 h;
    u32 c;

    for (i = 0; i < n; i++) {
        h = handles[i];
        if ((h & 0xFFFF) != 0 && &flTexture[(h & 0xFFFF) - 1] == node->tex) {
            return 1;
        }
        c = (u32)(h & 0xFFFF0000) >> 16;
        if (c != 0 && &gPalRecs[c - 1] == node->tex) {
            return 1;
        }
    }
    return 0;
}
#endif

#define EVICTABLE(pass, node) ((pass) != 0 || (node)->owner == 1 || (node)->owner == 4)

/* Where t can go by throwing out other textures (none of handles): first only ones kept in
   main memory anyway, then any. Returns the node to take over (1: room at the end, -1: none). */
/* Makes the textures and palettes of n handles resident in VRAM (uploading what isn't).
   Returns how many were uploaded. */
#ifdef NON_MATCHING   /* first draft */
s32 func_0019CD70(s32 n, s32 *handles) {
    FlTexture *last = NULL;
    FlTexture *t;
    FlTexture *pal;
    FlVramNode *at;
    u32 tex, c;
    s32 count = 0;
    s32 i, k;
    u128 *p;

    for (i = 0; i < n; i++) {
        tex = handles[i] & 0xFFFF;
        c = (u32)(handles[i] & 0xFFFF0000) >> 16;
        pal = &gPalRecs[c - 1];
        for (k = 0; k < 2; k++) {
            if (k == 0) {
                if (tex == 0 || tex >= 0x100) {
                    continue;
                }
                t = &flTexture[tex - 1];
            } else {
                if (c == 0 || c >= 0x100) {
                    continue;
                }
                t = pal;
            }
            if (!t->inVram) {
                at = flPS2SearchVramSpace(t->blocks, t->align);
                if (at != (FlVramNode *)-1) {
                    flPS2AddVramList(at, t);
                } else {
                    do {
                        at = VramSlot_FindVictim(t, handles, n);
                    } while (at == (FlVramNode *)-1);
                    flPS2RewriteVramList(at, t);
                }
                flPS2VramTrans(t);
                last = t;
                count++;
            }
        }
    }
    if (last != NULL) {
        p = (u128 *)flPS2GetSystemTmpBuff(flPS2VIF1CalcEndLoadImageSize(0), 0x10);
        flPS2VIF1MakeEndLoadImage(p, 1);
        DmaQueue_AddChain(0, (u32)p & 0x0FFFFFFF, (u32 *)p, &flPs2VIF1Control);
    }
    return count;
}
#endif

s32 func_0019CD60(s32 n, s32 *handles) {
    return func_0019CD70(n, handles);
}

extern void *D_0023BA10;

/* Sets D_0023BA10 (the current motion's data). */
// src: MH1-SYM 0x00170230
void flFCVSetBaseAddress(void *p) {
    D_0023BA10 = p;
}
