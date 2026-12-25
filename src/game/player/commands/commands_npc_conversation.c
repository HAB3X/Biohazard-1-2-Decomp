/* BOTH GAMES | game > player > commands > commands_npc_conversation.c */
/* The room's other people (NPCs: survivors and such), 0x1170-byte records from the pool gNpcPool, placed from the 64
   records of gNpcRecords: taking turns in the room's talk, whether they are alive, finding who they look for, and the
   messages that keep the other players' machines in step with them.
   An NPC's states: 2 alive, 3 hurt, 4 dead, 5 being put back at its saved place. Frames: 30 a second.

   Games: Both games.
   Versions: Japanese. */

#define D_0023AE88_IS_ARRAY
#define ROOM_ACTOR_ID_IS_INT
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
#include "actor_step.h"
#include "caterpillar_init_f1.h"
#include "game_types.h"
#include "game_talk_speech_decls.h"
#include "commands_npc_conversation_decls.h"

void Room_QueueActorMessage(s32 type, u8 id, u8 *b, u8 player);   /* (game/player/player_4.c: s32s) */
f32 Char_GetDistance(Npc *n, f32 *pos);

/* Queues room message 1 (the message for a person of the room) for the NPC's place in the record list, with an empty
   message body (four bytes of 0), from our player (Room_QueueActorMessage); the room's message list then tells the
   other players' machines about this NPC. The NPC code sends it when an NPC dies. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void queue_actor_message_with_zero_payload(u8 slot) {
    u8 b[4];

    b[0] = 0;
    b[1] = 0;
    b[2] = 0;
    b[3] = 0;
    Room_QueueActorMessage(1, slot, b, gGame.playerNo);
}

/* An NPC's turn in the room's talk, one frame at a time: you hear it speak its line when its turn comes.
   When the game runs it: once a frame while the NPC lives (Npc_DispatchCommandStep and the NPC kinds' own updates).
   In: n, the NPC; b, its turn's state (state, timer, wait). Out: nothing. States:
     0  look for a speaker of its model (Talk_FindTalker); found: wait half that speaker's line (its talkTime, the
        frames left of its speech, at byte 0xDBC) plus 16 frames, about half a second (File 2: 30, one second). Not
        found: ask to talk (when shown: its "wants to speak" byte, talk at 0xDA8, goes to 1), then try again after 8
        frames (about a quarter of a second)
     1  wait; then look again and wait its line's whole length plus 16 frames (File 2: 30)
     2  ask to talk
     3  hold while Talk_IsSpeaker says it speaks
     4  wait out the timer, then start again with an 8-frame wait
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Npc_StepConversationTurn(Npc *n, NpcCycle *b) {
    void *m;

    switch (b->state) {
    case 0:
        b->timer = 0;
        m = Talk_FindTalker(1, n->npcModel, 3);
        if (m != NULL) {
            b->timer = FIELD(m, s16, VER(0xDBC, 0xDCC)) / 2 + VER(0x10, 0x1E);
            b->state = 1;
        } else if (b->wait == 0) {
            if (n->visible != 0) {
                FIELD(n, u8, VER(0xDA8, 0xDAC)) = 1;
            }
            b->wait = 8;
        } else {
            b->wait--;
        }
        break;
    case 1:
        if (b->timer == 0) {
            b->timer = 0;
            b->state = 0;
            m = Talk_FindTalker(1, n->npcModel, 3);
            if (m != NULL) {
                b->timer = FIELD(m, s16, VER(0xDBC, 0xDCC)) + VER(0x10, 0x1E);
                b->state = 2;
            }
        } else {
            b->timer--;
        }
        break;
    case 2:
        b->state = 3;
        FIELD(n, u8, VER(0xDA8, 0xDAC)) = 1;
        break;
    case 3:
        b->timer--;
        if (Talk_IsSpeaker(1, n->npcModel) == 0) {
            b->state = 4;
        }
        break;
    case 4:
        if (--b->timer < 0) {
            b->state = 0;
            b->timer = 0;
            b->wait = 8;
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/commands/commands_f2.c. */
/* Says whether an NPC lives: 2 dead (status bit 0x20, the dead mark), 1 hurt (status bit 0x200, the "being hurt"
   mark, while in the hurt action, action 3, or later), else 0 (alive and well). Name: worked out from what it does.

   When it runs: once a frame from the NPC commands and jobs (Npc_DispatchCommandStep, Job_AdvanceNpcStep and others).
   How the games differ: File 2's copy is in commands_f2.c (bits 0x40 and 0x400).

   Games: File 1 only.
   Versions: Japanese. */
s32 Npc_GetLifeStatus(Npc *n) {
    s32 f = n->status;

    if (f & 0x20) {
        return 2;
    }
    if (f & 0x200) {
        return n->act[0] >= 3;
    }
    return 0;
}

/* Puts an NPC in state s (2 alive, 3 hurt, 4 dead, 5 being put back) and its scripted action back at its first step.
   Name: worked out from what it does.
   When it runs: when an NPC's scripted job or route moves it on (Npc_StepScriptedJob, Npc_WalkRouteToNextRoom).

   Games: Both games.
   Versions: Japanese. */
void Npc_SetAction(Npc *n, s8 s) {
    n->scriptStep[3] = 0;
    n->scriptStep[2] = 0;
    n->scriptStep[1] = 0;
    n->scriptStep[0] = 0;
    n->state = s;
}

/* NOT USED BY FILE 2: its own is in game/player/commands/commands_f2.c. */
/* Whether player p can be what the NPC looks for: answers 2 for "no" (not there, not shown, or hurt, dying or dead:
   any of status bits 0x20 to 0x100), 1 for "its partner" (the NPC is held in a pair, status bit 0x80000, the pair
   mark; it then takes its partner), 0 for "yes". Used by Npc_FindWantedTarget. Name: worked out from what it does.

   How the games differ: File 2's copy is in commands_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
static s32 Npc_ClassifyTarget(Npc *n, DrawObjFull *p) {
    if (p->active && p->visible) {
        if (n->status & 0x80000) {
            return 1;
        }
        return (p->status & 0x1E0) ? 2 : 0;
    }
    return 2;
}

/* NOT USED BY FILE 2: its own is in game/player/commands/commands_f2.c. */
/* Finds who or what an NPC looks for and keeps it in found. By the kind of search (findKind) and who it is for
   (findWho, a number the NPC's record sets):
     0  the player numbered findWho, in its room
     1  the player playing character findWho, in its room
     2  the NPC of model findWho
     3  the monster of kind findWho
     4  the nearest player in its room within followDistance (game units); a player it is paired with is taken, but
        the search goes on, so a nearer player later in the list still wins
     5  the farthest player in its room beyond followDistance
     6  the nearest NPC (within 10000 game units)
     7  none: it starts from distance 0 and keeps only nearer ones (a farthest search, as a good guess, that never
        finds one)
     8, 9  the same for monsters
     10 its target
   Runs from the NPC's step functions. Name: worked out from what it does.

   How the games differ: File 2's copy is not rebuilt from C yet.

   Games: File 1 only.
   Versions: Japanese. */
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
                    d = Char_GetDistance(n, q->pos);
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
                d = Char_GetDistance(n, q->pos);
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
            if (p->active) {
                d = Char_GetDistance(n, p->pos);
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
                d = Char_GetDistance(n, p->pos);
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
                d = Char_GetDistance(n, p->pos);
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
                d = Char_GetDistance(n, p->pos);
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

/* Asks for an NPC's action message (Npc_SendActionToOthers, of kind) to be sent to the other players' machines at the
   end of this frame (Npc_PlayQueuedTransitionMessage). Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Npc_QueueTransitionMessage(Npc *n, u8 kind) {
    n->unk1138 = 1;
    n->unk1139 = kind;
}

/* Does nothing. The NPC updates call it last each frame (an empty hook). Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void actor_command_post_update_original_noop(Npc *n) {
}

/* Sends an NPC's queued action message to the other players' machines (Npc_SendActionToOthers), once. Runs at the end
   of the NPC updates. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Npc_PlayQueuedTransitionMessage(Npc *n) {
    if (n->unk1138) {
        n->unk1138 = 0;
        Npc_SendActionToOthers(n, n->unk1139);
    }
}

/* Queues room message 1 (the message for a person of the room) for record id, with a four-byte body: 1, 1, then the
   new room (b) and 4 (c), from our player; the other players' machines then move that person too. Name: worked out
   from what it does.
   When it runs: when an NPC walks on into another room.

   Games: Both games.
   Versions: Japanese. */
void queue_pair_actor_message(u8 id, s32 b, s32 c) {
    u8 m[4];

    m[2] = b;
    m[3] = c;
    m[0] = 1;
    m[1] = 1;
    Room_QueueActorMessage(1, id, m, gGame.playerNo);
}

#ifndef VERSION_F2
#define SET_NPC_RESTING_WAY(a, w) \
    do { \
        if (!((a)->status & 0x80000)) { \
            if ((a)->way != (w)) { \
                (a)->act[0] = 0; \
                (a)->act[1] = 0; \
                (a)->act[2] = 0; \
                (a)->act[3] = 0; \
                (a)->wayStep[0] = 0; \
            } \
            (a)->way = (w); \
            (a)->visible = 1; \
        } \
    } while (0)

/* State 5 of an NPC: put it back at its saved place and walk it onto the floor there.
   When the game runs it: once a frame in state 5 (Npc_DispatchCommandStep and the NPC kinds' own updates).
   In: a, the NPC. Out: nothing. Pieces, by scriptStep[0]:
     0   hide it, set it at its saved place (standPos) and heading, and tell the others; func_00347240 is called with
         160 game units and that place and heading (assembly, not yet in C)
     1-2 wait 5 frames, then show it walking
     3   walk until it is within 20 game units of the place (or held in a pair); tell the others
     4   done: back to state 2 (alive)
     10  done at once: state 2, shown
   You see the person reappear at its place and step onto it.
   Name: worked out from what it does.
   Code note: pieces 1, 2 and 3 run on into the next, as in the original.

   How the games differ: File 2's copy is in commands_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StepRestoreSavedPose(Npc *a) {
    f32 distance;

    switch (a->scriptStep[0]) {
    case 0:
        a->visible = 0; /* not drawn */
        a->scriptStep[0]++;
        a->unk102C = 0;
        a->status |= 0x1000000;
        a->status &= ~0x80000;
        SET_NPC_RESTING_WAY(a, 0);
        Switch_PlaceById(a->doorTarget, (s32)a);
        *(StepVec3Val *)a->pos = *(StepVec3Val *)a->standPos;
        a->rot[1] = a->standHeading;
        a->walkHeading = a->rot[1];
        *(StepVec3Val *)a->walkGoal = *(StepVec3Val *)a->pos;
        a->demoTimer = 5;
        func_00347240(160.0f, a->walkGoal, a->walkHeading);
        Npc_SendActionToOthers(a, 1);
        return;
    case 1:
        a->scriptStep[0]++;
    case 2:
        a->status &= ~0x80000;
        if (a->demoTimer != 0) {
            a->demoTimer--;
            return;
        }
        a->scriptStep[0]++;
        SET_NPC_RESTING_WAY(a, 1);
        a->visible = 1; /* drawn */
    case 3:
        distance = Char_GetFloorDistance((DrawObjFull *)a, a->walkGoal);
        if (a->status & 0x80000) {
            a->scriptStep[0]++;
            Npc_SendActionToOthers(a, 1);
        } else if (distance < 20.0f) {
            a->status &= ~0x1000000;
            a->scriptStep[0]++;
            Npc_SendActionToOthers(a, 1);
            return;
        } else {
            SET_NPC_RESTING_WAY(a, 1);
            break;
        }
    case 4:
        a->status &= ~0x1000000;
        a->state = 2;
        a->scriptStep[3] = 0;
        a->scriptStep[2] = 0;
        a->scriptStep[1] = 0;
        a->scriptStep[0] = 0;
        memset(&a->unkFF7[1], 0, 16);
        break;
    case 10:
        a->state = 2;
        a->visible = 1; /* drawn */
        Npc_SendActionToOthers(a, 1);
        a->scriptStep[3] = 0;
        a->scriptStep[2] = 0;
        a->scriptStep[1] = 0;
        a->scriptStep[0] = 0;
        memset(&a->unkFF7[1], 0, 16);
        break;
    }
}
#endif
