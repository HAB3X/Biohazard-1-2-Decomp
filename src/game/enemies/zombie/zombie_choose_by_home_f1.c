/* FILE 1 ONLY | game > enemies > zombie > zombie_choose_by_home_f1.c */
/* Zombie (type 1), File 1 only: Zombie_ChooseStepByHomeDistance chooses between idling and going home by how far
   the zombie is from home. It is a NON_MATCHING draft.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "zombie_f1.h"
#include "game_enemies_zombie_types.h"
#include "enums/act_zombie.h"
#ifdef NON_MATCHING

/* Chooses the first state of an actor that walks inside a home circle (centre and radius from the room's home table):
   state 0x14 when it starts outside the circle, state 0 when inside. Same length; the order of the integer-to-float
   conversions and subtractions differs (FLOAT-ORDER, 8 words differ). */
typedef struct {
    u8 pad0[0xBA0];
    u8 unkBA0; /* 0xBA0 */
    u8 padBA1[6];
    u8 home;   /* 0xBA7 */
} HomeView;

/* Returns its argument unchanged; keeps the compiler from folding the value away.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline f32 Identity_F32(f32 x) {
    return x;
}

/* Picks its next step by how far it is from home: idling when it is within its circle, going back home when it is
   outside it.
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
