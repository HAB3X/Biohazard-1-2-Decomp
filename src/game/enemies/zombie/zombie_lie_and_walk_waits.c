/* BOTH GAMES | game > enemies > zombie > zombie_lie_and_walk_waits.c */
/* Zombie (type 1), both games: two short waits, lying for ten updates (Zombie_LieForTenUpdates) and walking toward
   its route goal until its wait ends (Zombie_WalkRouteGoalUntilWait).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_types.h"
#include "game_enemies_zombie_decls.h"


extern Speed12 gEnemySpeeds[];
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
s16 Enemy_RollWaitFrames(u8 row);
void Enemy_SaveOldActionAndEnd(Thing *t);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 a);

/* Plays its lying motion for ten updates, then picks what to do next.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieForTenUpdates(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer1 = 0xA;
        Zombie_SetMotionBlend(t, VER(0x33, 0x13), 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Zombie_ChooseAfterGetUp(t);
        }
        break;
    }
}

/* Walks the zombie toward its route goal until its wait ends, then picks what to do next; when it has a target it
   goes on to the next piece.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WalkRouteGoalUntilWait(Thing *t) {
    if (--t->timer1 <= 0) {
        Enemy_SaveOldActionAndEnd(t);
    } else {
        Enemy_UpdateRouteGoal(t, 1, (s8)t->unkB9D);
        Enemy_TurnTowardPoint(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), 0x40);
        if (t->enemyFlags & 0x800) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = Enemy_RollWaitFrames(t->waitRow);
        }
    }
    Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow].speed); /* move the animation on by one frame */
}
