/* FILE 1 ONLY | game > scripts > find_player_behind_actor_f1.c */
/* Finds the first of the four players behind an actor, within 500 units (File 1). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "job.h"
#include "enemy_update.h"
#include "game_scripts_decls.h"
extern u8 gPlayers[];


/* Returns the index of the first of the four players behind the actor, within 500 units, that the actor may act on, or
   -1 (it turns the actor half round for the test and back).
   File 1 only. */
s8 Actor_FindPlayerBehind(Thing *t) {
    u8 *p = gPlayers;

    t->rot[1] ^= 0x8000;
    for (D_0023C034 = 0; D_0023C034 < 4; D_0023C034++) {
        if (notice_if_run_by_this_machine(t, p, 0x5550, 0x14, 500.0f)) {
            t->rot[1] ^= 0x8000;
            return D_0023C034;
        }
        p += 0x10E0;
    }
    t->rot[1] ^= 0x8000;
    return -1;
}
