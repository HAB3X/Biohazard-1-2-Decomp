// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > zombie > zombie_pick_idle_motion.c */
/* Zombie (type 1): picks an idle motion at random from a short list of motions that suit the zombie. The file is
   built into both games, but only File 1 uses it (File 2 has its own copy in zombie_door_f2.c).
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
/* Picks one of a zombie's idle motions at random (D_0023AE38, a list of four), leaving out any its model has no
   motion for; 0 when none is left. You see it stand and sway in one of several ways.
   How the games differ: File 2 has its own, in zombie_door_f2.c.
   Called by Zombie_IdleStart when a zombie starts idling.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Enemy_PickIdleMotion(Thing *t) {
    IdList4 list = D_0023AE38;
    s32 r = pick_random_available_motion(t, list.v);

    if (r != 0) { /* the list holds the motions' numbers among all enemy motions, which start at 100 */
        r -= 100;
    }
    return r;
}
