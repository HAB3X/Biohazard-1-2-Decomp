// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > placement > placement_pool.c */
/* The pool the room's enemies come from: 50 enemies, a list of the free ones and the list of those in use.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "collection_f2.h"
#include "tentacle_tip.h"
#include "game_enemies_placement_decls.h"
#include "keeping_players_in_step_decls.h"

extern Thing *D_00386AD0[50];


/* NOT USED BY FILE 2: its own is in game/enemies/placement/placement_frame_f2.c. */
/* Empties the enemy pool: clears all 50 enemies, lists them all as free, and leaves none in use.

   When the game runs it: as the game clears everything for a new game, before the next scene's message, and when it
   frees a room's enemy models (Game_ClearAllSubsystems, Msg_ReleaseForNext, Room_ReleaseEnemyModels).
   Name: worked out from what it does.

   How the games differ: File 2's copy is in placement_frame_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy_EmptyPool(void) {
    u8 i;

    memset(gEnemyPool, 0, sizeof(gEnemyPool));
    D_0023BDF0 = NULL; /* the list's last enemy: none */
    D_0023BDEC = 50; /* the count of free enemies: all 50 */
    gEnemyList = NULL;
    for (i = 0; i < 50; i++) {
        D_00386AD0[i] = &gEnemyPool[i];
    }
}
