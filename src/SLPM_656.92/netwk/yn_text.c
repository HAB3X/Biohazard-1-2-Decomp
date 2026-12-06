/* NETWK.BIN, File 2: text of the network settings screens: the card slot message and a string cut for display. */
#include "common.h"
#include "mh1/types.h"
#include "options.h"
#define NULL 0

extern u8 *D_0024B4D0;
extern char D_005FC9A8[], D_005FC9B0[], D_005FC9B8[], D_005FDDC0[];

char *strcpy(char *, const char *);
char *strcat(char *, const char *);
char *strstr(const char *, const char *);
int sprintf(char *, const char *, ...);
s32 yn_mc_get_current(u8 *);
void copy_multibyte_font_pairs_and_expand_single_bytes_through_selected_table_candidate(char *, char *);
void func_001C2250(s32, s32, char *, s32);

/* Draws a message line; a D_005FC9A8 mark in it is replaced by the card slot's number (converted unless 0x3137DD is
   set) between two wrappers. */
void func_005C42D0(s16 x, s16 y, char *msg) {
    char name[0x10];
    char mark[0x10];
    char out[0x80];
    char line[0x80];
    char *p;
    char *rest;

    out[0] = 0;
    rest = line;
    strcpy(rest, msg);
    if ((p = strstr(rest, D_005FC9A8)) != NULL) {
        *p = 0;
        strcat(out, rest);
        strcat(out, D_005FC9B0);
        rest = p + 2;
        sprintf(mark, D_005FDDC0, yn_mc_get_current(D_0024B4D0 + 0x10D8) + 1);
        if (D_00306590.unk3D == 0) {
            copy_multibyte_font_pairs_and_expand_single_bytes_through_selected_table_candidate(mark, name);
        } else {
            strcpy(name, mark);
        }
        strcat(out, name);
        strcat(out, D_005FC9B8);
    }
    strcat(out, rest);
    func_001C2250(x, y, out, 0);
}

/* Copies src to dst for display, doubling %, and ends it with ".." once it passes max - 3 characters. */
void func_005C4650(u8 *dst, u8 *src, s32 max) {
    s32 i;
    s32 n;
    u8 *last;

    if (src != NULL) {
        n = 0;
        while (*src != 0) {
            last = dst;
            if (*src >= 0x80) {
                *dst = *src;
                n += 2;
                dst[1] = src[1];
                dst[2] = src[2];
                src += 3;
                dst += 3;
            } else {
                if (*src == '%') {
                    *dst++ = '%';
                }
                n++;
                *dst++ = *src++;
            }
            if (n > max - 3) {
                dst = last;
                for (i = 0; i < 2; i++) {
                    *dst++ = '.';
                }
                break;
            }
        }
    }
    *dst = 0;
}
