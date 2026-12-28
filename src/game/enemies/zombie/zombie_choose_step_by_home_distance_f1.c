/* FILE 1 ONLY | game > enemies > zombie > zombie_choose_step_by_home_distance_f1.c */
/* One function of File 1: Zombie_ChooseStepByHomeDistance. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"
#include "zombie_home.h"
#include "zombie_choose_step_by_home_distance_f1_decls.h"
#include "enums/act_zombie.h"


/* Picks its next step by how far it is from home (its home circle, D_006E5380, by its variant: a centre and a
   radius): idling (action 1, step 0) when it is within its circle, going back home (step 20, 0x14, Zombie_ReturnHome)
   when it is outside it. The step is kept in unkBA0 (nextStep, the step its wait leads to).
   Runs when a kind 7 zombie's move ends (row 7 of gZombieChoosersAfterMove, which Enemy_SaveOldActionAndEnd runs).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChooseStepByHomeDistance(Thing *t) {
    ZombieHomeStepView *v = (ZombieHomeStepView *)t;
    u8 k = t->unkBA7;
    f32 dx = D_006E5380[k].x;
    f32 dz = D_006E5380[k].z;
    f32 radius = D_006E5380[k].radius;

    dx -= t->pos[0];
    dz -= t->pos[2];
    if (!(radius < Math_SafeSqrt(dx * dx + dz * dz))) {
        v->nextStep = 0;
    } else {
        v->nextStep = 0x14;
    }
    t->act[0] = ZOMBIE_ACT_MOVE;
    t->act[1] = v->nextStep;
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}
