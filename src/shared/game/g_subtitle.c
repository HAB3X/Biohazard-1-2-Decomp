/* GAME.BIN: the message subtitles at the bottom of the screen. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "sce.h"
#include "options.h"

/* The subtitle window: how long it is still shown, the glyph buffers of its two lines and their texts. */
typedef struct {
    s32 active;         /* 0x00 */
    u8 pad4[4];
    s32 timer;          /* 0x08 */
    u8 padC[0x20 - 0xC];
    s32 speakerGlyphs;  /* 0x20 */
    s32 textGlyphs;     /* 0x24 */
    char speaker[0x40]; /* 0x28 */
    char text[0x80];    /* 0x68 */
} TextWindowState;

extern TextWindowState D_007209B0;

char *strchr(const char *s, s32 c);
void timed_message_expiry_cleanup_original_noop(void);
void set_active_font_draw_order_word78_candidate(s32 order);
void set_active_font_line_and_glyph_advance_size_candidate(s32 size);
void set_active_font_palette_index_word_candidate(s32 index);
void set_active_font_packed_rgba_candidate(u32 rgba);
void set_active_font_cursor_xy_candidate(s32 x, s32 y);
s32 append_preexpanded_text_bitmap_glyphs_with_horizontal_or_vertical_layout_candidate(char *text, s32 buf, s32 vertical);

/* Draws the current message as subtitles: one or two centred lines at the bottom, the second text in vertical
   layout on the right, fading out in the last 20 frames. */
void draw_message_subtitle(void) {
    char line[0x100];
    TextWindowState *w;
    char *eol;
    s32 next;
    s32 width;
    s32 len;

    w = &D_007209B0;
    if (w->active != 0) {
        if (w->timer == 0) {
            timed_message_expiry_cleanup_original_noop();
            D_00306590.unk2A = 0;
            D_00306590.unk3E = 0;
            return;
        }
        w->timer--;
        if (D_00306590.unk2A == 0) {
            w->timer = 0;
            return;
        }
        set_active_font_draw_order_word78_candidate(-2);
        set_active_font_line_and_glyph_advance_size_candidate(0x18);
        set_active_font_palette_index_word_candidate(0);
        if (w->timer >= 0x15) {
            set_active_font_packed_rgba_candidate(0x80808080);
        } else {
            set_active_font_packed_rgba_candidate(((u8)(w->timer * 6) << 24) | 0x808080);
        }
        set_active_font_cursor_xy_candidate(0x40, 0x154);
        strcpy(line, w->speaker);
        eol = strchr(line, 0xA);
        if (eol != NULL) {
            *eol = 0;
            len = strlen(line);
            width = 0x280 - len * 0xC;
            set_active_font_cursor_xy_candidate(width / 2, 0x150);
            next = append_preexpanded_text_bitmap_glyphs_with_horizontal_or_vertical_layout_candidate(line, w->speakerGlyphs, 0);
            strcpy(line, strchr(w->speaker, 0xA) + 1);
            len = strlen(line);
            width = 0x280 - len * 0xC;
            set_active_font_cursor_xy_candidate(width / 2, 0x168);
            append_preexpanded_text_bitmap_glyphs_with_horizontal_or_vertical_layout_candidate(line, next, 0);
        } else {
            len = strlen(w->speaker);
            width = 0x280 - len * 0xC;
            set_active_font_cursor_xy_candidate(width / 2, 0x150);
            append_preexpanded_text_bitmap_glyphs_with_horizontal_or_vertical_layout_candidate(w->speaker, w->speakerGlyphs, 0);
        }
        set_active_font_cursor_xy_candidate(0x228, 0x40);
        append_preexpanded_text_bitmap_glyphs_with_horizontal_or_vertical_layout_candidate(w->text, w->textGlyphs, 1);
    }
}
