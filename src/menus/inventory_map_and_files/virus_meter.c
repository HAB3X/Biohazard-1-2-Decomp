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

/* show_virus_meter: makes the virus meter pop up on screen for five seconds (0x12C, 300 frames).

   What the player sees: the meter showing how far the infection has gone, with a warning sound the first time (sound
   9; not played if the character's status has bit 8 set). If the meter is already up, its five seconds start again.
   It does not appear when the option unk10[2] is on, when the meter is switched off (unkBD), or while the in-game
   menu is open. When the game runs it: from update_virus_meter (files_and_map.c), when the percentage reaches a
   mark.

   Games: Both games.
   Versions: Japanese. */
void show_virus_meter(void) {
    GameState *g = &gGame;

    if (gOptions.unk10[2] == 0 && g->unkBD == 0 && gOpenMenuPage[0] == 0) {
        load_item_message_files(0);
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
