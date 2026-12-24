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
/* match: a macro, as the original writes it out in each of its places. */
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

/* Finds whom the NPC looks for, by its findKind, and keeps it in `found`: the player, character, NPC model or enemy
   with the number findWho (0 to 3), the nearest (4) or furthest (5) fit player in the room, the nearest NPC (6, 7) or
   enemy that is not dead (8, 9), or its target (10).
   File 2 only. */
void Npc_FindWantedTarget(Npc *n) {
    DrawObjFull *best = NULL;
    s32 i;
    DrawObjFull *p;
    f32 d;
    f32 bd;
    s32 r;

    switch (n->findKind) {
    case 0:
        for (i = 0, p = gPlayers; i < 8; i++, p++) {
            if (p->active && p->room == n->room && p->kind == n->findWho) {
                best = p;
                break;
            }
        }
        break;
    case 1: {
        DrawObjFull *q;
        s32 j;

        for (j = 0, q = gPlayers; j < 8; j++, q++) {
            if (q->active && q->room == n->room && q->character == n->findWho) {
                best = q;
                break;
            }
        }
        break;
    }
    case 2:
        for (p = (DrawObjFull *)gNpcList; p != NULL; p = p->next) {
            if (p->active && p->npcModel == n->findWho) {
                best = p;
                break;
            }
        }
        break;
    case 3:
        for (p = gEnemyList; p != NULL; p = p->next) {
            if (p->active && p->kind == n->findWho) {
                best = p;
                break;
            }
        }
        break;
    case 4: {
        DrawObjFull *q;
        s32 j;

        bd = n->followDistance;
        for (q = gPlayers, j = 0; j < 8; j++, q++) {
            if (q->active && q->room == n->room) {
                r = Npc_ClassifyTarget(n, q);
                if (r == 0) {
                    d = Char_GetDistance((DrawObjFull *)n, q->pos);
                    if (!(bd <= d)) {
                        bd = d;
                        best = q;
                    }
                } else if (r == 1) {
                    best = &gPlayers[(u16)n->unkC66];
                }
            }
        }
        break;
    }
    case 5: {
        DrawObjFull *q;
        s32 j;

        bd = n->followDistance;
        for (q = gPlayers, j = 0; j < 8; j++, q++) {
            if (q->active && q->room == n->room) {
                d = Char_GetDistance((DrawObjFull *)n, q->pos);
                if (bd < d) {
                    bd = d;
                    best = q;
                }
            }
        }
        break;
    }
    case 8:
        bd = 10000;
        for (p = gEnemyList; p != NULL; p = p->next) {
            if (p->active && !(gEnemySets[p->character].dead & 1)) {
                d = Char_GetDistance((DrawObjFull *)n, p->pos);
                if (!(bd <= d)) {
                    bd = d;
                    best = p;
                }
            }
        }
        break;
    case 9:
        bd = 0.0f;
        for (p = gEnemyList; p != NULL; p = p->next) {
            if (p->active) {
                d = Char_GetDistance((DrawObjFull *)n, p->pos);
                if (!(bd <= d)) {
                    bd = d;
                    best = p;
                }
            }
        }
        break;
    case 6:
        bd = 10000;
        for (p = (DrawObjFull *)gNpcList; p != NULL; p = p->next) {
            if (p->active) {
                d = Char_GetDistance((DrawObjFull *)n, p->pos);
                if (!(bd <= d)) {
                    bd = d;
                    best = p;
                }
            }
        }
        break;
    case 7:
        bd = 0.0f;
        for (p = (DrawObjFull *)gNpcList; p != NULL; p = p->next) {
            if (p->active) {
                d = Char_GetDistance((DrawObjFull *)n, p->pos);
                if (!(bd <= d)) {
                    bd = d;
                    best = p;
                }
            }
        }
        break;
    case 10:
        best = (DrawObjFull *)n->target;
        break;
    }
    n->found = best;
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
        a->visible = 0;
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
        a->visible = 1;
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
        a->visible = 1;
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
