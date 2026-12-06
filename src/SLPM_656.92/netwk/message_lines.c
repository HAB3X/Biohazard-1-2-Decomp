/* NETWK.BIN, File 2: drawing the centred message lines of the message tables (D_005DB930). */
#include "common.h"
#include "mh1/types.h"
#include "netwk_widget.h"
#include "options.h"
#define NULL 0

extern NetListLine *D_005DB930[];
extern char D_005F1338[], D_005F1398[], f2_D_005F13A0[], D_005F13A8[];

void set_active_font_control_word_a0_candidate(s32);
void set_active_font_draw_order_second_entry_candidate(s32);
void copy_multibyte_font_pairs_and_expand_single_bytes_through_selected_table_candidate(char *, char *);
void func_001C2250(s32, s32, char *, s32);
void ui_draw_set_color(s32);
void ui_draw_set_size(s32);
void func_005528D0(s32);
s32 measure_text_width(char *);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
char *strstr(const char *, const char *);
void set_line_draw_params(s32 kind);
void draw_message_line(s16 x, s16 y, char *msg);
void func_00552920(s32 page, s32 dy);

/* Draws message page id moved down by dy, for the pages listed. */
void func_005525A0(s32 id, s32 dy) {
    switch ((u8)id) {
    case 0x31:
    case 0x32:
    case 0x1D:
    case 0x23:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x58:
    case 0x69:
    case 0x6C:
    case 0x6F:
    case 0x6E:
    case 0x70:
    case 0x6A:
    case 0x6B:
    case 0x2C:
    case 0x72:
    case 0x2D:
        func_00552920(id, dy);
        break;
    }
}

/* Sets the colour for a message line of kind 0 to 3. */
/* @bug: any other kind passes an unset colour. */
/* match: old-style definition, so callers pass the byte as an int */
void set_line_draw_params(kind)
u8 kind;
{
    s32 color;

    switch (kind) {
    case 0:
        color = -0x22;
        break;
    case 1:
        color = -0x12;
        break;
    case 2:
        color = -2;
        break;
    case 3:
        color = -0x1E;
        break;
    }
    set_active_font_control_word_a0_candidate(1);
    set_active_font_draw_order_second_entry_candidate(color);
}

/* Draws a message line; a D_005F1398 mark in it is replaced by the string D_005F1338 (converted unless 0x3137DD is
   set) between two wrappers. */
void draw_message_line(s16 x, s16 y, char *msg) {
    char name[0x10];
    char mark[0x10];
    char out[0x80];
    char line[0x80];
    char *p;
    char *rest;

    out[0] = 0;
    rest = line;
    strcpy(rest, msg);
    if ((p = strstr(rest, D_005F1398)) != NULL) {
        *p = 0;
        strcat(out, rest);
        strcat(out, f2_D_005F13A0);
        rest = p + 2;
        strcpy(mark, D_005F1338);
        if (D_00306590.unk3D == 0) {
            copy_multibyte_font_pairs_and_expand_single_bytes_through_selected_table_candidate(mark, name);
        } else {
            strcpy(name, mark);
        }
        strcat(out, name);
        strcat(out, D_005F13A8);
    }
    strcat(out, rest);
    func_001C2250(x, y, out, 0);
}

/* Draws message table page's lines centred. */
/* match: with copy propagation on, y is read again after measure_text_width */
#pragma push
#pragma opt_propagation off
void func_00552810(s32 page) {
    NetListLine *l;
    s32 w;

    ui_draw_set_color(0);
    ui_draw_set_size(0x14);
    l = D_005DB930[page];
    for (;;) {
        s32 y;
        char *text;

        set_line_draw_params(l->align);
        text = l->text;
        y = l->y;
        w = measure_text_width(text);
        draw_message_line((0x280 - w * 0xA) / 2, y, text);
        if ((s8)l->unk0 != 0) {
            break;
        }
        l++;
    }
}
#pragma pop

/* As func_00552810, moved down by dy, with func_005528D0's colours. */
/* match: with copy propagation on, y is read again after measure_text_width */
#pragma push
#pragma opt_propagation off
void func_00552920(s32 page, s32 dy) {
    NetListLine *l;
    s32 w;

    ui_draw_set_color(0);
    ui_draw_set_size(0x14);
    l = D_005DB930[page];
    for (;;) {
        s32 y;
        char *text;

        func_005528D0(l->align);
        y = l->y + dy;
        text = l->text;
        w = measure_text_width(text);
        draw_message_line((0x280 - w * 0xA) / 2, y, text);
        if ((s8)l->unk0 != 0) {
            break;
        }
        l++;
    }
}
#pragma pop
