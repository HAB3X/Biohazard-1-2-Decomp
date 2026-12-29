/* BOTH GAMES | game > player > mark_restart_timers.c */
/* Setting a room mark's timers again when it loses its owner (online). */

#include "common.h"
#include "object.h"
#include "player_4_decls.h"

/* Sets a room mark's timers again by what it stands for: an NPC (NpcMark_InitTimers), an enemy set
   (EnemySetMark_InitTimers), or a player (nothing). Online, Mark_SendChanges calls it once for each mark that has
   just lost its owner, so the mark's countdowns start over on this machine. The player sees nothing. */
void Mark_RestartTimers(Mark *m) {
    switch (m->type) {
    case 1:
        NpcMark_InitTimers(m);
        break;
    case 2:
        EnemySetMark_InitTimers(m);
        break;
    case 0:
        break;
    }
}
