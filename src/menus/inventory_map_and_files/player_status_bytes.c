// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* BOTH GAMES | menus > inventory map and files > player_status_bytes.c */
/* The in-game menu's row of players: which players the menu lists, and for each one the picture of how badly hurt
   they are and how far the virus has got. Part of GAME.BIN, the program with the gameplay.
   Games: Both games.
   Versions: Japanese. File 2 keeps the "out of the game" marks in other bits of a player's status. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "uiscreen.h"
#include "engine_starting_up_decls.h"
#include "gamedecl.h"
#include "partner_ai_talking.h"
#include "tentacle_tip.h"
#include "menus_inventory_map_and_files_decls.h"
#include "aq_msg_decls.h"

extern PlayerRecord gPlayers[];


/* refresh_player_ui_status_bytes: works out what the menu shows beside one player.

   What the player sees. Beside each player's name the menu has a small picture for their condition and a virus
   gauge. This function chooses them. It fills three small tables, one entry for each player:
     gMenuPlayerHealth  how hurt: 0 (three quarters of health or more), 1, 2, 3 (under a quarter), or 4: out
     gMenuPlayerVirus   how far the virus gauge has risen: 0 (under half), 1, 2, 3 (nine tenths or more)
     gMenuPlayerIcon    the picture: the health number, or 4 or 5 for two special conditions, or 6: out

   When the game runs it. Each time the menu rebuilds its list of players (rebuild_menu_player_list).

   What goes in: the player's number (0 to 3). Nothing comes out.
   The "out of the game" marks sit at other places in the status number in each game (File 1: the marks in 0x4A0;
   File 2: those in 0x70).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void refresh_player_ui_status_bytes(s32 player) {
    PlayerRecord *rec;
    u32 flags;
    s32 pose;
    u8 health;

    /* A player's status is a row of on/off marks (bits) kept in one number. */
    rec = &gPlayers[player];
    flags = rec->status;
    if (flags & VER(0x4A0, 0x70)) {
        /* One of the "out of the game" marks is on: show the out picture, whatever the health. Which mark stands
           for what (dead, turned, gone) is not worked out. */
        gMenuPlayerHealth[player] = 4;
        gMenuPlayerIcon[player] = 6;
    } else {
        /* Two special conditions have pictures of their own: the mark with the value 2 gives picture 5, the mark
           with the value 1 gives picture 4. Which conditions they are is not worked out. pose stays 0 when neither
           is on. */
        if (flags & 2) {
            pose = 5;
            gMenuPlayerIcon[player] = pose;
        } else {
            pose = 0;
            if (flags & 1) {
                pose = 4;
                gMenuPlayerIcon[player] = pose;
            }
        }
        /* The health step is always kept; it is also the picture when no special condition took its place. */
        health = Player_GetHealthLevel(player);
        gMenuPlayerHealth[player] = health;
        if (pose == 0) {
            gMenuPlayerIcon[player] = health;
        }
    }
    /* The virus gauge's step. */
    gMenuPlayerVirus[player] = Player_GetVirusLevel(player);
}

extern u32 gCharacterCount;      /* how many players */

/* rebuild_menu_player_list: decides which players the menu lists, and in what order.

   What the player sees. The menu shows up to four players. You are always first. The others follow in player order,
   but only those the game lets you see: in an online game (session mode 1), a player who is out is listed only when
   in the room the game is showing (gOptionsRoom), and anyone else only when the online part of the game says that
   player may be shown (test_any_room_owner_by_session_mode; what it checks is not known yet); in every other kind
   of game, only players in the room the game is showing.

   When the game runs it. Each frame the item page of the menu is drawn (update_item_page).

   What it leaves behind: gUiScreen->players, four entries, each a player's number or 0xFF for an empty place; and
   the condition pictures of every listed player (refresh_player_ui_status_bytes).
   File 2 tests its own "out of the game" marks (those in 0x70, in place of 0x4A0).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void rebuild_menu_player_list(void) {
    s32 n;
    s32 i;
    PlayerRecord *rec;

    /* Place 0 is always the player at this console. */
    n = 0;
    gUiScreen->players[n] = gGamePlayerNo[0];
    refresh_player_ui_status_bytes(gGamePlayerNo[0]);
    n++;
    /* Then every other player in turn; each one that passes the test takes the next place. */
    for (i = 0; i < gCharacterCount; i++) {
        rec = &gPlayers[i];
        if (i == gGamePlayerNo[0]) {
            continue;
        }
        if (get_session_mode_byte() == 1) {
            /* Session mode 1 (online). A player who is out is listed only when in the room the game is showing. */
            if (rec->status & VER(0x4A0, 0x70)) {
                if (rec->room == gOptionsRoom[0]) {
                    gUiScreen->players[n] = i;
                    refresh_player_ui_status_bytes(i);
                    n++;
                }
            } else if (test_any_room_owner_by_session_mode(i) == 1) {
                /* Anyone else is listed when this test passes. */
                gUiScreen->players[n] = i;
                refresh_player_ui_status_bytes(i);
                n++;
            }
        } else if (rec->room == gOptionsRoom[0]) {
            /* Every other session mode: only players in the room the game is showing. */
            gUiScreen->players[n] = i;
            refresh_player_ui_status_bytes(i);
            n++;
        }
    }
    /* The places left over are marked empty (0xFF). */
    while (n < 4) {
        gUiScreen->players[n] = 0xFF;
        n++;
    }
}
