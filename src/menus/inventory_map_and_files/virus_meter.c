/* BOTH GAMES | menus > inventory map and files > virus_meter.c */
/* Showing the virus meter.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "files_background.h"
#include "thing.h"
#include "object.h"
#include "ver.h"
#include "uiscreen.h"
#include "sce.h"
#include "game.h"
#include "message.h"
#include "options.h"
#include "gamedecl.h"
#include "caterpillar_init_f1.h"
#include "item_msg_bg.h"
#include "engine_sound_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "src/engine/memory_cards/save_work.h"

/* Makes the virus meter pop up on screen for ten seconds (0x12C, 300 frames at 30 a second).

   What the player sees: the meter showing how far the infection has gone, with a warning sound the first time (sound
   9; not played when the character's status mark 8 is on, not named yet). If the meter is already up, its ten
   seconds start again. It does not appear when one of the options (byte 0x12, not named yet) is on, when the game has
   the meter switched off (gGame.unkBD), or while the in-game menu is open. When the game runs it: from
   update_virus_meter (files_and_map.c), when the percentage reaches a mark, and when the player is hit
   (Char_TakePendingHit, Net_ReportHit).
   The game's notes: unkB0 is 1 while the meter is up, unkB1 is set when it first shows, unkB2 is the frames left.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void show_virus_meter(void) {
    GameState *g = &gGame;

    if (gOptions.unk10[2] == 0 && g->unkBD == 0 && gOpenMenuPage[0] == 0) {
        /* Load the texts the meter shows. */
        load_item_message_files(0);
        /* Already up: start its ten seconds again. Otherwise show it, with the warning sound. */
        if (g->unkB0 != 0) {
            g->unkB2 = 0x12C;
        } else {
            g->unkB0 = 1;
            g->unkB1 = 1;
            g->unkB2 = 0x12C;
            if (!(gPlayers[g->playerNo].status & 8)) {
                play_bank_sound_default(9, 0);
            }
        }
        reset_files_background_tint();
        register_unique_render_callback_up(&Inventory_DrawVirusPercent);
    }
}
