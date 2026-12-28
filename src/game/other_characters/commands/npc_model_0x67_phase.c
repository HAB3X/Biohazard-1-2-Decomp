// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > other characters > commands > npc_model_0x67_phase.c */
/* The step counter and the walk phase of NPC model 0x67's room script (npc_models_0x65_0x67.c). They have a file of
   their own because the original was built with another compiler (the line above), so they cannot share a file with the
   code next to them.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#ifndef VERSION_F2
#include "npc_model_0x67_phase_decls.h"
#endif

/* Switches the character to way `m` (unless its status forbids it), restarting the way's steps when it changes. */
#define ROUTE_SET_WAY(n, m) \
    do { \
        if (!((n)->status & 0x80000)) { \
            if ((n)->way != (m)) { \
                (n)->act[0] = 0; \
                (n)->act[1] = 0; \
                (n)->act[2] = 0; \
                (n)->act[3] = 0; \
                (n)->wayStep[0] = 0; \
            } \
            (n)->way = (m); \
            (n)->visible = 1; \
        } \
    } while (0)

#ifndef VERSION_F2 /* File 2 has its own in npc_models_0x65_0x67_f2.c */
/* Moves NPC model 0x67's room 0x16 scene on to its next phase and clears the phase's steps.
   match: static and above Npc67_WalkToSpot, so the compiler sees which registers it leaves alone.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static void Npc67_AdvancePhase(Npc *n) {
    n->scriptStep[0] = 0;
    n->phase++;
    n->scriptStep[2] = 0;
    n->scriptStep[3] = 0;
}

/* Phase 1 of NPC model 0x67's room 0x16 scene (room 22), every frame: the character walks (way 1) to a set place (8482,
   310, 7535 in game units: across, height, along; D_006FD8E0). Within 20 game units it turns to face 0x5780 (about 123
   degrees; 0x10000 is a full turn; way 0xD, turn to a given facing, then stand), marks that a scripted move is under
   way (scriptKind; the way sets it back to 0 when the turn is done) and the scene moves on to phase 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc67_WalkToSpot(Npc *n) {
    RouteSpot goal = D_006FD8E0;

    n->scriptGoal[0] = goal.v[0];
    n->scriptGoal[1] = goal.v[1];
    n->scriptGoal[2] = goal.v[2];
    Npc_WalkTo(n, goal.v);
    ROUTE_SET_WAY(n, 1);
    if (!(20.0f <= Char_GetDistance((DrawObjFull *)n, n->scriptGoal))) {
        n->walkHeading = 0x5780;
        n->scriptKind = 1;
        ROUTE_SET_WAY(n, 0xD);
        Npc67_AdvancePhase(n);
    }
}
#endif
