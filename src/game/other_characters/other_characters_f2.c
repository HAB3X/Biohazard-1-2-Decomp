/* FILE 2 ONLY | game > other characters > other_characters_f2.c */
/* Story characters run by the computer (NPCs), File 2: the every-frame update of the first kind, the state steps the
   kinds share, and the second kind's own scene (it waits for a player, walks a route, and leaves). Two small job steps
   are here too. Which NPC models are of each kind is decided by File 2's NPC code (Npc_PlaceFromScenario, still in
   assembly). Places are given as (across, height, along) in game units. Words used here (state, way, request, held)
   are explained in command_steps/command_steps.c.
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
void Npc_WalkRouteToNextRoom();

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

/* Flashback (scenario 26; its place in the per-scenario list D_006D66F0): runs the step for a room job's kind, from
   Flashback's own list of jobs (D_00717830; offline, the computer partners' jobs use D_00717870). A room script starts
   the job with its command 0xD0; run_active_jobs then runs it every frame (30 a second) until the job ends.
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

/* File 2: the check of action 1's step 0x6D (row 109 of gActionOneStepChecks), every frame while a character is in that
   step: it waits, then sends the character on to step 0x6E of action 1 (the walk through a door, with the door's model
   moving along). Out: 1 when it moved the character on, 0 while still waiting. A computer-run character (byte 0xBB4
   set) waits out its timer. A player waits for the confirm control (CTRL_CONFIRM, 0x20); while any control is pressed
   the character makes its sound and byte 0xD14 is set to 5 (1 when nothing is pressed; its use is not known yet).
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

/* File 2: runs the first kind of NPC for one frame: the step for its state, then the updates every such character gets
   (it moves its body with Player_StepReduced, plays any message waiting for it, sends its actions to the other players
   online, and runs an empty step the original keeps). File 2's NPC code (Npc_PlaceFromScenario, still in assembly)
   runs it every frame for each NPC of that kind.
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

/* File 2: the first kind of NPC's own step while it lives: sets its status bit 0x10000000 (its use is not known yet)
   and runs Npc_WaitForCharacterWithin300 (it aims and fires at an enemy that comes near). func_006A0A10 calls it every
   frame.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A0A90(Person *o) {
    o->status |= 0x10000000;
    Npc_WaitForCharacterWithin300(&o->actor);
}

/* File 2: state 0 of the second kind of NPC, once, when it is placed: sets mark 1 on its saved record (record byte
   flags2; what it stands for is not known yet), clears its scene steps and actions, sets its way to 0 (standing),
   starts its route from the first point, and moves it on to state 1 (start). func_00712D10, the second kind's update,
   runs it.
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
    a->scriptPhase = 0;
}

/* File 2: state 1 of the second kind of NPC: it is shown and goes to state 2 (alive). In the online modes where the
   record's byte 3 counts (is_session_submode_1_or_2) and that byte is clear, only the machine that owns the NPC does
   this, and it tells the others; otherwise (byte 3 set, or another mode) every machine does it at once, with no owner
   check. Every frame it also takes its turn in the conversation. The same code as reset_command_steps_to_two_and_send
   in scripted_jobs.c. func_00712D10, the second kind's update, runs it every frame in that state.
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

/* File 2: state 5 of the second kind of NPC: it goes back to its saved place, and nothing can hit it meanwhile.
   func_00712D10 runs it every frame in that state.
   Games: File 2 only.
   Versions: Japanese. */
void func_00712FA0(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    Npc_StepRestoreSavedPose(t);
}

/* File 2: state 7 of the second kind of NPC: it only takes its turn in the conversation. func_00712D10 runs it every
   frame in that state.
   Games: File 2 only.
   Versions: Japanese. */
void func_00712FD0(Npc *n) {
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* File 2: moves the second kind of NPC's scene on to its next step: adds one to its scene step (byte 0x1168) and clears
   the three bytes of the step's own progress. Each of the second kind's steps below calls it when its step is done.
   Games: File 2 only.
   Versions: Japanese. */
static void func_007131A0(ActorF2 *a) {
    a->unkFEC = 0;
    a->scriptPhase++;
    a->unkFEE = 0;
    a->unkFEF = 0;
}

/* File 2: a step of the second kind of NPC's scene (Npc_RunPhaseHandler, still in assembly, runs its steps every
   frame): it
   stands (way 0) and looks for the player it wants within 800 game units (Npc_FindWantedTarget, its setting 4). When
   the one it finds is played by a person (not a computer-run character: byte 0xBB4 is 0), it goes on to its next step.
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

/* File 2: a step of the second kind of NPC's scene (run every frame by Npc_RunPhaseHandler, still in assembly): it
   runs (way
   2) to a set first point (2447, 0, 500; D_00750E90), walls not stopping it. Within 20 game units it is hidden, stands,
   and goes on to its next step.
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

/* File 2: a step of the second kind of NPC's scene (run every frame by Npc_RunPhaseHandler, still in assembly): it
   picks the
   next point of its route. Only the machine that owns the NPC decides. It stands and looks for the player it wants
   within 800 game units; when that player (played by a person) is there, it takes the next point of its route from the
   list D_00750EA8 (route points 1, 2, 4, 5, 6, 7, 8 and 0xA, then 0 for the end): with a point, step 1 (go there); at
   the end of the list, step 2. The other players are told.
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
                a->scriptPhase = 1;
            } else {
                a->scriptPhase = 2;
            }
            Npc_SendActionToOthers(a, 1);
        }
    }
}

/* File 2: a step of the second kind of NPC's scene (run every frame by Npc_RunPhaseHandler, still in assembly): it
   runs (way
   2) to the present point of its route (its place from Nav_GetNodePos). Within 40 game units it moves on to the next
   point, goes back to step 0 (wait for the player), and tells the other players.
   Games: File 2 only.
   Versions: Japanese. */
void func_007134E0(ActorF2 *a) {
    Nav_GetNodePos(a->unk113C, D_00750EA8[a->unk103E]);
    Npc_WalkTo(a, a->unk113C);
    ActorF2_EnterState(a, 2);
    if (!(40.0f <= Char_GetDistance(a, a->unk113C))) {
        a->unk103E++;
        func_007131A0(a);
        a->scriptPhase = 0;
        Npc_SendActionToOthers(a, 1);
    }
}

/* File 2: a step of the second kind of NPC's scene (run every frame by Npc_RunPhaseHandler, still in assembly): it
   runs (way
   2) to its last, set place (8160, 9.2, 9180; D_00750EB8). Within 40 game units it goes on to its next step and tells
   the other players.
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

/* File 2: state 1 of the third kind of NPC: it is shown, goes to state 2 (alive), and takes its turn in the
   conversation. func_00713AC0, the third kind's update, runs it every frame in that state; it is also rows 79 and 87 of
   the list D_00744ED8 (what that list is is not known yet).
   Games: File 2 only.
   Versions: Japanese. */
void func_00713C90(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* File 2: state 6 of the third kind of NPC: walks the character along its route into the next room
   (Npc_WalkRouteToNextRoom: File 2's walk, as File 1's Npc_WalkRouteToNextRoom). func_00713AC0 runs
   it every frame in that state.
   Games: File 2 only.
   Versions: Japanese. */
void func_00713CC0(void) {
    Npc_WalkRouteToNextRoom();
}

/* State 7 of the third kind of NPC: it only takes its turn in the conversation.

   The third kind's update (the code at 0x00713AC0) runs it every frame in that state.
   Games: File 2 only.
   Versions: Japanese. */
void func_00713CE0(Npc *n) {
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* File 2: a job step for the Elimination scenarios (row 1 of the list jtbl_00750F80, which ScenarioTask_RunTypeHandlerB
   runs for Elimination 1 to 3): runs the step of the job for its step number, from the list D_00750FA0. When our player
   is busy (func_0058EBD0, File 2's test of the controls being locked, as File 1's Player_IsBusy) the job jumps to step
   2 first. For a player who is not a computer-run character it sets the game's byte unkB9 to 3 (D_0048C019; the
   question jobs set the same each frame, and 1 there stops the map opening). Runs every frame while the job lives.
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
