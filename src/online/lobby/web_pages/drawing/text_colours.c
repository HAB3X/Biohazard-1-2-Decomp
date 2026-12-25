/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > drawing > text_colours.c */
/* NETWK.BIN: the colours of the page's text, kept as palettes of the font.
   A page's text colours live in palette slots of the font. Browser_InitTextColors sets up the first;
   Browser_ColorSlot finds or makes the slot for any other colour.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "netwk_browser.h"

void Font_SetSlotColours(s32, s32, u32, u32, u32);

/* Browser_InitTextColors: sets up the colours of a lobby web page's text. The font keeps numbered palette slots: each
   slot is a small set of colours the letters are drawn in (an edge colour and the letter's colours). The page's 16
   colour sets (0 to 15) use the font's slots 13 to 28 (slot = set + 13). This fills the first two and marks them in
   use: set 0 (slot 13) white, and set 1 (slot 14) near-black. Near-black is 0xFF000001, one step off pure black.
   Runs when the browser opens (Browser_Start).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Browser_InitTextColors(void) {
    gBrowserWork->colors[0].used = 1;
    gBrowserWork->colors[0].color = -1;
    gBrowserWork->colors[0].flag = 0;
    Font_SetSlotColours(0xD, 0, 0xFF000000, -1, -1);     /* slot 13: its three colours black, white, white */
    gBrowserWork->colors[1].used = 1;
    gBrowserWork->colors[1].color = 0xFF000001;
    gBrowserWork->colors[1].flag = 0;
    Font_SetSlotColours(0xE, 0, 0xFF000000, 0xFF000001, 0xFF000001);    /* slot 14: black, near-black, near-black */
}

/* Browser_ColorSlot: finds the font colour set for a colour a web page asks for, making one if needed.

   In: color, the colour (0 counts as 1); flag, 1 for a style with all three of the letter's colours set to the
   colour, 0 for one whose first colour is black and the other two the colour. If a set with that colour and flag
   exists, its number is the answer. Otherwise the first unused set from 2 to 15 is filled with the colour (font colour
   slot number set + 13). Out: the set's number, 0 to 15; 1 (the near-black set) when sets 2 to 15 are all taken.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
u8 Browser_ColorSlot(s32 color, s32 flag) {
    u8 k;
    u8 i;
    s32 c;
    s32 slot;

    if (color == 0) {
        color = 1;
    }
    c = color | 0xFF000000;
    for (k = 0; k < 16; k++) {
        if (gBrowserWork->colors[k].color == c && gBrowserWork->colors[k].flag == (u8)flag) {
            return k;
        }
    }
    /* No such set yet: take the first unused one from 2 up. (Code note: the set's number is copied into slot in the
       loop test and the font's slot worked out from that copy, as the original does.) */
    for (i = 2; (slot = i) < 16; i++) {
        if (gBrowserWork->colors[i].used == 0) {
            gBrowserWork->colors[i].used = 1;
            gBrowserWork->colors[i].color = c;
            gBrowserWork->colors[i].flag = flag;
            if (flag != 0) {
                Font_SetSlotColours(slot + 0xD, 0, c, c, c);
            } else {
                Font_SetSlotColours(slot + 0xD, 0, 0xFF000000, c, c);
            }
            return i;
        }
    }
    return 1;
}
