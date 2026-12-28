// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > other characters > commands > npc_model_0x67_phase.c */
/* The step counter of NPC model 0x67's room script (npc_models_0x65_0x67.c). It has a file of its own because the
   original was built with another compiler (the line above), so it cannot share a file with the code next to it.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"

#ifndef VERSION_F2 /* File 2 has its own in npc_models_0x65_0x67_f2.c */
/* Moves NPC model 0x67's room 0x16 scene on to its next phase and clears the phase's steps.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc67_AdvancePhase(Npc *n) {
    n->scriptStep[0] = 0;
    n->phase++;
    n->scriptStep[2] = 0;
    n->scriptStep[3] = 0;
}
#endif
