// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* GAME.BIN: the screen position adjustment. Monster Hunter 2's display code compiles to the same bytes.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/display_util.c. */

#define Display_SetOffset flAdjustScreen
#include "mh2/common.h"

extern s32 gSysDispAdjX;
extern s32 gSysDispAdjY;

/* Moves the picture by (x, y). */
// src: MH2 0x00186D10
// src: MH1 0x00179DB0
void Display_SetOffset(s32 x, s32 y) {
    gSysDispAdjX = x;
    gSysDispAdjY = y;
}
