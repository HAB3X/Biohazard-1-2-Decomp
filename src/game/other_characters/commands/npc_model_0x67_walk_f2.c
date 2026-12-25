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

/* Puts the character on way mode (its actions start again when the way changes) and shows it.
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

/* Phase 1 of NPC model 0x67's room 0x16 scene, every frame: the character walks to a fixed place (D_006FD8E0);
   within 20 game units it turns to 0x5780 (about 123 degrees; 0x10000 is a full turn), plays way 0xD and the scene
   moves on. Not finished: a first draft that does not rebuild the original yet (59 instructions for 70), so the game
   uses the original's code.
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
