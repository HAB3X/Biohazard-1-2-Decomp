/* FILE 2 ONLY | game > enemies > common > enemy_fall_and_reappear_f2.c */
/* Three enemy actions, File 2: a zombie's pause, dropping to the floor, and coming back after being killed.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "vu0.h"
#include "object.h"
#include "enemy_f2_steps.h"
#include "game_not_sorted_yet_f2_decls.h"

void Enemy_PlayOrContinueMotion(ActorF2 *a, s32 x);

void Enemy_ChooseStepNearPoint(ActorF2 *a, s32 slot, Vec3 *pos);

/* A zombie's pause: it stands and plays its animation until the pause is over.

   In: a, the zombie. Out: nothing; when timer1 runs out the action ends. If the animation ends first and timer0 has run
   out, other code (f2_func_00687AD0, not turned into C yet) picks what follows.
   How it differs from Zombie_PauseTick: timer1 ends the pause at 0, not below 0.
   When the game runs it: every frame of the pause; it is the second of a pair of zombie steps in the game's data
   (D_00249DA8, zombie_step_pairs_f2.c).

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PauseTickEndAtZero(ActorF2 *a) {
    s16 left;

    left = a->timer0 - 1;
    a->timer0 = left;
    if (left <= 0) {
        a->timer0 = 0;
    }
    left = a->timer1 - 1;
    a->timer1 = left;
    if (left <= 0) {
        Enemy_EndAction(a);
        return;
    }
    if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 2 && a->timer0 <= 0) {
        f2_func_00687AD0(a);
    }
}

/* An enemy drops down to the floor.

   What the player sees: the enemy plays its dropping animation, then falls 5 game units a frame until it lands.
   When the game runs it: once a frame while the enemy is in this action; no C code calls it by name (it is reached
   through an enemy's table of actions), so which enemies use it and the action's number are not known yet.
   In: a, the enemy. Out: nothing; on landing it goes to action 4, step 1.

   The pieces, by the number in act[2]: 0 starts animation 1; 1 plays it up to frame 16; 2 is the fall.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_FallToFloorAction(ActorF2 *a) {
    f32 y;
    f32 lim;

    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->contactFlags |= 1; /* it stops hurting what it touches */
        Enemy_PlayOrContinueMotion(a, 1);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (!(a->motionTracks < 16.0f)) {
            a->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        lim = a->floorY;
        y = a->pos[1] - 5.0f;
        a->pos[1] = y;
        if (y <= lim) {
            a->pos[1] = a->floorY;
            Enemy_SwitchAction(a, 4, 1);
        }
        break;
    }
}

/* An enemy that was killed comes back.

   What the player sees: the enemy plays an animation and fades away; later it is back at a set place, whole again.
   When the game runs it: once a frame while the enemy is in this action; no C code calls it by name (it is reached
   through an enemy's table of actions), so which enemy uses it is not known yet.
   In: a, the enemy. Out: nothing.

   The pieces, by the number in act[2]:
        0, 1  play animation 2 to its end
        2     fade out: its colour level (the first of its four colour bytes, 255 is full) drops by 8 a frame, about
              32 frames (a second); then it is not drawn, and the level is set back to full for next time
        3     back: drawn, at a fixed place kept in the game's data (D_0074E9C8: 7431, 100, 2664 in game units),
              with full health; the room's record no longer says dead; its next step is chosen
        5     hidden at once, then piece 3

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_ReappearAction(ActorF2 *a) {
    Vec3 pos;
    u8 val;
    s32 slot;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Enemy_PlayOrContinueMotion(a, 2);
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        if (a->unkCE4 < 8) {
            a->act[2]++; /* on to the next piece */
            /* Faded out: hide it, and put its colour level back to full for when it comes back. The original writes 0
               first, then 0xFF. */
            a->unkCE4 = 0;
            a->visible = 0; /* not drawn */
            a->unkCE4 = 0xFF;
        } else {
            a->unkCE4 -= 8;
        }
        /* The same level goes into all four bytes of its colour (three colours and how solid it is). */
        val = a->unkCE4;
        a->unkCE6 = val;
        a->unkCE5 = val;
        a->unkCE7 = val;
        break;
    case 3:
        pos = D_0074E9C8;
        a->visible = 1; /* drawn */
        slot = a->set;
        gEnemySets[slot].dead = 0;
        *(Vec3 *)a->pos = pos;
        a->hp = a->maxHp;
        a->timer2 = 0;
        Enemy_ChooseStepNearPoint(a, slot, &pos);
        break;
    case 5:
        a->act[2] = 3;
        a->visible = 0; /* not drawn */
        Enemy_PlayOrContinueMotion(a, 2);
        break;
    }
}
