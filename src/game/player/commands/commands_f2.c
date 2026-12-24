/* FILE 2 ONLY | game > player > commands > commands_f2.c */
/* Starting, refusing and cancelling a character's actions. */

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

/* Whether a target is fit for the NPC: 2 when it is gone, hidden or has a flag of 0x1E0, 1 when the NPC is frozen,
   else 0.
   File 2 only. */
static s32 Npc_ClassifyTarget(Npc *n, DrawObjFull *p) {
    if (p->active && p->visible) {
        if (n->status & 0x8000000) {
            return 1;
        }
        return (p->status & 0x1E0) ? 2 : 0;
    }
    return 2;
}

/* Returns 2 when the NPC is dead (flag 0x40), 1 when it is knocked down in a late action, and 0 otherwise.
   File 2 only. */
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

/* Restore sequence of an actor that goes back to its saved pose: puts it at the saved position and yaw, waits five
   frames, then waits until the floor under it is within 20 units (or the 0x08000000 flag is set), and ends by clearing
   its work bytes.
   File 2 only. */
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

/* Clears the actor's transient command flag and resets its pad state so that no button reads as pressed.
   File 2 only. */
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
