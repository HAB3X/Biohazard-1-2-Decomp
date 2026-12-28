// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | menus > inventory map and files > menu_draw_player_items_f1.c */
/* How File 1 draws one player's part of the item page. */

#include "common.h"
#include "menu_draw_player_items_f1_decls.h"
#include "enums/character.h"

/* The number of the last picture of the row that shows a player's health. */
#define ICON_HEALTH_LAST 0x78

/* Draws one player's part of the item page: the card with the picture of the character and the state of health, a frame
   for each item slot, a light on the slot the cursor is on and one of another colour on the slot an item goes to, the
   items themselves, and for our own player the extra slot. Yoko's bag, or a player whose items are hidden, takes the
   longer set of frames.
   In: player; panel, the player's place on the page (0 for our own).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Menu_DrawPlayerItems(s32 player, s32 panel) {
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    /* match: the disc's code needs this order of the locals */
    s32 i;
    DrawObjFull *o;
    UiSprite *p;
    UiSprite *light;
    AtlasEntry *e;
    UiSprite s;
    u32 color;
#else
    UiSprite s;
    DrawObjFull *o;
    UiSprite *p;
    UiSprite *light;
    AtlasEntry *e;
    s32 i;
    u32 color;
#endif

    o = &gPlayers[player];
    for (i = 0, p = D_006FEB60; p->id >= 0; i++) {
        s = *p++;
        s.x += D_006FEB30[panel][0];
        s.y += D_006FEB30[panel][1];
        switch (i) {
        case 0:
            color = D_006FEB40[gItemSelection.state[player]];
            break;
        case 1:
            color = -1;
            break;
        case 2:
            if (o->npcModel != 0) {
                continue;
            }
            color = -1;
            s.id += o->character;
            e = &gMenuIcons[s.id];
            s.w = e->w;
            s.h = e->h;
            break;
        case 3:
            s.id += gItemSelection.health[player];
            color = -1;
            if (s.id > ICON_HEALTH_LAST) {
                s.id = ICON_HEALTH_LAST;
            }
            break;
        case 4:
            color = -1;
            s.id += gItemSelection.state[player];
            e = &gMenuIcons[s.id];
            s.w = e->w;
            s.h = e->h;
            break;
        }
        draw_ui_sprites(&s, 1, color);
    }

    /* match: two tests with the same outcome; joined with ||, 4 instructions fewer. */
    if (player != gGamePlayerNo[0] && gPlayerItemsHidden[player] == 1) {
        p = D_006FEC00;
        light = D_006FECE0;
    } else if (o->character == CHARACTER_YOKO && player != gGamePlayerNo[0]) {
        p = D_006FEC00;
        light = D_006FECE0;
    } else {
        p = D_006FEBC0;
        light = D_006FECA0;
    }

    for (i = 0; p->id >= 0; i++, light++) {
        s = *p++;
        s.x += D_006FEBB0[panel][0];
        s.y += D_006FEBB0[panel][1];
        draw_ui_sprites(&s, 1, -1);
        if (gItemPagePart[0] != 1 && gBoxPickEnded[0] != 0 && player == gUiScreen->sel && i == gItemRequestRow[0]) {
            s = *light;
            s.x += D_006FEBB0[panel][0];
            s.y += D_006FEBB0[panel][1];
            draw_ui_sprites(&s, 1, -1);
        }
        if (gItemMessageShown[0] != 0 && player == gUiScreen->sel && i == gBoxTargetRow[0]) {
            s = *light;
            s.x += D_006FEBB0[panel][0];
            s.y += D_006FEBB0[panel][1];
            draw_ui_sprites(&s, 1, TARGET_SLOT_COLOR);
        }
    }

    if (player == gGamePlayerNo[0] && gItemPagePart[0] != 1) {
        if (gBoxPickEnded[0] != 0 && player == gUiScreen->sel && i == gItemRequestRow[0]) {
            draw_ui_sprites(&D_006FEC7C, 1, -1);
        }
        if (gItemMessageShown[0] != 0 && player == gUiScreen->sel && i == gBoxTargetRow[0]) {
            draw_ui_sprites(&D_006FEC7C, 1, TARGET_SLOT_COLOR);
        }
    }

    Menu_DrawPlayerItemGrid(player, panel);

    if (player == gGamePlayerNo[0] && gItemSelecting[0] != 1) {
        draw_ui_sprites(&D_006FEC70, 1, -1);
        if (gItemPagePart[0] == 1) {
            draw_ui_sprites(&D_006FEC7C, 1, -1);
        }
    }
}
