/* FILE 2 ONLY | game > other characters > command steps > command_steps_small_f2.c */
/* GAME.BIN, File 2 only: small functions of File 2's own code (no File 1 twin): empty ones, ones that return a
   constant, ones that only pass their arguments on to another function, and one getter. */

#include "common.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "actor_motion_step.h"

void func_00600A70(Npc *n);

/* State 5 of an NPC: steps its return to the saved place.
   File 2 only. */
void func_006A5610(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* State 6 of an NPC: steps its walk to the end of its route and into the next room.
   File 2 only. */
void func_006A5620(Npc *n) {
    func_00600A70(n);
}

/* State 3 of an NPC (dying): looks for a change of its command.
   File 2 only. */
void func_006A5630(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* Empty function.
   File 2 only. */
void func_006A5650(void) {
}
