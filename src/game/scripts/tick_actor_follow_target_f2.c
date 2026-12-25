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

/* Action 6 (chasing) of Thanatos in File 2 (entry 6 of its action table D_0074C830): runs every frame while it
   chases a player, and you see it follow them. With no target it picks its next action (Thanatos_ChooseNext).
   Otherwise it makes the target's position the place it heads for (kept at 0xC60), except while its number at 0xD84
   is not 0 (what that number is is not known yet); runs the step of the chase it is on; and, outside the Showdown
   scenarios, sets player flag 0x50 of the first player (what that flag marks is not known yet).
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
