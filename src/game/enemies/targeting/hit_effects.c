/* BOTH GAMES | game > enemies > targeting > hit_effects.c */
/* Enemies being hit: the function that shows a hit's effect, by the hit's kind. Kind 0 shows nothing; every other kind
   uses Enemy_ShowHitEffect.

   Games: Both games.
   Versions: Japanese. */
#include "enemy_hit.h"

void (*gHitEffects[])(Thing *t, u8 enemyType) = {
    Enemy_NoHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect,
    Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect,
    Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect,
    Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect,
    Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect,
    Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect,
    Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect,
    Enemy_ShowHitEffect,
};
