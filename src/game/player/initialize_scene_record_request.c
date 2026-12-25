/* BOTH GAMES | game > player > initialize_scene_record_request.c */
/* Setting a room mark's timers again when it loses its owner (online).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "item.h"
#include "thing.h"
#include "options.h"
#include "game.h"
void NpcMark_InitTimers(u8 *o);
void EnemySetMark_InitTimers(u8 *o);

/* Sets a room mark's timers again by its kind: 1 an NPC's mark (NpcMark_InitTimers), 2 an enemy set's mark
   (EnemySetMark_InitTimers), 0 nothing. Online, Claim_SendChanges calls it once a frame for each mark that has just
   lost its owner (no player's machine looks after it any more: owner number 0xFF), so the mark's countdowns start over
   on this machine. The player sees nothing. The mark's kind is kept in the mark's second byte; the code reads it
   through a character's field of that place, `visible`, because it borrows the character's layout.
   Name: worked out from what it does (first given by a fan's label list; a guess: it starts over a mark's timers, not a
   request).

   Games: Both games.
   Versions: Japanese. */
void initialize_scene_record_request(DrawObjFull *o) {
    switch ((u8)o->visible) {
    case 1:
        NpcMark_InitTimers((u8 *)o);
        break;
    case 2:
        EnemySetMark_InitTimers((u8 *)o);
        break;
    case 0:
        break;
    }
}

#include "talkcond.h"
