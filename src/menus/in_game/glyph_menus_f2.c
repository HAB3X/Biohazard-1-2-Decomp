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


/* Fills in the three digits of the dial menu (a lock the player turns to a three-digit number), each frame it is
   open; the dial lock's own code (func_006E65C0, not named yet) calls it. In: t, the menu's notes: timer3 holds
   which digit is under the cursor (the field's name is older than its use here), and the three digits' values come
   after it. For each digit it sets two pictures in the menu's list of pictures: the frame round it, picture number
   49 (the lit frame) under the cursor and 55 when not; and the digit, the picture of "0" (a number the game keeps)
   plus the digit's value, so picture "0" plus 3 is the picture of 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void update_three_digit_menu_glyphs(Thing *t) {
    s32 i;
    u8 *tbl;
    u8 *e;
    s32 mark;
    u16 base;
    u16 g;

    /* The menu's list of pictures: 6 bytes for each digit. */
    tbl = D_00755928[0];
    for (i = 0; i < 3; i++) {
        /* The frame: lit under the cursor. */
        mark = 0x37;
        if (i == t->timer3) {
            mark = 0x31;
        }
        e = tbl + i * 6;
        e[8] = mark;
        /* The digit's picture: "0" plus the value (the number is kept in two bytes, high byte first; so is the
           answer, in bytes 0xA and 0xB of the entry). */
        base = (u16)(D_24A3D4[0] << 8) | D_24A3D4[1];
        g = base + ((u8 *)t + i * 2)[0x14];
        e[0xA] = g >> 8;
        e[0xB] = g;
    }
}

/* Fills in the four places of the code lock menu, each frame it is open; the code lock's own code (func_00711470, not
   named yet) calls it. In: m, the menu's notes: the cursor's place and the four values. It works like
   update_three_digit_menu_glyphs (the same frame pictures, its own list of pictures), with two sets of pictures:
   values 0 to 9 count on from one picture number the game keeps, and values from 10 up from a second set, whose
   pictures are not read yet.
   Name: worked out from what it does.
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
        /* The frame: lit under the cursor. */
        mark = 0x37;
        if (i == m->cursor) {
            mark = 0x31;
        }
        e = tbl + i * 6;
        e[8] = mark;
        /* The value's picture: from the first set for 0 to 9, else from the second set. */
        v = m->digit[i];
        if (v < 10) {
            base = (u16)(D_24A618[0] << 8) | D_24A618[1];
            g = base + (u8)v;
        } else {
            base = (u16)(D_24A61C[0] << 8) | D_24A61C[1];
            g = base + (u8)(v - 10);
        }
        /* Store the picture number, high byte first.
           match: each sum is cut back to a 16-bit number before it is stored, as the original does. */
        e[0xA] = (u16)g >> 8;
        e[0xB] = (u16)g;
    }
}
