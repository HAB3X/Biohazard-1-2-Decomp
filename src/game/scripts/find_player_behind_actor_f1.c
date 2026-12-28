/* FILE 1 ONLY | game > scripts > find_player_behind_actor_f1.c */
/* GAME.BIN, File 1: finding a player behind an actor, within 500 game units.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "job.h"
#include "enemy_update.h"
#include "game_scripts_decls.h"
extern u8 gPlayers[];


/* Finds the first of the four players behind actor t: one t would notice if it faced the other way, within 500 game
   units and a 0x5550 angle (a third of a turn; 0x10000 is a full turn). It turns t half round (0x8000) for the test
   and back. Returns that player's number, or -1 when none is behind. (The 0x14 handed to the notice test is not read
   by it.)
   File 1's scripted actor that picks its next action by dice (func_006D3A80, scripts_f1.c) asks it: you see that
   actor turn on a player who is behind it. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s8 Actor_FindPlayerBehind(Thing *t) {
    u8 *p = gPlayers;

    t->rot[1] ^= 0x8000;
    for (D_0023C034 = 0; D_0023C034 < 4; D_0023C034++) {
        if (Enemy_NoticesIfRunHere(t, p, 0x5550, 0x14, 500.0f)) {
            t->rot[1] ^= 0x8000;
            return D_0023C034;
        }
        p += CHARACTER_SIZE;
    }
    t->rot[1] ^= 0x8000;
    return -1;
}
