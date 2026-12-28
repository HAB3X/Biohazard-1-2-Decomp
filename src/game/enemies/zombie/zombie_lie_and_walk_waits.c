/* BOTH GAMES | game > enemies > zombie > zombie_lie_and_walk_waits.c */
/* Zombie (type 1), both games: two short waits, lying for ten updates (Zombie_LieForTenUpdates) and walking toward
   its route goal until its wait ends (Zombie_WalkRouteGoalUntilWait).

   When the game runs them: each runs every frame the zombie is in its step or piece. Times: a plain count lowered by
   1 a frame counts 30 a second. Angles: 0x10000 is a full turn.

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

/* A zombie that was hit lies in its lying motion for 10 frames (a third of a second), then picks what to do next
   (Zombie_ChooseAfterGetUp). Kind 9 (the zombie that lies in wait) takes this step when hit: you see it flinch on
   the floor.
   Runs every frame it is in action 3 (hit), step 7 in File 1, step 8 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieForTenUpdates(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer1 = 0xA; /* 10 frames, a third of a second */
        Zombie_SetMotionBlend(t, VER(0x33, 0x13), 0); /* its lying motion (File 1's number, File 2's) */
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Zombie_ChooseAfterGetUp(t);
        }
        break;
    }
}

/* A zombie on its slow route walk walks on toward the goal on its route, turning slowly, until its wait runs out
   (timer1: 5 to 15 seconds, from Zombie_SetWait), then picks what to do next. When it has a target it rolls a wait
   from its set's wait row and goes on to the next piece. You see it shuffle along its route.
   Runs every frame it is in action 1, step 26 (Zombie_SlowRouteWalk), piece 1, in both games.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WalkRouteGoalUntilWait(Thing *t) {
    if (--t->timer1 <= 0) {
        Enemy_SaveOldActionAndEnd(t);
    } else {
        Enemy_UpdateRouteGoal(t, 1, (s8)t->unkB9D); /* move its goal along its route (unkB9D: its route group) */
        /* turn slowly, at most 0x40 (1/1024 of a turn) a frame, toward the goal (kept at 0xC44 in File 1, 0xC60 in
           File 2) */
        Enemy_TurnTowardPoint(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), 0x40);
        if (t->enemyFlags & 0x800) { /* enemy flag 0x800: it has a target */
            t->act[2]++; /* on to the next piece */
            t->timer0 = Enemy_RollWaitFrames(t->waitRow);
        }
    }
    /* move the animation on by one frame */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
}
