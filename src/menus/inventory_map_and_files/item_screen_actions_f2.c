/* FILE 2 ONLY | menus > inventory map and files > item_screen_actions_f2.c */
/* What the item screen does when the player confirms an item (File 2): the two confirm screens, the pickup request that
   waits for the server, the next player of the list, the item model preview, and two helpers (the files screen's spark
   and the position of a far player). */

#include "uiscreen.h"
#include "common.h"
#include "capcom/render_state.h"
#include "ctrl_bits.h"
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
extern u8 gItemRequestRow[];
extern u16 D_00723EA0[];

void place_inventory_cursor(u8 a, u8 *b, s32 c, s32 d, s32 e);
void Char_PlayVoiceStream(void *p);


/* The records of a table with a 0x3C stride; the first byte tells whether one is in use. */
extern Slot3C gRoomItems[];

/* match: built at the compiler's level 4; at the file's own level most of its code comes out different. */
#pragma push
#pragma optimization_level 4
/* Keeps spark i of the files screen's background inside its box (x 522 to 580, y 334 to 392 on screen): a spark
   that reaches an edge is put back on it and turns round on that axis. Runs every frame for each spark while the files
   screen is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Stores another player's room and position (in game units) in the map's table of remembered positions, with a wait of
   90 frames, so the map can show where they were. It skips the local player and does nothing with no map loaded.
   Runs when another player's update (kind 11) comes in over the network.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* The item screen's confirm question, kind A (giving an item to the chosen player). Confirm hands the
   item over when it is still there (ItemNotice_SendOrShow, last argument 0), with the yes sound, and closes the item
   screen;
   the other player's notice and this character's voice follow. Cancel (pad bit 0x10) closes only the question. Runs
   every frame while the question is up; answers 0 on cancel, else 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 run_item_confirm_screen_a(Menu *menu, Choice *c) {
    gItemModelShown[0] = 1;
    /* Confirm: hand the item over if it is still in the room's table, else the "no" sound. */
    if (menu->pressed & 0x20) {
        if (gRoomItems[c->item].used != 0) {
            ItemNotice_SendOrShow(gGamePlayerNo[0], gUiScreen->sel, c->id, c->item, 0);
            request_bank_zero_sound_event_zero();
        } else {
            request_bank_zero_sound_event_one();
        }
        D_00389744[0]--;
        clear_item_message();
        if (gRoomItems[c->item].used != 0) {
            ItemNotice_ShowCharacterLine(&gPlayers[gUiScreen->sel], 0);
            Char_PlayVoiceStream(&gPlayers[gGamePlayerNo[0]]);
        }
        close_status_menu();
    }
    /* Cancel: back to the item screen. */
    if (menu->pressed & 0x10) {
        request_bank_zero_sound_event_one();
        D_00389744[0]--;
        clear_item_message();
        return 0;
    }
    return 1;
}

/* The item screen's confirm question, kind B: as kind A (run_item_confirm_screen_a), but the functions that hand the
   item over are told 1 at the end of their inputs (kind A tells them 0; what the 1 changes for the player is not known
   yet) and this character says nothing. The item screen runs it (ItemMenu_RunScreen). Runs every frame while the
   question is up; answers 0 on cancel, else 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 run_item_confirm_screen_b(Menu *menu, Choice *c) {
    gItemModelShown[0] = 1;
    /* Confirm: hand the item over if it is still there, else the "no" sound. */
    if (menu->pressed & 0x20) {
        if (gRoomItems[c->item].used != 0) {
            ItemNotice_SendOrShow(gGamePlayerNo[0], gUiScreen->sel, c->id, c->item, 1);
            request_bank_zero_sound_event_zero();
        } else {
            request_bank_zero_sound_event_one();
        }
        D_00389744[0]--;
        clear_item_message();
        if (gRoomItems[c->item].used != 0) {
            ItemNotice_ShowCharacterLine(&gPlayers[gUiScreen->sel], 1);
        }
        close_status_menu();
    }
    /* Cancel: back to the item screen. */
    if (menu->pressed & 0x10) {
        request_bank_zero_sound_event_one();
        D_00389744[0]--;
        clear_item_message();
        return 0;
    }
    return 1;
}

/* run_room_item_take_request: picking an item up off the floor in a game where the items are shared between
   players, so the game must ask before it hands one over.

   What the player sees: after choosing an item lying in the room, a short wait, then the question "pick this item
   up?", then their own bag to choose where the item goes.
   When the game runs it: every frame while that choice is open on the item screen.
   In: menu, the item screen's buttons; c, the choice (c->item is the item on the floor).
   Out: 1 while the choice is still going, 0 when it is over (taken, refused, timed out or cancelled).

   The steps (the step number is kept in D_00389745):
     0  ask: send "I want this item" and start a 20 second timer
     1  wait for the answer; "no" or the timer running out ends the choice
     2  the question "pick this item up?"; backing out tells the others the item is free again
     3  the player's own bag: pick the slot, then the item is taken
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. File 1's copy is in files_and_map_f1.c; it differs only in where two remembered bytes are
   kept. */
s32 run_room_item_take_request(Menu *menu, Choice *c) {
    DrawObjFull *o = &gPlayers[gGamePlayerNo[0]];

    switch (D_00389745[0]) {
    case 0:
        /* Step 0. Note which item the character wants and send the request (kind 1: "I want it"). unk310D is 1
           while a request is open. */
        o->pickUpItem = c->item;
        clear_answer_and_send_item_message(o, 1, o->pickUpItem);
        gUiScreen->unk310D = 1;
        /* The wait is 20 seconds: 0x258 (600) frames when the game draws 30 pictures a second, 0x4B0 (1200) when it
           draws 60. */
        o->timer0 = gOptionsHalfRate[0] ? 0x258 : 0x4B0;
        /* Remember whose bag was on screen, go to step 1, and clear the remembered cursor place. */
        D_0038AE31[0] = gUiScreen->sel;
        D_00389745[0]++;
        D_0038AE33[0] = 0;
        break;
    case 1:
        /* Step 1: waiting for the answer (o->serverAnswer: 0 none yet, 1 yes, 2 no). */
        D_0038AE31[0] = gUiScreen->sel;
        /* An answer to some earlier request does not count: throw it away. */
        if (o->serverAnswer != 0 && o->serverAnswerTo != o->requestId) {
            o->serverAnswer = 0;
        }
        /* Yes: go on to the question (step 2). */
        if (o->serverAnswer == 1) {
            D_00389745[0]++;
        }
        /* Count the timer down. Keep waiting while there is time left and the answer is not "no"; otherwise the
           choice is over. (After a "yes" the wait simply carries on into step 2 next frame.) */
        if (--o->timer0 != 0) {
            if (o->serverAnswer != 2) {
                break;
            }
        }
        return 0;
    case 2:
        /* Step 2: the question "pick this item up?". update_item_prompt runs it and answers 1 when the player
           backed out: then send kind 2 ("I no longer want it") and end the choice. */
        D_0038AE31[0] = gUiScreen->sel;
        if (update_item_prompt(o, 0) == 1) {
            clear_answer_and_send_item_message(o, 2, o->pickUpItem);
            gUiScreen->unk310D = 0;
            return 0;
        }
        /* Remember where the cursor is. On the confirm button, show the player's own bag with the cursor on its
           first slot and go to step 3. (D_00723EA0 holds the buttons pressed this frame in the in-game menu.) */
        D_0038AE33[0] = gItemCursor[0];
        if (D_00723EA0[0] & CTRL_CONFIRM) {
            gUiScreen->sel = gGamePlayerNo[0];
            gUiScreen->cursor = 0;
            gItemCursor[0] = 0;
            gItemRequestRow[0] = 0;
            D_00389745[0]++;
        }
        break;
    case 3:
        /* Step 3: the player's own bag. Move the cursor up or down within the bag (never past its last place), with the
           cursor sound when it moved, and put the cursor picture there. */
        if (move_bounded_byte_cursor(menu, &gUiScreen->cursor, gUiScreen->itemCursor[gUiScreen->sel]) == 1) {
            request_bank_zero_sound_event_two();
        }
        /* match: the original reads the player number before the cursor; this way of writing it does the same. */
        place_inventory_cursor(gUiScreen->cursor, &gUiScreen->cursor, gUiScreen->sel, 0, 0);
        gItemRequestRow[0] = gUiScreen->cursor;
        gItemCursor[0] = gUiScreen->cursor;
        /* Confirm: take the item into that slot (update_item_prompt, mode 1), close the request, and send the
           other players the change to this character's items if there is one to send. */
        if (D_00723EA0[0] & CTRL_CONFIRM) {
            update_item_prompt(o, 1);
            gUiScreen->unk310D = 0;
            if (o->itemEvents != 0) {
                Char_SendUpdate(o, 7);
                o->itemEvents = 0;
            }
            return 0;
        }
        /* Cancel: send kind 2 ("I no longer want it") and end the choice. */
        if (D_00723EA0[0] & CTRL_MENU_CANCEL) {
            clear_answer_and_send_item_message(o, 2, o->pickUpItem);
            gUiScreen->unk310D = 0;
            return 0;
        }
        break;
    }
    /* Still going: call again next frame. */
    return 1;
}

/* Answers the next player in the item screen's list of four after the chosen one: forward when pad bit 8 (right) is
   held, else backward, skipping empty places (0xFF); -1 when there is none. Runs when the player turns to another
   character's items.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 find_next_listed_player(u16 buttons) {
    u8 *selp;
    s32 me;
    UiScreen *s;
    s32 k;
    s32 n;

    s = gUiScreen;
    selp = &s->sel;
    /* Where the chosen player is in the list. */
    for (me = 0; me < 4; me++) {
        if (s->players[me] == *selp) {
            break;
        }
    }
    k = me;
    /* Right: step forward round the list; else step back. */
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

/* Draws the chosen item's 3D model on the item screen, lit by the screen's three lights from a fixed camera: the item
   in the screen's extra cell (the spare place) when the local player's motion is kind 9 (not named yet), else the
   picked cell. It draws nothing while the screen's first state byte is set or the cell is empty. Runs every frame while
   the item screen is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_item_screen_item_model(void) {
    u8 buf[592];
    UiScreen *ui = gUiScreen;
    u8 *sel;

    if (ui->unk0 == 0) {
        if (gPlayers[gGamePlayerNo[0]].motionKind == 9) {
            sel = (u8 *)ui + 0x1CA0;
        } else {
            sel = gItemCellA[0];
        }
        /* Set the drawing up (depth writes, a clear, the fixed camera, the lights), then draw the model. */
        if (sel[0] != 0) {
            flSetRenderState(RS_ZWRITE, 1);
            Sprite2D_FillScreenRect(0, 0);
            Camera_SetFixedView();
            flSetRenderState(RS_TEX_FILTER, 0);
            flSetRenderState(RS_COLOR2, -1);
            flSetRenderState(RS_COLOR, -1);
            flSetRenderState(RS_LIGHT(0), (u32)D_00740B10);
            flSetRenderState(RS_LIGHT(1), (u32)D_00740B78);
            flSetRenderState(RS_LIGHT(2), (u32)D_00740BE0);
            func_006C6850(buf, sel, sel[0x4D] != 0, 0);
            RoomItem_DrawF2(buf);
            Camera_SendToRenderer();
        }
    }
}
