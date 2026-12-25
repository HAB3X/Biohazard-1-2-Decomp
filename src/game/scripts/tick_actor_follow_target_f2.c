// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > scripts > tick_actor_follow_target_f2.c */
/* GAME.BIN, File 2: Thanatos (the big boss) keeping on its target.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Keeps Thanatos on its target each frame: with no target it picks the next; otherwise it copies the target's
   position (while byte 0xD84 is clear), runs the step of its current action, and outside the Showdown scenarios
   sets player flag 0x50.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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
