/* FILE 1 ONLY | game > enemies > zombie > zombie_choose_by_home_f1.c */
/* Zombie (type 1), File 1 only: Zombie_ChooseStepByHomeDistance chooses between idling and going home by how far
   the zombie is from home. It is a NON_MATCHING draft.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "zombie_f1.h"
#include "game_enemies_zombie_types.h"
#include "enums/act_zombie.h"
#ifdef NON_MATCHING

/* Not rebuilt exactly yet: the length is right, but 8 machine words come out in another order (the sums that turn
   whole numbers into decimals). */
typedef struct {
    u8 pad0[0xBA0];
    u8 unkBA0; /* 0xBA0 */
    u8 padBA1[6];
    u8 home;   /* 0xBA7 */
} HomeView;

/* Hands back the number it is given. Zombie_ChooseStepByHomeDistance passes the home circle's numbers through it.
   Code note: written as the original seems to do; the rebuilt program still differs (see the note above).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline f32 Identity_F32(f32 x) {
    return x;
}

/* Picks its next step by how far it is from home (its home circle, D_006E5380, by its variant: a centre and a
   radius): idling (action 1, step 0) when it is within its circle, going back home (step 20, 0x14, Zombie_ReturnHome)
   when it is outside it. The step is kept in unkBA0 (nextStep, the step its wait leads to).
   Runs when a kind 7 zombie's move ends (row 7 of gZombieChoosersAfterMove, which Enemy_SaveOldActionAndEnd runs).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChooseStepByHomeDistance(Thing *t) {
    HomeView *v = (HomeView *)t;
    u8 k = v->home;
    f32 cx = Identity_F32(D_006E5380[k].x);
    f32 cz = Identity_F32(D_006E5380[k].z);
    f32 radius = D_006E5380[k].radius;
    f32 dx = cx - t->pos[0];
    f32 dz = cz - t->pos[2];

    if (!(radius < Math_SafeSqrt(dx * dx + dz * dz))) {
        v->unkBA0 = 0;
    } else {
        v->unkBA0 = 0x14;
    }
    t->act[0] = ZOMBIE_ACT_MOVE;
    t->act[1] = v->unkBA0;
    Zombie_SetWait((WaitEnemy *)t);
    Enemy_SetEventCode(t, 0);
}
#endif
