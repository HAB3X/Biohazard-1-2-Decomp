// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > menu_load_player_items_f2.c */
/* How File 2 fills the item page of a player. */

#include "common.h"
#include "menu_load_player_items_f2.h"

/* Fills a cell from its item: its words, what it can do, and whether it is marked; then `rest`. */
#define FILL_CELL(c, rest) \
    fill_item_cell_text(&gRoomItems[c->itemId], c); \
    info = ItemSlot_GetInfo(c->itemId); \
    if (info == NULL) { \
        c->present = 0; \
    } else { \
        c->flags = info->flags; \
        c->unk4F = info->unkC; \
        c->loadKind = info->loadKind; \
        c->present |= (u8)(((u8)(c->icon != NULL ? c->icon[2] : 0) & 1) << 7); \
        rest \
    }

/* Fills the cells of a player's page with the items carried: the name of the character, each item with its picture,
   how many cells there are, and which item is in hand. Someone who has left shows what was kept of them.
   File 2 only. */
void Menu_LoadPlayerItems(UiScreen *s, s32 player, s32 a) {
    s32 n;
    ItemInfo *info;
    s16 *handOut;
    s16 *handOut2;
    ItemCarrier *p;
    InvCell *c;

    if (a == 1) {
        memset(s, 0, sizeof(UiScreen));
        s->sel = player;
        player = s->sel;
    }
    p = &gPlayers[player];
    gUiScreen->names[player][0] = 0;
    n = find_npc_model_name_index(D_47C8F8[player].v - 1);
    if (n >= 0) {
        strcpy(gUiScreen->names[player], get_alternate_character_name(n));
    }
    c = s->items[player];
    s->handItem[player] = -1;
    if (player != D_4912BD[0] && (p->flags & 0x70)) {
        gPlayerItemsHidden[player] = 1;
        gUiScreen->itemCount[player] = 8;
        for (n = 0; n < gUiScreen->itemCount[player]; n++, c++) {
            c->present = gWorldState.kept[player][n] != 0;
            if (c->present == 0) {
                memset(c, 0, sizeof(InvCell));
            } else {
                c->itemId = gWorldState.kept[player][n];
                FILL_CELL(c, ;)
            }
        }
    } else {
        gPlayerItemsHidden[player] = 0;
        if (player != D_4912BD[0] && p->character == 6) {
            gUiScreen->itemCount[player] = 8;
            handOut = &s->handItem[player];
            for (n = 0; n < gUiScreen->itemCount[player]; n++, c++) {
                if (n < 4) {
                    c->present = p->slots[n] != 0;
                } else {
                    c->present = p->slots[n + 1] != 0;
                }
                if (c->present == 0) {
                    memset(c, 0, sizeof(InvCell));
                } else {
                    if (n < 4) {
                        c->itemId = p->slots[n];
                    } else {
                        c->itemId = p->slots[n + 1];
                    }
                    FILL_CELL(c, if (c->itemId == p->inHand) { *handOut = p->inHand; })
                }
            }
        } else {
            gUiScreen->itemCount[player] = 4;
            handOut2 = &s->handItem[player];
            for (n = 0; n < gUiScreen->itemCount[player]; n++, c++) {
                c->present = p->slots[n] != 0;
                if (c->present == 0) {
                    memset(c, 0, sizeof(InvCell));
                } else {
                    c->itemId = p->slots[n];
                    FILL_CELL(c, if (c->itemId == p->inHand) { *handOut2 = p->inHand; })
                }
            }
        }
    }
    load_storage_cells(p);
}
