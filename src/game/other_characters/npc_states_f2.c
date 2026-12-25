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

void func_00600A70(Npc *n);
f32 Char_GetDistance(DrawObjFull *o, f32 *p);
/* match: (kept this way to rebuild the original exactly) a function the original calls without handing it anything is
   declared with no list of what it takes. */

/* File 2: state 0 of the first kind of NPC (its update is func_006A07D0), once, when it is placed. It sets marks 1 and
   8 on its saved record (what they stand for is not known yet), clears its scene steps and actions, sets its way to 0
   (standing), and moves it on to state 1 (start). Its scene starts at step 0, 20 or 40 by its setting at byte 0x105C
   (3, 6 or 9; what that setting is is not known yet).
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
#ifdef NON_MATCHING

/* File 2: an armed NPC shoots at an enemy that comes near. Step 0: it takes way 9 (start aiming) and looks for an enemy
   the way its setting 8 says (Npc_FindWantedTarget). When one is within 300 game units and not marked dead in the
   room's enemy list, it notes the enemy's place and takes way 0xC (12: fire again and again). Step 1: when that is over
   (byte 0xFE8 back to 0), it tells the other players and goes back to step 0. func_006A0A90 runs it every frame while
   the NPC lives.
   Not finished: a first draft that does not rebuild the original yet (4 instructions differ: two numbers sit in each
   other's registers), so the game uses the original's code.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A0AB0(Actor *a) {
    ActorF2 *target;

    switch (a->unkFEE) {
    case 0:
        if (a->unkFD3 != 9) {
            a->act[0] = 2;
            a->act[1] = 0;
            a->act[2] = 0;
            a->act[3] = 0;
            a->unkFD4 = 0;
        }
        a->visible = 1; /* drawn */
        a->unkFD3 = 9;
        a->unkFE9 = 8;
        Npc_FindWantedTarget((Npc *)a);
        target = a->unk1040;
        if (target != NULL && !(300.0f <= Char_GetDistance(a,
                target->pos)) && !(gEnemySetsDead[target->unkBB0 * 0x60] & 1)) {
            *(Vec3 *)a->unkFFC = *(Vec3 *)target->pos;
            a->unk1154 = 1;
            if (a->unkFD3 != 0xC) {
                a->act[0] = 2;
                a->act[1] = 0;
                a->act[2] = 0;
                a->act[3] = 0;
                a->unkFD4 = 0;
            }
            a->visible = 1; /* drawn */
            a->unkFD3 = 0xC;
            a->unkFEE = 1;
            a->unkFE8 = 1;
        }
        break;
    case 1:
        if (a->unkFE8 == 0) {
            Npc_SendActionToOthers((Npc *)a);
            a->unkFEE = 0;
        }
        break;
    }
}
#endif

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

/* File 2: takes an NPC out of the scene: its saved record is marked not placed (bit 0 of the record's byte 7 cleared),
   its way goes back to 0 (standing; ActorF2_EnterState sets the way, not the NPC's state at byte 0xFEB), and it is
   hidden. Called from File 2 code still in assembly.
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
