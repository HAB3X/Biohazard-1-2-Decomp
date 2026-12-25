/* FILE 1 ONLY | game > player > npc_step_motion_eight_idle_f1.c */
/* One scripted job of a computer-run person (an NPC: a survivor the game runs, not a player): waiting for a signal,
   then moving in "way 8" until the move is over.

   Words used here: an NPC's "way" is a number for how it is moving at the moment. Way 0 is its normal way; what way 8
   looks like is not known yet.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "thing.h"
#include "ver.h"
#include "gamedecl.h"
#include "vu0.h"
#include "actor_step.h"
#include "actor_motion_step.h"

/* The record of an NPC's turn in a conversation (0x10A4 bytes into the NPC). Only named here; its fields are in
   game/other_characters/scripted_jobs/scripted_jobs.c. */
typedef struct NpcCycle NpcCycle;


/* Changes how NPC n moves, to way w. If the way is new, its action and step numbers start again from zero. An NPC with
   status flag 0x80000 is left alone (what that flag is for is not known yet). The NPC is also made visible. */
#define SET_NPC_WAY_F1(n, w) \
    do { \
        if (!((n)->status & 0x80000)) { \
            if ((n)->way != (w)) { \
                (n)->act[0] = 0; \
                (n)->act[1] = 0; \
                (n)->act[2] = 0; \
                (n)->act[3] = 0; \
                (n)->wayStep[0] = 0; \
            } \
            (n)->way = (w); \
            (n)->visible = 1; \
        } \
    } while (0)

/* A computer-run person waits for a signal, then plays one scripted animation (request 0x640) until it is done. Way 8
   is the way of moving that plays a requested animation; way 0 is its ordinary way.

   What the player sees: the person behaves normally until something in the game raises its signal; then it plays its
   special animation once and goes back to normal.
   When the game runs it: once a frame for File 1's NPC model 0x64 while it is outside room 0x64
   (dispatch_class64_script_phases, player_27_f1.c).
   In: t, the person. Out: nothing; the person itself is changed.

   The pieces, by the number in n->scriptStep[2]:
        0  wait for the signal; when it comes, ask for the move and tell the other players
        1  wait for the move to finish, then back to the normal way
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StepMotionEightIdle(Thing *t) {
    Npc *n = (Npc *)t; /* the same person, seen as an NPC so its NPC fields have names */

    switch (n->scriptStep[2]) {
    case 0:
        /* Piece 0: wait for the signal, a yes/no value kept in the person (the last of the 16 numbers in its field
           unk_113D; which part of the game sets it is not known yet). */
        if (n->unk_113D[0xF] != 0) {
            n->scriptStep[2] = 1; /* piece 1 next frame */
            n->scriptRequest = 0x640; /* the move asked for, number 0x640 (1600); the numbers are not listed yet */
            n->demoQueued = 1; /* a move is waiting */
            n->scriptKind = 1; /* 1 while the move is under way; the game sets it back to 0 when it is over */
            SET_NPC_WAY_F1(n, 8);
            Npc_SendActionToOthers(n, 1); /* (online) tell the other players' machines */
        } else {
            /* No signal: stay in the normal way. */
            SET_NPC_WAY_F1(n, 0);
        }
        break;
    case 1:
        /* Piece 1: the move is over (scriptKind is back to 0): go on, in the normal way. */
        if (n->scriptKind == 0) {
            n->scriptStep[2]++;
            SET_NPC_WAY_F1(n, 0);
        }
        break;
    }
}
