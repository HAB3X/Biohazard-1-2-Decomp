/* BOTH GAMES | game > player > commands > action_step_starts.c */
/* A script command that loads the map, files and item-message screens again.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "game.h"
#include "gamedecl.h"

/* Marks the item messages, map and files screen as not loaded (and clears gGame.unkBD, a byte of the game's state
   not named yet), then loads the item message files again (load_item_message_files). Called when a room script ends
   a scripted paired move (script_op_select_paired_control_action with 0), so the item messages, the map and the
   files screen are ready again when the player opens them. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void reset_screen_load_flags_and_reload(void) {
    gGame.unkBD = 0;
    gGame.filesScreenLoaded = 0;
    gGame.itemMessagesLoaded = 0;
    gGame.mapLoaded = 0;
    load_item_message_files(0);
}
