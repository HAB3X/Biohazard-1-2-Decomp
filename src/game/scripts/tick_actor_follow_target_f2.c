// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > scripts > tick_actor_follow_target_f2.c */
/* GAME.BIN, File 2: item use, two target-following steps and the room object grid lookup. */
#include "common.h"
#include "game.h"
#include "item.h"
#include "options.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "actor_steps_f2.h"
#include "enums/scenario.h"
extern void *volatile gThanatosTarget;
extern void (*D_24A288[1])(ActorF2 *a);
void Thanatos_ChooseNext(void);

/* Keeps an actor on its target: copies the target's position to the actor's vector at 0xC60 while the byte at
   0xD84 is clear, runs the handler for the current step, and sets player flag 0x50 outside the Showdown
   scenarios (SCENARIO_SHOWDOWN_1 to 3).
   File 2 only. */
void Thanatos_FollowTarget(ActorF2 *a) {
    void *target = a->target;

    /* Written this way so it rebuilds the original exactly; the game plays the same. match: volatile, so the target is
       read back from the global. */
    gThanatosTarget = target;
    if (target == NULL) {
        Thanatos_ChooseNext();
        return;
    }
    if (a->unkD84 == 0) {
        *(Vec3 *)a->unkC60 = *(Vec3 *)((ActorF2 *)gThanatosTarget)->pos;
    }
    D_24A288[a->act[1]](a);
    if (gOptions.scenario < SCENARIO_SHOWDOWN_1 || gOptions.scenario > SCENARIO_SHOWDOWN_3) {
        PlayerFlag_Put(0x50, 1, 0);
    }
}
