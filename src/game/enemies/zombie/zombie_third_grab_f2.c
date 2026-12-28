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

/* A zombie at a door starts the door moving: it goes on to the next piece, cannot be hit, sets its mark f2_unkD92 to 1
   (not known yet), sets a one-second wait (30 frames at 30 a second), starts the program that moves the door's model
   (Actor_StartDoorModelProgram) and starts its idle motion.
   Runs on the first frame of piece 7 of a door walk (action 7, Zombie_UseDoor, steps 0 and 3, Zombie_GoThroughDoor);
   you see the door begin to open in front of the zombie. The B marks it as the second of two near-copies: the other,
   Zombie_StartDoorScript (zombie_door_f2.c), also sets its movement marks.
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

/* The zombie lets go after its third kind of grab: it plays its let-go motion out, no longer carried along with the
   character it held (moveFlags mark 0x20, MOVE_CARRIED, off), then lies for a while (action 1, step 36,
   Zombie_LieForAWhile) and clears enemy flag 0x2000 (not known yet; Zombie_ThrownOff sets it while it is thrown off).
   Runs every frame of pieces 4 and 5 of the third grab (action 2, Zombie_RunGrab, step 2, Zombie_ThirdGrab); you see
   the zombie drop away from you.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ThirdGrabRelease(Thing *t) {
    t->moveFlags &= 0xFFDF;
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        Enemy_EnterAction(t, 1, 0x24);
        t->enemyFlags &= ~0x2000;
    }
}
