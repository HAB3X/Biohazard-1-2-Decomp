#ifndef UISCREEN_H
#define UISCREEN_H

#include "common.h"

/* The in-game menu's state, reached through D_0023BFBC (the game's own code addresses it through $gp). Only the members
   the menu code reads are named; the others are padding by offset. */
typedef struct UiScreen {
    u8 unk0[4];
    u8 open;            /* 0x004 */
    u8 sel;             /* 0x005: the player whose items are shown */
    u16 unk6;           /* 0x006: grows by 0x100 each time the player list is rebuilt */
    u8 unk8[0x11 - 8];
    u8 cursor;          /* 0x011 */
    u8 unk12[2];
    u8 players[4];      /* 0x014: the players in the list (0xFF: none) */
    u8 unk18[0x3109 - 0x18];
    u8 unk3109[4];      /* 0x3109: per player, the item cursor */
    u8 unk310D;         /* 0x310D */
    u8 unk310E[0x32C0 - 0x310E];
    u16 pad;            /* 0x32C0: buttons pressed */
    u16 held;           /* 0x32C2 */
    u16 repeat;         /* 0x32C4 */
} UiScreen;

extern UiScreen *D_0023BFBC;

#endif
