/* FILE 2 ONLY | game > enemies > common > enemy_fall_and_reappear_f2.c */
/* GAME.BIN (File 2): enemy actions: a zombie pause that ends at zero, dropping in from above, and coming back. */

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

/* The same as Zombie_PauseTick, but the second timer ends at zero instead of below it.
   File 2 only. */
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

/* Action handler for an enemy that drops in: step 0 starts motion 1, step 1 plays it until frame 16 and step 2
   lowers the enemy by 5 a frame until it reaches the floor, then goes to action 4, step 1.
   File 2 only. */
void Enemy_FallToFloorAction(ActorF2 *a) {
    f32 y;
    f32 lim;

    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->contactFlags |= 1;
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

/* Action handler that brings an enemy back: steps 0 and 1 play motion 2, step 2 fades it out by 8 a frame, and step
   3 puts it at a fixed spot with full health, clears its set's dead flag and lets the next action be picked. Step 5
   hides it and goes on to step 3.
   File 2 only. */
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
            a->unkCE4 = 0;
            a->visible = 0; /* not drawn */
            a->unkCE4 = 0xFF;
        } else {
            a->unkCE4 -= 8;
        }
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
