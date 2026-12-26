/* FILE 2 ONLY | menus > inventory map and files > inventory_drawing_f2.c */
/* Draws File 2's item screen (the inventory): draw_inventory_screen draws everything (backdrop, player tabs, lists,
   buttons, counts, the virus percent); draw_item_counts and draw_item_count_digits draw the counts,
   draw_item_atlas_icon one item icon. combine_selected_items also lives here: it reacts to Item_Combine's answer when
   the player combines two items. Positions are screen pixels (640 wide).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/render_state.h"
#include "inventory_screens_f2.h"
#include "ver.h"
#include "thing.h"
#include "options.h"
#include "uiscreen.h"
#include "object.h"
#include "sprite2d.h"
#include "actor_step.h"
#include "partner_ai.h"
#include "ui_page_cb.h"
#include "engine_sound_decls.h"
#include "shared_decls.h"
#include "menus_inventory_map_and_files_types.h"
#include "enemy_ai.h"
#include "game_player_decls.h"
#include "inventory_map_and_files_f2_decls.h"
#include "cnf_work_f2_externs.h"
#include "game_items_inventory_decls.h"
#include "enums/character.h"



extern s16 D_006FEDC0[];
extern s16 D_006FEDC2[];
void mark_own_items_changed(DrawObjFull *o);
s32 Sprite2D_DrawTexRectScreen(Sprite2D *s);
extern u8 gItemSelecting[];
extern UiSprite D_006FEA80[];
extern UiSprite D_006FE9F0[];
extern UiSprite D_006FEAD0[];
extern UiSprite D_006FEDE0[];
extern AtlasEntry gMenuIcons[];
extern u8 D_00720B80[];
extern u8 gItemModelShown[];
extern s16 D_0023B208;
s32 item_shows_count(u32 flags, u16 content);
void draw_held_item_marker(s32 n);
s32 count_sprites(UiSprite *s);
void Menu_DrawPlayerItems(s32 player, s32 slot);
void send_item_icon_packets(void);
void Menu_DrawItemPageText(void);
void draw_item_message(void);
s32 sprintf(u8 *buf, u8 *fmt, ...);
void draw_ui_sprites(UiSprite *s, s32 n, u32 color);

/* Draws a row of digit pictures (10 by 16 pixels each) from a string of digits, skipping leading zeros; an all-zero
   string still draws one zero. D_006FEDC0 and D_006FEDC2 hold the row's x and y for each list place idx.
   draw_item_counts uses it every frame while the item screen is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_item_count_digits(s32 idx, s8 *digits) {
    UiSprite s;
    s32 started;

    s.id = 0x65;
    s.kind = 0;
    s.flip = 0;
    s.x = D_006FEDC0[idx * 2];
    s.y = D_006FEDC2[idx * 2];
    started = 0;
    s.w = 10;
    s.h = 16;
    /* One picture a digit, 10 pixels apart, from the first digit that is not 0. */
    while (*digits != 0) {
        if (started != 0 || *digits != 0x30) {
            started = 1;
            s.id = (s8)(s32)*digits + 0x35;
            draw_ui_sprites(&s, 1, -1);
        }
        digits++;
        s.x += 10;
    }
    /* All zeros: one 0 in the last place. */
    if (started == 0) {
        s.x -= 10;
        s.id = 0x65;
        draw_ui_sprites(&s, 1, -1);
    }
}

/* Draws one item icon from the item icon sheet (texture 0x2604: five icons a row, 48 pixels square), n icons wide, at
   (x, y); mode 1 draws it solid, any other mode half see-through. Runs every frame while the item screen shows the
   icon.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_item_atlas_icon(u32 id, s32 b, s32 n, s32 x, s32 y, s32 mode) {
    Sprite2D s;
    s32 tex;

    tex = rescache_lookup_current(0x2604);
    if (tex != 0) {
        flReloadTexture(1, &tex);
        flSetRenderState(RS_TEXTURE, tex);
        if (mode == 1) {
            s.color = -1;
        } else {
            s.color = 0x80FFFFFF;
        }
        s.x = x;
        s.y = y;
        s.w = n * 0x30;
        s.h = 0x30;
        s.u0 = (id % 5) * 0x30;
        s.v0 = (id / 5) * 0x30;
        s.u1 = s.u0 + 0x30;
        s.v1 = s.v0 + 0x30;
        Sprite2D_DrawTexRectScreen(&s);
    }
}

#ifdef NON_MATCHING /* combine_selected_items: 121 instructions for 127: the game reads the selected slot D_0038AE32
   again for each use; that came only from declaring it volatile, and nothing shows it is */
/* Combines the item in *slot with the one in the chosen storage slot and acts on Item_Combine's answer: 0 they do not
   combine (the error sound); 1 both stay (the other players are told); 2 the slot's item is used up; 3 the stored item
   is used up. An item in hand that was used up is put away, the items are tidied and the other players are told. Runs
   when the player confirms a combine on the item screen.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void combine_selected_items(DrawObjFull *o, u8 *slot) {
    o->itemA = *slot;
    o->itemB = o->extraItems[D_0038AE32[0]];
    switch (Item_Combine(*slot, o->extraItems[D_0038AE32[0]])) {
    case 0:
        /* 0: they do not combine. */
        request_bank_zero_sound_event_three();
        break;
    case 1:
        /* 1: a result that keeps both. */
        play_bank_sound_default(5, 0);
        mark_own_items_changed(o);
        if (o->itemEvents != 0) {
            Char_SendUpdate(o, 7);
            o->itemEvents = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    case 2:
        /* 2: the slot's item is used up; the stored item moves to the spare place (cell 28, the one beside the bag). */
        play_bank_sound_default(5, 0);
        if (*slot == o->handItem) {
            ItemSlot_PutAway(*slot);
            o->handItem = 0;
            o->weaponKind = 0;
        }
        *slot = 0;
        o->extraItems[0x1C] = o->extraItems[D_0038AE32[0]];
        o->extraItems[D_0038AE32[0]] = 0;
        Char_TidyItems(o);
        mark_own_items_changed(o);
        if (o->itemEvents != 0) {
            Char_SendUpdate(o, 7);
            o->itemEvents = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    case 3:
        /* 3: the stored item is used up; the slot's item moves to the spare place. */
        play_bank_sound_default(5, 0);
        if (o->extraItems[D_0038AE32[0]] == o->handItem) {
            ItemSlot_PutAway(o->handItem);
            o->handItem = 0;
            o->weaponKind = 0;
        }
        o->extraItems[D_0038AE32[0]] = 0;
        if (slot != &o->extraItems[0x1C]) {
            o->extraItems[0x1C] = *slot;
            *slot = 0;
        }
        Char_TidyItems(o);
        mark_own_items_changed(o);
        if (o->itemEvents != 0) {
            Char_SendUpdate(o, 7);
            o->itemEvents = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    }
}
#endif

/* Draws the whole item screen while a player's items are shown: the backdrop pieces (the two player-coloured ones half
   see-through), each listed player's tab, the action buttons, the item icons, the counts, the item message, the virus
   percent, and the item model when one is shown. Runs every frame while the item screen is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_inventory_screen(void) {
    UiSprite s;
    s32 i;
    UiSprite *p;
    s16 *pw;
    s16 *ph;
    AtlasEntry *e;
    s32 n;
    UiSprite *q;

    if (gUiScreen->sel != 0xFF) {
        p = D_006FEA80;
        i = 0;
        pw = &s.w;
        ph = &s.h;
        /* The five backdrop pieces; pieces 3 and 4 take this player's colour. */
        for (; i < 5; i++) {
            s = *p++;
            if (i == 3 || i == 4) {
                s.id += D_00720B80[gGamePlayerNo[0] + 0x49];
                e = &gMenuIcons[s.id];
                *pw = e->w;
                *ph = e->h;
                draw_ui_sprites(&s, 1, 0x80FFFFFF);
            } else {
                draw_ui_sprites(&s, 1, -1);
            }
        }
        /* The other backdrop lists; the last piece of the second list moves across to a place the game keeps. */
        draw_ui_sprites(D_006FE9F0, count_sprites(D_006FE9F0), -1);
        q = D_006FEAD0;
        n = count_sprites(q) - 1;
        draw_ui_sprites(q, n, -1);
        q += n;
        s = *q;
        s.x = D_0023B208;
        draw_ui_sprites(&s, 1, -1);
        draw_ui_sprites(D_006FEDE0, 1, -1);
        /* Each listed player's tab, then the rest of the screen. */
        for (i = 0; i < 4; i++) {
            if (gUiScreen->players[i] != 0xFF) {
                Menu_DrawPlayerItems(gUiScreen->players[i], i);
            }
        }
        draw_item_action_buttons();
        send_item_icon_packets();
        draw_item_counts(gGamePlayerNo[0]);
        Menu_DrawItemPageText();
        draw_item_message();
        Inventory_DrawVirusPercent();
        if (gItemModelShown[0] != 0) {
            draw_item_screen_item_model();
        }
    }
}

/* Draws, for the local player, the count beside each listed item that shows one (and beside the spare place), and the
   mark on the item in hand. While the selection mode is on (gItemSelecting), it draws the counts of the list after the
   spare place instead; for Cindy, how many items are in each of her three groups of nine. Runs every frame while the
   item screen is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_item_counts(s32 player) {
    InvCell *c;
    s32 i;
    DrawObjFull *o;
    s32 j;
    s32 n;
    s32 held;
    u8 buf[16];

    if (player == gGamePlayerNo[0]) {
        o = &gPlayers[player];
        /* The player's own list, then the spare place. */
        if (gItemSelecting[0] == 0) {
            c = (InvCell *)((u8 *)gUiScreen + player * 0x720 + 0x20);
            for (i = 0; i < gUiScreen->itemCursor[player]; i++, c++) {
                if (c->present != 0) {
                    if (item_shows_count(c->flags, c->content) == 1) {
                        sprintf(buf, D_00755218, c->count);
                        draw_item_count_digits(i, (s8 *)buf);
                    }
                    held = o->handItem;
                    if (held != 0 && c->id == (u8)held) {
                        draw_held_item_marker(i);
                    }
                }
            }
            c = (InvCell *)((u8 *)gUiScreen + 0x1D38);
            if (c->present != 0) {
                if (item_shows_count(c->flags, c->content) == 1) {
                    sprintf(buf, D_00755218, c->count);
                    draw_item_count_digits(i, (s8 *)buf);
                }
                held = o->handItem;
                if (held != 0 && c->id == (u8)held) {
                    draw_held_item_marker(i);
                }
            }
        } else {
            /* Choosing: Cindy's three groups, or else the chosen list. */
            c = (InvCell *)((u8 *)gUiScreen + 0x1D38);
            c++;
            if (o->character == CHARACTER_CINDY) {
                j = 0;
                n = 0;
                do {
                    for (i = 0; i < 9; i++, c++) {
                        if (c->present != 0) {
                            n++;
                        }
                    }
                    if (n != 0) {
                        sprintf(buf, D_00755218, n);
                        draw_item_count_digits(j, (s8 *)buf);
                    }
                    j++;
                    n = 0;
                } while (j < 3);
                return;
            }
            for (i = 0; i < gUiScreen->itemCursor[player]; i++, c++) {
                if (item_shows_count(c->flags, c->content) == 1) {
                    sprintf(buf, D_00755218, c->count);
                    draw_item_count_digits(i, (s8 *)buf);
                }
                held = o->handItem;
                if (held != 0 && c->id == (u8)held) {
                    draw_held_item_marker(i);
                }
            }
        }
    }
}
