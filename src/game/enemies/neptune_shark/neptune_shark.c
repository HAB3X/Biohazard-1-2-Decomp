/* BOTH GAMES | game > enemies > neptune shark > neptune_shark.c */
/* The mutant shark Neptune (enemy type 26): the step where the hidden shark waits for a player. The rest of the shark
   is in neptune_shark_actions_f1.c and neptune_shark_hit_f1.c.

   Games: File 1 only (the file is built for both, but only File 1 has the shark).
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "job.h"
#include "savedtarget.h"

s32 Neptune_FindPlayerInTriggerBox(Thing *t);
void Neptune_PickStartPosition(Thing *t);

/* Waiting, step 0: the shark stays out of sight until a player walks into its trigger box, then leaps.

   What the player sees: nothing, until the shark bursts out beside them.
   When the game runs it: once a frame in action 1, step 0 (the first kind of shark).
   In: t, the shark. Out: nothing; may start action 2 (attack).

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_WaitForPlayerStep(Thing *t) {
    switch (t->act[2]) {
    case 0xFF: /* a fresh start: (online) tell the others with message 0x1C; no "break", so piece 0 follows */
        t->tellOthers = 0x1C;
    case 0:
        /* Piece 0: not drawn; walls do not stop it and nothing can hit it. */
        t->act[2] = 1;
        t->visible = 0; /* not drawn */
        t->moveFlags = 7;
        break;
    case 1:
        /* Piece 1: when the wait between attacks is over and a player is in the box, put the shark at its start and
           attack. */
        if (FIELD(t, s16, VER(0xCE4, 0xD00)) == 0 && Neptune_FindPlayerInTriggerBox(t) != 0) {
            Neptune_PickStartPosition(t);
            t->act[0] = 2;
            t->act[1] = 0;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        }
        break;
    }
}
