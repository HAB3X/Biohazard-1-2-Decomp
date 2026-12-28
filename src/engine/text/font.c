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

/* Used by the US and PAL code below only. */
void draw_unicode_text(DrawList *dl, const u8 *s);
u8 *expand_unicode_glyph(DrawList *dl, s32 g);
extern s32 flHeight;
extern s32 flWidth;             /* the frame buffer's size */
u8 *get_next_glyph_buffer(DrawList *dl);

void deactivate_queued_messages_by_text(u8 *t);

u32 *append_gs_image_upload_dma_packet(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h);

extern void (*gFrameCallbacks[8])(void);

/* Debug text lines */

void draw_queued_messages(void);
void draw_tagged_text_runs(s32 x, s32 y, s32 size, u8 *text, u8 color);
void clear_message_queue(void);
#define SJIS_LEAD(c) (((c) >= 0x80 && (c) <= 0x9F) || ((c) >= 0xE0 && (c) <= 0xFF))
void draw_text_at_cursor(char *s);
#if defined(VERSION_F1_US_V2_00) || defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
static s32 is_glyph_in_range(DrawList *dl, u32 glyph);
#endif
u8 *expand_glyph_pixels_for_frame(DrawList *dl, s32 glyph);
u32 *append_font_texture_glyph_packet(DrawList *dl, u32 *p, u8 *glyph, s32 half);
s32 ascii2sjis_sce(u32 c);
void draw_text_no_shadow(char *s);
s32 set_up_picture_font_list(s32 mode, u8 *font, s32 maxGlyphs, s32 tbp);
#if defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
#define PACKET_BYTES 0x48170
#define FONT_GLYPHS 0x400   /* how many glyphs one of them holds */
#else
#define PACKET_BYTES 0x24170
#define FONT_GLYPHS 0x200
#endif
#ifdef VERSION_F1_US_V2_00
#define TEXT_LENGTH(s) measure_text_width((const u8 *)((u8 *)(s)))
#else
#define TEXT_LENGTH(s) strlen(s)
#endif

/* Gets the second draw list (gFontDrawList, used for text drawn from ready-made letter pictures) ready over the font
   file at b, as font number a, with its pictures in graphics memory (VRAM) at the place gOptionsFontTbp holds. With no
   place set it marks that list not ready (D_003065BA 0) and answers 0; else it answers the font file's place. The game
   program's LoadingText_Show calls it to set up the message subtitles' font.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 set_up_font_over_vram(s32 a, s32 b) {
#ifdef VERSION_F2_PAL
    gOptions.unk2A = 1;
    return b;
#else
#if defined(VERSION_F1_US_V2_00) || defined(VERSION_F1_PAL)
    if (gOptions.unk3 == 2) {
        gOptions.unk2A = 1;
        return b;
    }
#endif
    if (gOptionsFontTbp[0] == 0) {
        D_003065BA[0] = 0;
        return 0;
    }
    return set_up_picture_font_list(a, (u8 *)b, 0x80, gOptionsFontTbp[0]);
#endif
}

/* Sets the letter size (width, also used as the step to the next line) and the letter height to the same number size,
   in screen pixels, on the draw list text goes to now. The menus call it before they draw their text.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_font_square_size(s32 size) {
    gTextDrawList->size = size;
    gTextDrawList->height = size;
}

/* Sets where the next letter is drawn: x pixels from the left and y pixels down a 640-wide screen. The menus call it
   before each line of text.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_active_font_cursor_xy(s32 x, s32 y) {
    gTextDrawList->x = x;
    gTextDrawList->y = y;
}

/* Sets the depth the next letters are drawn at (z): a larger number is drawn in front (each letter's shadow uses one
   less, so it sits behind its letter). The menus call it so their text sits in front of their pictures.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_active_font_draw_order(s32 z) {
    gTextDrawList->z = z;
}

/* Sets whether the next letters are drawn without their black shadow (1 no shadow, 0 with it). The records screen and
   the title's scenario wheel call it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void set_active_font_no_shadow(s32 v) {
    gTextDrawList->noShadow = v;
}

/* Sets whether the text list writes its depth when it is drawn (unkA0, 1 yes): with it on, the drawing settings get
   render state 0x6C (RS_ZWRITE) on, so things drawn later behind the text stay hidden. Screens that set up their font
   call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_active_font_render_flag(s32 v) {
    gTextDrawList->unkA0 = v;
}

/* Picks which of the font's colour lists (palettes, CLUTs: each one the 16 colours a letter's dots are painted with)
   the next letters use, by its number. The menus call it before their text.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_active_font_palette_index(s32 clut) {
    gTextDrawList->clutIndex = clut;
}

/* Sets the colour of the next letters. color holds red, green, blue and see-through amount (alpha) as one byte each
   (0x80808080 is the normal full colour). The menus call it before their text.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_active_font_packed_rgba(u32 color) {
    gTextDrawList->color = color;
}

#ifdef VERSION_F2_PAL
/* Writes an order to copy a w by h picture into the graphics chip's memory, as the copy below does for the other
   releases.
   Games: File 2 only.
   Versions: The PAL release only. */
u32 *append_gs_image_upload_dma_packet(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h) {
    u64 *q;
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
    *p++ = 0x10000007;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0x51000007;
    q = (u64 *)p;
    *q++ = 5 | ((u64)0x10000000 << 32);
    *q++ = 0xE;
    *q++ = 0;
    *q++ = 0x3F;
    *q++ = ((u64)(u32)dbp << 32) | ((u64)(u32)dbw << 48) | ((u64)(u32)psm << 56);
    *q++ = 0x50;   /* BITBLTBUF */
    *q++ = ((u64)(u32)dx << 32) | ((u64)(u32)dy << 48);
    *q++ = 0x51;   /* TRXPOS */
    *q++ = (u32)w | ((u64)(u32)h << 32);
    *q++ = 0x52;  /* TRXREG */
    *q++ = 0;
    *q++ = 0x53;  /* TRXDIR */
    *q++ = (s64)(s32)qwc | (0x8000 | ((u64)0x08000000 << 32));
    *q++ = 0;
    p = (u32 *)q;
    *p++ = qwc | 0x30000000;
    *p++ = src;
    *p++ = 0;
    *p++ = qwc | 0x51000000;
    return p;
}
#else

/* Writes, at p, an order for the graphics chip (GS) to copy a w by h picture from main memory (src) into its own video
   memory at (dx, dy) in the picture area that starts at dbp (dbw wide, in units of 64 pixels). The font, map and
   COLLECTION picture code use it to send pictures and colour lists each frame they draw them. Answers the place after
   the order. The picture's format (psm) sets how many half-bytes each pixel takes (8 for full colour, down to 1 for 16
   colours), and so the copy's size.
   Name: worked out from what it does (first given by a fan's label list).

   Code note: every pixel format gets its own test, format 0 too, as in the same Capcom routine in Street Fighter III
   3rd Strike (make_img_pkt, read for its shape only).
   Games: Both games.
   Versions: Japanese; not in File 2's PAL release. */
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
#endif
#ifdef VERSION_F2_PAL
/* Writes the first order of a text list, as the copy below does for the other releases.
   Games: File 2 only.
   Versions: The PAL release only. */
u32 *append_font_blend_and_clamp_packet(u32 *p, s32 size) {
    u64 *q;
    s32 m = size - 1;

    *p++ = 0x10000003;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0x51000003;
    q = (u64 *)p;
    *q++ = 2 | ((u64)0x10000000 << 32);
    *q++ = 0xE;
    *q++ = 0x44;
    *q++ = 0x42;
    *q++ = ((s64)m << 14) | 0xA | ((s64)m << 34);
    *q++ = 8;
    return (u32 *)q;
}
#else

/* Writes the first order of a text list for the graphics chip: how see-through letters mix with what is behind them
   (the chip's setting 0x42, its blend) and a limit that keeps each letter's picture to one letter's size, so the
   letters next to it in memory do not show (setting 0x08). The text lists call it when they are set up.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 2's PAL release. */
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
#endif

/* Writes the same first order as append_font_blend_and_clamp_packet, then one more setting: the depth buffer (the
   graphics chip's record of how near each dot is) stays as it is, so the letters do not hide what is drawn later.
   set_up_picture_font_list uses it for the second text list.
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

/* Adds the orders that send the font's colour lists (palettes, 16 colours each) to the graphics chip. The text lists
   call it when they start each frame's orders.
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

/* Sets up the main text list for font `mode` loaded at `font`: two areas for the letter pictures sent each frame and
   the colour lists are placed after the file, and both areas of orders to the graphics chip (one filled while the other
   is drawn) get their first orders. load_font_and_start_text_list runs it when a screen picks its font.
   Name: worked out from what it does.
   Code note: `font` itself walks the space after the file, as in the original.
   Games: Both games.
   Versions: Japanese. */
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
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    gDrawList.sendNow = 0;
#endif
    gDrawList.bufferBytes = PACKET_BYTES;
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    gDrawList.noShadow = 0;
    gDrawList.unkA0 = 0;
#endif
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
#if defined(VERSION_F1_US_V2_00) || defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
    gDrawList.glyphCount = f->glyphCount;
    gDrawList.unk90 = f->pages;
    gDrawList.unicode = f->unicode;
#endif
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
#ifdef VERSION_F2_PAL
    dl->start = dl->ptr = dl->buf[0];
#else
    dl->ptr = dl->buf[0];
#endif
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

/* Sets the second draw list up for font mode over the font file at font, with no letter-picture areas of its own (its
   pictures are already made), and returns the font file's place. It also marks that list ready (D_003065BA 1) and sets
   the main list's unk88 to -1. set_up_font_over_vram runs it for the message subtitles.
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
#if defined(VERSION_F1_US_V2_00) || defined(VERSION_F1_PAL)
    gFontDrawList.glyphCount = f->glyphCount;
    gFontDrawList.unk90 = f->pages;
    gFontDrawList.unicode = f->unicode;
#endif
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

/* Gets the main text list ready to draw letters from font file `font` (font number mode, up to maxGlyphs letters, its
   pictures in video memory at tbp). Unlike set_up_main_list_for_font, it keeps the list's orders to the graphics chip
   in the memory just after the letter pictures, not in the fixed areas. load_eighth_font_into_own_block and the
   start-up's load_font_file run it when they load a font; the text on those screens then uses it.
   Name: worked out from what it does.

   Code note: written in the shape of the same Capcom routine in Street Fighter III 3rd Strike (KnjInit, read for its
   shape only).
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
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    gDrawList.sendNow = 0;
#endif
    gDrawList.bufferBytes = 0x48170;
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    gDrawList.noShadow = 0;
    gDrawList.unkA0 = 0;
#endif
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
#ifdef VERSION_F2_PAL
    gDrawList.glyphCount = f->glyphCount;
    gDrawList.unk90 = f->pages;
    gDrawList.unicode = f->unicode;
#endif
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
#ifdef VERSION_F2_PAL
    dl->start = dl->ptr = dl->buf[0];
#else
    dl->ptr = dl->buf[0];
#endif
    dl->memoryBytes = font - dl->font;
    dl->size = dl->glyphSize;
    dl->x = 0;
    dl->y = 0;
    dl->z = -2;
    dl->clutIndex = 0;
    dl->color = 0x80808080;
    dl->unk88 = 0;
    select_draw_list(0);
#ifdef VERSION_F2_PAL
    set_active_font_no_shadow(1);
#endif
}

#ifdef VERSION_F2
#ifdef VERSION_F2_PAL
/* Loads the network screens' font into its own block, as the copy below does; the PAL disc reads the first file of the
   font list, not the eighth.
   Games: File 2 only.
   Versions: The PAL release only. */
void load_eighth_font_into_own_block(void) {
    u8 *buf;

    gOptions.fontReady = 0;
    buf = gOptions.fontBuf;
    if (gOptions.fontLoaded != 1 || gDrawList.mode != 0) {
        if (gfx_decode_image_dispatch(D_00216C20[0], buf, 1, 0) > 0) {
            gOptions.fontLoaded = 1;
        }
    }
    set_up_main_list_for_font(0, buf, FONT_GLYPHS, gOptions.fontTbp);
    gOptions.fontReady = 1;
    set_active_font_render_flag(0);
}
#else

/* Loads font file 7 (the eighth of the font list, D_0021C4E0) into its own 2.5 MB block and sets the main draw list up
   over it, for up to 1,536 (0x600) letters. File 2's network screens (FrontEnd_LoadAssets, Screen_GfxReset and the
   lobby) run it when they start; their text uses that font.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese; not in the PAL release. */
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
#endif

/* match: opt_propagation off keeps the original's single masking of the mode. */
#pragma push
#pragma opt_propagation off
/* Loads font file `mode`, sets the main draw list up over it and starts the text. The screens call it when they open,
   to pick their font. The file is not read again when it is already the font in use. With the highest bit of mode set
   (0x80000000) the caller asks to reuse the font in use only: when it is not the one in use, the function stops at once
   and sets nothing up, leaving the text off (fontReady 0).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_font_and_start_text_list(u32 mode) {
    s32 loaded;
    u8 *buf;

#if defined(VERSION_F1_US_V2_00) || defined(VERSION_F1_PAL)
    mode = (gOptions.unk3 == 2) ? 8 : mode;
#endif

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
    set_up_main_list_for_font(mode, buf, FONT_GLYPHS, gOptions.fontTbp);
    gOptions.fontReady = 1;
    set_active_font_render_flag(0);
}
#pragma pop

/* Adds a function to the jobs run each frame while drawing (at most 8; a "callback" is a function given to other code
   to run later) unless it is already there. The screens call it to have their text or pictures drawn every frame.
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

/* Takes a function off the jobs run each frame while drawing (see register_unique_render_callback_up). The screens call
   it when they close.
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

/* Says whether a line of size pixels at y can be put up: no (0) when a line with a smaller priority number (a smaller
   number wins; the spoken lines use 1) overlaps it on the screen or all 32 lines are in use, else yes (1).
   create_queued_text_record asks it first.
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

/* Says whether a line is new: 0 when a line with the same text is already shown at y, else 1. create_queued_text_record
   asks it so the same line is not put up twice.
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

/* Puts up a line of text for timer frames (30 a second), at once (fade 0) or fading in. It answers the place of the
   line's brightness byte so the caller can change it, or nothing (NULL) when the line is not put up: a line with a
   smaller priority number is in its way, the same text is already shown at y, or all 32 lines are in use. The two
   create_ functions below call it.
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

/* Shows a line of text with no fade, for timer frames (30 a second). During play (GAME.BIN loaded, a game running) a
   line with priority below 6 is dropped while a menu page is open (func_006AC490), so it does not show over the menu.
   The COLLECTION and the menus call it for their captions.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void create_text_message_unless_suppressed(s32 prio, s32 x, s32 y, s32 timer, s32 size, u8 *text) {
    if (is_overlay_loaded(2, 0) && gOptions.inGame != 0 && prio < 6 && func_006AC490()) {
        return;
    }
    create_queued_text_record(prio, x, y, timer, size, text, 0);
}

/* Shows text at x, y for timer frames (30 a second), priority 1, no fade, at brightness alpha (128, 0x80, is full).
   Speech_Update calls it for the lines the characters say.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void create_priority1_text_message_alpha(s32 x, s32 y, s32 timer, s32 size, u8 *text, u8 alpha) {
    u8 *a = create_queued_text_record(1, x, y, timer, size, text, 0);

    if (a != NULL) {
        *a = alpha;
    }
}



/* Takes away every line that is timed and has a priority, and with it every other line showing the same text (through
   deactivate_queued_messages_by_text). The game program's Menu_Open calls it.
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

/* Takes away the lines showing text t. Speech_Update, the item notices and the speech history call it when a line is
   finished or replaced.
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

/* Clears every line of text from the screen's list of 32. The COLLECTION, the movie subtitles and the game phases call
   it when the screen changes.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void clear_message_queue(void) {
    memset(&gTextLines, 0, sizeof(TextLines));
}

/* Clears the 32 lines of text and adds draw_queued_messages to the jobs run each frame while drawing, so new lines
   show. The COLLECTION, the movie subtitles and the message screens call it when they start.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void start_message_queue(void) {
    memset(&gTextLines, 0, sizeof(TextLines));
    register_unique_render_callback_up(draw_queued_messages);
}

/* Does nothing (left empty in the release). The script command script_op_file1_return_only calls it.
   Games: File 1 only.
   Versions: Japanese. */
void func_001B2C70(void) {
}

/* Does nothing (left empty in the release). The script command script_op_call_1b3c40 calls it.
   Games: File 1 only.
   Versions: Japanese. */
void func_001B2C80(void) {
}

/* Loads font 6 (load_font_and_start_text_list), then clears the lines of text and starts their drawing. The game phases
   (a room change, a message, waiting for players) and the boot screens call it before they show text.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void select_font6_reset_text_workspace(void) {
#ifdef VERSION_F1_PAL
    if (gOptions.fontReady == 1) {
        return;
    }
#endif
    load_font_and_start_text_list(6);
    start_message_queue();
}

/* Clears the lines of text and takes their drawing off the jobs run each frame. A room being left, a scene ending and
   the scene's memory being freed call it. The test of gOptions.unk2A at the end changes nothing: both ways the function
   ends there.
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
   of each other. draw_queued_messages runs it each frame before it draws.
   Name: worked out from what it does.
   Code note: the order of the locals follows the original.
   Games: Both games.
   Versions: Japanese. */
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

/* Each frame, while the font is ready and messages are not switched off (D_48C024 0), first hides lines covered by a
   line of higher priority (suppress_overlapping_text), then draws every used line of the text list at its place, size
   and colour. start_message_queue adds it to the jobs run each frame while drawing; you see the lines on screen.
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

/* Once a frame (30 a second): counts down each line's timer, fades lines in and out, and removes finished ones. It does
   nothing while the map is open, and clears the list when the font is not loaded. For a line of priority 0, during play
   while GAME.BIN is loaded (is_overlay_loaded(2, 0)), it also closes the status menu (close_status_menu) and clears
   gGame.unkBC (a game-state byte it sets to 1 each frame of play; its use is not known yet). Brightness runs from 0 to
   128 (full): fade-in adds 5 a frame below 100 and 3 above, so it takes about a second; fade-out starts when a line has
   under 31 frames (about 1 second) left and takes away 4 a frame. GameTask_RunPhase runs it each frame of play, the
   movie subtitles each frame of a movie.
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

/* Reads a tag (a short command written inside the text, such as "<c 3>" for colour 3) that starts with `c` into tag; s
   is the text after `c`. measure_first_line_half_width uses it.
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

/* Gives the width of a text's first line, counted in half-width letters (a Japanese character counts 2; tags count
   nothing). draw_tagged_text_runs uses it to centre lines.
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
#if defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
/* Draws one queued line of text at (x, y) and follows its colour and centring tags, as the copy below does for the
   other releases.
   Games: Both games.
   Versions: File 1's PAL release only; File 2's PAL release only. */
void draw_tagged_text_runs(s32 x, s32 y, s32 size, u8 *text, u8 alpha) {
    u32 c;
    s32 arg;
    u8 buf[512];
    char tag[8];
    s32 done;
    u8 *o;
    s32 shift;
    s32 centre;
    s32 colorIndex;
#ifdef VERSION_F1_PAL
    char *tagArg = &tag[2];
#else
    char *tagArg;
#endif
    s32 half;
    s32 i;
    s32 span;
    u32 alphaBits;
    s32 width;
    s32 cx;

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
        span = classify_font_char_span(text);
        shift = !(span & 0x10);
        switch (span & 3) {
        case 1:
            c = *text++;
            if (c == 0 || c == '\r') {
                goto finish;
            }
            if (c == '\n') {
                cx = x;
                y += size;
                done = 0;
                goto flush;
            }
            if (c < 0x80 && c == '<') {
                tag[0] = c;
                for (i = 1; i < 4; i++) {
                    if (((char *)text)[i - 1] == 0) {
                        break;
                    }
                    arg = text[(s32)(i - 1)];
                    tag[i] = arg;
                }
                tag[i] = 0;
#ifdef VERSION_F2_PAL
                tagArg = &tag[2];
#endif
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
            goto advance;
        case 3:
            *o++ = *text++;
            /* fall through */
        case 2:
            o[0] = text[0];
            o[1] = text[1];
            text += 2;
            o += 2;
            goto advance;
        default:
            goto finish;
        }
    flush:
        *o = 0;
        if (measure_text_width((const u8 *)(buf)) != 0) {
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
finish:
    *o = 0;
    if (measure_text_width((const u8 *)(buf)) != 0) {
        draw_text_at_cursor((char *)buf);
    }
}
#else

/* Draws one queued line of text at (x, y), in letters size pixels high; a new-line mark starts a new line at x. It
   starts in colour 7 of the colour list (D_0021699C is that entry). The tags: "<p n>" centres the following lines when
   n is not 0 and "<c n>" picks colour n. draw_queued_messages calls it for each line on screen.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release; not in File 2's PAL release. */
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
        if (TEXT_LENGTH((char *)buf) != 0) {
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
    if (TEXT_LENGTH((char *)buf) != 0) {
        draw_text_at_cursor((char *)buf);
    }
}
#endif

/* Gives the font's number for a one-byte letter (plain letters, digits and signs) in fonts that are not Shift JIS (the
   Japanese text code). It moves the letter into the part of the font where those letters sit: codes below 0x60 one way,
   0x60 to 0x7F one place further, the rest another. 0xA5 (a dot in the middle of the line) has its own entry, 0x85A3.
   remap_single_byte_font_code uses it.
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

/* Gives the font's number for a one-byte letter: for Shift JIS fonts (encoding 0) Sony's ASCII-to-Shift-JIS table, else
   remap_byte_to_extended_pair. Each text drawing function asks it for every one-byte letter.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 remap_single_byte_font_code(u32 c, s32 encoding) {
    if (encoding == 0) {
        return ascii2sjis_sce(c);
    }
    return remap_byte_to_extended_pair(c);
}

/* Gives the place of a character in its row of the JIS character table (JIS: Japan's standard table of characters, 94
   rows of 94): the second byte of its code, less 0x21. With the row, it gives the letter picture's number.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline s32 JisCell(u32 v) {
    return (v & 0xFF) - 0x21;
}

/* Gives a character's letter-picture number in the font: row x 94 + place of its JIS code. Encoding 0 turns the Shift
   JIS code into JIS with Sony's converter, the other encodings with NEC's. The text drawing functions call it for every
   character.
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

/* Gives the dots of letter picture glyph, ready to send to the graphics chip. When the font is packed (its dots stored
   at 2 bits each, 4 shades) it unpacks them into this frame's sending area first; otherwise it gives the font's own
   dots, or a plain copy of them. The text drawing functions call it for every letter.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u8 *expand_glyph_pixels_for_frame(DrawList *dl, s32 glyph) {
#if defined(VERSION_F1_US_V2_00) || defined(VERSION_F1_PAL)
    u8 *src;
#else
    u8 *src = dl->font + glyph * dl->glyphBytes;
#endif
    u8 *dst;
    s32 i;
    s32 n;
    u8 *start;
    u8 b;

#if defined(VERSION_F1_US_V2_00) || defined(VERSION_F1_PAL)
    if (dl->encoding == 2) {
        return expand_unicode_glyph(dl, glyph);
    }
    src = dl->font + glyph * dl->glyphBytes;
#endif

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

/* Unpacks letter picture g from 2 bits a dot (4 shades) to 4 bits a dot (the 16-colour format the graphics chip draws)
   at dst, turned a quarter when the list's turned mark is set (for letters written down the screen); returns the end.
   It reads the font and letter size of the main list, not of dl. expand_glyph_pictures uses it for the message
   subtitles.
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
#ifdef VERSION_F2_PAL
/* Writes the orders for one letter, as the copy below does for the other releases.
   Games: File 2 only.
   Versions: The PAL release only. */
u32 *append_font_texture_glyph_packet(DrawList *dl, u32 *p, u8 *glyph, s32 half) {
    u64 *q;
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
    ox = (0x1000 - flWidth) / 2 * 16;
    oy = (0x1000 - flHeight) / 2 * 16;
    adv = dl->size >> half;
    y = dl->y * 16;
    h = dl->height * 16;
    sx = flWidth / 640.0f;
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
    *p++ = 0x10000008;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0x51000008;
    q = (u64 *)p;
    *q++ = 3 | ((u64)0x10000000 << 32);
    *q++ = 0xE;
    *q++ = 0;
    *q++ = 0x3F; /* TEXFLUSH */
    *q++ = (u64)(u32)dl->tbp | 0x55404000 | ((u64)5 << 32) |
                    ((u64)(u32)(dl->cbp + dl->clutIndex) << 37) | ((u64)0x20000000 << 32);
    *q++ = 6; /* TEX0_1 */
    *q++ = 0x60;
    *q++ = 0x14; /* TEX1_1 */
    *q++ = 0x8001 | ((u64)0x64000000 << 32);
    *q++ = 0x535310;
    *q++ = 0x156; /* PRIM: sprite, textured, blended, UV */
    *q++ = dl->color;
    *q++ = 0x80008;
    *q++ = ((u64)(u32)dl->z << 32) | xy0;
    *q++ = (u64)u | ((u64)v << 16);
    *q++ = ((u64)(u32)dl->z << 32) | xy1;
    return (u32 *)q;
}
#else

/* Writes the orders for one letter: send its picture to the graphics chip and draw it as a flat picture (a sprite) at
   the list's place, half width when half is set. The text drawing functions call it for every letter.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 2's PAL release. */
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
#endif
#ifdef VERSION_F2_PAL
/* Adds a text's letters to the main list at the list's place, as the copy below does for the other releases.
   Games: File 2 only.
   Versions: The PAL release only. */
void draw_text_at_cursor(char *s) {
    DrawList *dl = &gDrawList;

    if ((gOptions.fontReady == 0 && gOptions.unk2A == 0) || gOptions.fontTbp == 0) {
        return;
    }
    if (dl->encoding == 2) {
        draw_unicode_text(dl, (const u8 *)s);
    }
}
#else

/* Adds a text's letters to the main list at the list's place, each with a black shadow unless the list's noShadow is
   set, the session mode is 3 (no code we know sets it) or debug switch 80 (0x50) is on (it is always off). It draws
   nothing while the font is not ready. The menus call it for every line they draw; you see the text on the next
   picture.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 2's PAL release. */
void draw_text_at_cursor(char *s) {
#ifdef VERSION_F2_US
    s32 x;
#endif
    /* Code note: the order of the locals follows the original. */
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
#if defined(VERSION_F1_US_V2_00) || defined(VERSION_F1_PAL)
    if (dl->encoding == 2) {
        draw_unicode_text(dl, (const u8 *)s);
        return;
    }
#endif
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
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
        if (c == ' ') {
            dl->x += dl->size >> 1;
            continue;
        }
#endif
#ifdef VERSION_F2_US
        x = dl->x;
        if (dl->mode == 6) {    /* font 6: round brackets stand 2 closer to the text between them */
            if (c == '(') {
                dl->x = x - 2;
            }
            if (c == ')') {
                dl->x += 2;
            }
        }
#endif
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
#ifdef VERSION_F2_US
        dl->x = x;
#endif
        dl->x += dl->size >> half;
    }
    dl->ptr = p;
}
#endif


/* Unpacks the letter pictures of text s, one after another, into the area at p, and returns its new end. Five marks are
   turned a quarter (the list's turned mark), so they stand the right way in text written down the screen: the long
   vowel dash (0x815B), the dash (0x815C), the wave dash (0x8160) and the two Japanese quote brackets (0x8175, 0x8176).
   The game program's LoadingText_Show calls it for the message subtitles.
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
#ifdef VERSION_F2_PAL
/* Draws text s at once, without a shadow, as the copy below does for the other releases.
   Games: File 2 only.
   Versions: The PAL release only. */
void draw_text_immediately(char *s) {
    s32 x0;
    u32 g;
    u32 *p;
    s32 half;
    DrawList *dl;
    u32 *head;
    u8 *glyph;
    u32 c;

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
        half = 1;
        c = utf82unicode((const u8 **)&s);
        if (c == 0) {
            break;
        }
        if (c == ' ') {
            goto advance;
        }
        if (c == '\n') {
            dl->x = x0;
            dl->y += dl->size;
            continue;
        }
        if (dl->unicode == 0) {
            if (c < 0x10) {
                half = 0;
                glyph = get_next_glyph_buffer(dl);
                goto draw;
            }
            if (c < 0x80) {
                glyph = get_next_glyph_buffer(dl);
                goto draw;
            }
        }
        g = lookup_font_codepoint(dl, c);
        half = is_glyph_in_range(dl, g);
        if (g >= (u32)dl->glyphs) {
            goto advance;
        }
        if (dl->count >= dl->maxGlyphs) {
            break;
        }
        glyph = expand_unicode_glyph(dl, g);
draw:
        p = append_font_texture_glyph_packet(dl, p, glyph, half);
        dl->bytesLeft -= 0x120;
        dl->count++;
advance:
        dl->x += dl->size >> half;
    }
    p = end_font_packet_segment(p, (u32)head);
    dl->bytesLeft -= 0x10;
    dl->ptr = p;
}
#else

/* Draws text s at the main list's place without a shadow, as its own set of orders sent to the graphics chip at once
   ("send-now" mode, used for text drawn outside the normal list), when there is room left: 368 bytes (0x170) for the
   start and 304 bytes (0x130) for each letter. A new-line mark goes back to the starting x; one-byte letters advance
   half a letter. draw_text_no_shadow calls it in send-now mode.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 2's PAL release. */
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
#ifdef VERSION_F2_US
        if (c == ' ') {
            dl->x += dl->size >> 1;
            continue;
        }
#endif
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
#endif

/* Gives the letter picture for a Unicode character (Unicode: the world-wide numbering of characters). The font starts
   with a table of 256 places, one per block of 256 characters; each block lists the picture number + 1 of each
   character (0: none). Missing ones become '?' when the font has all of Unicode. File 2's text measuring uses it.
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
#if defined(VERSION_F1_US_V2_00) || defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
/* match: static, so draw_unicode_text keeps the glyph number in a1 across the call. */
static
#endif

/* Says whether a letter picture number is below the font's picture count: 1 yes, 0 no. The text measuring code asks it
   before it counts a letter.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 is_glyph_in_range(DrawList *dl, u32 glyph) {
    return glyph < dl->glyphCount;
}

/* Gives how many bytes the character at s takes (0 at the end of the text), plus 16 (0x10) when it is drawn full width
   (two half-width places). For Shift JIS fonts: any byte from 0x80 to 0xBF or 0xE0 up counts as a two-byte, full-width
   character (this also takes in 0xA1 to 0xDF, the one-byte half-width katakana). For UTF-8 fonts (UTF-8: a way of
   writing Unicode in 1 to 3 bytes): a control character (below 16) or a character with no picture in the font. The
   tagged text drawing functions use it to step through their text.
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

/* Does nothing (left empty in the release). File 2's draw_net_screens calls it.
   Games: Both games.
   Versions: Japanese. */
void func_001B5EE0(void) {
}

/* Does nothing. The lobby's web pages call it (Browser_InitTextColors, Browser_ColorSlot) with their text colours,
   which this font code ignores.
   Name: worked out from where it is called (the web pages pass it text colours), not from what it does.
   Games: Both games.
   Versions: Japanese. */
void Font_SetSlotColours(void) {
}

/* Does nothing. The lobby's web pages and dialog boxes call it with 1 before they draw half-width letters
   (Page_DrawTextLine, BrowserDlg_DrawMsgBox), and this font code ignores it.
   Name: worked out from where it is called (just before half-width letters), not from what it does.
   Games: Both games.
   Versions: Japanese. */
void Font_SetHalfType(void) {
}

/* Does nothing. The lobby's dialog boxes call it (BrowserDlg_DrawMsgBox, BrowserDlg_DrawOk and others).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Font_DoNothing(void) {
}

/* Does nothing. The lobby's web pages and dialog boxes call it after they draw a line of text (Page_DrawTextLine,
   BrowserDlg_DrawMsgBox).
   Name: worked out from where it is called (at the end of each line of text), not from what it does.
   Games: Both games.
   Versions: Japanese. */
void Font_EndText(void) {
}

/* Does nothing (left empty in the release). File 2's set_yn_font (the yes/no box's font) calls it.
   Games: Both games.
   Versions: Japanese. */
void func_001B5F30(void) {
}

/* Sets the letter width and the letter height separately, in screen pixels, on the draw list text goes to now. The
   lobby, the on-screen keyboard and the countdown call it before their text.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_font_glyph_sizes(u32 size, u32 height) {
    gTextDrawList->size = size;
    gTextDrawList->height = height;
}

/* Sets where the next letter is drawn (x, y in screen pixels): the same as set_active_font_cursor_xy, a second copy at
   another place in the program ("second entry"); the lobby code calls this copy.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_active_font_cursor_xy_second_entry(s32 x, s32 y) {
    gTextDrawList->x = x;
    gTextDrawList->y = y;
}

/* Sets the depth of the next letters (a larger number in front): the same as set_active_font_draw_order, a second copy
   at another place in the program ("second entry"); the lobby code calls this copy.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_active_font_draw_order_second_entry(s32 z) {
    gTextDrawList->z = z;
}

/* Picks the colour list (CLUT, the palette: 16 colours a letter's dots are painted with) of the next letters on the
   list text goes to now: the same as set_active_font_palette_index. The name's "second font" is Monster Hunter's; it is
   a second copy, not a second font. The lobby code calls this copy.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void set_second_font_clut(s32 clut) {
    gTextDrawList->clutIndex = clut;
}

/* Sets the colour of the next letters on the list text goes to now: the same as set_active_font_packed_rgba. "Second"
   is a second copy, not a second font. The lobby code calls this copy.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_second_font_color(u32 color) {
    gTextDrawList->color = color;
}
#ifdef VERSION_F2_PAL
/* Draws text s at the main list's place without a shadow, as the copy below does for the other releases.
   Games: File 2 only.
   Versions: The PAL release only. */
void draw_text_no_shadow(char *s) {
    DrawList *dl = &gDrawList;

    if (gOptions.fontReady == 0 && gOptions.unk2A == 0) {
        return;
    }
    if (dl->sendNow != 0) {
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        if (dl->unkA0 != 0) {
            flSetRenderState(0x6C, 1);
        } else {
            flSetRenderState(0x6C, 0);
        }
        draw_text_immediately(s);
        return;
    }
    draw_unicode_text(dl, (const u8 *)s);
}
#else

/* Draws text s at the main list's place without a shadow. In send-now mode (text sent to the graphics chip at once) it
   first sets the drawing settings: letters with no colour are not drawn (alpha test), and the depth is written only
   when the list's depth mark is on (set_active_font_render_flag); then it hands the text to draw_text_immediately.
   Otherwise it adds each letter to the list while there is room. The lobby screens and draw_formatted_default_font_text
   call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 2's PAL release. */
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
#endif

/* Draws a text built from a pattern and values (for example "%d" in the pattern becomes a number) with
   draw_text_no_shadow. The lobby, the on-screen keyboard and the countdown call it.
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

/* Puts the main list into send-now mode (each text is sent to the graphics chip at once): it starts again from its
   first area with all of its order space free. The start-up's font load and the network front end call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void begin_immediate_text_list(void) {
    gDrawList.sendNow = 1;
    gDrawList.ptr = (u32 *)gDrawList.head[0];
    gDrawList.bytesLeft = gDrawList.bufferBytes;
}
#ifdef VERSION_F2_PAL
/* Ends the set of orders at p and queues it, as the copy below does for the other releases.
   Games: File 2 only.
   Versions: The PAL release only. */
u32 *end_font_packet_segment(u32 *p, u32 n) {
    u32 *end = p;

    *p++ = 0xF0000000;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0;
    DmaQueue_AddChain(0, n & 0x0FFFFFFF, end, flPs2VIF1Control);
    return p;
}
#else

/* Ends the set of orders at p with an end mark, adds the set (from n to here) to the queue of transfers to vector unit
   1 (VU1, the chip that passes drawing orders to the graphics chip), and gives where the next orders go.
   draw_text_immediately calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 2's PAL release. */
u32 *end_font_packet_segment(u32 *p, u32 n) {
    p[0] = 0xF0000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    DmaQueue_AddChain(0, n & 0x0FFFFFFF, p, flPs2VIF1Control);
    return p + 4;
}
#endif

/* Draws text s from letter pictures already unpacked one after another in buf: each letter twice, first as a black
   shadow 2 pixels right and 2 down, one depth step behind (its colour cut to black with full alpha). Lines run across,
   or down the screen when vertical (a new-line mark then moves one column left). Gives the end of the pictures used.
   draw_message_subtitle calls it for the message subtitles.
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
            /* Code note: set after the test, as in the original. */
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

/* Prints a text at the debug text cursor, one 8 by 8 pixel letter at a time, moving to a new line at the screen's right
   edge (640 pixels) and stopping below its bottom (448 pixels). format_debug_text calls it for the developers' debug
   text (none of it shows in the released game unless a debug switch is on).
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
#ifdef VERSION_F2_PAL
/* Writes the order for one letter of the debug letter sheet, as the copy below does for the other releases.
   Games: File 2 only.
   Versions: The PAL release only. */
u64 *append_atlas_glyph_sprite(u64 *p, s32 code, u32 color, s32 x, s32 y, s32 z, s32 w, s32 h) {
    s32 u = (code % 16) * 8;
    s32 v = (code / 16) * 8;
    s32 x0 = (x << 4) + 0x6C00;
    s32 y0 = (y << 4) + 0x7200;
    s32 x1 = ((x + w) << 4) + 0x6C00;
    s32 y1 = ((y + h) << 4) + 0x7200;

    p++;
    *p++ = color | ((u64)0x3F800000 << 32);
    *p++ = (u << 4) | ((u64)(v << 4) << 16);
    *p++ = (s64)x0 | ((s64)y0 << 16) | ((s64)z << 32);
    *p++ = ((u + 8) << 4) | ((u64)((v + 8) << 4) << 16);
    *p++ = (s64)x1 | ((s64)y1 << 16) | ((s64)z << 32);
    return p;
}
#else

/* Writes the order for one letter of the 8 by 8 debug letter sheet (16 letters per row) as a flat picture at screen
   pixels (x, y), w by h: its colour, then its two corners' places on the sheet and on the screen. Returns where the
   next order goes. draw_debug_text calls it for each letter.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 2's PAL release. */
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
#endif
