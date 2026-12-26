// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > zombie > zombie_choose_by_home_f2.c */
/* How a zombie of File 2 keeps near its home. */

#include "common.h"
#include "zombie_choose_by_home_f2.h"

/* Chooses the step by how far it is from its home: it goes back when it is too far.
   File 2 only. */
void Zombie_ChooseStepByHomeDistance(ActorF2 *t) {
    f32 dx;
    f32 dz;
    f32 far;

    dx = D_006E5380[t->unkBBF].x;
    dz = D_006E5380[t->unkBBF].z;
    far = D_006E5380[t->unkBBF].dist;
    dx -= t->pos[0];
    dz -= t->pos[2];
    if (!(far < Math_SafeSqrt(dx * dx + dz * dz))) {
        (*(u8 *)&t->unkBB8) = 0;
    } else {
        (*(u8 *)&t->unkBB8) = 0x14;
    }
    t->act[0] = ZOMBIE_ACT_MOVE;
    t->act[1] = (*(u8 *)&t->unkBB8);
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}
