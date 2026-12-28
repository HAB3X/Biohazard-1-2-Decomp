// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > other characters > npc_run_room_steps_f2.c */
/* What File 2's NPCs do in a room. */

#include "common.h"
#include "npc_run_room_steps_f2.h"

/* Shows an NPC, and has it begin its action afresh when `n` is a new step.
   File 2 only. */
static inline void Npc_ShowInStep(ActorF2 *o, s32 n) {
    if (!(o->unkBB8 & 0x8000000)) {
        if (o->unkFD3 != n) {
            o->act[0] = 0;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            o->unkFD4 = 0;
        }
        o->unkFD3 = n;
        o->visible = 1;
    }
}

/* Runs the step an NPC is in: following, waiting, being shown when an event flag is set, or leaving.
   Runs when func_006F8380 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc_RunRoomStep(ActorF2 *o) {
    NpcRecord *r = &gNpcRecords[o->unkFD1];

    if (r->unk3 == 0) {
        switch (o->scriptPhase) {
        case 0:
            Npc_StepFollowPlayer(o);
            func_006F8750(o);
            break;
        case 1:
            Npc_WalkToRoomSpot(o);
            Npc37_WaitToArrive(o);
            break;
        case 2:
            if (o->room == 0x3F) {
                Npc_ShowInStep(o, 0);
                if (gEventFlags[1] & 0x400) {
                    func_006F8730(o);
                    o->scriptPhase = 10;
                    o->unk103E = 0;
                    Npc_SendActionToOthers(o, 1);
                } else {
                    Npc37_ReturnIfStrayed(o);
                }
            } else {
                func_006F8730(o);
                o->scriptPhase = 0;
                Npc_SendActionToOthers(o, 1);
            }
            break;
        case 3:
            func_006F8C00(o);
            break;
        case 4:
            func_006F8C80(o);
            break;
        case 5:
            func_006F8D40(o);
            break;
        case 6:
            func_006F8DE0(o);
            break;
        case 10:
            Npc_WalkFixedRoute(o);
            break;
        case 11:
            Npc37_WaitForFlag84(o);
            break;
        case 12:
            func_006F92F0(o);
            break;
        }
    } else if (r->unk3 == 4) {
        switch (o->scriptPhase) {
        case 0:
            Npc_ShowInStep(o, 0);
            if (gEventFlags[1] & 0x800) {
                o->scriptPhase++;
            }
            break;
        case 1:
            Npc_ShowInStep(o, 3);
            o->unkFE8 = 1;
            o->scriptPhase++;
        case 2:
            if ((D_47C8E8[gGame.playerNo].v & 0x2000000) || o->unkFE8 == 0) {
                o->visible = 0;
                EvFlag_PutAsOurs(0x2C, 1);
                o->scriptPhase++;
            }
            break;
        case 3:
            break;
        }
    }
}
