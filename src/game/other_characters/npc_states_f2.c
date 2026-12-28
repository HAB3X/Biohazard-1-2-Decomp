/* FILE 2 ONLY | game > other characters > npc_states_f2.c */
/* Story characters run by the computer (NPCs), File 2: the states of three kinds of NPC. An NPC here has a "state" (the
   byte at 0xFEB): 0 set up, 1 and 7 kind-specific, 2 alive and following its scene, 3 hurt (it waits for its health to
   settle), 4 dead, 5 going back to its saved place, 6 walking to the end of its route and into the next room. Its "way"
   (byte 0xFD3) is how it moves now; see command_steps/command_steps.c.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "effect.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "enemy.h"
#include "item.h"
#include "vu0.h"
#include "ver.h"
#include "actor_motion_step.h"
#include "game_player_commands_decls.h"

extern NpcRecord gNpcRecords[];

void Npc_WalkRouteToNextRoom(Npc *n);
/* match: (kept this way to rebuild the original exactly) a function the original calls without handing it anything is
   declared with no list of what it takes. */

/* File 2: state 0 of the first kind of NPC (models 0x12, 0x66 and 0x6A; its update is func_006A07D0), once, when it is
   placed. It sets marks 1 and 8 on its saved record (what they stand for is not known yet), clears its scene steps and
   actions, sets its way to 0 (standing), and moves it on to state 1 (start). Its scene starts at step 0, 20 or 40 by
   its setting at byte 0x105C (3, 6 or 9; what that setting is is not known yet).
   Games: File 2 only.
   Versions: Japanese. */
void func_006A08C0(ActorF2 *a) {
    NpcRecord *npc;

    npc = &gNpcRecords[a->unkFD1];
    npc->flags |= 9;
    a->scriptStep[3] = 0;
    a->scriptStep[2] = 0;
    a->scriptStep[1] = 0;
    a->scriptStep[0] = 0;
    a->act[0] = 0;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    a->wayStep = 0;
    a->way = 0;
    a->state = 1;
    ActorF2_EnterState(a, 0);
    switch (a->unk105C) {
    case 3:
    default:
        a->scriptPhase = 0;
        break;
    case 6:
        a->scriptPhase = 20;
        break;
    case 9:
        a->scriptPhase = 40;
        break;
    }
}

/* State 5 of the first kind of NPC: it goes back to its saved place.

   Games: File 2 only.
   Versions: Japanese. */
void func_006A09C0(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* State 6 of the first kind of NPC: it walks to the end of its route and into the next room.

   Games: File 2 only.
   Versions: Japanese. */
void func_006A09D0(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
}

/* State 3 of the first kind of NPC (dying): waits to see whether it recovers or dies.

   Games: File 2 only.
   Versions: Japanese. */
void func_006A09E0(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* State 4 of the first kind of NPC (dead): nothing to do.

   Games: File 2 only.
   Versions: Japanese. */
void func_006A0A00(void) {
}

/* State 6 of the second kind of NPC (model 0x2F): it walks to the end of its route and into the next room.

   Games: File 2 only.
   Versions: Japanese. */
void Npc2F_WalkRoute(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
}

/* State 3 of the second kind of NPC (dying): waits to see whether it recovers or dies.

   Games: File 2 only.
   Versions: Japanese. */
void func_00712FC0(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* State 4 of the second kind of NPC (dead): nothing to do.

   Games: File 2 only.
   Versions: Japanese. */
void func_00712FE0(void) {
}

/* File 2: takes an NPC out of the scene: its saved record is marked not placed (bit 0 of the record's byte 7 cleared),
   its way goes back to 0 (standing; ActorF2_EnterState sets the way, not the NPC's state at byte 0xFEB), and it is
   hidden.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc_Hide(ActorF2 *a) {
    gNpcRecords[a->unkFD1].unk7 &= 0xFE;
    ActorF2_EnterState(a, 0);
    a->visible = 0; /* not drawn */
}

/* State 5 of the third kind of NPC: it goes back to its saved place.

   Games: File 2 only.
   Versions: Japanese. */
void func_00713CB0(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* State 3 of the third kind of NPC (dying): waits to see whether it recovers or dies.

   Games: File 2 only.
   Versions: Japanese. */
void func_00713CD0(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* State 4 of the third kind of NPC (dead): nothing to do.

   Games: File 2 only.
   Versions: Japanese. */
void func_00713CF0(void) {
}
