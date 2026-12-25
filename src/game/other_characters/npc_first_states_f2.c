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

/* State 0 of the third kind of NPC: sets it up.

   In: a, the NPC. Out: nothing; its record is marked (flags 9), its action and state bytes are cleared, and its step
   counter (0x1168) starts at 0, 20 or 40 by its mode (the word at 0x105C: 3, 6 or 9).

   The same as func_006A08C0, the first kind's.

   The third kind's update (func_00713AC0) runs it every frame in that state.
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
        a->unk1168 = 0;
        break;
    case 6:
        a->unk1168 = 0x14;
        break;
    case 9:
        a->unk1168 = 0x28;
        break;
    }
}

/* The third kind of NPC waits for a signal, plays one scene, and is then hidden.

   What the player sees: the character stands until the story reaches a point, plays its one move (pose 0x65E), and is
   gone.
   When the game runs it: once a frame while the NPC is alive (from run_npc_commands_while_alive).
   In: a, the NPC. Out: nothing.
        step 0: when the game's flag word D_0048FE78 has bit 0x40, start the move, set bit 0x10 there, and (online)
                tell the other players; once bit 0x10 is seen set at the start of a frame, the NPC is not drawn
        step 1: when the move is over (0xFE8 back to 0), the NPC is not drawn

   Games: File 2 only.
   Versions: Japanese. */
void func_00713D80(ActorF2 *a) {
    u32 flags;

    /* Every frame: status flags 0x4000 and 0x10000000 (not known yet), and it keeps its floor. */
    a->unkBB8 |= 0x4000;
    a->unkBB8 |= 0x10000000;
    a->moveFlags = (u16)a->moveFlags | 2;
    switch (a->unk1168) {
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
