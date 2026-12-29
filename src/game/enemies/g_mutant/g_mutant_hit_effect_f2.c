/* FILE 2 ONLY | game > enemies > g mutant > g_mutant_hit_effect_f2.c */
/* The G mutant (enemy type 29), File 2: the effect of a hit it takes. */
#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "g_mutant.h"
#include "game_enemies_decls.h"

void Player_ClearFrameCounterD2C(DrawObjFull *o);

extern void *gGMutantAttacker;

/* Runs the effect of the hit the G mutant took (blood, sparks and the like, from the list of hit effects; 0x1D is its
   enemy type, 29), then sets back to 0 a frame counter the attacker keeps (what it counts is not known yet). File 1's
   copy also calls effect_family_noop, which does nothing.

   When the game runs it: when the G mutant is hit. In: t, the G mutant. Out: nothing. */
void GMutant_RunHitEffect(Thing *t) {
    ((void (*)(Thing *, u8))gHitEffects[t->hitKind])(t, 0x1D);
    Player_ClearFrameCounterD2C(gGMutantAttacker);
}
