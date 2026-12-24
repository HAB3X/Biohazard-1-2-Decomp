/* FILE 2 ONLY | game > other characters > other_characters_f2.c */
/* Other characters. */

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

/* An NPC's conversation turn (NpcCycle), at 0x10C0. */
typedef struct NpcCycle NpcCycle;
#define NPC_CYCLE(n) ((NpcCycle *)((u8 *)(n) + 0x10C0))

void Npc_StepConversationTurn(Npc *n, NpcCycle *c);
void Npc_StepRestoreSavedPose(Thing *t);
void func_006A0AB0(Actor *o);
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

/* Runs the job's handler for its kind; offline (is_session_offline) the partners' jobs have a table of their own.
   File 2 only. */
void Job_RunHandler(Job *j) {
    if (is_session_offline() == 1 && j->player != 0) {
        D_00717870[j->kind](j);
    } else {
        D_00717830[j->kind](j);
    }
}

/* Ends in action 1 step 0x6E. An offline partner waits out the timer at 0x12; a player waits for flag 0x20 in the
   buttons pressed, and any press sets byte 0xD14 to 5. Returns 1 when it switched the action.
   File 2 only. */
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
            Char_SaveStart(a); /* remember where it stands as this begins */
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
        Char_SaveStart(a); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it.
   File 2 only. */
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

/* Shows the actor, sets its state to 2 and steps its conversation turn.
   File 2 only. */
void func_006A09A0(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* Steps the NPC's conversation turn (Npc_StepConversationTurn).
   File 2 only. */
void func_006A09F0(Npc *n) {
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* Sets flag 0x10000000 on the actor and runs func_006A0AB0.
   File 2 only. */
void func_006A0A90(Person *o) {
    o->status |= 0x10000000;
    func_006A0AB0(&o->actor);
}

/* Flags the actor's slot record, clears its counters and puts it in action 0.
   File 2 only. */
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

/* State 1 of this NPC kind: on to state 2 (in the network modes once Room_ActorIsOurs allows it and the NPC's record
   byte 3 is clear). The same code as reset_command_steps_to_two_and_send in scripted_jobs.c, a second copy.
   File 2 only. */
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

/* Sets unk32 to 0xFF and steps its saved-position restore sequence.
   File 2 only. */
void func_00712FA0(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    Npc_StepRestoreSavedPose(t);
}

/* Steps the NPC's conversation turn (Npc_StepConversationTurn).
   File 2 only. */
void func_00712FD0(Npc *n) {
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* Clears the actor's transition bytes and counts one more transition.
   File 2 only. */
static void func_007131A0(ActorF2 *a) {
    a->unkFEC = 0;
    a->unk1168++;
    a->unkFEE = 0;
    a->unkFEF = 0;
}

/* Holds the actor in state 0 facing its link, and starts the next transition once the linked actor has settled.
   File 2 only. */
void func_007131C0(ActorF2 *a) {
    ActorF2_EnterState(a, 0);
    a->unkFF8 = 800.0f;
    a->unkFE9 = 4;
    Npc_FindWantedTarget(a);
    if (a->unk1040 != NULL && a->unk1040->unkBB4 == 0) {
        func_007131A0(a);
    }
}

/* Walks the actor to the first route point; within 20 units it hides, returns to state 0 and starts the next
   transition.
   File 2 only. */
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

/* When the local player owns the actor's registry entry, steers it to the next route node and sends the new
   transition (1 when a node was found, 2 when the route is finished).
   File 2 only. */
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

/* Walks the actor to the current route node; within 40 units it moves on to the next node and sends the transition.
   File 2 only. */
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

/* Walks the actor to the fixed point D_00750EB8; within 40 units it starts the next transition and sends it.
   File 2 only. */
void func_007135B0(ActorF2 *a) {
    *(Vec3 *)a->unk113C = D_00750EB8;
    Npc_WalkTo(a, a->unk113C);
    ActorF2_EnterState(a, 2);
    if (!(40.0f <= Char_GetDistance(a, a->unk113C))) {
        func_007131A0(a);
        Npc_SendActionToOthers(a, 1);
    }
}

/* Puts an NPC into state 0.
   File 2 only. */
void Npc_EnterIdle(ActorF2 *n) {
    ActorF2_EnterState(n, 0);
}

/* Shows the actor, sets its state to 2 and steps its conversation turn.
   File 2 only. */
void func_00713C90(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* Calls func_00600A70.
   File 2 only. */
void func_00713CC0(void) {
    func_00600A70();
}

/* Steps the NPC's conversation turn (Npc_StepConversationTurn).
   File 2 only. */
void func_00713CE0(Npc *n) {
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* Moves the job to step 2 when func_0058EBD0 passes, sets D_0048C019 to 3 for a player who is not a partner, then runs
   the job's handler for its step.
   File 2 only. */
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
