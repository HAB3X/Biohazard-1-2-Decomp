/* FILE 2 ONLY | game > other characters > npc_states_f2.c */
/* Story characters run by the computer (NPCs), File 2: the short state functions of the three kinds. Several are the
   same function three times over, once per kind.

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

void func_00600A70(Npc *n);
/* Written this way so it rebuilds the original exactly; the game plays the same. match: no prototype, the caller
   passes none of its arguments. */

/* State 0 of the first kind of NPC: sets it up.

   In: a, the NPC. Out: nothing; its record is marked (flags 9), its action and state bytes are cleared, and its step
   counter (0x1168) starts at 0, 20 or 40 by its mode (the word at 0x105C: 3, 6 or 9).

   Games: File 2 only.
   Versions: Japanese. */
void func_006A08C0(ActorF2 *a) {
    NpcRecord *npc;

    npc = &gNpcRecords[a->unkFD1];
    npc->flags |= 9;
    a->unkFEF = 0;
    a->unkFEE = 0;
    a->unkFED = 0;
    a->unkFEC = 0;
    a->act[0] = 0;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    a->unkFD4 = 0;
    a->unkFD3 = 0;
    a->unkFEB = 1;
    ActorF2_EnterState(a, 0);
    switch (a->unk105C) {
    case 3:
    default:
        a->unk1168 = 0;
        break;
    case 6:
        a->unk1168 = 20;
        break;
    case 9:
        a->unk1168 = 40;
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
    func_00600A70(n);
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

/* State 6 of the second kind of NPC: it walks to the end of its route and into the next room.

   Games: File 2 only.
   Versions: Japanese. */
void func_00712FB0(Npc *n) {
    func_00600A70(n);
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

/* Takes an NPC out of the scene: its record says "not placed", it goes back to state 0, and it is not drawn.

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
