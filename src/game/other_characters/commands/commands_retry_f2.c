/* FILE 2 ONLY | game > other characters > commands > commands_retry_f2.c */
/* Command states of computer-run characters. */

#include "common.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "item.h"
#include "gamedecl.h"
#include "game.h"
#include "actord.h"
#include "vu0.h"
#include "enemy.h"

void Npc_StepRestoreSavedPose(Npc *n);
void func_00600A70(Npc *n);
void Npc_WaitForLifeToSettle(Npc *n);
void Npc_StepConversationTurn(Thing *n, void *turn);
void func_006A4CE0(ActorF2 *t);
void func_006A4D80(ActorF2 *t);
void func_006A4E50(ActorF2 *t);
void idle_then_advance_script_phase(Actor *t);
void func_006A4820(ActorF2 *t);
void Npc_StandByThenHide(ActorF2 *t);

void Npc_AdvanceScriptPhase(void *a);

/* State 5 of an NPC: steps its return to the saved place.
   File 2 only. */
void func_006A4650(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* State 6 of an NPC: steps its walk to the end of its route and into the next room.
   File 2 only. */
void func_006A4660(Npc *n) {
    func_00600A70(n);
}

/* State 3 of an NPC (dying): looks for a change of its command.
   File 2 only. */
void func_006A4670(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* Steps the NPC's conversation turn (Npc_StepConversationTurn).
   File 2 only. */
void f2_func_006A4680(Thing *n) {
    Npc_StepConversationTurn(n, (u8 *)n + 0x10C0);
}

/* Empty function.
   File 2 only. */
void func_006A4690(void) {
}

/* Runs the handler for the NPC's current phase (three phases).
   File 2 only. */
void func_006A4720(ActorF2 *t) {
    switch (t->unk1168) {
    case 0:
        idle_then_advance_script_phase(&t->actor);
        break;
    case 1:
        func_006A4820(t);
        break;
    case 2:
        Npc_StandByThenHide(t);
        break;
    }
}

/* State 5 of an NPC: steps its return to the saved place.
   File 2 only. */
void func_006A4BA0(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* State 6 of an NPC: steps its walk to the end of its route and into the next room.
   File 2 only. */
void func_006A4BB0(Npc *n) {
    func_00600A70(n);
}

/* State 3 of an NPC (dying): looks for a change of its command.
   File 2 only. */
void func_006A4BC0(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* Empty function.
   File 2 only. */
void func_006A4BE0(void) {
}

/* Runs the handler for the NPC's current phase (three phases).
   File 2 only. */
void f2_func_006A4C70(ActorF2 *t) {
    switch (t->unk1168) {
    case 0:
        func_006A4CE0(t);
        break;
    case 1:
        func_006A4D80(t);
        break;
    case 2:
        func_006A4E50(t);
        break;
    }
}

/* Step 0 enters state 0 and moves on to step 1 when the button bit 0x4000 is set; step 1 advances the route script
   phase.
   File 2 only. */
void func_006A4CE0(ActorF2 *a) {
    switch (a->unkFEE) {
    case 0:
        ActorF2_EnterState(a, 0);
        if (D_0048FFF4[0] & 0x4000) {
            a->unkFEE++;
        }
        break;
    case 1:
        Npc_AdvanceScriptPhase(a);
        break;
    }
}
