/* FILE 2 ONLY | game > other characters > commands > npc_model_0x67_walk_f2.c */
/* A draft of Npc67_WalkToSpot (File 2), the walk phase of NPC model 0x67's room script (npc_models_0x65_0x67.c):
   readable C that does what the original does but is not byte-identical. Build with -DNON_MATCHING to compile it; the
   matching build ignores it.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "options.h"
#include "npc_script_f1.h"
#ifdef NON_MATCHING

/* File 2 draft helper: sets the character's way (how it moves) to mode and shows it; a new way starts its actions
   again. Only the draft Npc67_WalkToSpot below uses it, for way 1 (walk) and way 0xD (turn, then stand), so "resting"
   in its name only fits the second.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static void set_resting_mode(ActorSaved *a, u8 mode) {
    if (a->unkFD3 != mode) {
        a->act[0] = 0;
        a->act[1] = 0;
        a->act[2] = 0;
        a->act[3] = 0;
        a->unkFD4 = 0;
    }
    a->unkFD3 = mode;
    a->visible = 1; /* drawn */
}

extern f32 D_006FD8E0[3];
void Npc67_AdvancePhase(Npc *a);

/* File 2: phase 1 of NPC model 0x67's room 0x16 scene (room 22), every frame: the character walks (way 1, unless it is
   held: status bit 0x08000000, a scripted action running) to a set place (D_006FD8E0). Within 20 game units it turns to
   face 0x5780 (about 123 degrees; 0x10000 is a full turn; way 0xD, turn to a given facing, then stand), marks that a
   scripted move is under way (byte 0xFE8 set to 1; the way sets it back to 0 when the turn is done) and the scene moves
   on to phase 2.
   Not finished: a first draft that does not rebuild the original yet (it comes out 11 instructions shorter), so the
   game uses the original's code.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc67_WalkToSpot(ActorSaved *a) {
    f32 target[3];

    target[0] = D_006FD8E0[0];
    target[1] = D_006FD8E0[1];
    target[2] = D_006FD8E0[2];
    a->goalPos[0] = target[0];
    a->goalPos[1] = target[1];
    a->goalPos[2] = target[2];
    Npc_WalkTo((Npc *)a, target);
    if (!(a->flags & 0x08000000)) {
        set_resting_mode(a, 1);
    }
    if (Char_GetDistance((Character *)a, a->goalPos) < 20.0f) {
        a->restoreYaw = 0x5780;
        a->unkFE8 = 1;
        if (!(a->flags & 0x08000000)) {
            set_resting_mode(a, 0xD);
        }
        Npc67_AdvancePhase((Npc *)a);
    }
}
#endif
