// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* SINGLE.BIN, File 2 only: its results screen. */
#include "common.h"
#include "sgltext.h"

extern SglText *D_0023C268;
extern SglPos D_007EEE40[];             /* text places: the item share, five items, six facts, ... */
extern SglSprite D_0083ABB8[];
extern SglSprite D_007EE830[];
extern SglSprite D_007EEBB0[];
extern SglSprite D_007EEBC8[];
extern SglSprite D_007EEC10[];
extern SglSprite D_007EEE20[];          /* the arrow up */
extern SglSprite D_007EEE2C[];          /* and down */
extern u32 D_0024AB30;
extern u32 D_0024AB34;
extern SglPos D_0024AB38;
extern u32 D_0024AB3C;
extern u8 D_003137DD[];
extern u8 D_00490109[];                 /* facts collected */
extern u16 D_0048AC10[];
extern char D_007F2788[];
extern char D_007F2798[];
extern char D_007F2750[];

typedef struct {
    u8 unk0[0x30];
    s32 unk30;
} ResultsInfo;

void flSetRenderState(s32 state, u32 value);
void func_00838260(SglSprite *s, s32 n, u32 color, s32 opaque);
void draw_ui_background_then_fixed_border_candidate(void);
void func_00838710(void);
void set_active_font_line_and_glyph_advance_size_candidate(s32 size);
void set_active_font_cursor_xy_candidate(s32 x, s32 y);
void set_active_font_draw_order_word78_candidate(s32 z);
void set_active_font_palette_index_word_candidate(s32 clut);
void set_active_font_packed_rgba_candidate(u32 color);
void func_001B43C0(char *s);
s32 measure_text_width(char *s);
ResultsInfo *func_001C1A70(s32 a);
char *func_001C1B20(u16 id);
char *func_001C1EC0(s32 chapter);
char *func_001C1EF0(s32 chapter);
u8 func_00350C40(void);
char *func_00837FF0(s32 chapter, s32 line);
s32 sprintf(char *s, const char *fmt, ...);
void emit_colored_two_vertex_packet_from_signed_halfword_rectangle_candidate(SglBox *b);

/* Draws the results screen: as File 1's func_00837D00, with the share's line by language, boxes under the
   facts for chapters 6-11 and the chapter's two captions. */
void func_007D50F0(void) {
    s32 i;
    s32 place;
    s32 x;
    s32 y;
    s32 end;
    s32 chapter;
    char buf[0x100];
    SglBox box;
    s32 k;
    char *line;
    ResultsInfo *info;
    SglPos *pos;
    s32 w;
    s16 *py0;
    s16 *px1;
    s16 *py1;
    s32 factPlace;
    u32 *color;
    char *text;

    flSetRenderState(0x6C, 0);
    func_00838260(D_0083ABB8, 1, 0x30000060, 0);
    draw_ui_background_then_fixed_border_candidate();
    flSetRenderState(0x6C, 0);
    func_00838260(D_0083ABB8, 1, 0, 0);
    func_00838260(D_007EE830, 0x16, 0xFFFFFFFF, 0);
    func_00838260(D_007EEBB0, 2, D_0024AB30, 0);
    func_00838260(D_007EEBC8, 6, D_0024AB34, 0);
    func_00838260(D_007EEC10, 0x2C, 0xFFFFFFFF, 0);
    func_00838710();
    set_active_font_draw_order_word78_candidate(-2);
    set_active_font_packed_rgba_candidate(0x80808080);
    set_active_font_line_and_glyph_advance_size_candidate(0x14);
    set_active_font_palette_index_word_candidate(0);
    info = func_001C1A70(0);
    text = buf;
    if (D_003137DD[0] == 0) {
        sprintf(text, D_007F2788, info->unk30, func_00350C40());
    } else {
        sprintf(text, D_007F2798, info->unk30, func_00350C40());
    }
    set_active_font_cursor_xy_candidate(D_007EEE40[0].x, D_007EEE40[0].y);
    func_001B43C0(text);
    if (D_0023C268->chapter >= 0) {
        set_active_font_line_and_glyph_advance_size_candidate(0x12);
        i = D_0023C268->top;
        chapter = D_0023C268->chapter;
        for (place = 1, end = i + 5; i < end; place++, i++) {
            k = D_0023C268->items[i];
            if (k == -1) {
                break;
            }
            x = D_007EEE40[place].x;
            y = D_007EEE40[place].y;
            line = func_00837FF0(chapter, k);
            set_active_font_cursor_xy_candidate(x, y);
            func_001B43C0(line);
        }
        if (D_0023C268->top != 0) {
            func_00838260(D_007EEE20, 1, 0xFFFFFFFF, 0);
        }
        if (D_0023C268->top + 5 < D_0023C268->nitems) {
            func_00838260(D_007EEE2C, 1, 0xFFFFFFFF, 0);
        }
    }
    set_active_font_line_and_glyph_advance_size_candidate(0x10);
    factPlace = 6;
    if (D_0023C268->chapter >= 6 && D_0023C268->chapter < 12) {
        /* match: the box written through pointers taken in the loop's start, which leaves factPlace in s1. */
        for (k = 0, py0 = &box.y0, px1 = &box.x1, py1 = &box.y1, color = &box.color; k < 8; k++, factPlace++) {
            x = D_007EEE40[factPlace].x;
            y = D_007EEE40[factPlace].y;
            if (x == 0x140) {
                x = 0x113;
            }
            y += 8;
            box.x0 = x;
            *py0 = y;
            *px1 = x + 0xA0;
            *py1 = y;
            *color = 0xFFFFFFFF;
            emit_colored_two_vertex_packet_from_signed_halfword_rectangle_candidate(&box);
        }
    } else {
        for (k = 0; k < D_00490109[0]; factPlace++, k++) {
            set_active_font_cursor_xy_candidate(D_007EEE40[factPlace].x, D_007EEE40[factPlace].y);
            func_001B43C0(func_001C1B20(D_0048AC10[0x12F6 / 2 + k]));
        }
    }
    pos = &D_0024AB38;
    if (D_0023C268->chapter >= 0 && D_0023C268->chapter < 12) {
        set_active_font_line_and_glyph_advance_size_candidate(0x20);
        set_active_font_packed_rgba_candidate(D_0024AB3C);
        set_active_font_cursor_xy_candidate(pos->x, pos->y);
        func_001B43C0(func_001C1EC0(D_0023C268->chapter));
        func_001B43C0(D_007F2750);
        set_active_font_line_and_glyph_advance_size_candidate(0x14);
        w = measure_text_width(func_001C1EC0(D_0023C268->chapter));
        set_active_font_cursor_xy_candidate(pos->x + w * 16 + 0xA, pos->y + 8);
        func_001B43C0(func_001C1EF0(D_0023C268->chapter));
    }
    flSetRenderState(0x6C, 1);
}
