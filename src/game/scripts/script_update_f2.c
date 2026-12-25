// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > scripts > script_update_f2.c */
/* File 2's Script_Update (File 1's is in scripts_room_script_load.c). */

#include "common.h"
#include "game.h"
#include "script_update_f2.h"

/* Each frame: the delayed flags, thread 0, Room_ClearTextureAnimations, thread 1, then the zones of kind 11. Once the
   time this setting allows is up, the game is over.
   File 2 only. */
void Script_Update(s32 arg) {
    if ((arg = gGame.playFrames) >= D_007251A0[D_00308097[0]]) {
        arg = 1;
        if (gGame.ownCharOut == 0) {
            kill_player_actor(1);
            return;
        }
    }
    Script_UpdateDelayedFlags(arg);
    Script_RunThread(0);
    Room_ClearTextureAnimations();
    Script_RunThread(1);
    Zones_ClearKind11Bits();
}
