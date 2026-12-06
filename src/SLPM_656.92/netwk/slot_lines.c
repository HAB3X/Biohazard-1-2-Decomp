/* NETWK.BIN, File 2: a centred list of message lines in which a mark stands for the converted text D_005F1EE0. */
#include "common.h"
#include "mh1/types.h"
#include "options.h"
#define NULL 0

extern char D_005F1ED0[], D_005F1ED8[], D_005F1EE0[], D_005F1EE8[];

char *strcpy(char *, const char *);
char *strcat(char *, const char *);
char *strstr(const char *, const char *);
void copy_multibyte_font_pairs_and_expand_single_bytes_through_selected_table_candidate(char *, char *);
void func_001C2250(s32, s32, char *, s32);
void func_001B5F00(s32);
void func_001B5F10(void);
void func_001B5F20(void);
void set_active_font_horizontal_and_vertical_glyph_sizes_candidate(s32, s32);
void func_001B5F90(s32);
void flSndOutputMode(u32);
s32 measure_text_width(char *);

/* Draws a line; a D_005F1ED0 mark in it is replaced by D_005F1EE0 (converted unless D_00306590.unk3D is set)
   between two wrappers. */
void func_005758E0(s16 x, s16 y, char *msg) {
    char name[0x10];
    char word[0x10];
    char out[0x80];
    char line[0x80];
    char *p;
    char *rest;

    out[0] = 0;
    rest = line;
    strcpy(rest, msg);
    if ((p = strstr(rest, D_005F1ED0)) != NULL) {
        *p = 0;
        strcat(out, rest);
        strcat(out, D_005F1ED8);
        rest = p + 2;
        strcpy(word, D_005F1EE0);
        if (D_00306590.unk3D == 0) {
            copy_multibyte_font_pairs_and_expand_single_bytes_through_selected_table_candidate(word, name);
        } else {
            strcpy(name, word);
        }
        strcat(out, name);
        strcat(out, D_005F1EE8);
    }
    strcat(out, rest);
    func_001C2250(x, y, out, 0);
}

/* Draws the lines (a list ended by NULL) centred, 0x14 apart from y. */
void func_005759F0(char **lines, s32 y) {
    s32 w;
    s32 x;

    func_001B5F10();
    func_001B5F00(1);
    set_active_font_horizontal_and_vertical_glyph_sizes_candidate(0x14, 0x14);
    func_001B5F90(0);
    flSndOutputMode(0x80808080);
    for (; *lines != NULL; y += 0x14, lines++) {
        w = measure_text_width(*lines);
        x = (0x280 - w * 0xA) / 2;
        if (w != 0) {
            func_005758E0(x, y, *lines);
        }
    }
    func_001B5F20();
}
