/* BOTH GAMES | engine > drawing > gsstate.c */
/* Drawing settings for the graphics chip (the GS, the PlayStation 2's Graphics Synthesizer, which paints the pixels).
   Each function here writes a few of the chip's settings (its registers) into a small packet, a block of data sent to
   the chip, and queues it to be sent with the frame's drawing. They choose which texture (picture laid over a model)
   the next things are drawn with, and how it is sampled. The chip has two sets of settings, context 1 and context 2;
   ctx picks one (0 context 1, 1 context 2, 2 both).
   Games: Both games.
   Versions: Japanese. */
#include "system.h"
#include "capcom/render_state.h"

#ifdef VERSION_F2_PAL
/* One quadword of a GIF packet. */
typedef union {
    u64 ud[2];
    u32 uw[4];
} PktQw;
#endif
#include "countdown_and_sprites_decls.h"
#include "engine_drawing_decls.h"
#include "gsstate_decls.h"

#define PHYS(p) ((u32)(p) & 0x0FFFFFFF)

/* match: declared here as giving an int, as the original's code uses it (fltex.c's own copy gives a short). */
s32 Tex_LevelVram(FlTexture *t, u32 mip);
s32 Gs_BuildTexRegisters(u32 h, u64 *texa, u64 *tex1, u64 *tex0, u64 *clamp, u64 *mip1, u64 *mip2, u32 flags);

/* Queues a change to how textures (pictures laid over models) are smoothed, in one of the graphics chip's two sets of
   drawing settings (contexts; ctx 0 picks the first, any other the second): smooth, blended between neighbouring dots
   (bilinear), or blocky, each dot taken as it is (point sampling), when the flags hold RF_TEX_NEAREST. Despite its name
   it sets the smoothing, not a texture. Runs when the drawing settings are set up and whenever the game's render state
   changes. Always answers 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Gs_QueueTexFilter(s32 flags, s32 ctx) {
#ifdef VERSION_F2_PAL   /* a later version of the library, which moves the pointer along */
    PktQw *p = (PktQw *)flPS2GetSystemTmpBuff(0x30, 0x10);
    PktQw *start = p;

    p->ud[0] = (u32)(0xF000 << 16) | 2;
    p->uw[2] = 0x13000000;
    p->uw[3] = 0x50000002;
    p++;
    p->ud[0] = 1 | 0x8000 | ((u64)1 << 60);
    p->ud[1] = 0xE;
    p++;
    if ((flags & RF_TEX_NEAREST) == RF_TEX_NEAREST) {
        p->ud[0] = 0;
    } else {
        p->ud[0] = 0x60;
    }
    if (ctx == 0) {
        p->ud[1] = 0x14;
    } else {
        p->ud[1] = 0x15;
    }
    DmaQueue_AddChain(0, PHYS(start), (u32 *)start, &flPs2VIF1Control);
    return 1;
#else
    u64 *p = (u64 *)flPS2GetSystemTmpBuff(0x30, 0x10);

    /* The packet's headings, for one setting: the copier's (0xF000 << 16 is its kind and signal mark, 2 units long);
       the data gate's 0x13000000 (FLUSHA: wait for the chip) and 0x50000002 (DIRECT: pass 2 units on); the chip's own
       (1 setting, 0x8000 the last, 1 << 60 one setting each time round); then 0xE: given as address and data (Sony's
       "A+D" form: a value followed by the setting's number). */
    p[0] = (u32)(0xF000 << 16) | 2;
    ((u32 *)p)[2] = 0x13000000;
    ((u32 *)p)[3] = 0x50000002;
    p[2] = 1 | 0x8000 | ((u64)1 << 60);
    p[3] = 0xE;
    /* TEX1's value: 0 blocky, 0x60 smooth; register 0x14 is TEX1 of context 1, 0x15 of context 2. */
    if ((flags & RF_TEX_NEAREST) == RF_TEX_NEAREST) {
        p[4] = 0;
    } else {
        p[4] = 0x60;
    }
    if (ctx == 0) {
        p[5] = 0x14;
    } else {
        p[5] = 0x15;
    }
    DmaQueue_AddChain(0, PHYS(p), (u32 *)p, &flPs2VIF1Control);
    return 1;
#endif
}

/* Makes texture h the one the next things are drawn with: fills the texture's block of commands with its settings
   (under the current drawing flags, flSystemRenderOperation) and queues it. Answers 0 when the texture is not in the
   graphics chip's memory, else 1. Runs when the game's render state changes.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00179570
s32 Gs_SendTexRegisters(u32 h) {
    if (Gs_BuildTexRegisters(h, gTexaWrite, gTex1Write, gTex0Write, gClampWrite, gMiptbp1Write, gMiptbp2Write,
                      flSystemRenderOperation) == 0) {
        return 0;
    }
    flPS2psAddQueue(gTextureRegisterPacket);
    return 1;
}

/* Works out the graphics chip's six texture settings for texture h and writes them into the words given: TEXA (how
   see-through it is), TEX1 (smoothing and mipmaps), TEX0 (where it is and its size and kind), CLAMP (repeat or stop at
   the edge), MIPTBP1 and MIPTBP2 (where its smaller copies are). Answers 0 when the texture (or its colour table) is
   not in the chip's memory, else 1. Runs before each model part or picture is drawn.

   h holds two numbers: the texture's number (h & 0xFFFF, 1 to 65535) and, for a texture whose colours come from a
   colour table (a palette), the table's number (h >> 16). flags: RF_TEX_NEAREST (0x10000) blocky sampling, RF_TEX_CLAMP
   (0x20000) stop at the texture's edge, RF_MIPMAP_NEAREST (0x400000) or RF_MIPMAP_LINEAR (0x800000) mipmaps (smaller
   copies of the texture for things far away: the nearest copy, or a blend of the two nearest).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Gs_BuildTexRegisters(u32 h, u64 *texa, u64 *tex1, u64 *tex0, u64 *clamp, u64 *mip1, u64 *mip2, u32 flags) {
    FlTexture *t = &flTexture[(h & 0xFFFF) - 1];
    FlTexture *c;
    s32 tbp[6];
    s32 tbw[6];
    s32 w;
    s32 i;
    s16 bw;

    /* Give up when there is no texture, or it (or its colour table) has no place in the chip's memory. */
    if ((h & 0xFFFF) == 0) {
        return 0;
    }
    if (t->tbp == 0) {
        return 0;
    }
    if (t->vram_on_flag == 0) {
        return 0;
    }
    if (t->desc & 4) {
        if ((h & 0xFFFF0000) >> 16 == 0) {
            return 0;
        }
        c = &gPalRecs[((h & 0xFFFF0000) >> 16) - 1];
        if (c->tbp == 0) {
            return 0;
        }
        if (c->vram_on_flag == 0) {
            return 0;
        }
    }

    /* TEX1: no mipmaps (or only one copy): 0 blocky, 0x60 smooth (the chip's "blend when enlarging" 0x20 and "when
       shrinking" 0x40). With mipmaps the setting also packs the number of copies less one (from binary digit 2), how to
       pick a copy (0x80, 0x120, 0xC0 or 0x160), and the distance settings L (from digit 19) and K (from digit 32). */
    if (!(flags & 0xC00000) || t->tex_num == 1) {
        if ((flags & 0x10000) == 0x10000) {
            *tex1 = 0;
        } else {
            *tex1 = 0x60;
        }
    } else if ((flags & 0xC00000) == 0x400000) {
        /* Mipmaps, the nearest copy: the number of copies and the distance settings (gMipmapL, gMipmapK). */
        if ((flags & 0x10000) == 0x10000) {
            *tex1 =
                ((u64)(t->tex_num - 1) << 2 | 0x80) | (u64)gMipmapL << 19 | (u64)(u32)((gMipmapK << 4) & 0xFFF) << 32;
        } else {
            *tex1 =
                ((u64)(t->tex_num - 1) << 2 | 0x120) | (u64)gMipmapL << 19 | (u64)(u32)((gMipmapK << 4) & 0xFFF) << 32;
        }
    } else {
        /* Mipmaps, a blend of the two nearest copies. */
        if ((flags & 0x10000) == 0x10000) {
            *tex1 =
                ((u64)(t->tex_num - 1) << 2 | 0xC0) | (u64)gMipmapL << 19 | (u64)(u32)((gMipmapK << 4) & 0xFFF) << 32;
        } else {
            *tex1 =
                ((u64)(t->tex_num - 1) << 2 | 0x160) | (u64)gMipmapL << 19 | (u64)(u32)((gMipmapK << 4) & 0xFFF) << 32;
        }
    }

    /* The texture's width in 64-pixel blocks, at least 1. */
    bw = t->width / 64;
    if (bw == 0) {
        bw = 1;
    }
    /* A texture with a colour table: TEXA (how see-through, by the table's bit depth) and TEX0 with the table's place
       and kind. Bit depth 3 (dots stored with no see-through level of their own) gets TEXA's 0x80 in both slots: every
       dot solid. TEX0 packs, by binary digit: the place in the chip's memory (from 0), the width in 64-dot steps (14),
       the dot format (20), the width and height as powers of two (26, 30), "use the dots' own see-through level" (34),
       the colour table's place (37) and format (51), and "load the colour table" (0x40000000 << 32). */
    if (t->desc & 4) {
        c = &gPalRecs[((h & 0xFFFF0000) >> 16) - 1];
        if (c->bitdepth == 3) {
            *texa = 0x80 | (u64)0x80 << 32;
        } else {
            *texa = (u64)0x80 << 32;
        }
        *tex0 = (u64)t->tbp | (u64)bw << 14 | (u64)t->uformat << 20 | (u64)t->tw << 26 | (u64)t->th << 30 |
                (u64)4 << 32 | (u64)c->tbp << 37 | (u64)(u32)c->format << 51 | (u64)0x40000000 << 32;
    } else {
        /* A texture with its own colours: TEXA by its bit depth and TEX0. */
        if (t->bitdepth == 3) {
            *texa = 0x80 | (u64)0x80 << 32;
        } else {
            *texa = (u64)0x80 << 32;
        }
        *tex0 =
            (u64)t->tbp | (u64)bw << 14 | (u64)t->uformat << 20 | (u64)t->tw << 26 | (u64)t->th << 30 | (u64)4 << 32;
    }

    /* CLAMP: 0 repeats the texture; RF_TEX_CLAMP stops at its width and height (0xA: stop in both directions; the width
       from binary digit 14, the height from digit 34). */
    switch (flags & 0x60000) {
    case 0:
        *clamp = 0;
        break;
    case 0x20000:
    default:
        *clamp = ((u64)t->width << 14 | 0xA) | (u64)t->height << 34;
        break;
    }

    /* MIPTBP1 and MIPTBP2: the places and widths of up to six smaller copies, each half as wide as the one before;
       three copies to a setting, each a place (14 binary digits) then a width in 64-dot steps (6 digits). */
    *mip1 = 0;
    *mip2 = 0;
    if (t->tex_num > 1) {
#ifdef VERSION_F2_PAL
        for (i = 0; i < 6; i++) {
#else
        for (i = 5; i >= 0; i--) {
#endif
            tbp[i] = 0;
            tbw[i] = 0;
        }
        w = t->width >> 1;
        for (i = 0; i < t->tex_num - 1; i++) {
            tbp[i] = Tex_LevelVram(t, i + 1);
            tbw[i] = w / 64;
            if (tbw[i] == 0) {
                tbw[i] = 1;
            }
            w >>= 1;
        }
        *mip1 = (u64)tbp[0] | (u64)tbw[0] << 14 | (u64)tbp[1] << 20 | (u64)tbw[1] << 34 |
                (u64)tbp[2] << 40 | (u64)tbw[2] << 54;
        *mip2 = (u64)tbp[3] | (u64)tbw[3] << 14 | (u64)tbp[4] << 20 | (u64)tbw[4] << 34 |
                (u64)tbp[5] << 40 | (u64)tbw[5] << 54;
    }
    return 1;
}
