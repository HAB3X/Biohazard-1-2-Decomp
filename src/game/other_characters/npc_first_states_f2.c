/* FILE 2 ONLY | game > other characters > npc_first_states_f2.c */
/* Story characters run by the computer (NPCs), File 2: the first states of the third kind of NPC in this folder.

   An NPC here has a "state" (the byte at 0xFEB): 0 set up, 1 and 7 kind-specific, 2 alive and following its commands, 3
   dying, 4 dead, 5 going back to its saved place, 6 walking to the end of its route and into the next room. Each of the
   three kinds of NPC has its own function per state.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_f2.h"
#include "game_other_characters_decls.h"

s32 Npc_SendActionToOthers(ActorF2 *t, s32 a);

extern NpcRecord gNpcRecords[];

/* File 2: state 0 of the third kind of NPC in this folder (its update is func_00713AC0; which NPC models are of this
   kind is decided by File 2's NPC code, still in assembly), once, when it is placed. It sets marks 1 and 8 on its saved
   record (what they stand for is not known yet), clears its scene steps and actions, sets its way to 0 (standing), and
   moves it on to state 1 (start). Its scene starts at step 0, 20 or 40 by its setting at byte 0x105C (3, 6 or 9; what
   that setting is is not known yet). It is the same as func_006A08C0, the first kind's.
   Games: File 2 only.
   Versions: Japanese. */
void func_00713BB0(ActorF2 *a) {
    NpcRecord *r;

    r = &gNpcRecords[a->unkFD1];
    r->flags |= 9;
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
        a->scriptPhase = 0;
        break;
    case 6:
        a->scriptPhase = 0x14;
        break;
    case 9:
        a->scriptPhase = 0x28;
        break;
    }
}

/* File 2: the scene of the third kind of NPC, every frame while it lives (from run_npc_commands_while_alive): the
   character stands until the story reaches a point, plays its one scripted motion (motion 0x65E, way 8) and is gone.
   Step 0: when player flag 0x46 is set (bit 0x40 of D_0048FE78, word 2 of the first flag bank) it starts the motion,
   sets player flag 0x44 there (bit 0x10), and tells the other players online; once flag 0x44 is already set at the
   start of a frame, the character is hidden. When it starts the motion, step 0 moves on to step 1 (func_00713EA0). Step
   1: when the motion is over (byte 0xFE8 back to 0), it is hidden.
   Games: File 2 only.
   Versions: Japanese. */
void func_00713D80(ActorF2 *a) {
    u32 flags;

    /* Every frame: status flags 0x4000 and 0x10000000 (not known yet), and it keeps its floor. */
    a->unkBB8 |= 0x4000;
    a->unkBB8 |= 0x10000000;
    a->moveFlags = (u16)a->moveFlags | 2;
    switch (a->scriptPhase) {
    case 0:
        flags = D_0048FE78[0];
        if (flags & 0x10) {
            a->visible = 0; /* not drawn */
        } else if (flags & 0x40) {
            D_0048FE78[0] = flags | 0x10;
            a->unk1178 = 0;
            a->unkFF0 = 0x65E;
            a->unkFF2 = 0;
            a->unk1167 = 1;
            a->unkFE8 = 1;
            ActorF2_EnterState(a, 8);
            func_00713EA0(a);
            Npc_SendActionToOthers(a, 1);
        }
        break;
    case 1:
        if (a->unkFE8 == 0) {
            a->visible = 0; /* not drawn */
        }
        break;
    }
}
