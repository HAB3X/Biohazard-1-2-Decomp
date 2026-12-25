/* FILE 2 ONLY | game > enemies > zombie > zombie_third_grab_f2.c */
/* Zombie (File 2): what it does when it lets go after its third grab.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "actor_f2.h"
#include "actord.h"
#include "vu0.h"
#include "gamma_hunter_f1.h"

void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void Enemy_EnterAction(Thing *t, s32 act,
    s32 step);

/* Sets the actor's flags and a 30-frame wait, starts its scene program and motion 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_StartDoorScriptB(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->act[2]++; /* on to the next piece */
    t->f2_unkD92 = 1;
    t->timer1 = 0x1E;
    Actor_StartDoorModelProgram(t, (u8)t->doorModel);
    Zombie_SetMotionBlend(t, 0, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Plays the motion out with flag 0x20 of unk54A off, then sends the enemy to action 1, substate 0x24.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ThirdGrabRelease(Thing *t) {
    t->moveFlags &= 0xFFDF;
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        Enemy_EnterAction(t, 1, 0x24);
        t->enemyFlags &= ~0x2000;
    }
}
