/* FILE 2 ONLY | online > game session > aq_items_f2.c */
/* NETAQ.BIN (File 2 only), during an online game: File 2's own copies and extras for two tables. The room player table
   lists, for each of the map's 128 rooms, the players in it (up to four; 0xFF is an empty place). The match player
   slots (aq_shop.h) hold the four players of the match, with their user ids, handles (on-screen names) and states, for
   the results screen. A slot is found by a code: when the code's low 12 bits are not zero they are the slot's own code;
   when they are zero, the slot is found by the player number in the code's top 4 bits.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "aq_shop.h"
#include "netwk_lobby_screens.h"
#include "enemy_ai.h"
#include "gamedecl.h"
#include "ui_page_cb.h"
#include "online_game_session_decls.h"
#include "online_game_session_f2_decls.h"
#include "aq_items_f2_decls.h"




/* Moves player a into room row of the map. The third number (on) picks the job. With 0 it only tells the other
   consoles: when a is this console's player and is in a room (the player's room number, D_00476FB2, is under 128), it
   sends message 4 (8 bytes: "this player is in this room"). Else, on the host only (D_00825CF5 is 1 there), it puts a
   in the room's first empty place in the working room table (D_00825410) and takes a out of every other room, closing
   the gap. Runs when a room message comes from another console (dispatch_received_gameplay_message) and from
   repeat_room_announcement. File 1's copy is in aq_msg.c.
   Games: File 2 only.
   Versions: Japanese. */
void func_007D3170(int a, int row, int on) {
    u8 m[16];
    s32 i;
    s32 k;
    u8 *p;
    u8 *q;
    u8 *s;
    u8 id;

    if (a < 4) {
        /* Tell the others which room this console's player is in. */
        if (on == 0) {
            u16 v = *(u16 *)D_00476FB2[a];

            if (v < 0x80 && a == gGamePlayerNo[0]) {
                m[0] = 4;
                m[1] = 8;
                m[2] = gGamePlayerNo[0];
                m[3] = 4;
                m[4] = 0;
                m[5] = gGamePlayerNo[0];
                m[6] = v;
                m[7] = 0;
                enqueue_outgoing_net_message(7, m, 0, 4);
            }
        } else if (D_00825CF5[0] != 0) {
            /* The host: already listed in that room, nothing to do. */
            /* Code note: the order of these first settings is the one that rebuilds the original. */
            for (i = 0, id = a, p = D_00825410[row], q = p; i < 4; i++, q++) {
                if (*q == id) {
                    return;
                }
            }
            /* Put the player in the room's first empty place. */
            for (i = 0; i < 4; i++, p++) {
                if (*p == 0xFF) {
                    *p = a;
                    break;
                }
            }
            /* Every other room (128 rooms of 4 places) that lists the player: take it out and move the rest up. */
            for (q = D_00825410[0], i = 0; i < 512; i++, q++) {
                if (i / 4 != row && *q == id) {
                    s = D_00825410[i / 4];
                    for (k = 0; k < 4; k++, s++) {
                        if (*s == id) {
                            break;
                        }
                    }
                    for (; k < 3; k++, s++) {
                        s[0] = s[1];
                    }
                    *s = 0xFF;
                }
            }
        }
    }
}

/* Answers the first player listed in the room table (gRoomPlayers) for the room this console's player is in
   (gOptionsRoom, the room we are in; the table gives each of the 128 rooms its four players). 0 when the room has none
   or the player is in no room; player 0 also answers 0. Called when a room's announcement is repeated
   (repeat_room_announcement).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 get_room_first_player(void) {
    u16 id = gOptionsRoom[0];
    u8 r;

    if (id >= 0x80) {
        return 0;
    }
    r = gRoomPlayers[id][0];
    if (r == 0xFF) {
        return 0;
    }
    return r;
}

/* Each frame of an online game: on the host, while gGame's byte 0x28 (a mark not known yet) is clear and the game runs
   (gGame's first byte is 2), when get_room_first_player answers 0 (no player is listed first in our player's room, or
   player 0 is), it tells the others which room our player is in (func_007D3170) once every 60 frames (2 seconds, at 30
   a second; D_0024B528 counts them down). On the host with that mark clear but the game not in state 2, it does nothing
   and keeps the count. In any other case the count is reset to 0. The online session's frame step (func_00821D60) runs
   it, after the room list changes are sent.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void repeat_room_announcement(void) {
    if (D_00825CF5[0] != 0 && gGame[0x28] == 0) {
        if (gGame[0] != 2) {
            return;
        }
        if (get_room_first_player() == 0) {
            if (D_0024B528 == 0) {
                func_007D3170(gGamePlayerNo[0], gOptionsRoom[0], 0);
                D_0024B528 = 0x3C;
            } else {
                D_0024B528--;
            }
            return;
        }
    }
    if (D_0024B528 != 0) {
        D_0024B528 = 0;
    }
}

/* Answers 1 when one of the four match player places in use (the players of this online match) holds the code; the
   results text then reads that place's values. Else 0. A code is a 2-byte number in two parts: its top hex digit (0 to
   15) is a player number, the other three (0 to 4,095) an item number. When the item part is not 0, the place's code
   must equal its last two hex digits (0 to 255).

   For a code whose item part is 0 it looks for the player named by the top digit but answers 0 whether it finds one or
   not (the original code is built this way). Its sibling MatchPlayer_GetNamesByCode answers 1 for the same test, so the
   original may have wanted 1 here; that is not proven, so it is not marked as a bug. Called when the result lines are
   written after an online game.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 MatchPlayer_HasCode(u16 code) {
    s8 player = (code & 0xF000) >> 12;
    u16 item = code & 0xFFF;
    s32 i;

    if (item == 0) {
        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded == 0 && player == lbShop[i].id && lbShop[i].used != 0) {
                return 0;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded != 0 && (s8)item == lbShop[i].code && lbShop[i].used != 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* Copies the user id (8 bytes) and handle (the name the player goes by online, 16 bytes) of the match player place (one
   of the four players of this online match) in use found by code (by player number id when code is 0) into name and
   second. Answers 1 when it found one, else 0. The online results screen (ResultScreen_RunOnline) uses it to show each
   player's names.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 MatchPlayer_GetNamesByCode(s32 id, s32 code, void *name, void *second) {
    s32 i;

    if ((u16)code == 0) {
        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded == 0 && (s8)id == lbShop[i].id && lbShop[i].used != 0) {
                memcpy(name, lbShop[i].name, MATCH_NAME_LEN);
                memcpy(second, lbShop[i].handle, 0x10);
                return 1;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded != 0 && (s8)code == lbShop[i].code && lbShop[i].used != 0) {
                memcpy(name, lbShop[i].name, MATCH_NAME_LEN);
                memcpy(second, lbShop[i].handle, 0x10);
                return 1;
            }
        }
    }
    return 0;
}

/* Writes state into every match player place in use found by code (by player number id when code is 0). After an online
   game the results code (Results_AddToSystemSave) stores there whether each player can still be shown
   (can_show_player).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void MatchPlayer_SetStateByCode(s32 state, u16 code, s32 id) {
    s32 i;

    if (code == 0) {
        s32 want = (s8)id;
        s32 k = (s8)state;

        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded == 0 && want == lbShop[i].id && lbShop[i].used != 0) {
                lbShop[i].state = k;
            }
        }
    } else {
        s32 want = (s8)code;
        s32 k = (s8)state;

        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded != 0 && want == lbShop[i].code && lbShop[i].used != 0) {
                lbShop[i].state = k;
            }
        }
    }
}

/* Answers the state of the match player place in use found by code (by player number id when code is 0): whether the
   player can still be shown, as MatchPlayer_SetStateByCode stored it; 0 when there is none. The battle result code
   (BattleResult_RecordF2) asks it. Called when the result of an online game is reported.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 MatchPlayer_GetStateByCode(s32 id, s32 code) {
    s32 i;

    if ((u16)code == 0) {
        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded == 0 && (s8)id == lbShop[i].id && lbShop[i].used != 0) {
                return lbShop[i].state;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded != 0 && (s8)code == lbShop[i].code && lbShop[i].used != 0) {
                return lbShop[i].state;
            }
        }
    }
    return 0;
}
