/* FILE 2 ONLY | menus > in game > glyph_menus_f2.c */
/* Two small in-game menus where the player sets digits (a three-digit dial and a four-digit code lock). Each frame
   these functions fill in the menu's table of things to draw: for each digit, the frame round it (highlighted for
   the one under the cursor) and the picture of the digit itself.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "shared_types.h"
#include "menus_in_game_decls.h"


/* The code menu's work: which digit is selected, and the digits. */


/* update_three_digit_menu_glyphs: fills in the three digits of the dial menu. In: t, the menu's notes: timer3 is the
   digit under the cursor, and the digits' values are at bytes 0x14, 0x16 and 0x18. For each digit, the frame's
   picture is 0x31 when it is under the cursor and 0x37 when not, and the digit's picture is the picture of "0" (a
   two-byte number at D_24A3D4) plus the digit's value.
   Games: File 2 only.
   Versions: Japanese. */
void update_three_digit_menu_glyphs(Thing *t) {
    s32 i;
    u8 *tbl;
    u8 *e;
    s32 mark;
    u16 base;
    u16 g;

    tbl = D_00755928[0];
    for (i = 0; i < 3; i++) {
        mark = 0x37;
        if (i == t->timer3) {
            mark = 0x31;
        }
        e = tbl + i * 6;
        e[8] = mark;
        base = (u16)(D_24A3D4[0] << 8) | D_24A3D4[1];
        g = base + ((u8 *)t + i * 2)[0x14];
        e[0xA] = g >> 8;
        e[0xB] = g;
    }
}

/* update_code_menu_glyphs: fills in the four places of the code lock menu. In: m, the menu's notes: the cursor's
   place and the four values. It works like update_three_digit_menu_glyphs, with two sets of pictures: values 0 to 9
   count on from the picture at D_24A618, and values from 10 up (letters, by the look of it) from D_24A61C.
   Games: File 2 only.
   Versions: Japanese. */
void update_code_menu_glyphs(CodeMenu *m) {
    s32 i;
    u8 *tbl;
    u8 *e;
    s32 mark;
    u16 base;
    u16 g;
    s16 v;

    tbl = D_0070E2A4[0];
    for (i = 0; i < 4; i++) {
        mark = 0x37;
        if (i == m->cursor) {
            mark = 0x31;
        }
        e = tbl + i * 6;
        e[8] = mark;
        v = m->digit[i];
        if (v < 10) {
            base = (u16)(D_24A618[0] << 8) | D_24A618[1];
            g = base + (u8)v;
        } else {
            base = (u16)(D_24A61C[0] << 8) | D_24A61C[1];
            g = base + (u8)(v - 10);
        }
        /* match: the casts mask the 16-bit sum again for each store, as the original does. */
        e[0xA] = (u16)g >> 8;
        e[0xB] = (u16)g;
    }
}
