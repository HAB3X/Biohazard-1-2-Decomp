/* FILE 2 ONLY | game > game flow > room change > game_phase_playing_f2.c */
/* File 2's map check for phase 2 (play), and its scenario-ending test. Its play phase itself (GamePhase_Playing) is in
   ../play_phase_f2.c.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "message.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "talkcond.h"
#include "ver.h"
#include "actord.h"
#include "gamecond.h"
#include "job.h"
#include "sce.h"
#include "task.h"
#include "tim2.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "game_game_flow_room_change_decls.h"
#include "game_game_flow_room_change_f2_decls.h"

s32 pad0_is_dualshock2(void);
extern u32 gCtrl[];            /* buttons pressed this frame */

/* Opens the map when the controller in port 1 (port 0 to the code) is not a DualShock 2, outside online play
   (session mode 1 is online). Map_UpdateOpenClose calls it on a frame the map button is not pressed, so with another
   kind of controller the player sees the map open by itself; the code does not show why.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Map_OpenIfPadNotDualShock(void) {
    if (get_session_mode_byte() != 1 && gGame.mapOpen == 0 && pad0_is_dualshock2() == 0) {
        gGame.mapOpen ^= 1;
    }
}

/* Opens or closes the map once a frame while you play offline (not session mode 1, online) and the setting D_0024ADA8
   is 0 (File 2 tests it where File 1 tests its "debug checks" setting): the map stays open while the map request
   (gGame.mapRequest) is 1 and is shut while Map_IsBlocked says so; otherwise the map button (game bit 0x4000) opens or
   shuts it, and a controller that is not a DualShock 2 opens it. Only parts of the game still kept as the original
   machine code call it.
   Name: worked out from what it does.
   How the games differ: File 1 does the same inside GamePhase_Playing and has no DualShock 2 test.
   Games: File 2 only.
   Versions: Japanese. */
void Map_UpdateOpenClose(void) {
    if (get_session_mode_byte() != 1 && D_0024ADA8 == 0) {
        if (gGame.mapRequest == 1) {
            gGame.mapOpen = 1;
        } else if (Map_IsBlocked(1) == 0) {
            if (gCtrl[0] & 0x4000) {
                if (gGame.mapOpen != 0) {
                    close_status_menu();
                }
                gGame.mapOpen ^= 1;
            } else {
                Map_OpenIfPadNotDualShock();
            }
        } else {
            if (gGame.mapOpen != 0) {
                close_status_menu();
            }
            gGame.mapOpen = 0;
        }
    }
}

/* Says whether the scenario is ending: the game record's "scenario is ending" mark (gGame.scenarioEnding), set when our
   character is out (ScenarioEnd_Countdown) or the players asked to end it. The play phase checks it each frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 Game_IsScenarioEnding(void) {
    return gGame.scenarioEnding;
}
