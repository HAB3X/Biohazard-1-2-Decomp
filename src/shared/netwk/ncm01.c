/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/ncm/ncm01.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/types.h"
#include "netwk_ver.h"

void flfntSetSize(int, int);
void flfntLocate(s16, s16);
void flfntSetPalette(s16);
void flfntPrintf(char *, ...);
void *memset(void *, int, int);
char *strchr(const char *, int);
char *strncat(char *, const char *, int);

extern u8 net_common_w[];
extern char *ncm_slot_str_tbl[];
extern s16 ncm_pos_col_tbl[][6];
extern s16 ncm_err_pos_col_tbl[][6];
extern char **net_con_msg_tbl[];
extern char **ms_err_str_tbl[];
extern char *ncm_br_ex_mess02;
extern char *ncm_br_ex_mess00;
extern char *ncm_br_ex_mess01;
extern s16 ncm_br_mc_pos_col_tbl[][6];
extern char **ncm_br_mc_mess_tbl[];
extern int menu_num_tbl[];
extern s16 *net_menu_pos_tbl[];
extern char **menu_str_tbl[];
extern u8 CNFile[];
int strlen(const char *);
extern char lit_445_00373450[];
extern char lit_446_00373458[];

u8 ncm_char_length(u8 *s);
void ncm_get_char_size_num(u8 *s, int *wide, int *narrow);
s16 ncm_center_x(char *s, int size);
void ncm_str_disp_sub(char *s, int x, int y, int col, int col2, int size);

// src: MH1 0x002702D0
u8 ncm_char_length(u8 *s) {
    u8 c = *s;
    u8 r = 0;

    if (c != 0) {
        if (c >= 0x80) {
            r = 2;
        } else {
            r = 1;
        }
    }
    return r;
}

void func_00596240(u8 *s, s32 *wide, s32 *single) {
    s32 i;

    *single = 0;
    *wide = 0;
    for (i = 0; i < 0x80; i++) {
        if (*s == 0) {
            break;
        }
        if (*s >= 0x80) {
            s++;
            (*wide)++;
        } else {
            (*single)++;
        }
        s++;
    }
}

extern u8 D_0068C704[], D_0068C740[];
void func_00599930(void *, void *);

void func_00596240(u8 *, s32 *, s32 *);
s32 func_001B5ED0(s32);

s32 func_005962B0(u8 *s, s32 width) {
    s32 wide = 0;
    s32 single = 0;
    s32 half;

    func_00596240(s, &wide, &single);
    if (func_001B5ED0(0) != 0) {
        half = width / 2;
    } else {
        half = (width * 2) / 3;
    }
    return (s16)((0x280 - width * wide - single * half) / 2);
}

void func_00596CA0(void) {
    memset(net_common_w, 0, 0x15C);
    func_00599930(D_0068C704, D_0068C740);
}

extern s32 D_0068C6F8[];
extern void *D_0023C0E0;
void func_00596CA0(void);
s32 func_00596D90(void);
void ui_gfx_page_setup(void);

void func_00596CE0(void *a) {
    switch (D_0068C6F8[0]) {
    case 0:
        D_0023C0E0 = a;
        func_00596CA0();
        D_0068C6F8[0]++;
        break;
    case 1:
        if (func_00596D90() != 0) {
            D_0068C6F8[0]++;
        }
        break;
    case 2:
    case 3:
        ui_gfx_page_setup();
        break;
    }
}

typedef struct NcmPage {
    s16 x;              /* -1 centres each line */
    s16 y;
    s16 font;
    s16 width;
    s16 height;
    s16 spacing;
} NcmPage;

extern NcmPage D_005E5E90[];
extern NcmPage D_005E69E0[];
extern u8 **D_005E69A0[];
extern u8 **D_005E5C20[];
void set_active_font_horizontal_and_vertical_glyph_sizes_candidate();
void func_00596360();      /* (line, x, y, width, height, font) */

/* Draws help page n's lines. */
void func_005966F0(s32 n) {
    s16 at;
    s16 y;
    s16 spacing;
    u8 **line;
    s16 width;
    s16 height;
    s16 x;
    s32 font;

    if (n == 0 || n >= BY_GAME(0x99, 0x9A)) {
        return;
    }
    at = D_005E5E90[n].x;
    y = D_005E5E90[n].y;
    font = D_005E5E90[n].font;
    width = D_005E5E90[n].width;
    height = D_005E5E90[n].height;
    spacing = D_005E5E90[n].spacing;
    line = D_005E5C20[n];
    set_active_font_horizontal_and_vertical_glyph_sizes_candidate(font, font - 2);
    x = (s16)at;
    for (; *line != 0; line++) {
        if (x == -1) {
            at = (s16)func_005962B0(*line, font);
        }
        func_00596360(*line, at, y, width, height, font);
        y += spacing;
    }
}

/* The same for the short pages. */
void func_00596860(s32 n) {
    s16 at;
    s16 y;
    s16 spacing;
    u8 **line;
    s16 width;
    s16 height;
    s16 x;
    s32 font;

    if (n == 0 || n >= 0xE) {
        return;
    }
    at = D_005E69E0[n].x;
    y = D_005E69E0[n].y;
    width = D_005E69E0[n].width;
    height = D_005E69E0[n].height;
    spacing = D_005E69E0[n].spacing;
    line = D_005E69A0[n];
    font = D_005E69E0[n].font;
    set_active_font_horizontal_and_vertical_glyph_sizes_candidate(font, font);
    x = (s16)at;
    for (; *line != 0; line++) {
        if (x == -1) {
            at = (s16)func_005962B0(*line, font);
        }
        func_00596360(*line, at, y, width, height, font);
        y += spacing;
    }
}
