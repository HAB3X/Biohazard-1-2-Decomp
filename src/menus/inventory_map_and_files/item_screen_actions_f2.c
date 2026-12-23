/* FILE 2 ONLY | menus > inventory map and files > item_screen_actions_f2.c */
/* What the item screen does when the player confirms an item (File 2): the two confirm screens, the pickup request that
   waits for the server, the next player of the list, the item model preview, and two helpers (the files screen's spark
   and the position of a far player). */

#include "uiscreen.h"
#include "common.h"
#include "files_background.h"
#include "inventory_screens_f2.h"
#include "object.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "caterpillar_init_f1.h"
#include "engine_sound_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "menus_inventory_map_and_files_types.h"
#include "capcom/lobby_f.h"
#include "player_movement.h"
#include "menus_collection_decls.h"

extern FilesBackground *gFilesBackground;

/* Keeps one of the files screen's sparks inside the box x 522..580, y 334..392 and flips its velocity on the side it
   hit. */
void bounce_spark_in_box(s32 i);

typedef struct {
    u8 pad0[0x74];
    u8 room[4];
    s32 wait[4];
    f32 x[4];
    f32 y[4];
    f32 z[4];
} ItemScreenActionsFarPlayers;
extern ItemScreenActionsFarPlayers *gMapDefinition;
extern u8 D_00720B8C[];
extern u16 D_00723EA0[];

void place_inventory_cursor(s32 a, u8 *b, u8 c, s32 d, s32 e);
void Char_PlayVoiceStream(void *p);


/* The records of a table with a 0x3C stride; the first byte tells whether one is in use. */
extern Slot3C gRoomItems[];

/* Returns v.
   File 2 only. */
static inline u32 U8Val(u8 v) {
    return v;
}

/* match: level 4 for this function: at the file's level 53 of its 65 instructions differ and it is 4 longer. */
#pragma push
#pragma optimization_level 4
/* Keeps spark i of the files background inside its box: a spark that reaches an edge is put back on it and turns
   round on that axis.
   File 2 only. */
void bounce_spark_in_box(s32 i) {
    FilesBackground *bg = gFilesBackground;

    if (bg->pos[i].x <= 522.0f) {
        bg->pos[i].x = 522.0f;
        bg->vel[i].x *= -1.0f;
    }
    if (bg->pos[i].y <= 334.0f) {
        bg->pos[i].y = 334.0f;
        bg->vel[i].y *= -1.0f;
    }
    if (!(bg->pos[i].x < 580.0f)) {
        bg->pos[i].x = 580.0f;
        bg->vel[i].x *= -1.0f;
    }
    if (!(bg->pos[i].y < 392.0f)) {
        bg->pos[i].y = 392.0f;
        bg->vel[i].y *= -1.0f;
    }
}
#pragma pop

/* Stores another player's room and position in the table of remembered positions with a 90-frame wait (the map shows
   it).
   File 2 only. */
void remember_far_player_position(s32 p) {
    DrawObjFull *o;

    if (p != gGamePlayerNo[0] && gMapDefinition != NULL) {
        o = &gPlayers[p];
        gMapDefinition->room[p] = o->room;
        gMapDefinition->x[p] = o->pos[0];
        gMapDefinition->y[p] = o->pos[1];
        gMapDefinition->z[p] = o->pos[2];
        gMapDefinition->wait[p] = 0x5A;
    }
}

/* Item confirm screen, kind A (the item screen asks it for the first of the two kinds of confirmation; the one that
   also refreshes the local player's notice): confirm sends the item to the selected player and closes the screen,
   cancel just closes it. Returns 0 on cancel and 1 otherwise.
   File 2 only. */
s32 run_item_confirm_screen_a(UiScreen *scr, Choice *c) {
    D_00723F94[0] = 1;
    if (scr->pad & 0x20) {
        if (gRoomItems[c->item].used != 0) {
            func_00660390(gGamePlayerNo[0], gUiScreen->sel, c->id, c->item, 0);
            request_bank_zero_sound_event_zero();
        } else {
            request_bank_zero_sound_event_one();
        }
        D_00389744[0]--;
        clear_item_message();
        if (gRoomItems[c->item].used != 0) {
            func_006BCD40(&gPlayers[gUiScreen->sel], 0);
            Char_PlayVoiceStream(&gPlayers[gGamePlayerNo[0]]);
        }
        close_status_menu();
    }
    if (scr->pad & 0x10) {
        request_bank_zero_sound_event_one();
        D_00389744[0]--;
        clear_item_message();
        return 0;
    }
    return 1;
}

/* Item confirm screen, kind B: like kind A but with the helper's last argument 1 and no refresh of the local player's
   notice. Returns 0 on cancel and 1 otherwise.
   File 2 only. */
s32 run_item_confirm_screen_b(UiScreen *scr, Choice *c) {
    D_00723F94[0] = 1;
    if (scr->pad & 0x20) {
        if (gRoomItems[c->item].used != 0) {
            func_00660390(gGamePlayerNo[0], gUiScreen->sel, c->id, c->item, 1);
            request_bank_zero_sound_event_zero();
        } else {
            request_bank_zero_sound_event_one();
        }
        D_00389744[0]--;
        clear_item_message();
        if (gRoomItems[c->item].used != 0) {
            func_006BCD40(&gPlayers[gUiScreen->sel], 1);
        }
        close_status_menu();
    }
    if (scr->pad & 0x10) {
        request_bank_zero_sound_event_one();
        D_00389744[0]--;
        clear_item_message();
        return 0;
    }
    return 1;
}

/* Online pickup of a room item (step 0 asks the server for the chosen item, 1 waits for the answer or the timeout, 2
   and 3 let the player pick the slot to put it in). Returns 0 when it ends and 1 while it runs.
   File 2 only. */
s32 run_room_item_take_request(UiScreen *scr, Choice *c) {
    DrawObjFull *o = &gPlayers[gGamePlayerNo[0]];

    switch (D_00389745[0]) {
    case 0:
        o->pickUpItem = c->item;
        clear_answer_and_send_item_message(o, 1, o->pickUpItem);
        gUiScreen->unk310D = 1;
        o->timer0 = gOptionsHalfRate[0] ? 0x258 : 0x4B0;
        D_0038AE31[0] = gUiScreen->sel;
        D_00389745[0]++;
        D_0038AE33[0] = 0;
        break;
    case 1:
        D_0038AE31[0] = gUiScreen->sel;
        if (o->serverAnswer != 0 && o->serverAnswerTo != o->requestId) {
            o->serverAnswer = 0;
        }
        if (o->serverAnswer == 1) {
            D_00389745[0]++;
        }
        if (--o->timer0 != 0) {
            if (o->serverAnswer != 2) {
                break;
            }
        }
        return 0;
    case 2:
        D_0038AE31[0] = gUiScreen->sel;
        if (update_item_prompt(o, 0) == 1) {
            clear_answer_and_send_item_message(o, 2, o->pickUpItem);
            gUiScreen->unk310D = 0;
            return 0;
        }
        D_0038AE33[0] = D_00389740[0];
        if (D_00723EA0[0] & 0x20) {
            gUiScreen->sel = gGamePlayerNo[0];
            gUiScreen->cursor = 0;
            D_00389740[0] = 0;
            D_00720B8C[0] = 0;
            D_00389745[0]++;
        }
        break;
    case 3:
        if (move_bounded_byte_cursor(scr, &gUiScreen->cursor, gUiScreen->itemCursor[gUiScreen->sel]) == 1) {
            request_bank_zero_sound_event_two();
        }
        /* match: the original reads the player number before the cursor; the inline makes the call load it first. */
        place_inventory_cursor(gUiScreen->cursor, &gUiScreen->cursor, U8Val(gUiScreen->sel), 0, 0);
        D_00720B8C[0] = gUiScreen->cursor;
        D_00389740[0] = gUiScreen->cursor;
        if (D_00723EA0[0] & 0x20) {
            update_item_prompt(o, 1);
            gUiScreen->unk310D = 0;
            if (o->itemEvents != 0) {
                Char_SendUpdate(o, 7);
                o->itemEvents = 0;
            }
            return 0;
        }
        if (D_00723EA0[0] & 0x10) {
            clear_answer_and_send_item_message(o, 2, o->pickUpItem);
            gUiScreen->unk310D = 0;
            return 0;
        }
        break;
    }
    return 1;
}

/* Returns the next player in the menu's player list after the selected one (forward when pad bit 8 is held, else
   backward, skipping empty entries), or -1 when there is none.
   File 2 only. */
s32 find_next_listed_player(u16 buttons) {
    u8 *selp;
    s32 me;
    UiScreen *s;
    s32 k;
    s32 n;

    s = gUiScreen;
    selp = &s->sel;
    for (me = 0; me < 4; me++) {
        if (s->players[me] == *selp) {
            break;
        }
    }
    k = me;
    if (buttons & 8) {
        for (n = 0; n < 4; n++) {
            k = (k + 1) & 3;
            if (k == me) {
                break;
            }
            if (s->players[k] != 0xFF) {
                return s->players[k];
            }
        }
    } else {
        for (n = 0; n < 4; n++) {
            k = (k - 1) & 3;
            if (k == me) {
                break;
            }
            if (s->players[k] != 0xFF) {
                return s->players[k];
            }
        }
    }
    return -1;
}

/* While byte 0 of the work block is 0, draws the model of the selected item: the screen's extra cell when the
   local player's motion kind is 9, else the cell D_00720B84 points at, when that cell is in use.
   File 2 only. */
void draw_item_screen_item_model(void) {
    u8 buf[592];
    UiScreen *ui = gUiScreen;
    u8 *sel;

    if (ui->unk0 == 0) {
        if (gPlayers[gGamePlayerNo[0]].motionKind == 9) {
            sel = (u8 *)ui + 0x1CA0;
        } else {
            sel = D_00720B84[0];
        }
        if (sel[0] != 0) {
            flSetRenderState(0x6C, (void *)1);
            Sprite2D_FillScreenRect(0, 0);
            Camera_SetFixedView();
            flSetRenderState(0x63, 0);
            flSetRenderState(0x67, (void *)-1);
            flSetRenderState(0xE, (void *)-1);
            flSetRenderState(0x5A, D_00740B10);
            flSetRenderState(0x5B, D_00740B78);
            flSetRenderState(0x5C, D_00740BE0);
            func_006C6850(buf, sel, sel[0x4D] != 0, 0);
            RoomItem_DrawF2(buf);
            Camera_SendToRenderer();
        }
    }
}
