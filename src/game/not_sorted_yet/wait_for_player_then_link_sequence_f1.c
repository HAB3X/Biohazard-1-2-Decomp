/* FILE 1 ONLY | game > not sorted yet > wait_for_player_then_link_sequence_f1.c */
/* File 1's cocoon wait: it takes hold of a player who enters its scene step.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "alpha_hunter_actions.h"
#include "actor_step.h"
#include "caterpillar_init_f1.h"
#include "game_enemies_cocoon_decls.h"
#include "game_not_sorted_yet_f1_decls.h"

void Cocoon_RunEventAction(Thing *t);

/* A cocoon's wait (row 1 of the action table D_006D57B0, run every frame): it is shown only while flag bit 0x4000000
   of D_0048AC18 is clear. When a player enters action 1 step 0xD7 or 0xD8 it takes hold of them (action 2 step 0,
   Cocoon_RunEventAction); without one, once event flag 0x1B is set it starts action 2 step 1 with motion 2 and a
   wait of 0x88 frames (about 4.5 seconds).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void wait_for_player_action_d7_d8_then_link(Thing *t) {
    DrawObjFull *p;

    if (D_0048AC18[0] & 0x4000000) {
        t->visible = 0; /* not drawn */
    } else {
        t->visible = 1; /* drawn */
    }
    for (p = gPlayers; p < &gPlayers[4]; p++) {
        if (p->act[0] == 1 && (p->act[1] == 0xD7 || p->act[1] == 0xD8)) {
            t->visible = 1; /* drawn */
            t->target = p;
            t->act[0] = 2;
            t->act[1] = 0;
            t->act[2] = 0;
            Enemy_StartMotionAtOnce(t, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            Cocoon_RunEventAction(t);
            return;
        }
    }
    if (gWorldState.flagBanks[6][0] & 0x8000000) {
        t->act[0] = 2;
        t->act[1] = 1;
        t->act[2] = 0;
        t->timer1 = 0x88;
        t->timer2 = 0x41;
        Enemy_StartMotionAtOnce(t, 2);
    }
}
