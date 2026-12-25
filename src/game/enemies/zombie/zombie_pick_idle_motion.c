// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > zombie > zombie_pick_idle_motion.c */
/* Zombie (type 1), both games: picks an idle motion at random from a short list of motions that suit the zombie.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "game_enemies_common_update_decls.h"
#include "game_enemies_zombie_file_types.h"
#include "game_enemies_zombie_decls.h"


/* NOT USED BY FILE 2: its own is in game/enemies/zombie/zombie_door_f2.c. */
/* Picks one of the idle motions at random from a short list (those that suit this zombie), or none.

   How the games differ: File 2 has its own, in zombie_door_f2.c.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Enemy_PickIdleMotion(Thing *t) {
    IdList4 list = D_0023AE38;
    s32 r = pick_random_available_motion(t, list.v);

    if (r != 0) {
        r -= 100;
    }
    return r;
}
