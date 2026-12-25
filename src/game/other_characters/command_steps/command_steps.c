/* BOTH GAMES | game > other characters > command steps > command_steps.c */
/* State 0 of a computer-run character, shared by both games.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"

/* State 0 of Npc26_Update (and File 2's func_006A54C0): clears the character's script steps, action and way and goes
   to state 1.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void reset_steps_and_set_action_one(Npc *n) {
    n->scriptStep[3] = 0;
    n->scriptStep[2] = 0;
    n->scriptStep[1] = 0;
    n->scriptStep[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->wayStep[0] = 0;
    n->way = 0;
    n->state = 1;
}
