// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* BOTH GAMES | menus > inventory map and files > player_status_bytes.c */
/* GAME.BIN: the per-player status bytes the inventory screen shows. */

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


/* Sets a player's pose icon, health level and virus level from the actor's status bits.
   Both games. */
void refresh_player_ui_status_bytes(s32 player) {
    PlayerRecord *rec;
    u32 flags;
    s32 pose;
    u8 health;

    rec = &gPlayers[player];
    flags = rec->status;
    if (flags & VER(0x4A0, 0x70)) {   /* File 2 moved these bits */
        D_00720BCD[player] = 4;
        D_00720BC9[player] = 6;
    } else {
        if (flags & 2) {
            pose = 5;
            D_00720BC9[player] = pose;
        } else {
            pose = 0;
            if (flags & 1) {
                pose = 4;
                D_00720BC9[player] = pose;
            }
        }
        health = Player_GetHealthLevel(player);
        D_00720BCD[player] = health;
        if (pose == 0) {
            D_00720BC9[player] = health;
        }
    }
    D_00720BD1[player] = Player_GetVirusLevel(player);
}

extern u32 gCharacterCount;      /* how many players */

/* Rebuilds the menu's player list: our player first, then the others who are shown, 0xFF for the rest.
   File 2 tests its own status bits (0x70).
   Both games. */
void rebuild_menu_player_list(void) {
    s32 n;
    s32 i;
    PlayerRecord *rec;

    n = 0;
    gUiScreen->players[n] = gGamePlayerNo[0];
    refresh_player_ui_status_bytes(gGamePlayerNo[0]);
    n++;
    for (i = 0; i < gCharacterCount; i++) {
        rec = &gPlayers[i];
        if (i == gGamePlayerNo[0]) {
            continue;
        }
        if (get_session_mode_byte() == 1) {
            if (rec->status & VER(0x4A0, 0x70)) {
                if (rec->room == gOptionsRoom[0]) {
                    gUiScreen->players[n] = i;
                    refresh_player_ui_status_bytes(i);
                    n++;
                }
            } else if (test_any_room_owner_by_session_mode(i) == 1) {
                gUiScreen->players[n] = i;
                refresh_player_ui_status_bytes(i);
                n++;
            }
        } else if (rec->room == gOptionsRoom[0]) {
            gUiScreen->players[n] = i;
            refresh_player_ui_status_bytes(i);
            n++;
        }
    }
    while (n < 4) {
        gUiScreen->players[n] = 0xFF;
        n++;
    }
}
