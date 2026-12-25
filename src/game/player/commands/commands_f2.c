/* FILE 2 ONLY | game > player > commands > commands_f2.c */
/* File 2's own copies of four NPC and player pieces from commands_npc_conversation.c and player_cancel_for_reaction.c.
   File 2's NPC data differs from File 1's (ActorSaved here), so the shared C does not rebuild File 2.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "model.h"
#include "item.h"
#include "gamedecl.h"
#include "thing.h"
#include "effect.h"
#include "message.h"
#include "actor_f2.h"
#include "actorm.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "game_player_types.h"
#include "game_player_commands_f2_decls.h"
#include "commands_f2_decls.h"

void Switch_PlaceById(u8 a, ActorSaved *b);
void Npc_SendActionToOthers(ActorSaved *a, s32 kind);
f32 Char_GetFloorDistance(ActorSaved *a, f32 *to);


/* While flag 0x08000000 is clear, marks the actor as resting in the given mode: its action bytes are cleared when the
   mode changes. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: a macro, as the original
   writes it out in each of its places. */
#define SET_RESTING_MODE(a, mode) \
    do { \
        if (!((a)->flags & 0x08000000)) { \
            if ((a)->unkFD3 != (mode)) { \
                (a)->act[0] = 0; \
                (a)->act[1] = 0; \
                (a)->act[2] = 0; \
                (a)->act[3] = 0; \
                (a)->unkFD4 = 0; \
            } \
            (a)->unkFD3 = (mode); \
            (a)->visible = 1; \
        } \
    } while (0)

/* Whether player p can be what the NPC looks for: answers 2 for "no" (not there, not shown, or hurt, dying or dead:
   any of status bits 0x20 to 0x100), 1 for "not now" (the NPC is held in a pair: status bit 0x8000000, the pair
   mark), 0 for "yes". Name: worked out from what it does.

   When it runs: when an NPC looks for the player it wants (Npc_FindWantedTarget).
   How the games differ: File 1's pair bit is 0x80000.

   Games: File 2 only.
   Versions: Japanese. */
static s32 Npc_ClassifyTarget(Npc *n, DrawObjFull *p) {
    if (p->active && p->visible) {
        if (n->status & 0x8000000) {
            return 1;
        }
        return (p->status & 0x1E0) ? 2 : 0;
    }
    return 2;
}

/* Says whether an NPC lives: 2 dead (status bit 0x40, File 2's dead mark), 1 hurt (status bit 0x400, File 2's
   "being hurt" mark, while in the hurt action, action 3, or later; it also clears unkFCC, a byte of the NPC's not
   named yet), else 0 (alive and well). Name: worked out from what it does.

   When it runs: once a frame from File 2's NPC commands and jobs (run_npc_commands_while_alive and others).
   How the games differ: File 1 tests bits 0x20 and 0x200.

   Games: File 2 only.
   Versions: Japanese. */
s32 Npc_GetLifeStatus(DrawObjFull *n) {
    s32 f = n->status;

    if (f & 0x40) {
        return 2;
    }
    if (f & 0x400) {
        if (n->act[0] < 3) {
            return 0;
        }
        n->unkFCC = 0;
        return 1;
    }
    return 0;
}

/* State 5 of an NPC (put back at its saved place; the NPC's states: 2 alive, 3 hurt, 4 dead, 5 this): it is set at
   its saved place and walked onto the floor there. You see the person reappear and walk a step. Pieces, by step:
     0   hide it, set it at its saved place and heading, and tell the others; func_34A530 is called with 160 game
         units and that place and heading (assembly, not yet in C)
     1-2 wait 5 frames (the count unkFE0), then show it walking
     3   walk until it is within 20 game units of the place (or held in a pair); tell the others
     4   done: back to state 2 (alive)
     10  done at once: state 2, shown
   unkFEB (set to 2 at the end) is a byte of the NPC's not named yet. Runs once a frame in state 5. Name: worked out
   from what it does.
   Code note: pieces 1, 2 and 3 run on into the next, as in the original.

   How the games differ: File 1's copy is in commands_npc_conversation.c.

   Games: File 2 only.
   Versions: Japanese. */
void Npc_StepRestoreSavedPose(ActorSaved *a) {
    f32 distance;

    switch (a->step) {
    case 0:
        a->visible = 0; /* not drawn */
        a->step++;
        a->unk1048 = 0;
        a->flags |= 0x4000;
        a->flags &= ~0x08000000;
        SET_RESTING_MODE(a, 0);
        Switch_PlaceById(a->unk1170, a);
        *(Vec3Copy *)a->pos = *(Vec3Copy *)a->savedPos;
        a->yaw = a->savedYaw;
        a->restoreYaw = a->yaw;
        *(Vec3Copy *)a->restorePos = *(Vec3Copy *)a->pos;
        a->unkFE0 = 5;
        func_34A530(160.0f, a->restorePos, a->restoreYaw);
        Npc_SendActionToOthers(a, 1);
        return;
    case 1:
        a->step++;
    case 2:
        a->flags &= ~0x08000000;
        if (a->unkFE0 != 0) {
            a->unkFE0--;
            return;
        }
        a->step++;
        SET_RESTING_MODE(a, 1);
        a->visible = 1; /* drawn */
    case 3:
        distance = Char_GetFloorDistance(a, a->restorePos);
        if (a->flags & 0x08000000) {
            a->step++;
            Npc_SendActionToOthers(a, 1);
        } else if (distance < 20.0f) {
            a->flags &= ~0x4000;
            a->step++;
            Npc_SendActionToOthers(a, 1);
            return;
        } else {
            SET_RESTING_MODE(a, 1);
            break;
        }
    case 4:
        a->flags &= ~0x4000;
        a->unkFEB = 2;
        a->unkFEF = 0;
        a->unkFEE = 0;
        a->unkFED = 0;
        a->step = 0;
        memset(a->unk1018, 0, 0x10);
        break;
    case 10:
        a->unkFEB = 2;
        a->visible = 1; /* drawn */
        Npc_SendActionToOthers(a, 1);
        a->unkFEF = 0;
        a->unkFEE = 0;
        a->unkFED = 0;
        a->step = 0;
        memset(a->unk1018, 0, 0x10);
        break;
    }
}

/* Drops what a character was doing so a reaction can start: no command is pending, the "script's command" status
   mark (File 2's bit 0x1000) comes off, and when a script held its controls (unkBD0) the buttons are let go. You
   see the character break off and react. Runs from Char_StartReaction and reaction 0 (the first entry of the
   reaction table).
   Name: worked out from what it does.

   How the games differ: File 1 clears status bit 0x200000.

   Games: File 2 only.
   Versions: Japanese. */
void Player_CancelForReaction(DrawObjFull *o) {
    gWorldState.commandPending = 0;
    o->status &= ~0x1000;
    if (o->unkBD0) {
        o->unkBD0 = 0;
        o->ctrl.prev[0] = o->ctrl.cur;
        o->ctrl.repeat = 0;
        o->ctrl.released = 0;
        o->ctrl.pressed = 0;
    }
}
