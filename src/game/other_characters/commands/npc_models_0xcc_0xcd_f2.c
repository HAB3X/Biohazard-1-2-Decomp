/* FILE 2 ONLY | game > other characters > commands > npc_models_0xcc_0xcd_f2.c */
/* File 2: states 3 to 7 of two computer-run characters, NPC models 0xCC and 0xCD, whose updates are NpcCC_Update and
   NpcCD_Update (commands_f2.c), and their scenes. Words used here (state, way, request, held) are explained in
   ../command_steps/command_steps.c. */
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
void Npc_WalkRouteToNextRoom(Npc *n);
void Npc_WaitForLifeToSettle(Npc *n);
void Npc_StepConversationTurn(Thing *n, void *turn);
void func_006A4CE0(ActorF2 *t);
void func_006A4D80(ActorF2 *t);
void func_006A4E50(ActorF2 *t);
void idle_then_advance_script_phase(Actor *t);
void func_006A4820(ActorF2 *t);
void Npc_StandByThenHide(ActorF2 *t);

void Npc_AdvanceScriptPhase(void *a);

/* State 5 of NpcCC_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose). */
void func_006A4650(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* State 6 of NpcCC_Update: walks the character along its route into the next room. Runs every frame while the
   character is in that state. */
void NpcCC_WalkRoute(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
}

/* State 3 of NpcCC_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle). */
void func_006A4670(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* State 7 of NpcCC_Update: steps the character's turn in a conversation (Npc_StepConversationTurn). */
void f2_func_006A4680(Thing *n) {
    Npc_StepConversationTurn(n, (u8 *)n + 0x10C0);
}

/* State 4 of NpcCC_Update (dead): does nothing. */
void func_006A4690(void) {
}

/* The scene of NPC model 0xCC, every frame while it lives: runs the step for its phase: 0 stand, then move on
   (idle_then_advance_script_phase); 1 walk to a set place (func_006A4820); 2 stand by, then be hidden
   (Npc_StandByThenHide). */
void func_006A4720(ActorF2 *t) {
    switch (t->scriptPhase) {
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

/* State 5 of NpcCD_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose). */
void func_006A4BA0(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* State 6 of NpcCD_Update: walks the character along its route into the next room. Runs every frame while the
   character is in that state. */
void NpcCD_WalkRoute(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
}

/* State 3 of NpcCD_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle). */
void func_006A4BC0(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* State 4 of NpcCD_Update (dead): does nothing. */
void func_006A4BE0(void) {
}

/* The scene of NpcCD_Update's character, every frame while it lives: runs the step for its phase: 0 wait for event
   flag 0x2E (func_006A4CE0), 1 walk to a fixed place (func_006A4D80), 2 leave the game (func_006A4E50). */
void f2_func_006A4C70(ActorF2 *t) {
    switch (t->scriptPhase) {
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

/* File 2: phase 0 of NpcCD_Update's scene, every frame: the character stands (way 0) until event flag 0x2E is set,
   then the scene moves on to phase 1 (it walks off). */
void func_006A4CE0(ActorF2 *a) {
    switch (a->scriptStep[2]) {
    case 0:
        ActorF2_SetWay(a, 0);
        if (D_0048FFF4[0] & 0x4000) {
            a->scriptStep[2]++;
        }
        break;
    case 1:
        Npc_AdvanceScriptPhase(a);
        break;
    }
}
