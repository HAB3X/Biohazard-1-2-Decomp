/* BOTH GAMES | engine > text > font.c */
/* Drawing text on the screen: every word the player reads in the menus, the messages that appear during play, and
   the developers' debug text.

   Words used below. A "font" is a file (DATA\ROM\FONT\*) holding the picture of every character, a "glyph". The game
   draws a character as a small picture ("sprite") made by the graphics chip (the GS); before each character it sends
   the glyph's picture to the chip's own memory (VRAM). A "draw list" is the list of orders for the chip that the
   game builds during a frame and sends at the end; each order is a "packet". A "palette" (CLUT) is the short list of
   colours a glyph's dots are painted with.

   load_font_and_start_text_list reads a font file and sets the main draw list up over it. draw_text_at_cursor then
   adds each character to that list. Timed lines of text (create_text_message_unless_suppressed) are kept in a queue
   of 32 that draw_queued_messages draws every frame through draw_tagged_text_runs; that function reads Shift JIS
   text (the Japanese text code) with two tags: <c n> picks colour n and <p n> centres the following lines. The debug
   text printer at the end of the file uses its own 8 by 8 picture sheet.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/render_state.h"
#include "capcom/ee_stdarg.h"
#include "system.h"
#include "sce.h"
#include "drawlist.h"
#include "options.h"
#include "game.h"
#include "gamedecl.h"
#include "engine_files_and_disc_decls.h"
#include "engine_not_sorted_yet_decls.h"
#include "engine_text_decls.h"
#include "capcom/font.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "engine_drawing_decls.h"
#include "font_decls.h"

void deactivate_queued_messages_by_text(u8 *t);

u32 *append_gs_image_upload_dma_packet(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h);

extern void (*gFrameCallbacks[8])(void);

/* Debug text lines */

void draw_queued_messages(void);
void draw_tagged_text_runs(s32 x, s32 y, s32 size, u8 *text, u8 color);
void clear_message_queue(void);
#define SJIS_LEAD(c) (((c) >= 0x80 && (c) <= 0x9F) || ((c) >= 0xE0 && (c) <= 0xFF))
void draw_text_at_cursor(char *s);
u8 *expand_glyph_pixels_for_frame(DrawList *dl, s32 glyph);
u32 *append_font_texture_glyph_packet(DrawList *dl, u32 *p, u8 *glyph, s32 half);
s32 ascii2sjis_sce(u32 c);
void draw_text_no_shadow(char *s);
s32 set_up_picture_font_list(s32 mode, u8 *font, s32 maxGlyphs, s32 tbp);

/* set_up_font_over_vram: set up font over graphics memory. Sets the font up over the VRAM block gOptionsFontTbp
   holds, 0 when there is none.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 set_up_font_over_vram(s32 a, s32 b) {
    if (gOptionsFontTbp[0] == 0) {
        D_003065BA[0] = 0;
        return 0;
    }
    return set_up_picture_font_list(a, (u8 *)b, 0x80, gOptionsFontTbp[0]);
}

/* Sets the width of the characters, their height and the step to the next line to size, on the list that text goes
   to now.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_font_square_size(s32 size) {
    gTextDrawList->size = size;
    gTextDrawList->height = size;
}

/* Sets the active font's text position.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_active_font_cursor_xy(s32 x, s32 y) {
    gTextDrawList->x = x;
    gTextDrawList->y = y;
}

/* Sets the active font's draw depth.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_active_font_draw_order(s32 z) {
    gTextDrawList->z = z;
}

/* Sets whether the active font draws without its black shadow (0 draws the shadow).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void set_active_font_no_shadow(s32 v) {
    gTextDrawList->noShadow = v;
}

/* Sets the flag that switches render state 0x6C on when the main list is sent.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_active_font_render_flag(s32 v) {
    gTextDrawList->unkA0 = v;
}

/* Sets the active font's palette (CLUT) index.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_active_font_palette_index(s32 clut) {
    gTextDrawList->clutIndex = clut;
}

/* Sets the active font's colour (packed RGBA).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_active_font_packed_rgba(u32 color) {
    gTextDrawList->color = color;
}

/* Writes, at p, an order for the graphics chip (GS) to copy a w x h picture from main memory (src) into its own video
   memory at (dx, dy) in the area at dbp. The font, map and COLLECTION picture code use it to send pictures and colour
   tables. Answers the place after the order. The picture's format (psm) sets how many half-bytes each pixel takes (8
   for full colour, down to 1 for 16 colours), and so the copy's size.
   Code note: every pixel format gets its own test, format 0 too (it repeats the default of 8), as in the same Capcom
   routine in Street Fighter III 3rd Strike (make_img_pkt, read for its shape only); without it the compiler moves the
   default to a different place.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
u32 *append_gs_image_upload_dma_packet(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h) {
    s32 nibbles;
    u32 qwc;
    u32 f;

    f = psm & 7;
    nibbles = 8;
    if (f == 0) {
        nibbles = 8;
    }
    if (f == 1) {
        nibbles = 6;
    }
    if (f == 2) {
        nibbles = 4;
    }
    if (f == 3) {
        nibbles = 2;
    }
    if (f == 4) {
        nibbles = 1;
    }
    f = nibbles * (w * h);
    qwc = f >> 5;
    if ((f & 0x1F) != 0) {
        qwc = qwc + 1;
    }
    p[0] = 0x10000007;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000007;
    ((u64 *)p)[2] = 5 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0;
    ((u64 *)p)[5] = 0x3F;
    ((u64 *)p)[6] = ((u64)(u32)dbp << 32) | ((u64)(u32)dbw << 48) | ((u64)(u32)psm << 56);
    ((u64 *)p)[7] = 0x50;   /* BITBLTBUF */
    ((u64 *)p)[8] = ((u64)(u32)dx << 32) | ((u64)(u32)dy << 48);
    ((u64 *)p)[9] = 0x51;   /* TRXPOS */
    ((u64 *)p)[10] = (u32)w | ((u64)(u32)h << 32);
    ((u64 *)p)[11] = 0x52;  /* TRXREG */
    ((u64 *)p)[12] = 0;
    ((u64 *)p)[13] = 0x53;  /* TRXDIR */
    ((u64 *)p)[14] = (s64)(s32)qwc | (0x8000 | ((u64)0x08000000 << 32));
    ((u64 *)p)[15] = 0;
    p[32] = qwc | 0x30000000;
    p[33] = src;
    p[34] = 0;
    p[35] = qwc | 0x51000000;
    return p + 36;
}

/* GS packet at the start of a list: sets the blend mode (register 0x42) and clamps texture coordinates to the glyph
   size (register 0x08).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 *append_font_blend_and_clamp_packet(u32 *p, s32 size) {
    s32 m = size - 1;

    p[0] = 0x10000003;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000003;
    ((u64 *)p)[2] = 2 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0x44;
    ((u64 *)p)[5] = 0x42;
    ((u64 *)p)[6] = ((s64)m << 14) | 0xA | ((s64)m << 34);
    ((u64 *)p)[7] = 8;
    return p + 16;
}

/* The same as append_font_blend_and_clamp_packet's packet, then the Z buffer register with writes masked.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
u32 *append_font_gs_state_packet(u32 *p, s32 size) {
    u32 zbp = flPs2State.zbp >> 5;
    u32 zpsm = flPs2State.zPsm;
    s64 m = size - 1;

    p[0] = 0x10000004;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000004;
    ((u64 *)p)[2] = 3 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0x44;
    ((u64 *)p)[5] = 0x42;
    ((u64 *)p)[6] = (m << 14) | 0xA | (m << 34);
    ((u64 *)p)[7] = 8;
    ((u64 *)p)[8] = (u64)zbp | ((u64)zpsm << 24) | ((u64)1 << 32);
    ((u64 *)p)[9] = 0x4E;
    return p + 20;
}

/* Adds the orders that send the font's palettes (its colours) to the graphics chip.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
u32 *append_font_palette_uploads(DrawList *dl, u32 *p) {
    u32 i = 0;

    for (; i < (u32)dl->cluts; i++) {
        p = append_gs_image_upload_dma_packet(p, (u32)((u8 *)dl->clut + (i << 6)), dl->cbp + i, 1, 0, 0, 0, 8, 2);
    }
    return p;
}

/* Sets up the main text list for font `mode` loaded at `font`: its two glyph buffers and palettes are placed after
   the file, and both packet buffers get their first packets.
   Games: Both games.
   Versions: Japanese. */
/* match: `font` itself walks the space after the file, so the cursor takes the parameter's register */
void set_up_main_list_for_font(s32 mode, u8 *font, s32 maxGlyphs, s32 tbp) {
    DrawList *dl = &gDrawList;
    s32 j;
    u32 *c;
    u8 *src;
    u32 i;
    s32 b;
    FontInfo *f;

    memset(dl, 0, sizeof(DrawList) - 8);
    memset(D_002C0FC0, 0, sizeof(D_002C0FC0));
    memset(D_0029CE40, 0, sizeof(D_0029CE40));
    gDrawList.mode = mode;
    gDrawList.bufferBytes = 0x24170;
    f = &D_00216A80[gDrawList.mode];
    gDrawList.encoding = f->encoding;
    gDrawList.glyphSize = f->glyphSize;
    gDrawList.packed = f->packed;
    gDrawList.unk14 = f->unk14;
    gDrawList.uploadBytes = f->uploadBytes;
    gDrawList.glyphs = f->glyphs;
    gDrawList.glyphBytes = f->glyphBytes;
    gDrawList.cluts = f->cluts;
    gDrawList.maxGlyphs = maxGlyphs;
    gDrawList.font = font;
    font = (u8 *)(((u32)font + f->fontSize + 0x3F) & ~0x3F);
    for (b = 0; b < 2; b++) {
        dl->glyphBuf[b] = font;
        font = (u8 *)(((u32)font + dl->uploadBytes * dl->maxGlyphs + 0x3F) & ~0x3F);
    }
    dl->clut = (u32 *)font;
    src = f->clutData;
    c = dl->clut;
    for (i = 0; i < (u32)dl->cluts; i++) {
        for (j = 0; j < 16; j++) {
            ((u8 *)c)[3] = src[0];
            ((u8 *)c)[0] = ((u8 *)c)[1] = ((u8 *)c)[2] = src[1];
            src += 2;
            c++;
        }
    }
    font += dl->cluts << 6;
    dl->tbp = tbp;
    dl->cbp = tbp + 2;
    for (b = 0; b < 2; b++) {
        dl->buf[b] = append_font_palette_uploads(dl, append_font_blend_and_clamp_packet((u32 *)(dl->head[b] =
                D_00239F78[b]), dl->glyphSize));
    }
    dl->cur = 0;
    dl->ptr = dl->buf[0];
    dl->memoryBytes = font - dl->font;
    dl->size = dl->glyphSize;
    dl->x = 0;
    dl->y = 0;
    dl->z = -2;
    dl->clutIndex = 0;
    dl->color = 0x80808080;
    dl->unk88 = 0;
    select_draw_list(0);
}

/* Sets the second draw list up for font mode over the font file at font, with no glyph buffers of its own, and
   returns the font file's address.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 set_up_picture_font_list(s32 mode, u8 *font, s32 maxGlyphs, s32 tbp) {
    s32 j;
    u32 *c;
    u8 *src;
    u32 i;
    s32 b;
    DrawList *dl = &gFontDrawList;
    FontInfo *f;

    memset(dl, 0, sizeof(DrawList) - 8);
    memset(D_002EE2C0, 0, sizeof(D_002EE2C0));
    memset(D_002E5140, 0, sizeof(D_002E5140));
    gFontDrawList.mode = mode;
    gFontDrawList.bufferBytes = 0x9180;
    f = &D_00216A80[gFontDrawList.mode];
    gFontDrawList.encoding = f->encoding;
    gFontDrawList.glyphSize = f->glyphSize;
    gFontDrawList.packed = f->packed;
    gFontDrawList.unk14 = f->unk14;
    gFontDrawList.uploadBytes = f->uploadBytes;
    gFontDrawList.glyphs = f->glyphs;
    gFontDrawList.glyphBytes = f->glyphBytes;
    gFontDrawList.cluts = f->cluts;
    gFontDrawList.maxGlyphs = maxGlyphs;
    gFontDrawList.font = font;
    font = (u8 *)(((u32)font + 0x2703F) & ~0x3F);
    gFontDrawList.clut = (u32 *)font;
    src = f->clutData;
    c = gFontDrawList.clut;
    for (i = 0; i < (u32)dl->cluts; i++) {
        for (j = 0; j < 16; j++) {
            ((u8 *)c)[3] = src[0];
            ((u8 *)c)[0] = ((u8 *)c)[1] = ((u8 *)c)[2] = src[1];
            src += 2;
            c++;
        }
    }
    font += dl->cluts << 6;
    dl->tbp = tbp;
    dl->cbp = tbp + 2;
    for (b = 0; b < 2; b++) {
        dl->buf[b] = append_font_palette_uploads(dl,
                append_font_gs_state_packet((u32 *)(dl->head[b] = D_00239F70[b]), dl->glyphSize));
    }
    dl->cur = 0;
    dl->ptr = dl->buf[0];
    dl->memoryBytes = font - dl->font;
    D_003065BA[0] = 1;
    dl->size = dl->glyphSize;
    dl->x = 0;
    dl->y = 0;
    dl->z = 10;
    dl->clutIndex = 0;
    dl->color = 0x80808080;
    gDrawList.unk88 = -1;
    return (s32)dl->font;
}

/* Gets the main text list ready to draw letters from font file `font` (font number mode, up to maxGlyphs letters,
   its pictures in video memory at tbp). Unlike set_up_main_list_for_font, it keeps the list's orders to the graphics
   chip in the memory just after the letter pictures, not in the fixed areas. load_eighth_font_into_own_block and the
   start-up's load_font_file run it when they load a font.
   Code note: written in the shape of the same Capcom routine in Street Fighter III 3rd Strike (KnjInit, read for its
   shape only): both loops share one counter, and each area's place is stored before its orders are built.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_up_main_list_in_own_memory(s32 mode, u8 *font, s32 maxGlyphs, s32 tbp) {
    s32 i;
    s32 j;
    u32 *c;
    u8 *src;
    FontInfo *f;
    u32 packetBytes;
    u32 *pp;
    DrawList *dl = &gDrawList;

    memset(dl, 0, sizeof(DrawList) - 8);
    gDrawList.mode = mode;
    gDrawList.bufferBytes = 0x48170;
    f = &D_00216A80[gDrawList.mode];
    gDrawList.encoding = f->encoding;
    gDrawList.glyphSize = f->glyphSize;
    gDrawList.packed = f->packed;
    gDrawList.unk14 = f->unk14;
    gDrawList.uploadBytes = f->uploadBytes;
    gDrawList.glyphs = f->glyphs;
    gDrawList.glyphBytes = f->glyphBytes;
    gDrawList.cluts = f->cluts;
    gDrawList.maxGlyphs = maxGlyphs;
    gDrawList.font = font;
    font = (u8 *)(((u32)font + f->fontSize + 0x3F) & ~0x3F);
    for (i = 0; i < 2; i++) {
        dl->glyphBuf[i] = font;
        font = (u8 *)(((u32)font + dl->uploadBytes * dl->maxGlyphs + 0x3F) & ~0x3F);
    }
    dl->clut = (u32 *)font;
    c = dl->clut;
    src = f->clutData;
    for (i = 0; i < (u32)dl->cluts; i++) {
        for (j = 0; j < 16; j++) {
            ((u8 *)c)[3] = *src++;
            ((u8 *)c)[0] = ((u8 *)c)[1] = ((u8 *)c)[2] = *src++;
            c++;
        }
    }
    font += dl->cluts * 64;
    packetBytes = (dl->cluts * 144 + 0x8F + dl->maxGlyphs * 288) & ~0x3F;
    dl->tbp = tbp;
    dl->cbp = tbp + 2;
    for (i = 0; i < 2; i++) {
        dl->head[i] = (u32)font;
        pp = (u32 *)font;
        font += packetBytes;
        pp = append_font_blend_and_clamp_packet(pp, dl->glyphSize);
        pp = append_font_palette_uploads(dl, pp);
        dl->buf[i] = pp;
    }
    dl->cur = 0;
    dl->ptr = dl->buf[0];
    dl->memoryBytes = font - dl->font;
    dl->size = dl->glyphSize;
    dl->x = 0;
    dl->y = 0;
    dl->z = -2;
    dl->clutIndex = 0;
    dl->color = 0x80808080;
    dl->unk88 = 0;
    select_draw_list(0);
}

#ifdef VERSION_F2

/* Loads the eighth font file into its own 2.5 MB block and sets the main draw list up over it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void load_eighth_font_into_own_block(void) {
    void *buf;

    if (D_0024AD48 == 0) {
        D_0024AD48 = flPS2GetSystemMemoryHandle(0x280000, 1);
        if (D_0024AD48 == 0) {
            return;
        }
    }
    buf = (void *)flPS2GetSystemBuffAdrs(D_0024AD48);
    if (buf == NULL) {
        free_image_buffer();
        return;
    }
    gfx_decode_image_dispatch(D_0021C4E0[7], buf, 1, 0);
    gOptionsFontLoaded[0] = 1;
    set_up_main_list_in_own_memory(7, buf, 0x600, gOptionsFontTbp[0]);
}
#endif

/* match: opt_propagation off masks the mode once, into its own register */
#pragma push
#pragma opt_propagation off
/* Loads font file `mode`, sets the main draw list up over it and starts the text. The screens call it when they open,
   to pick their font. The file is not read again when it is already the font in use. With the top bit of mode set
   (0x80000000) the caller asks to reuse the font in use only: when it is not the one in use, the function stops at
   once and sets nothing up, leaving the text off (fontReady 0).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_font_and_start_text_list(u32 mode) {
    s32 loaded;
    u8 *buf;

    gOptions.fontReady = 0;
    buf = gOptions.fontBuf;
    loaded = (mode & 0x80000000) != 0;
    mode &= 0x7FFFFFFF;
    if (gOptions.fontLoaded != 1 || mode != gDrawList.mode) {
        if (loaded) {
            return;
        }
        if (gfx_decode_image_dispatch(D_00216C20[mode], buf, 1, 0) > 0) {
            gOptions.fontLoaded = 1;
        }
    }
    set_up_main_list_for_font(mode, buf, 0x200, gOptions.fontTbp);
    gOptions.fontReady = 1;
    set_active_font_render_flag(0);
}
#pragma pop

/* Adds a function to the per-frame draw callbacks (at most 8) unless it is already there.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void register_unique_render_callback_up(void (*fn)(void)) {
    s32 i;

    for (i = 0; i < gFrameCallbackCount; i++) {
        if (gFrameCallbacks[i] == fn) {
            return;
        }
    }
    if (gFrameCallbackCount != 8) {
        gFrameCallbacks[gFrameCallbackCount] = fn;
        gFrameCallbackCount++;
    }
}

/* Removes a per-frame callback.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void unregister_render_callback(void (*fn)(void)) {
    s32 i;

    for (i = 0; i < gFrameCallbackCount; i++) {
        if (gFrameCallbacks[i] == fn) {
            gFrameCallbacks[i] = NULL;
            break;
        }
    }
    if (i >= gFrameCallbackCount) {
        return;
    }
    for (; i < gFrameCallbackCount - 1; i++) {
        gFrameCallbacks[i] = gFrameCallbacks[i + 1];
    }
    gFrameCallbacks[i] = NULL;
    gFrameCallbackCount--;
}

/* Tells whether a line of size at y can be added: no when a line of a smaller priority number overlaps it on the
   screen or all 32 lines are in use.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
static s32 admit_text_priority_span(s32 prio, s32 x, s32 y, s32 size) {
    TextLines *t = &gTextLines;
    TextLine *l;
    s32 i;
    s32 bottom = y + size;

    for (l = gTextLines.line, i = 0; i < 32; i++, l++) {
        if (l->used != 0 && l->prio < prio && l->y < bottom && y < l->y + l->size) {
            return 0;
        }
    }
    for (l = t->line, i = 0; i < 32; i++, l++) {
        if (l->used == 0) {
            return 1;
        }
    }
    return 0;
}

/* Returns 0 when a line with the same text is already shown at y, else 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 is_message_new(s32 x, s32 y, u8 *text) {
    TextLine *l = gTextLines.line;
    s32 i;

    for (i = 0; i < 32; i++, l++) {
        if (l->used != 0 && l->y == y && strcmp((char *)l->text, (char *)text) == 0) {
            return 0;
        }
    }
    return 1;
}

/* Puts up a line of text (fade 0: at once, else fading in) if nothing above prio is in its way; its alpha, or NULL.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
u8 *create_queued_text_record(s32 prio, s32 x, s32 y, s32 timer, s32 size, u8 *text, s32 fade) {
    TextLines *t = &gTextLines;
    TextLine *l;
    s32 i;

    if (admit_text_priority_span(prio, x, y, size) == 0) {
        return NULL;
    }
    if (is_message_new(x, y, text) == 0) {
        return NULL;
    }
    for (i = 0, l = t->line; i < 32; i++, l++) {
        if (l->used == 0) {
            break;
        }
    }
    if (i == 32) {
        return NULL;
    }
    l->used = 1;
    l->prio = prio;
    l->x = x & 0xFFFE;
    l->y = y & 0xFFFE;
    strcpy((char *)l->text, (char *)text);
    l->timer = timer;
    l->size = size;
    if (fade == 0) {
        l->color = 0x80;
    } else {
        l->color = 0;
    }
    l->fade = (s16)fade;
    return &l->color;
}

/* Shows a line of text with no fade, except that a line of priority below 6 is dropped while the game shows the text
   itself (an overlay is loaded and the game's own check says so).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void create_text_message_unless_suppressed(s32 prio, s32 x, s32 y, s32 timer, s32 size, u8 *text) {
    if (is_overlay_loaded(2, 0) && gOptions.inGame != 0 && prio < 6 && func_006AC490()) {
        return;
    }
    create_queued_text_record(prio, x, y, timer, size, text, 0);
}

/* Shows text at x, y for timer frames (prio 1, no fade) at alpha.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void create_priority1_text_message_alpha(s32 x, s32 y, s32 timer, s32 size, u8 *text, u8 alpha) {
    u8 *a = create_queued_text_record(1, x, y, timer, size, text, 0);

    if (a != NULL) {
        *a = alpha;
    }
}



/* Drops the text of every line in use that is timed and has a priority.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void clear_timed_messages(void) {
    TextLine *l = gTextLines.line;
    s32 i;

    for (i = 0; i < 32; i++, l++) {
        if (l->used != 0 && l->timer != 0 && l->prio != 0) {
            deactivate_queued_messages_by_text(l->text);
        }
    }
}

/* Takes away the lines showing text t.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void deactivate_queued_messages_by_text(u8 *t) {
    TextLine *l = gTextLines.line;
    s32 i = 0;

    do {
        if (l->used != 0 && strcmp((char *)l->text, (char *)t) == 0) {
            l->used = 0;
        }
        i++;
        l++;
    } while (i < 32);
}

/* Clears every line.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void clear_message_queue(void) {
    memset(&gTextLines, 0, sizeof(TextLines));
}

/* Clears the 32 queued text lines and registers the callback that draws them.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void start_message_queue(void) {
    memset(&gTextLines, 0, sizeof(TextLines));
    register_unique_render_callback_up(draw_queued_messages);
}

/* Does nothing.
   Games: File 1 only.
   Versions: Japanese. */
void func_001B2C70(void) {
}

/* Does nothing.
   Games: File 1 only.
   Versions: Japanese. */
void func_001B2C80(void) {
}

/* Selects font 6, then clears the queued text lines and registers their draw callback.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void select_font6_reset_text_workspace(void) {
    load_font_and_start_text_list(6);
    start_message_queue();
}

/* Clears the queue of text lines and takes their drawing off the frame's jobs.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void clear_text_queue_and_unregister(void) {
    clear_message_queue();
    unregister_render_callback(draw_queued_messages);
    if (gOptions.unk2A == 1) {
        return;
    }
}

/* Hides the lines of text covered by a line of higher priority (a smaller number), so two messages never sit on top
   of each other.
   Games: Both games.
   Versions: Japanese. */
/* match: b is set between y and end, and prio declared before them: the original's registers. */
void suppress_overlapping_text(void) {
    TextLines *t = &gTextLines;
    TextLine *a = gTextLines.line;
    TextLine *b;
    s32 i;
    s32 j;
    s32 prio;
    s32 y;
    s32 end;

    for (i = 0; i < 32; i++, a++) {
        if (a->used == 0) {
            continue;
        }
        y = a->y;
        b = t->line;
        end = y + a->size;
        prio = a->prio;
        for (j = 0; j < 32; j++, b++) {
            if (b->used != 0 && b->prio < prio && b->y < end && y < b->y + b->size) {
                a->used = 0;
                break;
            }
        }
    }
}

/* Each frame, when messages are switched on, draws every used line of the text queue at its position, size and
   colour.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void draw_queued_messages(void) {
    TextLine *l;
    s32 i;

    if (gOptions.fontReady != 0 && D_48C024[0] == 0) {
        suppress_overlapping_text();
        l = gTextLines.line;
        set_active_font_draw_order(-2);
        i = 0;
        do {
            if (l->used != 0) {
                draw_tagged_text_runs(l->x, l->y, l->size, l->text, l->color);
            }
            i++;
            l++;
        } while (i < 32);
    }
}

/* Once a frame: counts down each line's timer, fades lines in and out, and removes finished ones. It does nothing
   while the map is open, and clears the queue when the font is not loaded. For a line of priority 0, during play while
   program part 2 is loaded (is_overlay_loaded(2, 0)), it also closes the status menu (close_status_menu). Fade-in adds
   5 brightness a frame below 100 and 3 above, up to 128 (full); fade-out starts when a line has under 31 frames (about
   1 second at 30 a second) left and takes 4 a frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void advance_queued_text_lifetimes(void) {
    TextLine *l;
    s32 i;
    s32 busy;
    s32 a;

    if (gGame.mapOpen != 0) {
        return;
    }
    if (gOptions.inGame != 0) {
        gGame.unkBC = 1;
    }
    if (gOptions.fontLoaded == 0) {
        clear_message_queue();
        unregister_render_callback(draw_queued_messages);
        return;
    }
    busy = is_overlay_loaded(2, 0);
    l = gTextLines.line;
    for (i = 0; i < 32; i++, l++) {
        if (l->used == 0) {
            continue;
        }
        l->timer--;
        if (l->timer == 0) {
            l->used = 0;
            continue;
        }
        if (busy != 0 && gOptions.inGame != 0 && l->prio == 0) {
            close_status_menu();
            gGame.unkBC = 0;
        }
        switch (l->fade) {
        case 0:
            break;
        case 1:
            /* Fading in: quickly while dim, then slower, until full brightness (0x80). */
            if (l->color < 100) {
                l->color += 5;
            } else {
                l->color += 3;
            }
            if (l->color >= 0x80) {
                l->color = 0x80;
                l->fade = 2;
            }
            break;
        case 2:
            /* Shown: in its last 31 frames, fade out by 4 a frame. */
            if (l->timer < 0x1F && l->color != 0) {
                a = l->color - 4;
                if (a < 0) {
                    a = 0;
                }
                l->color = a;
            }
            break;
        }
    }
}

/* Reads the tag that starts with `c` ("<p >", "<c >") into tag; s is the text after `c`.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void read_tag(char *tag, u8 *s, u32 c) {
    u8 t;
    s32 i;

    tag[0] = c;
    for (i = 1; i < 4; i++) {
        if (((char *)s)[i - 1] == 0) {
            break;
        }
        t = s[(s32)(i - 1)];
        /* @bug: this tests c, the '<' that opened the tag, not the byte just read (t), so a Shift JIS lead byte inside
           the tag never ends it early; the tag is cut at 3 bytes whatever it holds. */
        if (SJIS_LEAD(c)) {
            break;
        }
        tag[i] = t;
    }
    tag[i] = 0;
}

/* Out: the width of a text's first line, counted in half-width letters (a Japanese character counts 2; tags count
   nothing).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 measure_first_line_half_width(u8 *s) {
    char tag[8];
    s32 n = 0;
    char *mid = &tag[2];
    u32 c;

    for (;;) {
        c = *(u8 *)s++;
        if (c == 0 || c == '\n') {
            break;
        }
        if (SJIS_LEAD(c)) {
            n++;
            if (*s++ == 0) {
                break;
            }
            n++;
            continue;
        }
        if (c == '<') {
            read_tag(tag, s, c);
            if (*mid != 0) {
                *mid = ' ';
            }
            if (strcmp((char *)tag, D_00231CB8) == 0) {
                s += 3;
                continue;
            }
            if (strcmp((char *)tag, D_00231CC0) == 0) {
                s += 3;
                continue;
            }
        }
        n++;
    }
    return n;
}

/* Draw a string at (x, y); \n starts a new line at x. The tags: "<p n>" centres the following lines when n is not 0
   and "<c n>" picks colour n.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void draw_tagged_text_runs(s32 x, s32 y, s32 size, u8 *text, u8 alpha) {
    char tag[8];
    char *tagArg = &tag[2]; /* the digit of "<p n>" or "<c n>" */
    u8 buf[512];
    s32 centre;
    s32 colorIndex;
    s32 half;
    u32 alphaBits;
    s32 done;
    s32 arg;
    u32 c;
    u8 *o;
    s32 cx;
    s32 shift;
    s32 width;
    u8 trail;
    s32 i;

    if (text == NULL) {
        return;
    }
    set_font_square_size(size);
    set_active_font_palette_index(0);
    colorIndex = 7;
    cx = x;
    buf[0] = 0;
    o = buf;
    centre = 0;
    set_font_square_size(size);
    set_active_font_palette_index(0);
    alphaBits = (alpha & 0xFF) << 24;
    set_active_font_packed_rgba(alphaBits | (D_0021699C[0] & 0xFFFFFF));
    set_active_font_cursor_xy(x, y);
    done = 0;
    half = size / 2;
    for (;;) {
        if (done == 0 && centre != 0) {
            width = measure_first_line_half_width(text);
            if (width == 0) {
                return;
            }
            cx = (640 - width * half) / 2;
            set_active_font_cursor_xy(cx, y);
            done = 1;
        }
        c = *text++;
        if (c == 0 || c == '\r') {
            break;
        }
        if (c == '\n') {
            cx = x;
            y += size;
            done = 0;
            goto flush;
        }
        if (SJIS_LEAD(c)) {
            *o++ = c;
            trail = *text++;
            if (trail == 0) {
                break;
            }
            *o++ = trail;
            shift = 0;
            goto advance;
        }
        if (c == '<') {
            tag[0] = c;
            for (i = 1; i < 4; i++) {
                if (((char *)text)[i - 1] == 0) {
                    break;
                }
                arg = text[(s32)(i - 1)];
                /* @bug: tests c, the '<', not the byte just read (as in read_tag), so a Shift JIS lead byte
                   inside the tag never ends it early. */
                if (SJIS_LEAD(c)) {
                    break;
                }
                tag[i] = arg;
            }
            tag[i] = 0;
            if (*tagArg != 0) {
                arg = *tagArg;
                *tagArg = ' ';
            }
            if (strcmp((char *)tag, D_00231CB8) == 0) {
                text += 3;
                centre = arg - '0';
                goto flush;
            }
            if (strcmp((char *)tag, D_00231CC0) == 0) {
                text += 3;
                colorIndex = arg - '0';
                goto flush;
            }
        }
        *o++ = c;
        shift = 1;
        goto advance;
    flush:
        *o = 0;
        if (strlen((char *)buf) != 0) {
            draw_text_at_cursor((char *)buf);
            buf[0] = 0;
            o = buf;
        }
        set_active_font_packed_rgba(alphaBits | (D_00216980[colorIndex] & 0xFFFFFF));
        set_active_font_cursor_xy(cx, y);
        continue;
    advance:
        cx += size >> shift;
    }
    *o = 0;
    if (strlen((char *)buf) != 0) {
        draw_text_at_cursor((char *)buf);
    }
}

/* Gives the font code of a half-width character for fonts that are not Shift JIS: shifts the code into the font's
   range, with 0xA5 special.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 remap_byte_to_extended_pair(s32 c) {
    c &= 0xFF;
    if (c < 0x60) {
        return c + 0x7FFF + 0x520;
    }
    if (c < 0x80) {
        return c + 0x7FFF + 0x521;
    }
    if (c == 0xA5) {
        return 0x85A3;
    }
    return c + 0x7FFF + 0x4FF;
}

/* Maps a one-byte character to a font code: Sony's ASCII-to-Shift-JIS table for encoding 0, else
   remap_byte_to_extended_pair.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 remap_single_byte_font_code(u32 c, s32 encoding) {
    if (encoding == 0) {
        return ascii2sjis_sce(c);
    }
    return remap_byte_to_extended_pair(c);
}

/* Out: the cell of a character in its row of the JIS character table (the second half of its code). With the row, it
   gives the glyph's number.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline s32 JisCell(u32 v) {
    return (v & 0xFF) - 0x21;
}

/* The character's glyph number in the font: row * 94 + cell of its JIS code.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
u32 map_char_pair_to_glyph_index(u32 c, s32 encoding) {
    u32 r;

    if (encoding == 0) {
        c = Font_SjisToJis(c);
        r = ((c >> 8) - 0x21) * 94 + JisCell(c);
    } else {
        c = sjis2jis_nec(c);
        r = (c & 0xFF) - 0x21 + (((c >> 8) & 0xFF) - 0x21) * 94;
    }
    return r;
}

/* The glyph's pixels, expanded into this frame's upload buffer when the font is packed
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u8 *expand_glyph_pixels_for_frame(DrawList *dl, s32 glyph) {
    u8 *src = dl->font + glyph * dl->glyphBytes;
    u8 *dst;
    s32 i;
    s32 n;
    u8 *start;
    u8 b;

    if (dl->packed == 0 && dl->unk14 == 1) {
        return src;
    }
    dst = dl->glyphBuf[dl->cur] + dl->uploadBytes * dl->count;
    if (dl->packed == 0) {
        memcpy(dst, src, dl->glyphBytes);
        return dst;
    }
    start = dst;
    n = (u32)(dl->glyphSize * ((dl->glyphSize + 3) & ~3)) >> 2;
    for (i = 0; i < n; i++) {
        b = *src++;
        *(u16 *)dst = ((b & 0xC0) >> 6) | (b & 0x30) | ((b & 0xC) << 6) | ((b & 3) << 12);
        dst += 2;
    }
    return start;
}

/* Expands glyph g's 2-bit pixels to 4-bit ones at dst, turned a quarter when the list's turned member is set;
   returns the end. It reads the font and glyph size of the main list, not of dl.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u8 *expand_glyph_2bit_to_4bit(DrawList *dl, u32 g, u8 *dst) {
    u8 pix[20][20];
    u8 rot[20][20];
    u8 *src;
    u8 *end;
    s32 i;
    s32 n;
    s32 x;
    u8 c;
    DrawList *m;

    /* @bug: the font, glyph size and upload size come from the main list (gDrawList), not from dl. Its one caller,
       expand_glyph_pictures, passes the picture list (gFontDrawList), which set_up_picture_font_list set up over its
       own font file, so the glyphs come out right only while both lists use the same font (the original's
       loading-message code starts the picture list with font 6). */
    m = &gDrawList;
    end = dst;
    src = gDrawList.font + g * gDrawList.glyphBytes;
    n = (u32)(gDrawList.glyphSize * ((gDrawList.glyphSize + 3) & ~3)) >> 2;
    if (dl->turned == 0) {
        for (i = 0; i < n; i++) {
            c = *src++;
            *(u16 *)dst = ((c & 0xC0) >> 6) | (c & 0x30) | ((c & 0xC) << 6) | ((c & 3) << 12);
            dst += 2;
        }
    } else {
        for (i = 0; i < 20; i++) {
            for (x = 0; x < 20; x += 4) {
                c = *src++;
                pix[i][x] = (c & 0xC0) >> 6;
                pix[i][x + 1] = (c & 0x30) >> 4;
                pix[i][x + 2] = (c & 0xC) >> 2;
                pix[i][x + 3] = c & 3;
            }
        }
        for (i = 0; i < 20; i++) {
            for (x = 19; x >= 0; x--) {
                rot[x][19 - i] = pix[i][x];
            }
        }
        for (i = 0; i < 20; i++) {
            for (x = 0; x < 20; x += 4) {
                *(u16 *)dst = rot[i][x] | (rot[i][x + 1] << 4) | (rot[i][x + 2] << 8) | (rot[i][x + 3] << 12);
                dst += 2;
            }
        }
    }
    return end + m->uploadBytes;
}

/* GS packet: upload the glyph and draw it as a sprite at the list's position
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
u32 *append_font_texture_glyph_packet(DrawList *dl, u32 *p, u8 *glyph, s32 half) {
    s32 ox;
    s32 oy;
    s32 x;
    s32 x0;
    s32 y0;
    s32 y;
    u32 h;
    f32 sx;
    u32 adv;
    u32 w;
    u32 tw;
    s64 xy0;
    s64 xy1;
    u32 u;
    u32 v;

    p = append_gs_image_upload_dma_packet(p, (u32)glyph, dl->tbp, 1, 20, 0, 0, dl->glyphSize, dl->glyphSize);
    ox = (0x1000 - flPs2State.width) / 2 * 16;
    oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
    adv = dl->size >> half;
    y = dl->y * 16;
    h = dl->height * 16;
    sx = flPs2State.width / 640.0f;
    x = 16.0f * (dl->x * sx);
    w = 16.0f * (adv * sx);
    if (flPs2State.field == 0) {
        y >>= 1;
        h >>= 1;
    }
    x0 = ox + x;
    y0 = oy + y;
    xy0 = (s64)x0 | ((s64)y0 << 16);
    xy1 = (s64)(s32)(x0 + w) | ((s64)(s32)(y0 + h) << 16);
    tw = dl->glyphSize * 16;
    u = (tw >> half) + 8;
    v = tw + 8;
    p[0] = 0x10000008;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000008;
    ((u64 *)p)[2] = 3 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0;
    ((u64 *)p)[5] = 0x3F; /* TEXFLUSH */
    ((u64 *)p)[6] = (u64)(u32)dl->tbp | 0x55404000 | ((u64)5 << 32) |
                    ((u64)(u32)(dl->cbp + dl->clutIndex) << 37) | ((u64)0x20000000 << 32);
    ((u64 *)p)[7] = 6; /* TEX0_1 */
    ((u64 *)p)[8] = 0x60;
    ((u64 *)p)[9] = 0x14; /* TEX1_1 */
    ((u64 *)p)[10] = 0x8001 | ((u64)0x64000000 << 32);
    ((u64 *)p)[11] = 0x535310;
    ((u64 *)p)[12] = 0x156; /* PRIM: sprite, textured, blended, UV */
    ((u64 *)p)[13] = dl->color;
    ((u64 *)p)[14] = 0x80008;
    ((u64 *)p)[15] = ((u64)(u32)dl->z << 32) | xy0;
    ((u64 *)p)[16] = (u64)u | ((u64)v << 16);
    ((u64 *)p)[17] = ((u64)(u32)dl->z << 32) | xy1;
    return p + 36;
}

/* Adds a string's characters to the main list, each with a black shadow unless the list's noShadow is set, the
   online mode is 3 or a disabled-feature query for 0x50 says so.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_text_at_cursor(char *s) {
    /* match: the declaration order decides which locals get which saved registers */
    s32 x0;
    u8 *glyph;
    u8 c2;
    u32 *p;
    s32 ch;
    s32 half;
    DrawList *dl = &gDrawList;
    u32 scol;
    u32 g;
    s32 sx;
    u32 c;
    s32 sy;
    s32 sz;

    if (gOptions.fontReady == 0 && gOptions.unk2A == 0) {
        return;
    }
    x0 = dl->x;
    p = dl->ptr;
    for (;;) {
        if (dl->count >= dl->maxGlyphs) {
            break;
        }
        c = *(u8 *)s++;
        if (c == 0) {
            break;
        }
        if (c == '\n') {
            dl->x = x0;
            dl->y += dl->size;
            continue;
        }
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            c2 = *s++;
            if (c2 == 0) {
                break;
            }
            half = 0;
            ch = (c << 8) | c2;
        } else {
            ch = remap_single_byte_font_code((u8)c, dl->encoding);
            half = 1;
        }
        g = map_char_pair_to_glyph_index(ch, dl->encoding);
        if (g < (u32)dl->glyphs) {
            glyph = expand_glyph_pixels_for_frame(dl, g);
            if (dl->noShadow == 0 && gOptions.online != 3 && disabled_feature_query_zero(0x50) == 0) {
                sx = dl->x;
                scol = dl->color;
                sy = dl->y;
                sz = dl->z;
                dl->color = scol & 0xFF000000;
                dl->x += 2;
                dl->y += 2;
                dl->z--;
                p = append_font_texture_glyph_packet(dl, p, glyph, half);
                dl->color = scol;
                dl->x = sx;
                dl->y = sy;
                dl->z = sz;
                if (++dl->count >= dl->maxGlyphs) {
                    break;
                }
            }
            p = append_font_texture_glyph_packet(dl, p, glyph, half);
            dl->count++;
        }
        dl->x += dl->size >> half;
    }
    dl->ptr = p;
}


/* Expands the glyph pictures of s, one after another, into the buffer at p, and returns its new end. Dashes and
   brackets are turned a quarter (the list's turned member).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u8 *expand_glyph_pictures(char *s, u8 *p) {
    DrawList *dl = &gFontDrawList;
    u32 c;
    u32 g;
    u8 c2;

    if (gOptionsFontLoaded[0] == 0) {
        return p;
    }
    for (;;) {
        dl->turned = 0;
        c = (u8)*s++;
        if (c == 0) {
            break;
        }
        if (c == '\n') {
            continue;
        }
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            c2 = *s++;
            if (c2 == 0) {
                break;
            }
            c = (c << 8) | c2;
            if (c == 0x815B || c == 0x815C || c == 0x8160 || c == 0x8175 || c == 0x8176) {
                dl->turned = 1;
            }
        } else {
            c = remap_single_byte_font_code((u8)c, dl->encoding);
        }
        g = map_char_pair_to_glyph_index(c, dl->encoding);
        if (g < dl->glyphs) {
            p = expand_glyph_2bit_to_4bit(dl, g, p);
        }
    }
    return p;
}

u32 *end_font_packet_segment(u32 *p, u32 n);

/* Draws s at the main list's pen without a shadow, as its own packet chain that is queued at once (the send-now
   mode), if the buffer has room. A newline goes back to the starting x; single-byte characters advance half a cell.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_text_immediately(char *s) {
    u32 *p;
    s32 x0;
    s32 half;
    DrawList *dl;
    u32 *head;
    u32 c;
    u32 g;
    u8 c2;

    dl = &gDrawList;
    if ((u32)gDrawList.bytesLeft < 0x170) {
        return;
    }
    p = dl->ptr;
    p = end_font_packet_segment(append_font_palette_uploads(dl, append_font_blend_and_clamp_packet(p, dl->glyphSize)),
            (u32)p);
    head = p;
    dl->bytesLeft -= 0x170;
    x0 = dl->x;
    for (;;) {
        if ((u32)dl->bytesLeft < 0x130) {
            return;
        }
        c = (u8)*s++;
        if (c == 0) {
            break;
        }
        if (c == '\n') {
            dl->x = x0;
            dl->y += dl->size;
            continue;
        }
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            c2 = *s++;
            if (c2 == 0) {
                break;
            }
            half = 0;
            c = (c << 8) | c2;
        } else {
            c = remap_single_byte_font_code((u8)c, dl->encoding);
            half = 1;
        }
        g = map_char_pair_to_glyph_index(c, dl->encoding);
        if (g < (u32)dl->glyphs) {
            p = append_font_texture_glyph_packet(dl, p, expand_glyph_pixels_for_frame(dl, g), half);
            dl->bytesLeft -= 0x120;
            dl->count++;
        }
        dl->x += dl->size >> half;
    }
    p = end_font_packet_segment(p, (u32)head);
    dl->bytesLeft -= 0x10;
    dl->ptr = p;
}

/* The glyph for a Unicode character: a 256-entry page table at the start of the font, then pages of 256 u16 glyph
   numbers (+1, 0 = none). Missing ones become '?' when the font has all of Unicode.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 lookup_font_codepoint(DrawList *dl, u32 c) {
    u8 *font = dl->font;
    u8 page = font[(c >> 8) & 0xFF];
    u16 g;

    if (page != 0) {
        g = ((u16 (*)[0x100])(font - 0x100))[page][c & 0xFF];
        if (g != 0) {
            return g - 1;
        }
    }
    if (dl->unicode == 0) {
        return 0;
    }
    /* @bug: a font that maps all of Unicode but has no '?' glyph makes this call itself for ever (its page table has no
       entry for '?', so every miss lands here again). No shipped font is known to lack it. */
    return lookup_font_codepoint(dl, '?');
}

/* Tells whether a glyph number is below the draw list's glyph count.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 is_glyph_in_range(DrawList *dl, u32 glyph) {
    return glyph < dl->glyphCount;
}

/* Returns the number of bytes in the character at s (0 at the end), plus 0x10 when it takes two cells: every two-
   byte Shift JIS character, a control character, or a UTF-8 character whose glyph is not below the glyph count.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/sf33rd/Source/PS2/mc/knjsub.c KnjCheckCode
s32 classify_font_char_span(u8 *s) {
    s32 n;
    DrawList *dl = &gDrawList;
    u32 c = *s;
    u32 u;

    if (c == 0) {
        return 0;
    }
    if (dl->encoding != 2) {
        if (((c >= 0x80) && (c <= 0xBF)) || ((c >= 0xE0) && (c < 0x100))) {
            return 0x12;
        }
        return 1;
    }
    if (c < 0x80) {
        n = 1;
    } else if ((c >= 0xC0) && (c < 0xE0)) {
        n = 2;
    } else if ((c >= 0xE0) && (c < 0xF0)) {
        n = 3;
    } else {
        return 1;
    }
    u = utf82unicode((const u8 **)&s);
    if (dl->unicode == 0) {
        if (u < 0x10) {
            n |= 0x10;
            return n;
        }
        if (u < 0x80) {
            return n;
        }
    }
    if (is_glyph_in_range(dl, lookup_font_codepoint(dl, u)) == 0) {
        n |= 0x10;
    }
    return n;
}

/* Always answers 1 (the lobby code tests it).
   Games: Both games.
   Versions: Japanese. */
s32 func_001B5ED0(void) {
    return 1;
}

/* Does nothing.
   Games: Both games.
   Versions: Japanese. */
void func_001B5EE0(void) {
}

/* Does nothing. The lobby's web pages call it (Browser_InitTextColors) with their text colours, which this font code
   ignores.
   Name: worked out from where it is called (the web pages pass it text colours), not from what it does.
   Games: Both games.
   Versions: Japanese. */
void Font_SetSlotColours(void) {
}

/* Does nothing. The lobby's web pages call it with 1 before they draw half-width letters (Page_DrawTextLine), and this
   font code ignores it.
   Name: worked out from where it is called (just before half-width letters), not from what it does.
   Games: Both games.
   Versions: Japanese. */
void Font_SetHalfType(void) {
}

/* Does nothing.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Font_DoNothing(void) {
}

/* Does nothing. The lobby's web pages call it after they draw a line of text (Page_DrawTextLine).
   Name: worked out from where it is called (at the end of each line of text), not from what it does.
   Games: Both games.
   Versions: Japanese. */
void Font_EndText(void) {
}

/* Does nothing.
   Games: Both games.
   Versions: Japanese. */
void func_001B5F30(void) {
}

/* Sets the width of the characters and their height separately, on the list that text goes to now.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_font_glyph_sizes(u32 size, u32 height) {
    gTextDrawList->size = size;
    gTextDrawList->height = height;
}

/* Same as set_active_font_cursor_xy; the lobby code calls this copy.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_active_font_cursor_xy_second_entry(s32 x, s32 y) {
    gTextDrawList->x = x;
    gTextDrawList->y = y;
}

/* Same as set_active_font_draw_order; the lobby code calls this copy.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_active_font_draw_order_second_entry(s32 z) {
    gTextDrawList->z = z;
}

/* Same as set_active_font_palette_index; the lobby code calls this copy.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void set_second_font_clut(s32 clut) {
    gTextDrawList->clutIndex = clut;
}

/* Same as set_active_font_packed_rgba; the lobby code calls this copy.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_second_font_color(u32 color) {
    gTextDrawList->color = color;
}

/* Draws s at the main list's pen without a shadow. When the list is in send-now mode it hands the text to
   draw_text_immediately; otherwise it adds each glyph to the list while there is room.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_text_no_shadow(char *s) {
    s32 x0;
    u32 *p;
    s32 half;
    DrawList *dl;
    u32 c;
    u32 g;
    u8 c2;

    dl = &gDrawList;
    if (gOptions.fontReady == 0 && gOptions.unk2A == 0) {
        return;
    }
    if (dl->sendNow != 0) {
        flSetRenderState(RS_ALPHA_TEST, 5);
        flSetRenderState(RS_ALPHA_REF, 0);
        if (dl->unkA0 != 0) {
            flSetRenderState(RS_ZWRITE, 1);
        } else {
            flSetRenderState(RS_ZWRITE, 0);
        }
        draw_text_immediately(s);
        return;
    }
    x0 = dl->x;
    p = dl->ptr;
    for (;;) {
        c = (u8)*s++;
        if (c == 0) {
            break;
        }
        if (c == '\n') {
            dl->x = x0;
            dl->y += dl->size;
            continue;
        }
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            c2 = *s++;
            if (c2 == 0) {
                break;
            }
            half = 0;
            c = (c << 8) | c2;
        } else {
            c = remap_single_byte_font_code((u8)c, dl->encoding);
            half = 1;
        }
        g = map_char_pair_to_glyph_index(c, dl->encoding);
        if (g < (u32)dl->glyphs) {
            if (dl->count >= dl->maxGlyphs) {
                break;
            }
            p = append_font_texture_glyph_packet(dl, p, expand_glyph_pixels_for_frame(dl, g), half);
            dl->count++;
        }
        dl->x += dl->size >> half;
    }
    dl->ptr = p;
}

/* Draws a text made from a format and values (as printf does) with draw_text_no_shadow.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void draw_formatted_default_font_text(const char *fmt, ...) {
    char buf[512];
    char *p;
    va_list ap;

    va_start(ap, fmt);
    p = buf;
    p += vsprintf(p, fmt, ap);
    *p = 0;
    draw_text_no_shadow(buf);
}

/* Puts the main list into send-now mode: starts again from its first buffer with all of its packet space free.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void begin_immediate_text_list(void) {
    gDrawList.sendNow = 1;
    gDrawList.ptr = (u32 *)gDrawList.head[0];
    gDrawList.bytesLeft = gDrawList.bufferBytes;
}

/* Ends the packet at p with an end tag, queues n for the VIF1 channel, and gives where the next one goes.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
u32 *end_font_packet_segment(u32 *p, u32 n) {
    p[0] = 0xF0000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    DmaQueue_AddChain(0, n & 0x0FFFFFFF, p, flPs2VIF1Control);
    return p + 4;
}

/* Draws s from glyph pictures already expanded one after another in buf: each glyph twice, first as a shadow (offset
   2,2, one layer back, colour reduced to its top bit). Lines run across, or down the screen when vertical (a newline
   then moves one column left). Gives the end of the glyphs used.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 draw_expanded_glyphs_with_shadow(char *s, s32 buf, s32 vertical) {
    u32 *p;
    s32 half;
    DrawList *dl = &gFontDrawList;
    u8 *glyph;
    s32 x0;
    s32 y0;
    s32 x;
    s32 y;
    s32 x1;
    s32 y1;
    s32 z;
    u32 color;
    u8 c2;
    u32 c;

    if (buf == 0) {
        return buf;
    }
    x0 = dl->x;
    y0 = dl->y;
    p = dl->ptr;
    for (;;) {
        c = *(u8 *)s++;
        if (c == 0) {
            break;
        }
        if (c == '\n') {
            if (vertical == 0) {
                dl->x = x0;
                dl->y += dl->size;
            } else {
                dl->x -= dl->size + 4;
                dl->y = y0;
            }
            continue;
        }
        x = dl->x;
        y = dl->y;
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            c2 = *s++;
            if (c2 == 0) {
                break;
            }
            if (((c << 8) | c2) == 0x8141) {
                dl->x += dl->size >> 1;
                dl->y -= dl->size >> 1;
            }
            /* match: set after the test, so the end of this branch is a block of its own (the original's
               separate `b`, with the next block's first instruction in its delay slot) */
            half = 0;
        } else {
            remap_single_byte_font_code((u8)c, dl->encoding);
            half = 1;
        }
        glyph = (u8 *)buf;
        color = dl->color;
        buf += dl->uploadBytes;
        x1 = dl->x;
        y1 = dl->y;
        z = dl->z;
        dl->color = color & 0x80000000;
        dl->x += 2;
        dl->y += 2;
        dl->z -= 1;
        p = append_font_texture_glyph_packet(dl, p, glyph, half);
        dl->color = color;
        dl->x = x1;
        dl->y = y1;
        dl->z = z;
        dl->count++;
        if (dl->count >= dl->maxGlyphs) {
            break;
        }
        p = append_font_texture_glyph_packet(dl, p, glyph, half);
        dl->count++;
        dl->x = x;
        dl->y = y;
        if (vertical == 0) {
            dl->x += dl->size >> half;
        } else {
            dl->y += dl->size;
        }
    }
    dl->ptr = p;
    return buf;
}

/* The debug text printer: cell size, cursor, the sprite's depth and colour, and the packet. */

u64 *append_atlas_glyph_sprite(u64 *p, s32 code, u32 color, s32 x, s32 y, s32 z, s32 w, s32 h);

/* Prints a string at the cursor, wrapping at 640 and stopping below 448.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_debug_text(const char *str) {
    const char *s;
    u64 *p;
    u32 left;
    u32 x;
    u32 y;
    DebugFont *f = &gDebugFont;
    s32 c;

    if (gOptionsFontTbp[0] == 0) {
        return;
    }
    p = f->packet;
    if (p == NULL) {
        return;
    }
    x = f->col * f->cw;
    y = f->row * f->ch;
    left = x;
    s = str;
    while ((c = *s++) != 0) {
        if (c == '\n') {
            x = left;
            if (!f->keepColumn) {
                x = 0;
            }
            y += f->ch;
        } else {
            if (x >= 640) {
                y += f->ch;
                x = 0;
                if (y >= 448) {
                    break;
                }
            }
            if (f->count < f->max && c >= 0x10 && c != ' ') {
                p = append_atlas_glyph_sprite(p, c, f->color, x, y, f->z, f->cw, f->ch);
                f->count++;
            }
            x += f->cw;
        }
    }
    f->col = x / f->cw;
    f->row = y / f->ch;
    f->packet = p;
}

/* A glyph sprite of the 8x8 font sheet (16 per row) at pixels (x, y), w by h: colour, then the two corners' UV and
   XYZ. Returns the next packet slot.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
u64 *append_atlas_glyph_sprite(u64 *p, s32 code, u32 color, s32 x, s32 y, s32 z, s32 w, s32 h) {
    s32 u = (code % 16) * 8;
    s32 v = (code / 16) * 8;
    s32 x0 = (x << 4) + 0x6C00;
    s32 y0 = (y << 4) + 0x7200;
    s32 x1 = ((x + w) << 4) + 0x6C00;
    s32 y1 = ((y + h) << 4) + 0x7200;

    p[1] = color | ((u64)0x3F800000 << 32);
    p[2] = (u << 4) | ((u64)(v << 4) << 16);
    p[3] = (s64)x0 | ((s64)y0 << 16) | ((s64)z << 32);
    p[4] = ((u + 8) << 4) | ((u64)((v + 8) << 4) << 16);
    p[5] = (s64)x1 | ((s64)y1 << 16) | ((s64)z << 32);
    return p + 6;
}
