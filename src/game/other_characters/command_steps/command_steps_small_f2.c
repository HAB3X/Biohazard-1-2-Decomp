/* FILE 2 ONLY | game > other characters > command steps > command_steps_small_f2.c */
/* States 3 to 6 of the File 2 computer-run character whose update is func_006A54C0 (command_steps_f2.c).
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "actor_motion_step.h"

void Npc_WalkRouteToNextRoom(Npc *n);

/* State 5 of func_006A54C0: puts the character back in its saved pose (Npc_StepRestoreSavedPose).
   Games: File 2 only.
   Versions: Japanese. */
void func_006A5610(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* File 2: state 6 of func_006A54C0: walks the character along its route into the next room (Npc_WalkRouteToNextRoom:
   File 2's walk, as File 1's Npc_WalkRouteToNextRoom). Runs every frame while the character is in that state.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A5620(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
}

/* State 3 of func_006A54C0: waits while a hurt character's health settles (Npc_WaitForLifeToSettle).
   Games: File 2 only.
   Versions: Japanese. */
void func_006A5630(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* State 4 of func_006A54C0 (dead): does nothing.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A5650(void) {
}
