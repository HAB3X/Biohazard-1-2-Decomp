/* FILE 1 ONLY | menus > inventory map and files > files_and_map_f1.c */
/* File 1's menu loading and drawing: the icon pictures, palette uploads, the files screen sparks, the text window
   texts in both languages, the virus meter start, the item confirm screens, and the list of players the item screen
   cycles through. */

#include "common.h"
#include "capcom/render_state.h"
#include "ctrl_bits.h"
#include "world_state.h"
#include "files_background.h"
#include "thing.h"
#include "object.h"
#include "ver.h"
#include "uiscreen.h"
#include "sce.h"
#include "game.h"
#include "message.h"
#include "collection_f2.h"
#include "gamedecl.h"
#include "inventory_screens_f2.h"
#include "item_msg_bg.h"
#include "caterpillar_init_f1.h"
#include "engine_sound_decls.h"
#include "engine_text_decls.h"
#include "menus_decls.h"
#include "menus_inventory_map_and_files_types.h"
#include "map_state.h"
#include "capcom/lobby_f.h"
#include "player_movement.h"
#include "menus_collection_decls.h"
#include "inventory_map_and_files_f1_decls.h"

#ifdef VERSION_F1_US_V2_00
#define V200_RECORD 0x31E728     /* the record MapData_SaveSnapshot points into on SLUS_207.65 v2.00 */
#endif

extern u8 gOptionsVramKind[16];
extern MapState gMapScreen;


extern u8 gItemRequestRow[];
extern u16 D_00723EA0[];

void place_inventory_cursor(u8 a, u8 *b, s32 c, s32 d, s32 e);


/* The records of a table with a 0x3C stride; the first byte tells whether one is in use. */

extern s8 gItemModelShown[];
extern Slot3C gRoomItems[];
extern u8 D_00389744[];
extern void *gMapData[];
extern u8 gPositionRecords[];
void show_item_use_message(void *p, s32 a);
void Char_PlayVoiceStream(void *p);

void MapData_SaveSnapshot(void *buf);

char *strchr(const char *s, s32 c);
void String_CopyInverted();

/* Loads the menu's two icon pictures (D_0070D9E0 for the item icons, D_0070DA10 for the file icons) into the memory at
   D_00306620 the first time and sets up their image packets, then the files screen background; returns 0 while that
   memory is not ready.
   Games: File 1 only.
   Versions: Japanese. */
s32 load_menu_icon_images(void) {
    s32 buf;

    Movie_SetFullScreenVram();
    if (gOptionsVramKind[0] != 1) {
        return 0;
    }
    if (D_00306620[0] == 0) {
        return 0;
    }
    buf = (D_00306620[0] + 0x3F) / 64 * 64;
    memset(&gMapScreen, 0, sizeof(MapState));
    if (D_0048C00C[0] == 0) {
        gfx_decode_image_dispatch(D_0070D9E0, (void *)buf, 1, 0);
    }
    buf = setup_image_packet_buffers(0, buf, 0x28, gOptionsVramBlock[0]);
    if (D_0048C00C[0] == 0) {
        gfx_decode_image_dispatch(D_0070DA10, (void *)buf, 1, 0);
    }
    setup_file_image_packet_buffers(0, buf, 1, gOptionsVramBlock[0] + 0x600);
    D_0048C00C[0] = 1;
    return load_files_screen_data();
}

/* Appends upload packets for an item icon's palettes, one 16 by 16 block each, and returns the next packet.
   Games: File 1 only.
   Versions: Japanese. */
u32 *append_item_icon_clut_upload_reference(u8 *o, u32 *p) {
    u32 i = 0;
    s32 dbp = *(s32 *)(o + 0x3C);

    for (; i < *(u32 *)(o + 0x14); i++) {
        p = append_gs_image_upload_dma_packet(p, *(u32 *)(o + 0x1C) + (i << 10), dbp, 1, 0, 0, 0, 16, 16);
        dbp += 4;
    }
    return p;
}

/* Appends upload packets for a file's palettes, one 16 by 16 block each, and returns the next packet.
   Games: File 1 only.
   Versions: Japanese. */
u32 *append_file_clut_upload_reference(u8 *o, u32 *p) {
    u32 i = 0;
    s32 dbp = *(s32 *)(o + 0xC8);

    for (; i < *(u32 *)(o + 0xA0); i++) {
        p = append_gs_image_upload_dma_packet(p, *(u32 *)(o + 0xA8) + (i << 10), dbp, 1, 0, 0, 0, 16, 16);
        dbp += 4;
    }
    return p;
}

/* Clears a 0x800-byte record and fills it with a snapshot of the three inventory menu data blocks, the first capped
   at 0x5C0 bytes.
   Games: File 1 only.
   Versions: Japanese. */
void MapData_SaveSnapshot(void *buf) {
    void **blocks;
    Restore *r;

    r = buf; /* match: assigned as its own statement, which keeps the original's register order */
    memset(r, 0, 0x800);
    blocks = gMapData;
    r->len = D_007209A4[0] + 0x80;
    if (r->len >= 0x5C0) {
        r->len = 0x5C0;
    }
#ifdef VERSION_F1_PAL
    /* SLES_515.89 keeps where each copy starts as an offset into the record, as File 2 does. */
    memcpy((u8 *)r + 0x40, blocks[0], r->len);
    r->src0 = (u8 *)0x40;
    memcpy((u8 *)r + 0x600, blocks[6], 0x80);
    r->src1 = (u8 *)0x600;
    memcpy((u8 *)r + 0x680, gPositionRecords, 0x200);
    r->src2 = (u8 *)0x680;
#elif defined(VERSION_F1_US_V2_00)
    /* SLUS_207.65 v2.00 notes where the copies lie in one fixed record in the main program, whatever record it
       fills. */
    memcpy((u8 *)r + 0x40, blocks[0], r->len);
    r->src0 = (u8 *)(V200_RECORD + 0x40);
    memcpy((u8 *)r + 0x600, blocks[6], 0x80);
    r->src1 = (u8 *)(V200_RECORD + 0x600);
    memcpy(r->src2 = (u8 *)r + 0x680, gPositionRecords, 0x200);
    r->src2 = (u8 *)(V200_RECORD + 0x680);
#else
    r->src0 = (u8 *)r + 0x40;
    r->src1 = (u8 *)r + 0x600;
    r->src2 = (u8 *)r + 0x680;
    memcpy(r->src0, blocks[0], r->len);
    memcpy(r->src1, blocks[6], 0x80);
    memcpy(r->src2, gPositionRecords, 0x200);
#endif
}

#ifdef VERSION_F1_US_V2_00
/* SLUS_207.65 v2.00: a record other than the fixed one first has its three places set to its own blocks.
   Games: File 1 only.
   Versions: The USA 2.00 release only. */
void MapData_LoadSnapshot(void *buf) {
    void **blocks;
    Restore *r;
    u8 other;

    other = ((u32)buf == V200_RECORD) ? 0 : 1; /* match: written this way, the test comes out as on the disc */
    r = buf;
    blocks = gMapData;
    if (other == 1) {
        r->src0 = (u8 *)buf + 0x40;
        r->src1 = (u8 *)buf + 0x600;
        r->src2 = (u8 *)buf + 0x680;
    }
    memcpy(blocks[0], r->src0, r->len);
    memcpy(blocks[6], r->src1, 0x80);
    memcpy(gPositionRecords, r->src2, 0x200);
}
#else

/* Copies three blocks of inventory menu data from a record into their work areas.
   Games: File 1 only.
   Versions: Japanese; not in the USA 2.00 release. */
void MapData_LoadSnapshot(Restore *r) {
#ifdef VERSION_F1_PAL
    u32 *h = (u32 *)r; /* the length, then the three offsets */
    u8 *base = (u8 *)r;

    memcpy(gMapData[0], &base[h[1]], h[0]);
    memcpy(D_007209A8[0], &base[h[2]], 0x80);
    memcpy(gPositionRecords, &base[h[3]], 0x200);
#else
    memcpy(gMapData[0], r->src0, r->len);
    memcpy(D_007209A8[0], r->src1, 0x80);
    memcpy(gPositionRecords, r->src2, 0x200);
#endif
}
#endif

/* set_window_text_en: puts a short text into a message window's name line.

   What the player sees: the line of a window that names something. One special case: the text can start with a
   marker line (the fixed text D_0070DBA8, noted as "same time"). The player whose own action brought the window up
   does not see that marker line; everyone else does.
   The "_en" in the name sets it apart from set_window_text_jp (menu_setup_and_item_actions.c), which does the same
   job with other marker texts; "en" for English is our guess.
   When the game runs it: when such a window is filled in.
   In: window, the window to fill; id, the text as stored. The game stores these texts scrambled (every bit of every
   letter flipped), so they cannot be read straight off the disc.
   Out: nothing; window->speaker holds the text.

   Games: File 1 only.
   Versions: Japanese. */
void set_window_text_en(TextWindow *window, char *id) {
    char text[64];      /* the text, unscrambled */
    char line[64];      /* a copy cut off after its first line */
    char *eol;          /* where the first line ends */

    /* Unscramble the text. */
    String_CopyInverted(id, text);
    /* Did this console's player cause it? flagOwner says, for each event in the level, which player set it off
       (player number + 1); D_00360010 holds the number of the event in question. */
    if (gWorldState.flagOwner[D_00360010[0]] == gGamePlayerNo[0] + 1) {
        /* Cut a copy at the end of its first line (0xA is the "new line" character) and compare that line with the
           marker. If it is the marker, keep only what comes after it. */
        strcpy(line, text);
        eol = strchr(line, 0xA);
        if (eol != NULL) {
            *eol = 0;
            if (strcmp(line, D_0070DBA8) == 0) {
                strcpy(window->speaker, strchr(text, 0xA) + 1);
                return;
            }
        }
    }
    strcpy(window->speaker, text);
}

/* Handles the item confirmation screen: confirm applies the item and closes it, cancel closes it; returns 0 on
   cancel and 1 otherwise.
   Games: File 1 only.
   Versions: Japanese. */
s32 run_item_confirm_screen_a(Menu *menu, Choice *c) {
    gItemModelShown[0] = 1;
    if (menu->pressed & 0x20) {
        if (gRoomItems[c->item].used != 0) {
            route_item_notice_to_peers(gGamePlayerNo[0], gUiScreen->sel,
                    c->id, c->item, 0);
            request_bank_zero_sound_event_zero();
        } else {
            request_bank_zero_sound_event_one();
        }
        D_00389744[0]--;
        clear_item_message();
        if (gRoomItems[c->item].used != 0) {
            show_item_use_message(&gPlayers[gUiScreen->sel], 0);
            Char_PlayVoiceStream(&gPlayers[gGamePlayerNo[0]]);
        }
        close_status_menu();
    }
    if (menu->pressed & 0x10) {
        request_bank_zero_sound_event_one();
        D_00389744[0]--;
        clear_item_message();
        return 0;
    }
    return 1;
}

/* Handles the second item confirmation screen: confirm applies the item and closes it, cancel closes it; returns 0
   on cancel and 1 otherwise.
   Games: File 1 only.
   Versions: Japanese. */
s32 run_item_confirm_screen_b(Menu *menu, Choice *c) {
    gItemModelShown[0] = 1;
    if (menu->pressed & 0x20) {
        if (gRoomItems[c->item].used != 0) {
            route_item_notice_to_peers(gGamePlayerNo[0], gUiScreen->sel,
                    c->id, c->item, 1);
            request_bank_zero_sound_event_zero();
        } else {
            request_bank_zero_sound_event_one();
        }
        D_00389744[0]--;
        clear_item_message();
        if (gRoomItems[c->item].used != 0) {
            show_item_use_message(&gPlayers[gUiScreen->sel], 1);
        }
        close_status_menu();
    }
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

   Games: File 1 only.
   Versions: Japanese. File 2's copy is in item_screen_actions_f2.c; it differs only in where two remembered bytes
   are kept. */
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
        D_00389741[0] = gUiScreen->sel;
        D_00389745[0]++;
        D_00389743[0] = 0;
        break;
    case 1:
        /* Step 1: waiting for the answer (o->serverAnswer: 0 none yet, 1 yes, 2 no). */
        D_00389741[0] = gUiScreen->sel;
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
        D_00389741[0] = gUiScreen->sel;
        if (update_item_prompt(o, 0) == 1) {
            clear_answer_and_send_item_message(o, 2, o->pickUpItem);
            gUiScreen->unk310D = 0;
            return 0;
        }
        /* Remember where the cursor is. On the confirm button, show the player's own bag with the cursor on its
           first slot and go to step 3. (D_00723EA0 holds the buttons pressed this frame in the in-game menu.) */
        D_00389743[0] = gItemCursor[0];
        if (D_00723EA0[0] & CTRL_CONFIRM) {
            gUiScreen->sel = gGamePlayerNo[0];
            gUiScreen->cursor = 0;
            gItemCursor[0] = 0;
            gItemRequestRow[0] = 0;
            D_00389745[0]++;
        }
        break;
    case 3:
        /* Step 3: the player's own bag. Move the cursor up to the last slot of the bag, with the cursor sound when
           it moved, and put the cursor picture there. */
        if (move_bounded_byte_cursor(menu, &gUiScreen->cursor, gUiScreen->itemCursor[gUiScreen->sel]) == 1) {
            request_bank_zero_sound_event_two();
        }
        /* match: the original reads the player number before the cursor; the inline makes the call load it first. */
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

/* Returns the next player in the menu's player list (forward when button bit 3 is held, else backward, skipping
   empty entries) after the selected one, or -1 when there is none.
   Games: File 1 only.
   Versions: Japanese. */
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

/* When byte 0 of the menu state is 0: picks the record at 0x1CA0 of the menu state (or gItemCellA when the local
   player's byte 0x54F is not 9), and if its first byte is set draws it with the shared render states and packet
   helpers.
   Games: File 1 only.
   Versions: Japanese. */
void draw_item_screen_item_model(void) {
    u8 buf[592];
    UiScreen *ui = gUiScreen;
    u8 *sel;

    if (ui->unk0 == 0) {
        if (D_0047731F[gGamePlayerNo[0]].v == 9) {
            sel = (u8 *)ui + 0x1CA0;
        } else {
            sel = gItemCellA[0];
        }
        if (sel[0] != 0) {
            flSetRenderState(RS_ZWRITE, 1);
            Sprite2D_FillScreenRect(0, 0);
            Camera_SetFixedView();
            flSetRenderState(RS_TEX_FILTER, 0);
            flSetRenderState(RS_COLOR2, -1);
            flSetRenderState(RS_COLOR, -1);
            flSetRenderState(RS_LIGHT(0), (u32)D_006FFD00);
            flSetRenderState(RS_LIGHT(1), (u32)D_006FFD68);
            flSetRenderState(RS_LIGHT(2), (u32)D_006FFDD0);
            setup_item_preview_model(buf, sel, sel[0x4D] != 0, 0);
            RoomItem_Draw(buf);
            Camera_SendToRenderer();
        }
    }
}
