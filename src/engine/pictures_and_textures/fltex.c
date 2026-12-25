// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | engine > pictures and textures > fltex.c */
/* Capcom's flPS2 texture manager (its error messages name it). A texture is a picture the game wraps on a model or
   draws on screen; a palette is its table of colours, for pictures that store a colour number per dot. Words used:
     - VRAM is the graphics chip's own memory (the GS: the PlayStation 2's graphics chip). A texture must be in VRAM
       to be drawn, and VRAM is small, so textures are moved in when needed and others pushed out.
     - DMA is the hardware that copies memory without the main processor; it follows a chain of tags, each saying
       how much to copy and where the chain goes next. The VIF is the gate into the vector unit (VU1, a helper
       processor) and the GS; VIF codes tell it what the data is.
     - a quadword is 16 bytes. A mipmap level is a smaller copy of a texture (half as wide and high), used far off.
     - a handle names a texture and its palette: the texture's slot + 1 in its low 16 bits, the palette's slot + 1 in
       the high 16.
   In the order of the file: the DMA and VIF tag writers; finding a free texture or palette slot and freeing one; how
   much VRAM a texture or palette needs; putting textures into VRAM (flPS2GetVramFreeArea, flPS2ReloadTexture);
   describing a texture's pixels; and converting pixels to the GS's formats when a texture is filled
   (flPS2ConvertTextureFromContext, flPS2ConvertContext). Creating and uploading handles is texture.c; the VRAM list is
   vram.c and vr01.c.
   Games: Both games.
   Versions: Japanese. */
#include "fltex.h"
#include "sce.h"
#include "engine_maths_decls.h"
#include "engine_pictures_and_textures_decls.h"

typedef struct DmaQueue DmaQueue;
extern DmaQueue flPs2VIF1Control;

u32 flPS2GetSystemBuffAdrs(s32 handle);
s32 DmaQueue_AddChain(s32 mode, u32 entry, u32 *tag, DmaQueue *q);
s32 flLogOut(const char *fmt, ...);

void flPS2VIF1MakeEndLoadImage(u128 *p, s32 irq);
void flMemcpy(void *dst, void *src, u32 size);
s32 flPS2GetTextureInfoFromContext(PixFormat *fmt, s32 mips, s32 handle, u32 owner);
s32 flPS2AddVramList(FlVramNode *after, FlTexture *t);
FlVramNode *flPS2SearchVramSpace(s16 size, s16 align);
s32 flPS2CreateTextureHandle(u32 th, u32 flag);

/* --- DMA/VIF/GIF packet pieces --- */

s32 flPS2ReleaseSystemMemory(s32 handle);

/* Writes a DMA "cnt" tag at p: qwc quadwords of data follow it, then the next tag (with irq 1 the copy signals when it
   gets there; a quadword is 16 bytes). Returns the place after the tag. The model code uses it while it builds a
   model's drawing lists (flPS2ConvClayData), when a model is made ready.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0016D9C0
u128 *flPS2DmaAddCntTag(u128 *p, s32 qwc, s32 irq, s32 unused) {
    *p = U128_ZERO;
    *(u32 *)p = qwc + 0x10000000;
    if (irq == 1) {
        *(u32 *)p |= 0x80000000;
    }
    return p + 1;
}

/* flPS2DmaAddNextTag: flPS2 stands for Capcom's PS2 hardware code, Dma for DMA copy.
   Writes a DMA "next" tag at p: qwc quadwords follow, then the chain goes on at next (a scratchpad address, 0x70000000
   up, is marked as one; the scratchpad is a small fast memory beside the processor). Returns the place after it. The
   model code uses it while it builds a model's drawing lists (flPS2ConvClayData).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0016D9F0
u128 *flPS2DmaAddNextTag(u128 *p, s32 qwc, u128 *next, s32 irq, s32 unused) {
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

/* flPS2DmaAddCallTag: flPS2 stands for Capcom's PS2 hardware code, Dma for DMA copy.
   Writes a DMA "call" tag at p: qwc quadwords (16 bytes each) follow, then the chain at addr runs and comes back here.
   Returns the place after it. The model code uses it to send a material's settings (flPS2SetMaterialData).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0016DB00
u128 *flPS2DmaAddCallTag(u128 *p, s32 qwc, u32 addr, s32 irq, s32 unused) {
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

/* Writes a DMA "ret" tag at p: qwc quadwords (16 bytes each) follow, then the chain goes back to where it was called
   from. Returns the place after it. The model code uses it while it builds a model's drawing lists
   (flPS2ConvClayData).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0016DB60
u128 *flPS2DmaAddRetTag(u128 *p, s32 qwc, s32 irq, s32 unused) {
    *p = U128_ZERO;
    *(u32 *)p = qwc + 0x60000000;
    if (irq == 1) {
        *(u32 *)p |= 0x80000000;
    }
    return p + 1;
}

/* Writes the VIF code MSCNT (go on with VU1's program from where it stopped) after three empty codes. Returns the place
   after it. (The VIF is the gate in front of VU1 that reads these codes.) The model code uses it while it builds a
   model's drawing lists and a material's settings.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0016DBC0
u128 *flPS2VIF1CodeAddMscnt(u128 *p) {
    ((u32 *)p)[0] = 0x17000000;
    ((u32 *)p)[1] = 0;
    ((u32 *)p)[2] = 0;
    ((u32 *)p)[3] = 0;
    return p + 1;
}

/* Writes the VIF codes that copy qwc quadwords (16 bytes each) into VU1's memory at addr, as they are: one code sets
   a plain one-after-another copy (STCYCL 4/4), the next copies whole 16-byte rows of four 32-bit numbers (UNPACK
   V4-32). VU1's memory is used in two halves in turn, and addr counts from the half in use. Returns the place after
   them. The model code uses it while it builds a model's drawing lists and a material's settings.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0016DBE0
u32 *flPS2VIF1CodeAddUnpackr(u128 *p, s32 qwc, s32 addr) {
    ((u32 *)p)[0] = 0;
    ((u32 *)p)[1] = 0;
    ((u32 *)p)[2] = 0x01000404;
    ((u32 *)p)[3] = addr | 0x8000 | (qwc << 16) | 0x6C000000;
    return (u32 *)(p + 1);
}

/* Writes the VIF code DIRECTHL: the n quadwords (16 bytes each) that follow go straight to the GS. Returns the place
   after it. The end of a picture upload uses it (flPS2VIF1MakeEndLoadImage).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0016DC20
u128 *flPS2VIF1CodeAddDirectHL(u128 *p, s32 n) {
    ((u32 *)p)[0] = 0;
    ((u32 *)p)[1] = 0;
    ((u32 *)p)[2] = 0;
    ((u32 *)p)[3] = n | 0x51000000;
    return p + 1;
}

/* Answers how many bytes of DMA tags an image of size bytes needs to go up to VRAM: 128 for each 458,752 bytes
   (0x70000, 448 KB, the most one copy takes) or part of them. File 1's picture upload (flPS2VramTrans) asks it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0016DC40
s32 flPS2VIF1CalcLoadImageSize(u32 size) {
    u32 n = size / 0x70000;

    if (size % 0x70000 != 0) {
        n++;
    }
    return n << 7;
}

/* Answers 64 (0x40), the size in bytes of the packet that ends an image upload. flPS2ReloadTexture asks it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0016DC90
s32 flPS2VIF1CalcEndLoadImageSize(u32 size) {
    return 0x40;
}

/* Dma_BuildLoadImage, the GS image upload that these packets use, is in engine/drawing/flps2dma.c. */

/* --- textures --- */

/* Turns a 32-bit picture's see-through values (alpha) into the GS's scale: the GS takes 0 to 128 (128 solid), so 255
   becomes 128 and the others are halved (at least 1 unless 0). Runs when a TIM2 picture becomes a texture
   (Tex_CreateFromTim2).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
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

/* Answers a free texture slot + 1 (257, 0x101, when all 256 are in use). Runs when a texture is made: from TIM2, PNG
   and BMP pictures, and flCreateTextureHandle.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
s32 Tex_FindFree(void) {
    s32 i;

    for (i = 0; i < 256; i++) {
        if (!flTexture[i].be_flag) {
            break;
        }
    }
    return i + 1;
}

/* flReleaseTextureHandle: fl stands for Capcom's low-level library.
   Frees texture handle tex: waits for DMA to stop, takes it out of VRAM, frees its pixels and clears its slot. Returns
   1, or 0 when tex is not a texture in use. Runs when the start-up's picture cache lets its pictures go
   (resource_release_low_high_handles).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 flReleaseTextureHandle(u32 tex) {
    FlTexture *t = &flTexture[tex - 1];

    if (tex == 0) {
        return 0;
    }
    if (tex > 0x100) {
        return 0;
    }
    if (t->be_flag == 0) {
        return 0;
    }
    flPS2DmaTerminate();
    flPS2DeleteVramList(t);
    if (t->mem_handle != 0) {
        flPS2ReleaseSystemMemory(t->mem_handle);
    }
    flMemset(t, 0, sizeof(FlTexture));
    gTexCount--;
    return 1;
}

/* flReleasePaletteHandle: fl stands for Capcom's low-level library.
   Frees palette slot pal (counted from 1) the same way as flReleaseTextureHandle. Returns 1, or 0 when it is not in
   use. Runs when the start-up's picture cache lets its pictures go (resource_release_low_high_handles).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 flReleasePaletteHandle(u32 pal) {
    FlTexture *t = &gPalRecs[pal - 1];

    if (pal == 0) {
        return 0;
    }
    if (pal > 0x100) {
        return 0;
    }
    if (t->be_flag == 0) {
        return 0;
    }
    flPS2DmaTerminate();
    flPS2DeleteVramList(t);
    if (t->mem_handle != 0) {
        flPS2ReleaseSystemMemory(t->mem_handle);
    }
    flMemset(t, 0, sizeof(FlTexture));
    gPalCount--;
    return 1;
}

/* Answers a free palette slot + 1, moved up into the top half of a handle number (a handle keeps the texture in its
   low half and the palette in its high half: slot + 1 times 65,536; 257 times 65,536 when all 256 are in use). Runs
   when a palette (a picture's colour table) is made: TIM2, PNG and BMP pictures.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
s32 Pal_FindFree(void) {
    s32 i;

    for (i = 0; i < 256; i++) {
        if (!gPalRecs[i].be_flag) {
            break;
        }
    }
    return (i + 1) << 16;
}

/* flPS2GetTextureVramBlock: flPS2 stands for Capcom's PS2 hardware code, Vram for graphics memory.
   Answers how many VRAM blocks a texture needs: whole pages (the GS's 8 KB units, whose size in dots depends on the
   pixel format) for each mipmap level, 32 blocks a page. Runs when a texture is set up
   (flPS2GetTextureInfoFromContext).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00189FF0
s16 flPS2GetTextureVramBlock(FlTexture *t) {
    s16 pw, ph;
    s16 w, h;
    s16 n;
    u32 i;

    /* A page's width and height in dots for each pixel format. */
    switch (t->format) {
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
    w = t->width;
    h = t->height;
    n = 0;
    /* Add the pages of each level; each level is half as wide and high. */
    for (i = 0; i < t->tex_num; i++) {
        n += (((w + pw - 1) / pw) * ((h + ph - 1) / ph)) << 5;
        w >>= 1;
        h >>= 1;
    }
    return n;
}

/* flPS2GetPaletteVramBlock: flPS2 stands for Capcom's PS2 hardware code, Vram for graphics memory.
   Answers how many VRAM blocks a palette needs: 2 for a palette one line high, 4 for a taller one in a 32-, 24- or
   16-bit format. For any other format it answers nothing set (the function has no return there). Runs when a palette
   is set up (File 1's flPS2GetPaletteInfoFromContext).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018A490
s16 flPS2GetPaletteVramBlock(FlTexture *t) {
    if (t->height == 1) {
        return 2;
    }
    switch (t->format) {
    case PSMCT32:
    case PSMCT24:
        return 4;
    case PSMCT16:
        return 4;
    }
}

/* --- VRAM --- */

/* flPS2GetVramFreeArea: flPS2 stands for Capcom's PS2 hardware code, Vram for graphics memory.
   Gives each of the n handles' texture and palette a place in VRAM if it has none. Returns 1, or 0 when VRAM has no
   room. Runs when a texture or palette is made (File 1's flCreateTextureHandle, flPS2CreateTextureHandle,
   flPS2CreatePaletteHandle).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018B8A0
s32 flPS2GetVramFreeArea(s32 *handles, s32 n) {
    s32 h;
    s32 i;
    FlTexture *t;
    FlVramNode *at;
    u32 c;

    for (i = 0; i < n; i++) {
        h = *handles++;
        /* The texture. */
        if ((h & 0xFFFF) != 0) {
            t = &flTexture[(h & 0xFFFF) - 1];
            if (!t->vram_on_flag) {
                at = flPS2SearchVramSpace(t->block_size, t->block_align);
                if (at == (FlVramNode *)-1) {
                    return 0;
                }
                if (flPS2AddVramList(at, t) == 0) {
                    return 0;
                }
            }
        }
        /* The palette. */
        c = (u32)(h & 0xFFFF0000) >> 16;
        if (c != 0) {
            t = &gPalRecs[c - 1];
            if (!t->vram_on_flag) {
                at = flPS2SearchVramSpace(t->block_size, t->block_align);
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

/* Describes a texture's pixels into fmt: its size, bytes per dot, and for each colour (red, green, blue, alpha) how
   many bits it has and where they sit. Returns 1. Runs when the start-up's picture cache loads a picture
   (rescache_alloc_load_variantA and _variantB).
   Name: from Auto Modellista's symbols.
   Games: Both games.
   Versions: Japanese. */
s32 flRetrieveTextureInfo(PixFormat *fmt, s32 handle) {
    FlTexture *t = &flTexture[(handle & 0xFFFF) - 1];

    fmt->width = t->width;
    fmt->height = t->height;
    fmt->bpp = t->bitdepth;
    fmt->pitch = fmt->width * fmt->bpp;
    switch (t->format) {
    case PSMCT32:
        fmt->r.bits = 8;
        fmt->r.shift = 16;
        fmt->r.mask = 0xFF;
        fmt->g.bits = 8;
        fmt->g.shift = 8;
        fmt->g.mask = 0xFF;
        fmt->b.bits = 8;
        fmt->b.shift = 0;
        fmt->b.mask = 0xFF;
        fmt->a.bits = 8;
        fmt->a.shift = 24;
        fmt->a.mask = 0xFF;
        fmt->r.shift = 0;
        fmt->b.shift = 16;
        break;
    case PSMCT24:
        fmt->r.bits = 8;
        fmt->r.shift = 16;
        fmt->r.mask = 0xFF;
        fmt->g.bits = 8;
        fmt->g.shift = 8;
        fmt->g.mask = 0xFF;
        fmt->b.bits = 8;
        fmt->b.shift = 0;
        fmt->b.mask = 0xFF;
        fmt->a.bits = 0;
        fmt->a.shift = 0;
        fmt->a.mask = 0;
        fmt->r.shift = 0;
        fmt->b.shift = 16;
        break;
    case PSMCT16:
        fmt->r.bits = 5;
        fmt->r.shift = 10;
        fmt->r.mask = 0x1F;
        fmt->g.bits = 5;
        fmt->g.shift = 5;
        fmt->g.mask = 0x1F;
        fmt->b.bits = 5;
        fmt->b.shift = 0;
        fmt->b.mask = 0x1F;
        fmt->a.bits = 1;
        fmt->a.shift = 15;
        fmt->a.mask = 1;
        fmt->r.shift = 0;
        fmt->b.shift = 10;
        fmt->g.bits = 5;
        fmt->g.mask = 0x1F;
        break;
    case PSMT8:
    case PSMT4:
        fmt->r.mask = 0;
        fmt->r.shift = 0;
        fmt->r.bits = 0;
        fmt->g.mask = 0;
        fmt->g.shift = 0;
        fmt->g.bits = 0;
        fmt->b.mask = 0;
        fmt->b.shift = 0;
        fmt->b.bits = 0;
        fmt->a.mask = 0;
        fmt->a.shift = 0;
        fmt->a.bits = 0;
        break;
    }
    return 1;
}

/* flPS2ReloadTexture: flPS2 stands for Capcom's PS2 hardware code.
   Makes sure the textures and palettes of the n handles are in VRAM, uploading those that are not; when VRAM is full it
   pushes another texture out (VramSlot_FindVictim picks which). Handles of 256 (0x100) and over are skipped. Returns
   how many it uploaded. Runs every frame a model or a screen's pictures are drawn (flExecuteClay, flReloadTexture).
   Name: from Street Fighter III's decomp (sf3-3s-decomp), whose function of that name does the same job.
   Games: Both games.
   Versions: Japanese. */
s32 flPS2ReloadTexture(s32 n, s32 *handles) {
    FlTexture *last = NULL;
    FlTexture *t;
    FlTexture *texture;
    FlTexture *pal;
    FlVramNode *at;
    s32 i;
    s32 k;
    s32 count = 0;
    u32 tex;
    u32 c;
    u128 *p;

    for (i = 0; i < n; i++) {
        tex = handles[i] & 0xFFFF;
        c = (u32)(handles[i] & 0xFFFF0000) >> 16;
        texture = &flTexture[tex - 1];
        pal = &gPalRecs[c - 1];
        /* The texture (k 0), then its palette (k 1). */
        for (k = 0; k < 2; k++) {
            if (k == 0) {
                if (tex == 0 || tex >= 0x100) {
                    continue;
                }
                t = texture;
            } else {
                if (c == 0 || c >= 0x100) {
                    continue;
                }
                t = pal;
            }
            if (!t->vram_on_flag) {
                at = flPS2SearchVramSpace(t->block_size, t->block_align);
                if (at != (FlVramNode *)-1) {
                    flPS2AddVramList(at, t);
                } else {
                    do {
                        at = (FlVramNode *)VramSlot_FindVictim(t, handles, n);
                    } while (at == (FlVramNode *)-1);
                    flPS2RewriteVramList(at, t);
                }
                flPS2VramTrans(t);
                last = t;
                count++;
            }
        }
    }
    /* After any upload, add the packet that ends it. */
    if (last != NULL) {
        p = (u128 *)flPS2GetSystemTmpBuff(flPS2VIF1CalcEndLoadImageSize(0), 0x10);
        flPS2VIF1MakeEndLoadImage(p, 1);
        DmaQueue_AddChain(0, (u32)p & 0x0FFFFFFF, (u32 *)p, &flPs2VIF1Control);
    }
    return count;
}

/* flReloadTexture: fl stands for Capcom's low-level library.
   Makes sure the textures and palettes of the n handles are in VRAM (it only calls flPS2ReloadTexture). The screens
   call it every frame before they draw their pictures (the boot notice, menus, COLLECTION, message boxes).
   Name: from Street Fighter III's decomp (sf3-3s-decomp), whose function of that name does the same.
   Games: Both games.
   Versions: Japanese. */
s32 flReloadTexture(s32 n, s32 *handles) {
    return flPS2ReloadTexture(n, handles);
}

/* flFCVSetBaseAddress: fl stands for Capcom's low-level library, FCV for animation curve.
   Sets gMotionData, the data of the motion in use (the name is Capcom's; FCV is its animation curve code). Its one
   caller is flMotionSetBaseAddress (anim.c), which runs before a motion's curves are read; how gMotionData relates to
   skeleton.c's gMotionBase is not shown here.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00170230
void flFCVSetBaseAddress(void *p) {
    gMotionData = p;
}

/* Frees palette handle pal like flReleasePaletteHandle, but without waiting for DMA to stop first. MH1 calls it
   flReleasePaletteHandle_NOWAITDMA; its texture twin is flReleaseTextureHandle_NOWAITDMA (texture_f1.c and
   texture_f2.c). Runs when a PNG or BMP picture's palette is replaced and when File 2's front end frees a texture.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
s32 flReleasePaletteHandle_NOWAITDMA(u32 pal) {
    FlTexture *t = &gPalRecs[pal - 1];

    if (pal == 0) {
        return 0;
    }
    if (pal > 0x100) {
        return 0;
    }
    if (t->be_flag == 0) {
        return 0;
    }
    flPS2DeleteVramList(t);
    if (t->mem_handle != 0) {
        flPS2ReleaseSystemMemory(t->mem_handle);
    }
    flMemset(t, 0, sizeof(FlTexture));
    gPalCount--;
    return 1;
}

s32 read_bmp_header(PixFormat *fmt, u8 *bmp);   /* the pixel format of a BMP file */

/* Makes a texture from a BMP picture file in memory: 24-bit only (any other depth returns 0). A BMP stores its rows
   bottom first and each dot as blue, green, red, so the copy turns both round. Returns the new handle. Runs when the
   start-up's picture cache loads a BMP picture (rescache_alloc_load_variantB).
   Name: from Street Fighter III's decomp (sf3-3s-decomp), whose function of that name has the same body.
   Games: Both games.
   Versions: Japanese. */
// src: sf3-3s-decomp flps2etc.c flCreateTextureFromBMP_mem
u32 flCreateTextureFromBMP_mem(u8 *bmp, u32 flag) {
    s32 x;
    s32 y;
    FlTexture *t;
    u8 *keep;
    u8 r;
    u8 *src;
    u32 th;
    u8 *dst;
    u8 g;
    u8 b;
    PixFormat fmt;

    th = Tex_FindFree();
    t = &flTexture[(th & 0xFFFF) - 1];
    read_bmp_header(&fmt, bmp);
    if (fmt.bpp != 3) {
        return 0;
    }
    flPS2GetTextureInfoFromContext(&fmt, 1, th, flag);
    t->mem_handle = flPS2GetSystemMemoryHandle(t->size, 2);
    dst = (u8 *)flPS2GetSystemBuffAdrs(t->mem_handle);
    keep = plBMPGetPixelAddressFromImage(bmp);
    /* Copy each dot, top row first, as red, green, blue. */
    switch (fmt.bpp) {
    case 3:
        for (y = 0; y < fmt.height; y++) {
            for (x = 0; x < fmt.width; x++) {
                src = keep + x * fmt.bpp + (fmt.height - 1 - y) * fmt.pitch;
                b = *src++;
                g = *src++;
                r = *src++;
                *dst++ = r;
                *dst++ = g;
                *dst++ = b;
            }
        }
        break;
    default:
        return 0;
    }
    flPS2CreateTextureHandle(th, flag);
    return th;
}

s32 flPS2ConvertContext(PixFormat *lpSrc, PixFormat *lpDst, u32 direction, u32 type);

char *mflTemporaryUse(s32 size);

/* flPS2ConvertTextureFromContext: flPS2 stands for Capcom's PS2 hardware code.
   Fills a texture's pixel memory from the source pixels of each of its mipmap levels, in the texture's GS format: 4-
   and 8-bit pictures are copied (or swizzled: their dots reordered the way the GS reads them), 16- and 32-bit ones
   converted by flPS2ConvertContext. Returns 1. Runs when a texture is made (flCreateTextureHandle).
   Name: from the game's own text: File 2's error line "Not supported texture bit depth
   @flPS2ConvertTextureFromContext". Monster Hunter 2's and Street Fighter III's decomps use the same name.
   Games: Both games.
   Versions: Japanese. */
// src: sf3-3s-decomp flps2vram.c flPS2ConvertTextureFromContext
s32 flPS2ConvertTextureFromContext(PixFormat *lpcontext, FlTexture *t, u32 type) {
    u32 lp0;
    s32 dw;
    s32 dh;
    PixFormat tcon;
    u8 *dst_ptr;
    s32 tex_size;

    t->mem_handle = flPS2GetSystemMemoryHandle(t->size, 2);
    dst_ptr = (u8 *)flPS2GetSystemBuffAdrs(t->mem_handle);
    tcon.bpp = lpcontext->bpp;
    tcon.flags = lpcontext->flags;
    dw = t->width;
    dh = t->height;
    /* Each mipmap level, half as wide and high as the one before. */
    for (lp0 = 0; lp0 < t->tex_num; lp0++) {
        tcon.width = dw;
        tcon.height = dh;
        tcon.pitch = tcon.width * tcon.bpp;
        switch (t->format) {
        default:
            flLogOut(gTextureBitDepthMsg);
            break;
        case 0x14:
            /* 4-bit dots (16 colours). */
            tex_size = (dw * dh) >> 1;
            if (t->dma_type == 0) {
                flMemcpy(dst_ptr, lpcontext->pixels, t->size);
            } else {
                tcon.pixels = mflTemporaryUse(tex_size);
                flMemcpy(tcon.pixels, lpcontext->pixels, tex_size);
                flPS2Conv4_8_32(dw, dh, tcon.pixels, dst_ptr, 0);
            }
            break;
        case 0x13:
            /* 8-bit dots (256 colours). */
            tex_size = dw * dh;
            if (t->dma_type == 0) {
                flMemcpy(dst_ptr, lpcontext->pixels, t->size);
            } else {
                tcon.pixels = mflTemporaryUse(tex_size);
                flMemcpy(tcon.pixels, lpcontext->pixels, tex_size);
                flPS2Conv4_8_32(dw, dh, tcon.pixels, dst_ptr, 1);
            }
            break;
        case 2:
            /* 16-bit dots. */
            tex_size = dw * dh * 2;
            tcon.pixels = dst_ptr;
            tcon.r.bits = 5;
            tcon.r.shift = 0xA;
            tcon.r.mask = 0x1F;
            tcon.g.bits = 5;
            tcon.g.shift = 5;
            tcon.g.mask = 0x1F;
            tcon.b.bits = 5;
            tcon.b.shift = 0;
            tcon.b.mask = 0x1F;
            tcon.a.bits = 1;
            tcon.a.shift = 0xF;
            tcon.a.mask = 1;
            tcon.r.shift = 0;
            tcon.b.shift = 0xA;
            tcon.g.bits = 5;
            tcon.g.mask = 0x1F;
            flPS2ConvertContext(lpcontext, &tcon, 0, type);
            break;
        case 1:
            /* 24-bit dots (no alpha). */
            tex_size = dw * dh * 4;
            tcon.pixels = dst_ptr;
            tcon.r.bits = 8;
            tcon.r.shift = 0x10;
            tcon.r.mask = 0xFF;
            tcon.g.bits = 8;
            tcon.g.shift = 8;
            tcon.g.mask = 0xFF;
            tcon.b.bits = 8;
            tcon.b.shift = 0;
            tcon.b.mask = 0xFF;
            tcon.a.bits = 0;
            tcon.a.shift = 0;
            tcon.a.mask = 0;
            tcon.r.shift = 0;
            tcon.b.shift = 0x10;
            flPS2ConvertContext(lpcontext, &tcon, 0, type);
            break;
        case 0:
            /* 32-bit dots. */
            tex_size = dw * dh * 4;
            tcon.pixels = dst_ptr;
            tcon.r.bits = 8;
            tcon.r.shift = 0x10;
            tcon.r.mask = 0xFF;
            tcon.g.bits = 8;
            tcon.g.shift = 8;
            tcon.g.mask = 0xFF;
            tcon.b.bits = 8;
            tcon.b.shift = 0;
            tcon.b.mask = 0xFF;
            tcon.a.bits = 8;
            tcon.a.shift = 0x18;
            tcon.a.mask = 0xFF;
            tcon.r.shift = 0;
            tcon.b.shift = 0x10;
            flPS2ConvertContext(lpcontext, &tcon, 0, type);
            break;
        }
        dst_ptr = &dst_ptr[tex_size];
        dw >>= 1;
        dh >>= 1;
        lpcontext++;
    }
    return 1;
}

/* flPS2ConvertContext: flPS2 stands for Capcom's PS2 hardware code.
   Converts each dot of a picture from one pixel format to another. Direction 0 turns alpha into the GS's scale (255
   becomes 128), 1 turns it back; type 1 also reorders a 256-colour palette into the order the GS keeps palettes in.
   Returns 1. It writes each dot by the source's bytes per dot, as the original does. Runs when a texture is made
   from a BMP picture or from source pixels (flCreateTextureFromBMP_mem, flPS2ConvertTextureFromContext).
   Name: from Street Fighter III's decomp (sf3-3s-decomp), whose function of that name has the same body.
   Games: Both games.
   Versions: Japanese. */
// src: sf3-3s-decomp flps2vram.c flPS2ConvertContext
s32 flPS2ConvertContext(PixFormat *lpSrc, PixFormat *lpDst, u32 direction, u32 type) {
    s32 x;
    s32 y;
    u32 r;
    u32 g;
    u32 b;
    u32 a;
    u32 color;
    u32 wk0;
    u32 wk1;
    u8 *keep_src;
    u8 *keep_dst;
    u8 *src;
    u8 *dst;

    keep_src = (u8 *)lpSrc->pixels;
    keep_dst = (u8 *)lpDst->pixels;
    wk0 = 0;
    wk1 = 0;

    for (y = 0; y < lpDst->height; y++) {
        for (x = 0; x < lpDst->width; x++) {
            /* Where the dot comes from (palettes reordered when going back). */
            if ((type == 1) && (direction == 1)) {
                src = keep_src;
                src += lpSrc->bpp * ((wk0 & 0xE0) + gPaletteEntryOrder[wk0 & 0x1F]);
            } else {
                src = keep_src + wk1;
                wk1 += lpSrc->bpp;
            }

            switch (lpSrc->bpp) {
            case 2:
                color = ((u16 *)src)[0];
                break;

            case 3:
                color = (src[2] << 16) | (src[1] << 8) | src[0];
                break;

            case 4:
                color = ((u32 *)src)[0];
                break;
            }

            /* Take the dot apart into red, green, blue and alpha, each as 8 bits. */
            r = (lpSrc->r.mask & (color >> lpSrc->r.shift)) << (8 - lpSrc->r.bits);
            g = (lpSrc->g.mask & (color >> lpSrc->g.shift)) << (8 - lpSrc->g.bits);
            b = (lpSrc->b.mask & (color >> lpSrc->b.shift)) << (8 - lpSrc->b.bits);
            a = (lpSrc->a.mask & (color >> lpSrc->a.shift)) << (8 - lpSrc->a.bits);

            if ((type == 1) && (direction == 0)) {
                dst = keep_dst;
                dst += lpDst->bpp * ((wk0 & 0xE0) + gPaletteEntryOrder[wk0 & 0x1F]);
            } else {
                dst = keep_dst + (lpDst->pitch * y) + (lpDst->bpp * x);
            }

            /* Alpha to the GS's scale, or back. */
            if (direction == 0) {
                if (a == 0xFF) {
                    a = 0x80;
                } else {
                    a >>= 1;
                }
            } else if (a == 0x80) {
                a = 0xFF;
            } else {
                a *= 2;
            }

            /* Put the dot together in the new format and write it. */
            color = ((lpDst->a.mask & (a >> (8 - lpDst->a.bits))) << lpDst->a.shift) |
                    (((lpDst->b.mask & (b >> (8 - lpDst->b.bits))) << lpDst->b.shift) |
                     (((lpDst->r.mask & (r >> (8 - lpDst->r.bits))) << lpDst->r.shift) |
                      ((lpDst->g.mask & (g >> (8 - lpDst->g.bits))) << lpDst->g.shift)));

            switch (lpSrc->bpp) {
            case 2:
                ((u16 *)dst)[0] = color;
                break;

            case 3:
                dst[0] = r;
                dst[1] = g;
                dst[2] = b;
                break;

            case 4:
                ((u32 *)dst)[0] = color;
                break;
            }

            wk0 += 1;
        }
    }

    return 1;
}
