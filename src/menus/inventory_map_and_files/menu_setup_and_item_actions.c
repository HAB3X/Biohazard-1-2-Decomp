// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | menus > inventory map and files > menu_setup_and_item_actions.c */
/* The in-game menu's setup, its sprite drawing and its item action dispatch, the item message, the room message files,
   and the pool of 64 position records (the marks the map shows in its rooms, 8 bytes each).
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "menu_ver.h"
#include "capcom/render_state.h"
#include "world_state.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "message.h"
#include "menus_inventory_map_and_files_decls.h"
#include "shared_types.h"
#include "player_movement.h"
#include "src/engine/memory_cards/save_work.h"
#include "capcom/libc.h"
#include "engine_drawing_decls.h"
#include "menus_inventory_map_and_files_types.h"


typedef struct {
    s16 x0, y0, x1, y1;
    u32 color;
} MenuSpriteBox;

#ifdef VERSION_F2
extern u8 gPlayers[0x8800];
#else
extern u8 gPlayers[0x8700];
#endif
extern u8 *gMapDefinition;
extern u8 gPositionRecords[0x200];
extern u8 (*D_006FFEB0[])(DrawObjFull *o, u8 *a);
void draw_menu_page(void);
void String_CopyInverted();

/* Clears the in-game menu's state (gMenu) and the item notices, points gUiScreen and gMapDefinition at their work
   areas, and sets two game marks to 1: gGame.unk63 (while it is 0 no menu page counts as open, func_006AC490) and
   gGame.unkBC (not named yet). Runs when a game is set up (Game_ClearAllSubsystems) and when the messages are freed
   for the next ones (Msg_ReleaseForNext).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void init_in_game_menu(void) {
    memset(&gMenu, 0, sizeof(gMenu));
    D_00720890[0] = 0;
    gGame.unk63 = 1;
    gGame.unkBC = 1;
    gUiScreen = (UiScreen *)D_00720BF0;
    gMapDefinition = D_00723D28;
    D_00720910[0] = 0;
    D_00720790[0] = 0;
}

/* Takes the item message off the screen: clears its timer and its text. The item screens run it when a question
   closes.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void clear_item_message(void) {
    D_00723EE0[0] = 0;
    D_00723EE4[0] = 0;
}

/* Starts drawing the menu every frame (draw_menu_page is added to the frame's list of drawing jobs) and marks the menu
   page shown; only once until it is taken off again. Runs when the in-game menu opens.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void register_menu_draw(void) {
    if (gMenuDrawRegistered[0] == 0) {
        MenuPage_SetShown(1);
        gMenuDrawRegistered[0] = 1;
        register_unique_render_callback_up(draw_menu_page);
    }
}

#pragma push

#pragma optimize_for_size off

/* Draws n menu sprites in colour: a sprite of kind 0 is a picture from the menu's icon sheet (gMenuIcons; flip mirrors
   it left to right), any other kind a plain box. The menu screens run it every frame for their pieces.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_ui_sprites(UiSprite *s, s32 n, u32 color) {
    /* One pass for each of the n sprites. match: the loop is written with jumps (goto) because only that form
                                           rebuilds the original. */
    u32 tex;
    MenuSpriteBox b;
    SpriteQuad q;
    SpriteQuad *qp;
    SpritePic *d;
    s32 i;

    i = 0;
    goto test;
loop: {
    /* A picture: its texture, then the rectangle from the icon sheet. */
    if (s->kind == 0) {
        d = &gMenuIcons[s->id];
        tex = gMenu.tex[d->tex];
        qp = &q;
        if (tex != 0) {
            set_blend_mode(4, 5);
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
            flSetRenderState(RS_TEX_FILTER, 0);
#else
            flSetRenderState(RS_TEX_FILTER, 0x10000);
#endif
            flSetRenderState(RS_ZWRITE, 0);
            flReloadTexture(1, &tex);
            flSetRenderState(RS_TEXTURE, tex);
            qp->x = s->x;
            qp->y = s->y;
            qp->w = s->w;
            qp->h = s->h;
            qp->color = color;
            if (s->flip) {
                qp->u0 = d->u + d->w - 1;
                qp->u1 = d->u;
                qp->v0 = d->v;
                qp->v1 = d->v + d->h - 1;
            } else {
                /* Not mirrored: the picture as it is. */
                qp->u0 = d->u;
                qp->u1 = d->u + d->w - 1;
                qp->v0 = d->v;
                qp->v1 = d->v + d->h - 1;
            }
            Sprite2D_DrawTexRectScreen(qp);
        }
    } else {
        /* Any other kind: a plain box in the colour. */
        b.x0 = s->x;
        b.y0 = s->y;
        b.x1 = b.x0 + s->w;
        b.y1 = b.y0 + s->h;
        b.color = color;
        Sprite2D_DrawRectScreen(&b);
    }
    i++;
    s++;
}
test:
    if (i < n) {
        goto loop;
    }
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    /* File 2 sets the picture smoothing (RS_TEX_FILTER) back on once, after the sprites. */
    flSetRenderState(RS_TEX_FILTER, 0x10000);
#endif
}

#pragma pop

/* Runs item action i (equip, use, combine and the like, from the table D_006FFEB0) for character o, then sends the
   other players any change it made to the character's items (Char_SendUpdate kind 7). Answers the action's result. Runs
   when the player picks an action on the item screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u8 run_item_action_handler(s32 i, DrawObjFull *o, u8 *a) {
    u8 r = D_006FFEB0[i](o, a);

    if (o->itemEvents != 0) {
        Char_SendUpdate(o, 7);
        o->itemEvents = 0;
    }
    return r;
}

/* NOT USED BY FILE 2: its own is in menus/inventory_map_and_files/files_and_map_f2.c. */
/* For the local player's character only: marks its items as changed (its mark 0x80 of what it did with items) and sets
   gItemsCombined. Runs after a combine.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void mark_own_items_changed(DrawObjFull *o) {
    if ((u8 *)o == &gPlayers[gGame.playerNo * 0x10E0]) {
        o->itemEvents |= 0x80;
        gItemsCombined[0] = 1;
    }
}

/* Clears all 64 position records (the map's marks). Runs when a game is set up (game_setup.c).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void clear_position_records(void) {
    memset(gPositionRecords, 0, sizeof(gPositionRecords));
}

/* Shows an item message: keeps its time v (frames at 60 a second, halved when the game runs at 30) and up to 127 bytes
   of its text. The item actions use it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_item_message(void *src, s32 v) {
    D_00723EE0[0] = v >> gOptions.halfRate;
    memcpy(D_00723EE4, src, 0x80);
    D_00723EE4[0x7F] = 0;
}

/* Answers the scenario's message block (of the four loaded, 4,228 bytes each) whose first byte is id (the callers give
   the scenario number); NULL when none is or nothing is loaded. The item notices and the item screen use it for a
   scenario item's texts.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u8 *find_room_message_block(u8 id) {
    u8 *p = D_0023BFC4;
    s32 i;

    if (p == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; p += MSGBLOCK_SIZE, i++) {
        if (*p == id) {
            return p;
        }
    }
    return NULL;
}

#ifdef VERSION_F2
void decode_ff_xor_message_string(char *text, void *a);
#endif
/* Unscrambles the flipped text from place `from` up to (not including) place `to` of src into a (each byte flipped
   back). The file pages use it for document titles.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void decode_message_text_range(void *a, u8 *src, s32 from, s32 to) {
    char buf[256];
    s32 n = to - from;

    memcpy(buf, src + from, n);
    buf[n] = 0;
#ifdef VERSION_F2
    decode_ff_xor_message_string(buf, a);
#else
    String_CopyInverted(buf, a);
#endif
}

/* Sets a message window's text from a flipped (scrambled) text, in Japanese: when the player has the current story
   mark and the text's first line is a marker line, only the rest of the text is shown, in another pattern. What the
   marker line and the other pattern look like on screen is not known yet. Like set_window_text_en for the other
   language. Runs from LoadingText_Show, which the game calls when it shows a message.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_window_text_jp(TextWindow *window, char *id) {
    char text[128];
    char line[128];
    char *eol;
    char *rest;

#ifdef VERSION_F2
    decode_ff_xor_message_string(id, text);
#else
    String_CopyInverted(id, text);
#endif
    if (gWorldState.flagOwner[D_00360010[0]] == gGamePlayerNo[0] + 1) {
        strcpy(line, text);
        eol = strchr(line, 0xA);
        if (eol != NULL) {
            *eol = 0;
            if (strcmp(line, D_0070DBB8) == 0) {
                rest = strchr(text, 0xA) + 1;
                sprintf(window->text, D_0070DBC8, rest);
                return;
            }
        }
    }
    strcpy(window->text, text);
}

/* Takes one mark off the map: clears the in-use mark (0x80) of the first of the 64 position records with this id in its
   second byte. files_and_map_3.c and item_message_files_f1.c use it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void deactivate_first_position_record(s32 id) {
    u8 *e = gPositionRecords;
    s32 i;

    for (i = 0; i < 64; i++, e += 8) {
        if ((e[0] & 0x80) && e[1] == id) {
            e[0] &= 0x7F;
            return;
        }
    }
}

/* Texts this file uses.
   Games: File 2 only.
   Versions: Japanese. */
#ifdef VERSION_F2
char D_0070DBB8[] = "\201b\201@\223\257\216\236\215\217";   /* ｜　同時刻: at the same time */
/* Games: File 2 only.
   Versions: Japanese. */
char D_0070DBC8[] = "\201b%s";   /* ｜%s: a bar before the text */
#endif
