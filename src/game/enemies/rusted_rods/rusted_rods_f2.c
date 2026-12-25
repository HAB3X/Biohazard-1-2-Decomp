/* FILE 2 ONLY | game > enemies > rusted rods > rusted_rods_f2.c */
/* The rusted steel rods (enemy type 56), File 2: its own copies of three of the rods' actions. They do the same as File
   1's in rusted_rods.c; only the step tables are File 2's own.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "item.h"
#include "options.h"
#include "talkcond.h"
#include "rusted_rods.h"
#include "game_enemies_rusted_rods_decls.h"


/* Action 1: the standing rods (sort 0) move in time with the Queen Leech.

   What the player sees: the standing rods move with the Queen Leech; when it is no longer drawn, the rods vanish too.
   When the game runs it: once a frame while the rods are in action 1.
   In: o, the rods. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 1's copy is in rusted_rods.c.

   Games: File 2 only.
   Versions: Japanese. */
void RustedRods_FollowQueenLeech(DrawObjFull *o) {
    if (gRustedRodsOwner->visible == 0) {
        o->act[0] = 5; /* the Queen Leech is hidden: action 5 (hide) */
        o->visible = 0; /* not drawn */
    } else {
        gRustedRodsFollowStepsF2[o->act[1]](o); /* its only step: RustedRods_SyncMotion */
    }
}

/* Action 5: the rods are not drawn: you no longer see them.

   When the game runs it: once a frame while the rods are in action 5. In: a, the rods. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 1's copy is in rusted_rods.c.

   Games: File 2 only.
   Versions: Japanese. */
void RustedRods_Hide(ActorF2 *a) {
    a->visible = 0; /* not drawn */
}

/* Action 2: a cluster falls and strikes (RustedRods_FallAndStrike in rusted_rods.c). When the Queen Leech is no longer
   drawn, the rods vanish.

   When the game runs it: once a frame while the rods are in action 2.
   In: o, the rods. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 1's copy is in rusted_rods.c.

   Games: File 2 only.
   Versions: Japanese. */
void RustedRods_RunFallAction(DrawObjFull *o) {
    if (gRustedRodsOwner->visible == 0) {
        o->act[0] = 5; /* the Queen Leech is hidden: action 5 (hide) */
        o->visible = 0; /* not drawn */
    } else {
        gRustedRodsFallStepsF2[o->act[1]](o); /* its only step: RustedRods_FallAndStrike */
    }
}
