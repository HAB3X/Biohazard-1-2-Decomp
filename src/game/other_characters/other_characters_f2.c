/* FILE 2 ONLY | game > other characters > other_characters_f2.c */
/* Story characters run by the computer (NPCs), File 2: the per-frame update of the first kind, the state functions the
   kinds share, and the second kind's own steps (it waits for a player, walks a route, and leaves). Two small job
   functions are here too.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "job.h"
#include "thing.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "rwork.h"
#include "sce.h"
#include "actor_f2.h"
#include "actorm.h"
#include "game.h"
#include "actor_steps_f2.h"
#include "caterpillar_init_f1.h"
#include "game_player_commands_decls.h"
#include "game_other_characters_file_types.h"

extern void (*D_00717870[])(Job *j);
extern void (*D_00717830[])(Job *j);
void Actor_PlayKindSound();
void Player_StepReduced(Npc *n);
void send_periodic_actions_to_others(Npc *n);
void actor_command_post_update_original_noop(Npc *n);
void func_006A08C0(Npc *n);
void func_006A09A0(Npc *n);
void func_006A0A10(Npc *n);
void func_006A09E0(Npc *n);
void func_006A09C0(Npc *n);
void func_006A09D0(Npc *n);
void func_006A09F0(Npc *n);
void func_006A0A00(Npc *n);

/* An NPC's turn in a conversation: its record sits at 0x10C0 in the NPC's work area. */
typedef struct NpcCycle NpcCycle;
#define NPC_CYCLE(n) ((NpcCycle *)((u8 *)(n) + 0x10C0))

void Npc_StepConversationTurn(Npc *n, NpcCycle *c);
void Npc_StepRestoreSavedPose(Thing *t);
void Npc_WaitForCharacterWithin300();
void func_00600A70(void);

extern SlotRecord gNpcRecords[];


void Npc_FindWantedTarget();
f32 Char_GetDistance(void *o, f32 *pos);
void Npc_WalkTo(ActorF2 *a, f32 *to);
void Nav_GetNodePos(f32 *out, u8 node);
s32 Room_ActorIsOurs(s32 type, s32 id);
s32 Npc_SendActionToOthers(ActorF2 *t, s32 a);

extern RouteCopy D_00750E90;
extern u8 D_00750EA8[];
extern Vec3 D_00750EB8;

s32 func_0058EBD0(void);
extern void (*D_00750FA0[])(Job *j, DrawObjFull *p);
extern u8 D_0048C019[];

/* Runs the function for a job's kind. (A "job" is a small task the game keeps running for a character, such as using an
   object.) Offline, the jobs of partners use their own table of functions.

   It is Flashback's event function (row 26 of D_006D66F0, by scenario), which room script op 0xD0 starts as a job;
   run_active_jobs then runs it every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_RunHandler(Job *j) {
    if (is_session_offline() == 1 && j->player != 0) {
        D_00717870[j->kind](j);
    } else {
        D_00717830[j->kind](j);
    }
}

/* Waits for a character to finish with something, then sends it to step 0x6E of the normal action.

   In: a, the character. Out: 1 when the step was changed; 0 while still waiting.
        a partner run by the computer (unkBB4 set): waits out its timer
        a player: waits for the button with bit 0x20; any button press also plays the character's sound and sets
        the byte at 0xD14 to 5 (1 with no press)

   It is row 109 of the step-check table gActionOneStepChecks, run every frame while a character is in that step.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00601D80(ActorD *a) {
    if (a->unkBB4 != 0) {
        if (a->timer3 != 0) {
            a->timer3--;
        }
        if (a->timer3 == 0) {
            a->act[0] = 1;
            a->act[1] = 0x6E;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart((DrawObjFull *)a); /* remember where it stands as this begins */
            return 1;
        }
        return 0;
    }
    if (a->unkF88 != 0) {
        a->unkD14 = 5;
        Actor_PlayKindSound(a, 0, 0);
    } else {
        a->unkD14 = 1;
    }
    if (a->unkF88 & 0x20) {
        a->act[0] = 1;
        a->act[1] = 0x6E;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart((DrawObjFull *)a); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* Runs the first kind of NPC for one frame: the function for its state, then the parts every NPC shares (its reduced
   character step, any queued scene message, the regular messages to the other players).

   The code at 0x00662DC0 runs it every frame for each NPC of that kind.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A07D0(Npc *n) {
    switch (n->state) {
    case 0:
        func_006A08C0(n);
        break;
    case 1:
        func_006A09A0(n);
        break;
    case 2:
        func_006A0A10(n);
        break;
    case 3:
        func_006A09E0(n);
        break;
    case 5:
        func_006A09C0(n);
        break;
    case 6:
        func_006A09D0(n);
        break;
    case 7:
        func_006A09F0(n);
        break;
    case 4:
        func_006A0A00(n);
        break;
    }
    Player_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* State 1 of the first kind of NPC: it is shown, goes to state 2 (alive), and takes its turn in the conversation.

   func_006A07D0 runs it every frame in that state.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A09A0(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* State 7 of the first kind of NPC: it only takes its turn in the conversation.

   func_006A07D0 runs it every frame in that state.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A09F0(Npc *n) {
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* The first kind of NPC's own step while alive: sets status flag 0x10000000 and runs Npc_WaitForCharacterWithin300
   (going to the one it is looking for).

   The code at 0x006A0A10 calls it every frame.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A0A90(Person *o) {
    o->status |= 0x10000000;
    Npc_WaitForCharacterWithin300(&o->actor);
}

/* State 0 of the second kind of NPC: sets it up. Its record is marked, its action and state bytes are cleared, and its
   route starts from the first point.

   The second kind's update (the code at 0x00712D10) runs it every frame in that state.
   Games: File 2 only.
   Versions: Japanese. */
void func_00712E00(ActorF2 *a) {
    SlotRecord *r = &gNpcRecords[a->unkFD1];

    r->flags2 |= 1;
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
    a->unk103E = 0;
    a->unk1168 = 0;
}

/* State 1 of the second kind of NPC: it is shown and goes to state 2 (alive).

   Online, only the machine that owns the NPC does this (and tells the others), and only when byte 3 of the NPC's record
   is clear. Every frame it also takes its turn in the conversation.

   The same code as reset_command_steps_to_two_and_send in scripted_jobs.c.

   The second kind's update (the code at 0x00712D10) runs it every frame in that state.
   Games: File 2 only.
   Versions: Japanese. */
void func_00712EB0(Npc *n) {
    SlotRecord *r = &gNpcRecords[n->slot];

    if (is_session_submode_1_or_2() == 1 && r->unk3 == 0) {
        if (Room_ActorIsOurs(1, n->slot)) {
            n->scriptStep[3] = 0;
            n->scriptStep[2] = 0;
            n->scriptStep[1] = 0;
            n->scriptStep[0] = 0;
            n->act[3] = 0;
            n->act[2] = 0;
            n->act[1] = 0;
            n->act[0] = 0;
            n->state = 2;
            n->visible = 1; /* drawn */
            Npc_SendActionToOthers((ActorF2 *)n, 0);
        }
    } else {
        n->scriptStep[3] = 0;
        n->scriptStep[2] = 0;
        n->scriptStep[1] = 0;
        n->scriptStep[0] = 0;
        n->act[3] = 0;
        n->act[2] = 0;
        n->act[1] = 0;
        n->act[0] = 0;
        n->state = 2;
        n->visible = 1; /* drawn */
    }
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* State 5 of the second kind of NPC: it goes back to its saved place; nothing can hit it meanwhile.

   The second kind's update (the code at 0x00712D10) runs it every frame in that state.
   Games: File 2 only.
   Versions: Japanese. */
void func_00712FA0(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    Npc_StepRestoreSavedPose(t);
}

/* State 7 of the second kind of NPC: it only takes its turn in the conversation.

   The second kind's update (the code at 0x00712D10) runs it every frame in that state.
   Games: File 2 only.
   Versions: Japanese. */
void func_00712FD0(Npc *n) {
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* Moves the second kind of NPC on to its next step: adds one to its step counter (0x1168) and clears three of its step
   bytes.

   Each of the second kind's steps below calls it when its step is done.
   Games: File 2 only.
   Versions: Japanese. */
static void func_007131A0(ActorF2 *a) {
    a->unkFEC = 0;
    a->unk1168++;
    a->unkFEE = 0;
    a->unkFEF = 0;
}

/* The second kind of NPC stands and waits for the player it is looking for (within 800 units). When that player is one
   played by a person (unkBB4 is 0), it goes on to its next step.

   Distances are in game units. The second kind's step code (the code at 0x00713080) runs it every frame in that
   step.
   Games: File 2 only.
   Versions: Japanese. */
void func_007131C0(ActorF2 *a) {
    ActorF2_EnterState(a, 0);
    a->unkFF8 = 800.0f;
    a->unkFE9 = 4;
    Npc_FindWantedTarget(a);
    if (a->unk1040 != NULL && a->unk1040->unkBB4 == 0) {
        func_007131A0(a);
    }
}

/* The second kind of NPC walks to a fixed first point (D_00750E90). Within 20 units of it the NPC is hidden, stands,
   and goes on to its next step.

   Distances are in game units. The second kind's step code (the code at 0x00713080) runs it every frame in that
   step.
   Games: File 2 only.
   Versions: Japanese. */
void func_00713260(ActorF2 *a) {
    RouteCopy r;

    r = D_00750E90;
    a->moveFlags |= 1; /* for this frame: walls do not stop it */
    a->unk113C[0] = r.v[0];
    a->unk113C[1] = r.v[1];
    a->unk113C[2] = r.v[2];
    Npc_WalkTo(a, a->unk113C);
    ActorF2_EnterState(a, 2);
    if (!(20.0f <= Char_GetDistance(a, a->unk113C))) {
        a->visible = 0; /* not drawn */
        ActorF2_EnterState(a, 0);
        func_007131A0(a);
    }
}

/* The second kind of NPC picks the next point of its route.

   Only the machine that owns the NPC decides. When the player it is looking for is there, it takes the next point from
   the list D_00750EA8: with a point, step 1 (walk there); at the end of the list, step 2. The other players are told.

   The second kind's step code (the code at 0x00713080) runs it every frame in that step.
   Games: File 2 only.
   Versions: Japanese. */
void func_007133F0(ActorF2 *a) {
    s32 node;

    ActorF2_EnterState(a, 0);
    if (Room_ActorIsOurs(1, a->unkFD1) != 0) {
        a->unkFF8 = 800.0f;
        a->unkFE9 = 4;
        Npc_FindWantedTarget(a);
        if (a->unk1040 != NULL && a->unk1040->unkBB4 == 0) {
            node = D_00750EA8[a->unk103E];
            func_007131A0(a);
            if (node != 0) {
                Nav_GetNodePos(a->unk113C, node);
                a->unk1168 = 1;
            } else {
                a->unk1168 = 2;
            }
            Npc_SendActionToOthers(a, 1);
        }
    }
}

/* The second kind of NPC walks to the present point of its route. Within 40 units it moves on to the next point, goes
   back to step 0, and tells the other players.

   Distances are in game units. The second kind's step code (the code at 0x00713080) runs it every frame in that
   step.
   Games: File 2 only.
   Versions: Japanese. */
void func_007134E0(ActorF2 *a) {
    Nav_GetNodePos(a->unk113C, D_00750EA8[a->unk103E]);
    Npc_WalkTo(a, a->unk113C);
    ActorF2_EnterState(a, 2);
    if (!(40.0f <= Char_GetDistance(a, a->unk113C))) {
        a->unk103E++;
        func_007131A0(a);
        a->unk1168 = 0;
        Npc_SendActionToOthers(a, 1);
    }
}

/* The second kind of NPC walks to its last, fixed point (D_00750EB8). Within 40 units it goes on to its next step and
   tells the other players.

   Distances are in game units. The second kind's step code (the code at 0x00713080) runs it every frame in that
   step.
   Games: File 2 only.
   Versions: Japanese. */
void func_007135B0(ActorF2 *a) {
    *(Vec3 *)a->unk113C = D_00750EB8;
    Npc_WalkTo(a, a->unk113C);
    ActorF2_EnterState(a, 2);
    if (!(40.0f <= Char_GetDistance(a, a->unk113C))) {
        func_007131A0(a);
        Npc_SendActionToOthers(a, 1);
    }
}

/* Makes an NPC stand still (its pose state 0).

   The second kind's step code (the code at 0x00713080) calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc_EnterIdle(ActorF2 *n) {
    ActorF2_EnterState(n, 0);
}

/* State 1 of the third kind of NPC: it is shown, goes to state 2 (alive), and takes its turn in the conversation.

   The third kind's update (the code at 0x00713AC0) runs it every frame in that state. It is also rows 79 and 87 of
   the table D_00744ED8.
   Games: File 2 only.
   Versions: Japanese. */
void func_00713C90(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* State 6 of the third kind of NPC: it walks to the end of its route and into the next room (func_00600A70).

   The third kind's update (the code at 0x00713AC0) runs it every frame in that state.
   Games: File 2 only.
   Versions: Japanese. */
void func_00713CC0(void) {
    func_00600A70();
}

/* State 7 of the third kind of NPC: it only takes its turn in the conversation.

   The third kind's update (the code at 0x00713AC0) runs it every frame in that state.
   Games: File 2 only.
   Versions: Japanese. */
void func_00713CE0(Npc *n) {
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* Runs one frame of a job that has steps: the function for its step, from the table D_00750FA0.

   In: j, the job. Out: nothing. When func_0058EBD0 says so, the job jumps to step 2 first. For a player who is not a
   computer-run partner, D_0048C019 is set to 3.

   It is row 1 of the job table jtbl_00750F80 (ScenarioTask_RunTypeHandlerB runs that table by type), run every frame
   while the job lives.
   Games: File 2 only.
   Versions: Japanese. */
void func_00714160(Job *j) {
    DrawObjFull *p = &gPlayers[j->player];

    if (func_0058EBD0()) {
        j->step = 2;
        FIELD(j, s16, 0xC) = 0;
    }
    if (p->isNpc == 0) {
        D_0048C019[0] = 3;
    }
    D_00750FA0[j->step](j, p);
}
