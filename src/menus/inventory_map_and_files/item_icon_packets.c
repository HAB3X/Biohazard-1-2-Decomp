/* BOTH GAMES | menus > inventory map and files > item_icon_packets.c */
/* The item and file icons of the in-game menu as GS packets (blocks of drawing commands for the PS2's drawing chip:
   palette and texture uploads, then sprites), the item page's frame (the chosen player, when the menu must close), and
   the cursor over the item grid's single and double (wide) cells. Each packet buffer is kept twice: one is filled while
   the other is sent. Positions are in screen pixels; the GS counts them in sixteenths.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "capcom/render_state.h"
#include "ver.h"
#include "thing.h"
#include "effect.h"
#include "uiscreen.h"
#include "object.h"
#include "actor_step.h"
#include "inventory_screens_f2.h"
#include "batch_gameplay_step.h"
#include "caterpillar_init_f1.h"
#include "gamedecl.h"
#include "engine_sound_decls.h"
#include "engine_text_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "map_state.h"
#include "shared_decls.h"

extern MapState gMapScreen;
s32 flPS2DmaAddQueue(u32 entry, void *q);

/* An item icon: its texture size, GS addresses and the placement values of its sprite. */
typedef struct {
    u8 pad00[4];
    s32 texW;           /* 0x04 */
    u8 pad08[0x30];
    u32 tbp;            /* 0x38 */
    u32 cbp;            /* 0x3C */
    u8 pad40[0x10];
    s32 sprW;           /* 0x50 */
    u8 pad54[4];
    s32 sprX;           /* 0x58 */
    s32 sprY;           /* 0x5C */
    u32 depth;          /* 0x60 */
    s32 clutIndex;      /* 0x64 */
    u32 color;          /* 0x68 */
} ItemIcon;

/* Queues an item icon's texture upload, then draws it as one textured sprite; shift scales the sprite width. */
u32 *append_item_icon_sprite(ItemIcon *icon, u32 *p, u32 src, s32 shift);


s32 move_bounded_byte_cursor(Menu *menu, u8 *cur, s32 limit);

/* One slot of a player's item list. A slot with bit 7 of `present` set is two columns wide. */
typedef struct {
    u8 present;
    u8 pad1[0x98 - 1];
} CursorSlot;

/* One player's part of the menu state: the item list starts 0x20 into it (stride 0x720 per player). */
typedef struct {
    u8 unk0[0x20];
    CursorSlot slot[12];
} PlayerItems;

#define PLAYER_ITEMS(ui, player) ((PlayerItems *)((u8 *)(ui) + (player) * 0x720))

#define WIDE_SLOT 0x80


/* Sends this frame's list of item icon drawing commands (kept in the picture notes, gMapScreen) to the graphics chip,
   with an end mark, through the console's copier (the DMA queue), then swaps to the other of its two lists for the
   next frame. When the menu is not open (a menu byte, at 0x3065D5 in File 1 and 0x3137F5 in File 2, is not 1) it
   only hides the icons. Runs each frame the item screen or the map draws (draw_inventory_screen, Map_DrawScreen).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void send_item_icon_packets(void) {
    MapState *d = &gMapScreen;
    u32 *p;

    if (*(u8 *)VER(0x3065D5, 0x3137F5) != 1) {
        gMapScreen.shown = 0;
    } else if (d->shown != 0 && d->npackets != 0) {
        flSetRenderState(RS_TEX_FILTER, 0x10000);
        flSetRenderState(RS_ALPHA_TEST, 5);
        flSetRenderState(RS_ALPHA_REF, 0);
        flSetRenderState(RS_ZWRITE, 0);
        p = (u32 *)d->cursor;
        p[0] = 0xF0000000;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        flPS2DmaAddQueue((u32)d->pkt[d->side] & 0x0FFFFFFF, flPs2VIF1Control);
        flSetRenderState(RS_ZWRITE, 1);
    }
    d->side ^= 1;
    d->cursor = d->pktEnd[d->side];
    d->prevNpackets = d->npackets;
    d->npackets = 0;
}

/* Sends this frame's list of file icon drawing commands to the graphics chip, as send_item_icon_packets does for the
   item icons (the same "hide when the menu is not open" test included), then swaps to its other list. Runs each frame
   the files page draws. Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void enqueue_file_icon_packet(void) {
    MapState *d = &gMapScreen;
    u32 *p;

    if (*(u8 *)VER(0x3065D5, 0x3137F5) != 1) {
        gMapScreen.shown = 0;
    } else if (d->fileReady != 0) {
        flSetRenderState(RS_TEX_FILTER, 0x10000);
        flSetRenderState(RS_ALPHA_TEST, 5);
        flSetRenderState(RS_ALPHA_REF, 0);
        flSetRenderState(RS_ZWRITE, 0);
        p = d->fileCursor;
        p[0] = 0xF0000000;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        flPS2DmaAddQueue((u32)d->filePkt[d->fileSide] & 0x0FFFFFFF, flPs2VIF1Control);
        flSetRenderState(RS_ZWRITE, 1);
    }
    d->fileReady = 0;
    d->fileSide ^= 1;
    d->fileCursor = (u32 *)d->filePktEnd[d->fileSide];
}
/* 194 vs 192 instructions: the height lives in t3 and the sprite x offset in a2 where the original has a2 and a3; the
   sprite and texture packet words are identical */
#ifdef NON_MATCHING

/* Adds the drawing commands of an item icon: a copy order that sends its picture to the graphics chip, then one
   picture drawn scaled to the screen's width (640 dots in the game's own measure) and placed from the icon's own
   position (halved in height when the screen draws every other line); shift halves the picture's width that many
   times. Answers the end of the packet. The item page
   runs it for each icon it draws. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 *append_item_icon_sprite(ItemIcon *icon, u32 *p, u32 src, s32 shift) {
    s32 i;
    s32 offY;
    u32 height;
    s32 offX;
    s32 x;
    s32 y;
    u32 width;
    u32 texW;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    u32 cbp;
    f32 scale;

    p = append_gs_image_upload_dma_packet(p, src, icon->tbp, 1, 0x13, 0, 0, icon->texW, icon->texW);
    offY = icon->sprY << 4;
    x = ((0x1000 - D_00281DBC[0]) / 2) << 4;
    y = ((0x1000 - D_00281DC0[0]) / 2) << 4;
    height = icon->sprW << 4;
    scale = (f32)D_00281DBC[0] / 640.0f;
    offX = (s32)((f32)(icon->sprX << 4) * scale);
    width = (u32)((f32)(height >> shift) * scale);
    if (D_00281DB4[0] == 0) {
        offY >>= 1;
        height >>= 1;
    }
    x0 = x + offX;
    y0 = y + offY;
    x1 = x0 + width;
    y1 = y0 + height;
    cbp = icon->cbp;
    texW = icon->texW << 4;
    for (i = 0; i < icon->clutIndex; i++, cbp += 4) {
    }
    p[0] = 0x10000008;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000008;
    ((u64 *)p)[2] = 3 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0;
    ((u64 *)p)[5] = 0x3F;
    ((u64 *)p)[6] = ((icon->tbp | ((((u64)0x9930 << 16) | 0x4000) | ((u64)5 << 32))) | ((u64)cbp << 37)) |
                    ((u64)0x20000000 << 32);
    ((u64 *)p)[7] = 6;
    ((u64 *)p)[8] = 0x60;
    ((u64 *)p)[9] = 0x14;
    ((u64 *)p)[10] = 0x8001 | ((u64)0x64000000 << 32);
    ((u64 *)p)[11] = 0x535310;
    ((u64 *)p)[12] = 0x156;
    ((u64 *)p)[13] = icon->color;
    ((u64 *)p)[14] = 0;
    ((u64 *)p)[15] = ((u64)x0 | ((u64)y0 << 16)) | ((u64)icon->depth << 32);
    ((u64 *)p)[16] = (u64)(texW >> shift) - 8 | ((u64)(texW - 8) << 16);
    ((u64 *)p)[17] = ((u64)x1 | ((u64)y1 << 16)) | ((u64)icon->depth << 32);
    return p + 36;
}
#endif

/* Puts the item page back on the player's own items, unless the player chosen now is still one of the four listed (the
   others in the room).  Name: worked out from what it does.
   Runs on the item screen each frame it runs (ItemMenu_Run), so the screen never stays on a player who has left the
   room.
   Games: Both games.
   Versions: Japanese. */
void reset_selected_player_if_unlisted(void) {
    u8 sel;
    s32 i;
    u8 *owner;
    UiScreen *p;

    p = gUiScreen;
    sel = gGamePlayerNo[0];
    if (p->sel != sel) {
        owner = &p->sel;
        for (i = 0; i < 4; i++) {
            if (p->players[i] == *owner) {
                return;
            }
        }
        *owner = sel;
    }
}

/* Closes the player's own item page when it can no longer stay open: the player's status marks 0x120 (File 1) or
   0x140 (File 2) are on (not named yet), the player's motion is not kind 9 (the standing motion the menu needs, as a
   guess; unless a menu setting, D_0048BF7E, is on), or the player's mark in a menu byte (D_0048C016) is on. Answers 1
   when it closed it, else 0. Runs every frame the item page is up (update_item_page). Name: worked out from what it
   does.

   @bug: the test (D_0048C016[0] & (1 << me)) == 1 is true only for player 0, so for every other player the mask never
   closes the screen.

   Games: Both games.
   Versions: Japanese. */
s32 close_menu_if_not_usable(void) {
    DrawObjFull *p;
    s32 me = gGamePlayerNo[0];
    u8 sel = gUiScreen->sel;

    if (sel != me) {
        return 0;
    }
    p = &gPlayers[sel];
    if (p->status & VER(0x120, 0x140)) {
        close_status_menu();
        return 1;
    }
    if (p->motionKind != 9 && D_0048BF7E[0] == 0) {
        close_status_menu();
        return 1;
    }
    if ((D_0048C016[0] & (1 << me)) == 1) {
        close_status_menu();
        return 1;
    }
    return 0;
}

/* update_item_page: runs the item screen (the bag the player opens during play) for one frame.

   What the player sees: their bag of items, and beside it the bags of the other players in the same room.
   When the game runs it: every frame while the in-game menu is on its items page.
   In and out: nothing; it works on the menu's notes (gUiScreen, gMenu).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void update_item_page(void) {
    u8 *page = &gMenu.step;
    s32 i;

    /* First check the player may still have the bag open. If not, close_menu_if_not_usable has closed it and
       there is nothing to do. */
    if (close_menu_if_not_usable() != 1) {
        /* Work out again which players' bags are shown (up to four; 0xFF marks an empty place), and fetch each
           one's items so the screen shows what they hold right now. */
        rebuild_menu_player_list();
        for (i = 0; i < 4; i++) {
            if (gUiScreen->players[i] != 0xFF) {
                Menu_LoadPlayerItems(gUiScreen, gUiScreen->players[i], 0);
            }
        }
        /* gMenu.step 0: the item screen is in use, so run its controls and drawing. Step 1 does nothing here. */
        switch (page[0]) {
        case 0:
            ItemMenu_Run();
            break;
        case 1:
            break;
        }
        /* Turn the angle that spins the item's 3D picture (itemSpin) a little: 0x100 a frame, where 0x10000 is a full
           turn (draw code in menu_sprite_packets_f1.c turns the picture by it). */
        gUiScreen->itemSpin += 0x100;
    }
}

/* Moves a menu cursor over a two-column grid by the held direction: up and down by 2 (one row), right and left by 1,
   within 0 to limit - 1. Answers 1 when it moved, else 0. Name: worked out from what it does (first given by a fan's
   label list).
   Runs when the player presses up or down in a short list of the item screen (the item box, a bag, a take request).
   Games: Both games.
   Versions: Japanese. */
s32 move_bounded_byte_cursor(Menu *menu, u8 *cur, s32 limit) {
    u16 bits = menu->repeat;
    s32 v;

    if ((bits & 1) && (v = *cur - 2) >= 0) {
        *cur = v;
    } else if ((bits & 2) && (v = *cur + 2) < limit) {
        *cur = v;
    } else if ((bits & 8) && (v = *cur) < limit - 1) {
        *cur = v + 1;
    } else if ((bits & 4) && (v = *cur) > 0) {
        *cur = v - 1;
    } else {
        return 0;
    }
    return 1;
}

/* Moves the cursor over the chosen player's two-column item grid by the held direction, stepping over both halves of a
   wide slot (a cell whose item takes two places, marked by its top mark, 0x80), and plays the cursor sound when it
   moves. count is the number of cells. Runs every frame the item cursor can move. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void move_item_cursor(Menu *menu, s32 count, u8 *cursor) {
    s32 wide;
    s32 pos;
    s32 i;
    u8 *sel;
    UiScreen *ui;
    s32 column;
    u8 old;

    i = 0;
    column = 0;
    old = *cursor;
    ui = gUiScreen;
    pos = old;
    sel = &ui->sel;
    /* Which column the cursor is in: wide slots take two. */
    for (; i < pos; i++) {
        if (PLAYER_ITEMS(ui, *sel)->slot[i].present & WIDE_SLOT) {
            column += 2;
        } else {
            column += 1;
        }
    }
    switch (menu->repeat & 0xF) {
    case 1:
        /* Up: back a row (one wide slot or two narrow ones). */
        if (pos > 1) {
            wide = PLAYER_ITEMS(ui, *sel)->slot[pos].present & WIDE_SLOT;
            pos--;
            if (!wide) {
                if (!(PLAYER_ITEMS(ui, *sel)->slot[pos].present & WIDE_SLOT) && pos > 0) {
                    pos--;
                }
            }
        }
        break;
    case 2:
        /* Down: on a row, when there is one. */
        if (column + 2 < count) {
            if (pos != count - 1) {
                wide = PLAYER_ITEMS(ui, *sel)->slot[pos].present & WIDE_SLOT;
                pos++;
                if (!wide) {
                    if (!(PLAYER_ITEMS(ui, *sel)->slot[pos].present & WIDE_SLOT) && pos < count - 1) {
                        pos++;
                    }
                }
            }
        }
        break;
    case 8:
        /* Right: to the next cell when this one is narrow and on the left. */
        if (!(PLAYER_ITEMS(ui, *sel)->slot[pos].present & WIDE_SLOT) && column % 2 == 0) {
            pos++;
        }
        break;
    case 4:
        /* Left: back when this one is narrow and on the right. */
        if (!(PLAYER_ITEMS(ui, *sel)->slot[pos].present & WIDE_SLOT) && column % 2 != 0) {
            pos--;
        }
        break;
    }
    if (pos != old) {
        *cursor = pos;
        request_bank_zero_sound_event_two();
    }
}
