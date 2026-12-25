/* BOTH GAMES | game > other characters > command steps > command_steps.c */
/* State 0 of a computer-run character (an NPC: a survivor the game runs, not a player), shared by both games. Words
   used in these folders: an NPC's "state" is the part of its life it is in (start, its scene, hurt, dead); its "way" is
   how it is moving now (0 stand, 1 walk to a place, 3 turn to a set facing, 6 use a zone, 8 play a scripted motion, 0xD
   turn to a given facing, then stand; Npc_StepWay runs it); a "request" is the number of the motion way 8 plays; "held"
   is a status bit (File 1 0x80000, File 2 0x08000000) set while the character runs a scripted action instead of its
   way, so its way is not changed then.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"

/* State 0 of Npc26_Update (File 1) and of File 2's func_006A54C0: clears the character's scene steps, its actions and
   its way (back to 0, standing) and moves it on to state 1 (start). Runs once, on the frame the character is placed.
   The name says "action one"; it is state 1 it moves on to.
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
