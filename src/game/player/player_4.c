/* BOTH GAMES | game > player > player_4.c */
/* Room marks and claims, shared by both games: each person or monster in a room has a mark (gRoomEntityRegistry, 64
   entries) saying which player's machine runs it; the marks' timers and routes, the claims of timed item slots, and
   the messages that keep the other players' machines in step (switches, flags, items, NPC states). Also three scripted
   motion steps of action 1.

   Online, "the others" are the other players' machines; offline most sends do nothing. Frames: 30 a second.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "hurt_terminal_step.h"
#include "game_player_types.h"
#include "game_setup.h"
#include "player_4_decls.h"
#include "enums/character.h"
#include "enums/scenario.h"
#include "enums/actor_type.h"

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);

typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    u8 data[0x6C];
} NetMsg;

typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    s8 i;
    s8 take;
    s16 count;
    u8 pad[0x28];
} LockMsg;

typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    s8 a;
    s8 b;
    s8 c;
    u8 pad;
    s16 d;
    u8 data[0x24];
} OwnerMsg;

typedef struct {
    s32 n;              /* 0x00: queued */
    s32 changes;        /* 0x04 */
    u8 msg[0x40][5];    /* 0x08 */
} MarkQueue;


/* A switch move message: up to 10 switch changes (room, switch number, how far it moved), sent by
   RoomSwitches_BroadcastChanges and Switch_HoldCounter below. */

typedef struct {
    u8 room;
    u8 bit;
    s16 value;
} SwitchMove;

typedef struct {
    u8 type;            /* 0x0 */
    u8 len;             /* 0x1 */
    u8 unk2[2];
    u8 n;               /* 0x4 */
    u8 unk5[3];
    SwitchMove e[10];   /* 0x8 */
} SwitchMsg;

typedef struct {
    u8 unk0[0x30];
    u8 kind;            /* 0x30 */
    u8 unk31[0x44 - 0x31];
    s32 room;           /* 0x44 */
    s32 bit;            /* 0x48 */
} SwitchZoneRef;

/* An NPC's message: its header, then what each kind carries (Npc_SendActionToOthers lists the kinds). */
typedef struct {
    u16 model;          /* 0x04 */
    u8 b6;              /* 0x06 */
    u8 b7;              /* 0x07 */
    union {
        struct {
            s32 state;
            s32 w;
            u16 hp;
        } k0;
        struct {
            s32 state;
            f32 pos[3];
            s32 w;
            u16 dir;
        } k1;
        struct {
            s32 state;
            f32 pos[3];
            u16 dir;
            u16 hp;
            s32 w;
            s32 b;
        } k6;
        struct {
            f32 pos[3];
            u16 dir;
        } k7;
    } u;
    u8 unk2C[4];
} NpcBody;

typedef struct {
    u8 kind;            /* 0x00 */
    u8 size;            /* 0x01 */
    u8 from;            /* 0x02: the sender's player number */
    u8 unk3;
    NpcBody b;          /* 0x04 */
} NpcMsg;               /* 0x30 */

typedef struct {
    u8 unk0[0x820];
    s16 n;              /* 0x820 */
    s16 unk822;
    s16 ids[1];         /* 0x824 */
} MarkIdList;

void EventFlagOwner_Set(s32 id, u8 on, s32 player);
void cancel_four_pending_commands(void);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
void service_disconnected_timed_claim_owners(void);
void memcpy(void *dst, const void *src, s32 n);
u8 derive_actor_registry_owner(Mark *m);
void Mark_Update(Mark *m);

/* Each mark's own update, by what the mark stands for: 0 a player (single_actor_goal_support_no_op, which does
   nothing), 1 an NPC (its record in gNpcRecords), 2 an enemy set (a group of monsters the room places). */
void NpcMark_UpdateRoute(Mark *m);

void EnemySetMark_UpdateRoute(Mark *m);
void single_actor_goal_support_no_op(Mark *m);
s8 Room_NextRoomOnRoute(s8 room, s8 a, u8 *out);
void EnemySet_MoveToRoomOnline(EnemySet *e, u8 a, u8 b);
s32 EnemySet_RunRouteWork(EnemySet *e, Mark *m, u8 a, s32 b);
s32 run_hellfire_enemy_set_operation(EnemySet *e, Mark *m, u8 a, s32 b);
s32 Route_StepKind0Record(EnemySet *e, Mark *m, u8 a, s32 b);
s32 dispatch_optional_zero_stubs(EnemySet *e, Mark *m, u8 a, s32 b);
s32 dispatch_relocation_query(EnemySet *e, Mark *m, u8 a, s32 b);
s32 Route_StepKind0RecordOther(EnemySet *e, Mark *m, u8 a, s32 b);
s32 EnemySet_RunScenarioOp(EnemySet *e, Mark *m, u8 a, s32 b);
void send_descriptor_type_8_message(ActorRec *t, u8 a, u8 b);
void route_auxiliary_descriptor_position(ActorRec *t);
void Char_StartPush(Person *n, Vec3 *to, s32 a);

/* Hands back the number it is given, unchanged; it calls nothing and changes nothing in the game. The two route
   updates below pass the next room through it only so the program builds the same as the original (match: kept this
   way to rebuild the original exactly; the original reads that room number before the target room). Called by
   EnemySetMark_UpdateRoute and NpcMark_UpdateRoute.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline u32 Identity_U8(u8 v) {
    return v;
}

s32 EnemySet_RunScenarioOp(EnemySet *e, Mark *m, u8 a, s32 b);

/* Step 0xD6 of action 1: the character plays one animation of the sideways-stance set (the animation kept in
   D_006D5820; others see motion kind 0x27, the kind of the sideways moves), then goes into step 0xCD, the sideways
   stance it holds on a loop (initialize_numeric_action27_contact). "Idle" in the name is that stance. What the
   animation looks like in the game is not proven. Runs every frame while a character is in this step (entry 0xD6 of
   File 1's step table D_006DED10). In: o, the character. Out: nothing.
   Name: worked out from what it does.
   Pieces (act[2]): 0 sets up and runs on into 1 (no break); 1 starts the animation; 2 plays it; 0xFF goes on to
   step 0xCD.

   Games: File 1 only.
   Versions: Japanese. */
void Char_PlayMotion27ThenIdle(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    /* status bit 0x800000: the scripted-move mark File 1's monsters check (the Gamma Hunter will not leap at a
       character that has it) */
    o->status |= 0x800000;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x27; /* what others see it doing: number 0x27 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5820);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}

/* Step 0xB9 of action 1: the character plays the first animation of the mash hold (the animation kept in D_006D5920;
   others see motion kind 0x2A), then goes on to step 0xBA, where it holds the next one (Char_PlayHoldMotion1 in
   player_7.c). Player_StartAction1StepB9Mash60 starts it: the player is held until they press buttons fast enough
   (player_held_until_mashed.c). Runs every frame while a character is in this step (entry 0xB9 of File 1's step
   table D_006DED10). In: o, the character. Out: nothing.
   Name: worked out from what it does.
   Pieces (act[2]): 0 sets up and runs on into 1 (no break); 1 starts the animation; 2 plays it, then step 0xBA.

   Games: File 1 only.
   Versions: Japanese. */
void Char_PlayMotion2AThenNext(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2A; /* what others see it doing: number 0x2A (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5920);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[0] = 1;
            o->act[1] = 0xBA;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        }
        break;
    }
}

/* Step 0xCC of action 1: the character plays one animation (kept in D_006DC328; others see motion kind 0x3B, the kind
   Char_StepBeingRevived also uses) and then stays on its last frame until something else changes its step. What the
   animation shows is not proven. Runs every frame while a character is in this step (entry 0xCC of both games' step
   tables, D_006DED10 in File 1 and jtbl_006DED10 in File 2). In: o, the character. Out: nothing.
   Name: worked out from what it does.
   Pieces (act[2]): 0 sets up; 1 starts the animation; 2 plays it; 3 holds the last frame.

   Games: Both games.
   Versions: Japanese. */
void initialize_action3b_then_play(DrawObjFull *o) {
    /* for this frame: nothing can hit it, it moves as far as its animation does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1C;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x3B; /* what others see it doing: number 0x3B (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC328);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        break;
    }
}

/* Starts an NPC's mark timers again, by the mark's state. A mark's state says what this machine does with the NPC
   while it runs it: 0 nothing; 1 with operation 1, wait delaySeconds and then send the NPC on to the next room of its
   route; 2, walk it round seven fixed places, one every 5 seconds; 3, let the scenario's own code move it
   (EnemySet_RunScenarioOp). Here state 1 sets the wait to delaySeconds times 30 frames (30 a second), state 2 starts at
   the first place with a 150-frame (5-second) wait, and state 3 clears both and runs the scenario's code once.
   Runs online when the NPC's mark loses its owner and this machine takes it over (initialize_scene_record_request).
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the operation test is written as a switch with
   one case.

   Games: Both games.
   Versions: Japanese. */
void NpcMark_InitTimers(Mark *m) {
    Rec3614F0 *r = &gNpcRecords[m->id];

    switch (m->state) {
    case 0:
        break;
    case 1:
        switch (m->operation) {
        case 1:
            m->unk12 = m->delaySeconds * 30;
            break;
        }
        break;
    case 2:
        m->unk10 = 0;
        m->unk12 = 0x96;
        break;
    case 3:
        m->unk10 = 0;
        m->unk12 = 0;
        EnemySet_RunScenarioOp((EnemySet *)r, m, m->operation, 0);
        break;
    }
}

/* The enemy-set twin of NpcMark_InitTimers: starts an enemy set's mark timers again by the mark's state (1 with
   operation 1: wait delaySeconds times 30 frames, then move the set on to the next room of its route; 2: a 150-frame
   (5-second) wait; 3: run the scenario's own code once). An enemy set is a group of monsters the room places. Runs
   online when the set's mark loses its owner and this machine takes it over (initialize_scene_record_request).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void EnemySetMark_InitTimers(Mark *m) {
    EnemySet *r = &gEnemySets[m->id];

    switch (m->state) {
    case 0:
        break;
    case 1:
        switch (m->operation) {
        case 1:
            m->unk12 = m->delaySeconds * 30;
            break;
        }
        break;
    case 2:
        m->unk10 = 0;
        m->unk12 = 0x96;
        break;
    case 3:
        m->unk10 = 0;
        m->unk12 = 0;
        EnemySet_RunScenarioOp(r, m, m->operation, 0);
        break;
    }
}

/* Runs one room mark's update by what the mark stands for: 0 a player (nothing to do), 1 an NPC
   (NpcMark_UpdateRoute), 2 an enemy set (EnemySetMark_UpdateRoute). Runs once a frame online for each mark that no
   player's machine owns (Claim_SendChanges).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Mark_Update(Mark *m) {
    switch (m->type) {
    case 1:
        NpcMark_UpdateRoute(m);
        break;
    case 2:
        EnemySetMark_UpdateRoute(m);
        break;
    case 0:
        single_actor_goal_support_no_op(m);
        break;
    }
}

/* One frame of an NPC's mark, by its state. State 1 (operation 1): counts the wait down (one a frame, 30 a second);
   when it ends, works out the next room on the NPC's route to its target room and tells the others it moves there
   (send_descriptor_type_8_message), then the mark rests (state 0). State 2: every 150 frames (5 seconds) moves the
   NPC on to the next of seven fixed places (the table D_006D59C0, seven spots of one room) and tells the others.
   State 3: runs the scenario's own code (EnemySet_RunScenarioOp). Runs once a frame online for an NPC mark no
   machine owns (Mark_Update).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void NpcMark_UpdateRoute(Mark *m) {
    ActorRec *t = &((ActorRec *)gNpcRecords)[m->id];
    u8 r;

    switch (m->state) {
    case 0:
        break;
    case 1:
        switch (m->operation) {
        case 1:
            if (m->unk12 <= 0) {
                if (Room_NextRoomOnRoute((s8)t->room, m->targetRoom, &r) >= 0) {
                    send_descriptor_type_8_message(t, m->targetRoom, Identity_U8(r));
                }
                m->state = 0;
            } else {
                m->unk12--;
            }
            break;
        }
        break;
    case 2:
        if (m->unk12 == 0) {
            m->unk10 = (m->unk10 + 1) % 7;
            m->unk12 = 150;
            t->pos = D_006D59C0[m->unk10];
            route_auxiliary_descriptor_position(t);
        } else {
            m->unk12--;
        }
        break;
    case 3:
        EnemySet_RunScenarioOp((EnemySet *)t, m, m->operation, 1);
        break;
    }
}

/* One frame of an enemy set's mark, by its state. State 1 (operation 1): counts the wait down (one a frame, 30 a
   second); when it ends, moves the enemy set to the next room on its route to the target room and tells the others
   (EnemySet_MoveToRoomOnline): this is the monsters following you to another room. Then the mark rests (state 0).
   State 2 does nothing for an enemy set. State 3 runs the scenario's own code (EnemySet_RunScenarioOp). Runs once a
   frame online for an enemy-set mark no machine owns (Mark_Update).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void EnemySetMark_UpdateRoute(Mark *m) {
    EnemySet *e = &gEnemySets[m->id];
    u8 r;

    switch (m->state) {
    case 0:
        break;
    case 1:
        switch (m->operation) {
        case 1:
            if (m->unk12 <= 0) {
                Room_NextRoomOnRoute((s8)e->room, m->targetRoom, &r);
                EnemySet_MoveToRoomOnline(e, m->targetRoom, Identity_U8(r));
                m->state = 0;
            } else {
                m->unk12--;
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        EnemySet_RunScenarioOp(e, m, m->operation, 1);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_38_f2.c. */
/* Runs the scenario's own code for a mark in state 3, chosen by the scenario being played: Outbreak and Hellfire have
   their own (EnemySet_RunRouteWork, run_hellfire_enemy_set_operation), End of the Road, Flashback and The Hive theirs,
   and Below Freezing Point and Decisions, Decisions share one. In: e, the enemy set or NPC record; m, its mark; a, the
   mark's operation; b, 0 to start the work and 1 to move it on one frame. Out: what that code answers, or 0 for a
   scenario with none. Called by EnemySetMark_InitTimers, EnemySetMark_UpdateRoute, NpcMark_InitTimers and
   NpcMark_UpdateRoute.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 EnemySet_RunScenarioOp(EnemySet *e, Mark *m, u8 a, s32 b) {
    s32 r = 0;

    switch (gOptions.scenario) {
    case SCENARIO_OUTBREAK:
        r = EnemySet_RunRouteWork(e, m, a, b);
        break;
    case SCENARIO_HELLFIRE:
        r = run_hellfire_enemy_set_operation(e, m, a, b);
        break;
    case SCENARIO_END_OF_THE_ROAD:
        r = Route_StepKind0Record(e, m, a, b);
        break;
    case SCENARIO_FLASHBACK:
        r = dispatch_optional_zero_stubs(e, m, a, b);
        break;
    case SCENARIO_THE_HIVE:
        r = dispatch_relocation_query(e, m, a, b);
        break;
    case SCENARIO_BELOW_FREEZING_POINT:
        r = Route_StepKind0RecordOther(e, m, a, b);
        break;
    case SCENARIO_DECISIONS_DECISIONS:
        r = Route_StepKind0RecordOther(e, m, a, b);
        break;
    }
    return r;
}

/* NOT USED BY FILE 2: its own is in game/player/player_26_f2.c. */
/* Records which player last changed a story flag (an event flag, such as "this door was opened") and, online, tells
   the others about the change. Offline it only stores the player. Online it sends the flag and its new setting, and
   then stores the player only when the flag already had an owner. It does nothing while our own character is out of
   play (status bits 0x5C0, most of the set Char_IsOutOfGame uses for a character out of the game). Called by
   EvFlag_PutAsOurs, EvFlag_PutAsScenario and cancel_four_pending_commands.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void EventFlagOwner_Set(s32 id, u8 on, s32 player) {
    FlagMsg m;

    /* our own character is out of play: change nothing */
    if (gPlayers[gGame.playerNo].status & 0x5C0) {
        return;
    }
    /* offline: just store who changed it */
    if (is_session_submode_1_or_2() == 0) {
        gWorldState.flagOwner[id] = player;
        return;
    }
    /* online: send the flag and its setting (message type 0), then store the player only when the flag had an owner
       (0xFF: none) */
    m.len = 8;
    m.on = on;
    m.type = 0;
    m.id = id;
    Session_SendMessage(5, (NetMsg *)&m, 0, 4);
    if (gWorldState.flagOwner[id] != 0xFF) {
        gWorldState.flagOwner[id] = player;
    }
}

/* Takes (take not 0) or lets go of claim i for our player. A claim is a lock on one of the room script's
   interactions (16 of them), so that two players cannot use the same thing at once. value is how long the claim
   lasts, in frames (30 a second). Online it counts the request, sends it to the others (message type 2) and leaves
   the holder to their answer; offline it sets the holder at once. A claim someone else already
   holds is refused and its time cleared. Runs when a room-script job asks for a claim or ends (InteractionJob_Cancel,
   InteractionJob_WaitForClaim, Job_End, Job_OfferClaimedChoice, Job_OfferItem135Use and others).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Claim_RequestOrRelease(s32 i, s32 take, s16 value) {
    LockMsg m;

    if (is_session_submode_1_or_2() == 1 && is_session_offline() == 0) {
        if (take != 0) {
            /* someone else holds it: our claim's time is cleared and nothing is sent */
            if (gWorldState.claimHolder[i] != 0xFF && gWorldState.claimHolder[i] != gGame.playerNo) {
                gWorldState.claimTime[i] = 0;
                return;
            }
            gWorldState.claimTime[i] = value;
            gWorldState.claimCount[i]++;
        } else {
            gWorldState.claimTime[i] = value;
        }
        m.i = i;
        m.type = 2;
        m.len = 8;
        m.unk3 = 3;
        m.take = take;
        m.count = gWorldState.claimCount[i];
        Session_SendMessage(5, (NetMsg *)&m, 1, 4);
        return;
    }
    if (take != 0) {
        if (gWorldState.claimHolder[i] != 0xFF && gWorldState.claimHolder[i] != gGame.playerNo) {
            gWorldState.claimTime[i] = 0;
            return;
        }
        gWorldState.claimHolder[i] = gGame.playerNo;
        return;
    }
#ifdef VERSION_F2
    /* File 2 lets go only of a thing this player holds. */
    if (gWorldState.claimHolder[i] == gGame.playerNo) {
        gWorldState.claimHolder[i] = 0xFF;
    }
#else
    gWorldState.claimHolder[i] = 0xFF;
#endif
}

/* Online only: tells the others who now holds a claim (message type 3). In: a, the old holder's player number; b, the
   new holder (0xFF: nobody); c and d, two numbers sent with it (the callers pass 0 and -1 when a claim is let go; what
   they are for is not known yet). Runs when a claim changes hands or a holder leaves (Net_RecvFlagMsg,
   Session_ReleaseGoneSlots, service_disconnected_timed_claim_owners).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void route_claim_slot_owner_timer_update(u8 a, u8 b, u8 c, s16 d) {
    OwnerMsg m;

    if (is_session_submode_1_or_2() == 0 || is_session_offline() == 1) {
        return;
    }
    m.type = 3;
    m.len = 0xA;
    m.unk3 = 3;
    m.a = a;
    m.b = b;
    m.c = c;
    m.d = d;
    Session_SendMessage(7, (NetMsg *)&m, 0, 4);
}

#pragma push

#pragma optimization_level 4

/* Lets go of every claim whose holder is gone, and tells the others. Offline a holder is gone when its character is
   out of the game (dead or down: Char_IsOutOfGame); online, when that player has left the session. First it also
   ends the room-script timers of players who left (cancel_four_pending_commands). Runs once a frame from the offline
   game's stand-in session (func_00820200, src/offline_mode/single.c).
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the pragma builds this function with the
   compiler's optimization level 4, as the original was.

   Games: File 1 only.
   Versions: Japanese. */
void service_disconnected_timed_claim_owners(void) {
    s32 i;

    if (is_session_submode_1_or_2() == 0) {
        return;
    }
    cancel_four_pending_commands();
    if (is_session_up() == 0) {
        return;
    }
    if (is_session_offline() == 1) {
        for (i = 0; i < 16; i++) {
            if (gWorldState.claimHolder[i] != 0xFF && Char_IsOutOfGame(&gPlayers[gWorldState.claimHolder[i]], 0) != 0) {
                gWorldState.claimHolder[i] = 0xFF;
                gWorldState.claimStamp[i] = -1;
                route_claim_slot_owner_timer_update(gWorldState.claimHolder[i], 0xFF, 0, -1);
            }
        }
        return;
    }
    for (i = 0; i < 16; i++) {
        if (gWorldState.claimHolder[i] != 0xFF && is_player_in_session(gWorldState.claimHolder[i]) == 0) {
            gWorldState.claimHolder[i] = 0xFF;
            gWorldState.claimStamp[i] = -1;
            route_claim_slot_owner_timer_update(gWorldState.claimHolder[i], 0xFF, 0, -1);
        }
    }
}

#pragma pop

#pragma push

#pragma optimization_level 4

#ifdef VERSION_F1   /* File 2 has no timers in WorldState */
/* For each player who is no longer in the session, stops their four room-script timers (gScriptTimers, which room
   scripts start with op 0x05) and, for each that was running, passes the timer's two numbers to EventFlagOwner_Set
   with no owner, which tells the others. Does nothing when the game is offline. Called by
   service_disconnected_timed_claim_owners.
   Name: worked out from what it does (the name's "commands" are those timers).
   Code note: match: (kept this way to rebuild the original exactly) built at optimization level 4, as the original.

   Games: File 1 only.
   Versions: Japanese. */
void cancel_four_pending_commands(void) {
    s32 i;
    s32 j;

    if (is_session_offline() == 1) {
        return;
    }
    for (i = 0; i < (s32)gCharacterCount; i++) {
        if (is_player_in_session(i) != 0) {
            continue;
        }
        for (j = 0; j < 4; j++) {
            if (gWorldState.timers[i].on[j] != 0) {
                EventFlagOwner_Set(gWorldState.timers[i].count[j], gWorldState.timers[i].arg[j], 0);
                gWorldState.timers[i].on[j] = 0;
                gWorldState.timers[i].arg[j] = 0;
                gWorldState.timers[i].count[j] = 0;
            }
        }
    }
}
#endif

#pragma pop

/* Counts down the time of each claim (a lock on a room-script interaction) that another player holds, one a frame
   (30 a second), and lets the claim go when its time runs out. Runs once a frame from the offline game's stand-in
   session (func_00820200, src/offline_mode/single.c).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void decrement_remote_claim_timers(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (gWorldState.claimHolder[i] != gGame.playerNo && gWorldState.claimTime[i] != 0) {
            gWorldState.claimTime[i]--;
            if (gWorldState.claimTime[i] == 0) {
                Claim_RequestOrRelease(i, 0, 0);
            }
        }
    }
}

#ifdef VERSION_F2
#define RoomCounter_Decrease func_00543A60
#endif

/* Once a frame: moves on the room's switches that are being worn down, and online sends the changes to the others in
   one message (up to 10). A switch here is a room thing with a counter that goes down until it is done, such as a
   door that monsters break (EnemySet_WaitAtDoor moves those); each
   has a progress value in D_00470090 (the room's switch table) and a "done" bit in the room's state
   (gWorldState.rooms[room][2]). For each switch whose progress reached 1 or more, it lowers that switch's counter
   (RoomCounter_Decrease) and, when the switch is still not done, adds the change to the message; a switch that just
   got done is marked as told (FlagWord_SetTold). File 1 has 24 switches, File 2 32. Called by
   Attacks_UpdateInProgress.
   How the games differ: File 2 sends only the entries it filled; File 1 always sends the full message.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void RoomSwitches_BroadcastChanges(void) {
    s32 i;
    u32 b;
    f32 f;
    u8 *n;
    SwitchZoneRef *z;
    SwitchMsg m;

    n = &m.n;
    for (i = 0, *n = 0; i < VER(24, 32); i++) {
        f = D_00470090.sw[i];
        if (f < 1.0f) {
            continue;
        }
        b = 1 << i;
        if (!(gWorldState.rooms[gOptions.room][2] & b)) {
            RoomCounter_Decrease(gOptions.room, i,
                    (s32)f);
            if (!(gWorldState.rooms[gOptions.room][2] & b)) {
                m.e[*n].value = (s32)f;
                m.e[*n].bit = i;
                m.e[*n].room = gOptions.room;
                (*n)++;
                if (*n >= 10) {
                    break;
                }
            } else {
                FlagWord_SetTold(gOptions.room, i, 2);
            }
        }
        /* the first 16 switches can also stand for a door zone: move that door's switch the same way */
        if (i < 0x10 && (z = Zone_FindDoor(i)) != NULL && z->kind == 0 &&
            !(gWorldState.rooms[z->room][2] & (1 << z->bit))) {
            RoomCounter_Decrease(z->room, z->bit, (s32)f);
            if (!(gWorldState.rooms[z->room][2] & (1 << z->bit))) {
                m.e[*n].value = (s32)f;
                m.e[*n].bit = z->bit;
                m.e[*n].room = z->room;
                (*n)++;
                if (*n >= 10) {
                    break;
                }
            } else {
                FlagWord_SetTold(z->room, z->bit, 2);
            }
        }
    }
    if (*n != 0) {
        m.type = 4;
#ifdef VERSION_F2
        m.len = *n * 4 + 8;   /* only the entries used */
#else
        m.len = 0x30;
#endif
        if (is_session_submode_1_or_2() == 1) {
            Session_SendMessage(5, (NetMsg *)&m, 0, 2);
        }
    }
}

#ifdef VERSION_F1
/* Online only: moves one switch (a room thing with a counter that goes down until it is done) by value,
   and sends the change to the others (message type 4). A switch whose "done" bit is set (gWorldState.rooms[room][2])
   only has its counter and its "being worked" byte (D_004747CB) cleared. A switch marked in the room's
   rooms[room][3] bits moves a fifth as fast. The message goes out even when the switch got done by this move, with
   no change in it. Runs while monsters work at a door (EnemySet_WaitAtDoor, poll_enemy_set_two_way_door).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Switch_HoldCounter(u8 room, u8 bit, s32 value) {
    u32 b;
    f32 f;
    u8 *n;
    SwitchMsg m;

    if (is_session_submode_1_or_2() != 1) {
        return;
    }
    b = 1 << (u8)bit;
    if (gWorldState.rooms[room][2] & b) {
        gRoomCounters[room][bit] = 0;
        D_004747CB[bit * 0x60] = 0;
        return;
    }
    n = &m.n;
    *n = 0;
    f = value;
    if (gWorldState.rooms[room][3] & b) {
        f /= 5.0f;
    }
    if (f < 1.0f) {
        return;
    }
    RoomCounter_Decrease(room, bit, (s32)f);
    if (!(gWorldState.rooms[gOptions.room][2] & b)) {
        m.e[*n].value = (s32)f;
        m.e[*n].bit = bit;
        m.e[*n].room = room;
        (*n)++;
    }
    m.type = 4;
    m.len = 0x30;
    Session_SendMessage(5, (NetMsg *)&m, 0, 2);
}
#endif
#ifdef VERSION_F2
#undef RoomCounter_Decrease
#endif

/* Online only: tells the others one number of enemy set i (message type 6, the number v that the callers store in the
   set's byte 0x2E; what it stands for in the game is not known yet). Runs when a room script changes that byte
   (set_first_matching_record2e, set_first_matching_record2e_and_emit).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void route_six_byte_type_six_two_argument(s8 i, s8 v) {
    struct {
        u8 type;
        u8 len;
        u8 unk2[2];
        s8 i;
        s8 v;
        u8 unk6[42];
    } m;

    if (is_session_submode_1_or_2() != 0) {
        m.type = 6;
        m.len = 6;
        m.i = i;
        m.v = v;
        Session_SendMessage(5, (NetMsg *)&m, 0, 4);
    }
}

/* Online only: tells the others three small numbers about a door zone (message type 7), when a player touches or
   works a door (Zone_OnDoorTouched, Zone_StepDoor). What each of a, b and c stands for is not known yet.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void route_eight_byte_type_seven_three(s32 a, s32 b, s32 c) {
    struct {
        u8 type;
        u8 len;
        u8 unk2[2];
        u8 a;
        u8 b;
        u8 c;
        u8 unk7[41];
    } m;

    if (is_session_submode_1_or_2() != 0) {
        m.type = 7;
        m.len = 8;
        m.a = a;
        m.b = b;
        m.c = c;
        Session_SendMessage(5, (NetMsg *)&m, 0, 4);
    }
}

/* Shows the on-screen notice another player sent us, such as "<name>'s request: wants <item>": when the message is
   for our player (the player number in its 4th byte), it shows the notice (show_item_notice_lines) with the item from
   the message, the sender's slot and whether it is a request or an instruction. Runs when such a message arrives
   (Char_ReceiveUpdate).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Item_ShowNoticeFromMessage(s32 unused, u8 *m) {
    if (m[3] == gGame.playerNo) {
        show_item_notice_lines(FIELD(m, u16, 0x4), m[2], m[6]);
    }
}

/* Answers 1 when the room marks already hold a mark for this person or monster group (type: 0 a player, 1 an NPC, 2
   an enemy set; id: its number), else 0. Runs when a mark is added (Room_RegisterActor).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static s32 test_room_actor_registry_contains_kind(u8 type, s16 id) {
    s32 i;
    Mark *m = gRoomEntityRegistry;

    for (i = 0; i < 64; i++, m++) {
        if (m->used != 0 && m->type == type && m->id == id) {
            return 1;
        }
    }
    return 0;
}

/* Gives a person or monster group a room mark (one of 64), unless it has one. type: 0 a player, 1 an NPC, 2 an enemy
   set; id: its number. A new mark starts with its timers at 0 and no owner (0xFF); Claim_SendChanges then gives it
   the machine of the player in its room. Runs when the room places its NPCs, partners and monsters
   (Npc_PlaceFromScenario, Npc_PlaceModel, Partner_ResetBrain, Placement_LoadEnemyList).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Room_RegisterActor(u8 type, s16 id) {
    Mark *m;
    s32 i;

    if (test_room_actor_registry_contains_kind(type, id) != 0) {
        return;
    }
    for (i = 0, m = gRoomEntityRegistry; i < 64; i++, m++) {
        if (m->used == 0) {
            m->used = 1;
            m->type = type;
            m->id = id;
            /* timers cleared, no owner yet */
            m->unk16 = 0;
            m->unk14 = 0;
            m->unk12 = 0;
            m->unk10 = 0;
            m->owner = 0xFF;
            return;
        }
    }
}

/* Works out which machine should run a mark's person or monster group: the first player in the room it is in, stored
   as that player's number plus 1 (so 0 is never a player). Answers 0xFF when no player is in that room (no owner) and
   0 for a mark of unknown type. Runs once a frame online for each mark (Claim_SendChanges).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
u8 derive_actor_registry_owner(Mark *m) {
    Rec3614F0 *rec;
    EnemySet *es;
    DrawObjFull *o;
    s32 r;
    u8 v;

    switch (m->type) {
    case 1:
        rec = &gNpcRecords[m->id];
        r = get_first_room_owner(rec->room);
        if (r == -1) {
            v = 0xFF;
        } else {
            v = r + 1;
        }
        return v;
    case 2:
        es = &gEnemySets[m->id];
        r = get_first_room_owner(es->room);
        if (r == -1) {
            v = 0xFF;
        } else {
            v = r + 1;
        }
        return v;
    case 0:
        o = &gPlayers[m->id];
        r = get_first_room_owner(o->room);
        if (r == -1) {
            return 0xFF;
        }
        return r + 1;
    default:
        return 0;
    }
}

/* Once a frame: keeps the room marks in step with the other players' machines. Online it first runs the update of
   each mark no machine owns (Mark_Update); a new mark waits one frame first. Then it sends the queued short messages
   about the marks (each 5 bytes: the mark and four numbers; message 0xA). Online it last works out each mark's owner
   again and sends the marks whose owner changed, as (mark, new owner) pairs; a mark left with no owner has its timers
   started again here (initialize_scene_record_request). Called by GamePhase_PlayMessage and Game_UpdateFrame.
   Name: worked out from what it does.
   Code note: a draft. It does what the original does, but 7 of its 129 machine instructions differ, because the
   original keeps two of its working values in other places.

   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING
void Claim_SendChanges(void) {
    MarkQueue *q = (MarkQueue *)D_0070F8B0;
    u8 msg[16];
    NetMsg *pm = (NetMsg *)msg;
    u8 *src;
    u8 *out;
    Mark *m;
    s32 i;
    u8 s;
    s32 up = is_session_up();

    src = q->msg[0];
    if (up != 0) {
        for (i = 0, m = gRoomEntityRegistry; i < 64; i++, m++) {
            if (m->used != 0) {
                /* a new mark waits one frame; after that, a mark with no owner runs its own update here */
                if (m->unk2 == 0) {
                    m->unk2 = 1;
                } else if (m->owner == 0xFF) {
                    Mark_Update(m);
                }
            }
        }
        src = q->msg[0];
    }
    while (q->n != 0) {
        pm->type = 0;
        pm->len = 9;
        pm->unk3 = 0;
        pm->idx = gGame.playerNo | 0x80;
        memcpy(pm->data, src, 5);
        Session_SendMessage(0xA, pm, 0, 4);
        src += 5;
        q->n--;
    }
    if (up == 0) {
        return;
    }
    out = (u8 *)q + 0xC + q->changes * 2;
    if ((u32)(q->changes * 2 + 4) >= 0x141) {
        return;
    }
    for (i = 0, m = gRoomEntityRegistry; i < 64; i++, m++) {
        if (m->used == 0) {
            continue;
        }
        s = derive_actor_registry_owner(m);
        if (m->owner != s) {
            m->owner = s;
            out[0] = i;
            out[1] = s;
            out += 2;
            q->changes++;
            if (s == 0xFF) {
                /* nobody runs it now: start its timers again on this machine */
                initialize_scene_record_request((Character *)m);
            }
        }
    }
    if (q->changes > 0) {
        ((u8 *)q)[8] = 1;
        ((u8 *)q)[9] = q->changes * 2 + 4;
        ((u8 *)q)[0xB] = 0;
        ((u8 *)q)[0xA] = 0xFF;
        Session_SendMessage(0xA, (NetMsg *)((u8 *)q + 8), 0, 4);
    }
}
#endif

/* Finds the room mark of one person or monster group (type and id, as for Room_RegisterActor) that the given player's
   machine owns (player -1: one that nobody owns). Answers the mark's number (0 to 63), or -1 when there is none.
   Room_QueueActorMessage uses it to say which mark a message is about.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static s32 find_actor_registry_index_matching_kind(Mark *m, s32 type, s32 id, s32 player) {
    u8 p;
    s32 i;

    if (player == -1) {
        p = 0xFF;
    } else {
        p = (u8)player + 1;
    }
    for (i = 0; i < 64; i++, m++) {
        if (m->used != 0 && m->type == type && m->id == id && m->owner == p) {
            return i;
        }
    }
    return -1;
}

/* Puts a short message about one person or monster group in the queue that Claim_SendChanges sends next frame: the
   number of its mark and four numbers from b (what they say depends on the caller, such as an enemy's flag change or a
   partner's move). Does nothing when the mark is not found or the queue holds 64 already. Called by
   Enemy_TellOthersFlag, Partner_SendRoomMessage, queue_actor_message_with_zero_payload and queue_pair_actor_message.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Room_QueueActorMessage(s32 type, s32 id, u8 *b, s32 player) {
    MarkQueue *q = (MarkQueue *)D_0070F8B0;
    s32 i = find_actor_registry_index_matching_kind(gRoomEntityRegistry, type, id, player);

    if (i != -1 && q->n != 0x40) {
        u8 *e = q->msg[q->n];

        e[0] = i & 0x3F;
        e[1] = b[0];
        e[2] = b[1];
        e[3] = b[2];
        e[4] = b[3];
        q->n++;
    }
}

/* Takes one mark's news from another player's message. Kind 0 carries the mark's state, operation, target room and
   wait (see NpcMark_InitTimers). Kind 1 carries its new owner, which is taken only while is_session_up answers 0
   (while it answers 1, this machine works the owners out itself in Claim_SendChanges). Called by RoomMark_ReadMessage.
   Name: worked out from what it does.
   How the versions differ: the PAL File 2 release reads the four numbers one after another; the others read each by
   its place. Both give the same result.

   Games: Both games.
   Versions: Japanese. */
void RoomMark_ApplyUpdate(u8 id, u8 *data, u8 sender, u8 kind) {
    s32 r = is_session_up();
    Mark *m = (Mark *)((u8 *)&((Mark *)D_0070F8B0)[id & 0x3F] + 0x148);

    if (kind == 0) {
#ifdef VERSION_F2_PAL
        /* the PAL File 2 release reads the four bytes one after another */
        m->state = *data++;
        m->operation = *data++;
        m->targetRoom = *data++;
        m->delaySeconds = *data;
#else
        m->state = data[0];
        m->operation = data[1];
        m->targetRoom = data[2];
        m->delaySeconds = data[3];
#endif
    } else if (kind == 1 && r == 0) {
        m->owner = data[0];
    }
}

/* Reads a room-mark message from another player. Kind 0 carries the news of one mark; other kinds carry a list of
   (mark, new owner) pairs, as Claim_SendChanges sends them, and each is applied in turn (RoomMark_ApplyUpdate). Runs
   when such a message arrives, online and in the offline stand-in session (dispatch_received_gameplay_message,
   dispatch_single_gameplay_message).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void RoomMark_ReadMessage(u8 channel, void *data, s32 unused) {
    u8 *msg = (u8 *)data;
    u8 *entry = (u8 *)data + 4;
    s32 i;
    s32 n;

    if (msg[0] == 0) {
        RoomMark_ApplyUpdate(entry[0], entry + 1, msg[2], msg[0]);
        return;
    }
    n = (u32)(msg[1] - 4) >> 1;
    for (i = 0; i < n; i++) {
        RoomMark_ApplyUpdate(entry[0], entry + 1, msg[2], msg[0]);
        entry += 2;
    }
}

/* Answers 1 when our machine runs this person or monster group (type and id, as for Room_RegisterActor): its mark's
   owner is our player number plus 1. Else 0. NPC and enemy code asks it before sending news to the others, so only
   one machine sends (Enemy_PublishNetMessage, Npc_SendActionToOthers, Npc_StepBeingPushed, Npc_StopFollowing,
   Npc_WaitForLifeToSettle and others).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Room_ActorIsOurs(s32 type, s32 id) {
    Mark *m;
    s32 i;

    for (m = gRoomEntityRegistry, i = 0; i < 64; i++, m++) {
        if (m->used == 1 && m->type == type && m->id == id && m->owner == gGamePlayerNo[0] + 1) {
            return 1;
        }
    }
    return 0;
}

/* Every room mark owned by this player's machine is left with no owner, when that player leaves (Net_RecvFlagMsg,
   invalidate_local_registry_ownership). Another machine takes them over next frame.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void invalidate_registry_owner(u8 player) {
    Mark *m;
    s32 i;

    for (m = gRoomEntityRegistry, i = 0; i < 64; i++, m++) {
        if (m->used == 1 && m->owner == player + 1) {
            m->owner = 0xFF;
        }
    }
}

/* Once a frame: when our character's four items changed since the last send, tells the other players' machines
   (Char_SendUpdate, update kind 0xC, "my items") and keeps a copy of what was sent; Yoko's four extra item slots go
   the same way (update kind 0xF). A skip byte in gGame (at 0xA0) stops the send for this one frame and is cleared at
   the end. Called by Game_UpdateFrame.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Player_SendItemChanges(void) {
    DrawObjFull *p = &gPlayers[gGame.playerNo];
    u8 *a;
    u8 *b;
    s32 i;

    if (p->active == 0) {
        return;
    }
    for (a = p->items, b = D_0048BFF8, i = 0; i < 4; i++, a++, b++) {
        if (*a != *b) {
            if (FIELD(&gGame, u8, 0xA0) == 0) {
                Char_SendUpdate(p, 0xC); /* (online) tell the other players' machines (update kind 0xC) */
                memcpy(D_0048BFF8, p->items, 4);
            }
            break;
        }
    }
    /* Yoko's extra item slots */
    if (p->character == CHARACTER_YOKO) {
        for (b = D_0048BFFC, a = &p->extraItems[1], i = 0; i < 4; i++, a++, b++) {
            if (*a != *b) {
                if (FIELD(&gGame, u8, 0xA0) == 0) {
                    Char_SendUpdate(p, 0xF); /* (online) tell the other players' machines (update kind 0xF) */
                    memcpy(D_0048BFFC, &p->extraItems[1], 4);
                }
                break;
            }
        }
    }
    /* the skip lasts one frame only */
    FIELD(&gGame, u8, 0xA0) = 0;
}

/* Answers 1 when our machine runs the enemy set this monster belongs to: there is an enemy-set mark (type 2) whose
   number matches the monster's set number (the field the character type calls `character`) and whose owner is our
   player number plus 1. Else 0. Runs before a monster sends its scenario message (Enemy_SendScenarioMessageOnce), so
   only one machine sends it.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Room_EnemyIsOurs(DrawObjFull *o) {
    u8 me = gGame.playerNo;
    s32 found = 0;
    Mark *m = gRoomEntityRegistry;
    u16 i;
    u8 p;

    if (me == -1) {
        p = 0xFF;
    } else {
        p = (me & 0xFF) + 1;
    }
    for (i = 0; i < 64; i++, m++) {
        if (m->used != 0 && m->id == o->character && m->type == 2 && m->owner == p) {
            found = 1;
            break;
        }
    }
    return found;
}

/* Online, when our player leaves the game: our machine gives up every room mark it runs (invalidate_registry_owner),
   and, while is_session_up answers 0 (this machine does not work the owners out itself), it tells the others we left
   (message type 5). Called by GamePhase_Playing and Script_InvalidateRegistryOwnership.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void invalidate_local_registry_ownership(void) {
    struct {
        u8 type;
        u8 len;
        u8 data[38];
    } m;

    if (is_session_submode_1_or_2() == 1) {
        invalidate_registry_owner(gGame.playerNo);
        if (is_session_up() == 0) {
            m.type = 5;
            m.len = 4;
            Session_SendMessage(5, (NetMsg *)&m, 0, 4);
        }
    }
}

/* Finds an effect resource's number in the list of loaded effect resources (a list in the game's work memory: a count,
   then the numbers). Answers its place in the list, or -1 when it is not loaded. Runs when an effect is started
   (Effect_AllocFromId, allocate_render_work, bind_effect_resource_id_model_index).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s16 IdList_IndexOf(s16 id) {
    MarkIdList *w = (MarkIdList *)(gOptions.workMemory + 0x2FF000);
    s16 n = w->n;
    s32 i;

    for (i = 0; i < n; i++) {
        if (id == w->ids[i]) {
            return i;
        }
    }
    return -1;
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Sends news of an NPC (a computer-run survivor) to the other players' machines and copies the same news into its
   record (gNpcRecords), which keeps the NPC's state while it is in another room. It sends only for an NPC our machine
   runs (Room_ActorIsOurs). What each kind carries:
     0  its state, health, room, condition and phase (its script part);
     1  its state, place, facing and phase as it walks in the room;
     2  it went to another room: its place, room and a byte not named yet (unk1154);
     3  its state and two bytes not named yet (unk1020, unk101F);
     4  like 2, without the phase;
     5  like 1, without the facing;
     6  everything: state, place, facing, health, room, condition, phase and one more byte;
     7  its place and facing only.
   The send goes through func_1AF000 (the session's send, by the symbol list's guess). Runs when an NPC's state changes
   (Npc64_UpdateNormal, Npc65_UpdateNormal, Npc67_UpdateNormal, Npc_DispatchCommandStep,
   Npc_PlayQueuedTransitionMessage and others).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_SendActionToOthers(Npc *o, u8 kind) {
    NpcMsg msg;
    ActorRec *t;

    if (o->type == ACTOR_TYPE_NPC && Room_ActorIsOurs(1, o->slot)) {
        msg.unk3 = 0;
        msg.from = 0;
        msg.kind = kind;
        msg.size = 0x2C;
        t = &((ActorRec *)gNpcRecords)[o->slot];
        switch (kind) {
        case 0:
            /* its state, health, room and condition */
            msg.size = 0x14;
            msg.b.u.k0.state = o->state;
            msg.b.u.k0.hp = o->hp;
            msg.b.b6 = o->room;
            msg.b.model = o->npcModel;
            msg.b.b7 = o->condition;
            msg.b.u.k0.w = o->phase;
            func_1AF000(9, &msg, 0, 4);
            t->unk30 = o->state;
            t->room = o->room;
            t->unk16 = o->hp;
            t->unk20 = o->condition;
            t->unk28 = o->phase;
            t->unk1E = 0;
            break;
        case 1:
            /* its place and facing as it walks in the room */
            msg.size = 0x20;
            msg.b.u.k1.state = o->state;
            msg.b.u.k1.pos[0] = o->pos[0];
            msg.b.u.k1.pos[1] = o->pos[1];
            msg.b.u.k1.pos[2] = o->pos[2];
            msg.b.u.k1.dir = o->rot[1];
            msg.b.model = o->npcModel;
            msg.b.b6 = o->unk1020;
            msg.b.b7 = o->unk101F;
            msg.b.u.k1.w = o->phase;
            t->unk30 = o->state;
            t->pos.x = o->pos[0];
            t->pos.y = o->pos[1];
            t->pos.z = o->pos[2];
            t->unk14 = o->rot[1];
            t->unk24 = o->unk1020;
            t->unk25 = o->unk101F;
            t->unk28 = o->phase;
            t->unk1E = 0;
            func_1AF000(9, &msg, 0, 4);
            break;
        case 2:
            /* it went to another room */
            msg.size = 0x1C;
            msg.b.u.k1.state = o->state;
            msg.b.u.k1.pos[0] = o->pos[0];
            msg.b.u.k1.pos[1] = o->pos[1];
            msg.b.u.k1.pos[2] = o->pos[2];
            msg.b.b6 = o->room;
            msg.b.model = o->npcModel;
            msg.b.b7 = o->unk1154;
            msg.b.u.k1.w = o->phase;
            t->unk30 = o->state;
            t->pos.x = o->pos[0];
            t->pos.y = o->pos[1];
            t->pos.z = o->pos[2];
            t->room = o->room;
            t->unk21 = o->unk1154;
            t->unk28 = o->phase;
            t->unk1E = 2;
            func_1AF000(9, &msg, 0, 4);
            break;
        case 3:
            /* its state and two bytes not named yet */
            msg.size = 0xC;
            msg.b.u.k0.state = o->state;
            msg.b.b6 = o->unk1020;
            msg.b.b7 = o->unk101F;
            msg.b.model = o->npcModel;
            func_1AF000(9, &msg, 0, 4);
            t->unk30 = o->state;
            t->room = o->room;
            t->unk24 = o->unk1020;
            t->unk25 = o->unk101F;
            t->unk1E = 0;
            break;
        case 4:
            /* it went to another room (no phase) */
            msg.size = 0x1C;
            msg.b.u.k1.state = o->state;
            msg.b.u.k1.pos[0] = o->pos[0];
            msg.b.u.k1.pos[1] = o->pos[1];
            msg.b.u.k1.pos[2] = o->pos[2];
            msg.b.b6 = o->room;
            msg.b.model = o->npcModel;
            msg.b.b7 = o->unk1154;
            t->unk30 = o->state;
            t->pos.x = o->pos[0];
            t->pos.y = o->pos[1];
            t->pos.z = o->pos[2];
            t->room = o->room;
            t->unk21 = o->unk1154;
            t->unk1E = 1;
            func_1AF000(9, &msg, 0, 4);
            break;
        case 5:
            /* its place, without the facing */
            msg.size = 0x20;
            msg.b.u.k1.state = o->state;
            msg.b.model = o->npcModel;
            msg.b.b6 = o->unk1020;
            msg.b.b7 = o->unk101F;
            msg.b.u.k1.w = o->phase;
            msg.b.u.k1.pos[0] = o->pos[0];
            msg.b.u.k1.pos[1] = o->pos[1];
            msg.b.u.k1.pos[2] = o->pos[2];
            t->unk30 = o->state;
            t->pos.x = o->pos[0];
            t->pos.y = o->pos[1];
            t->pos.z = o->pos[2];
            t->unk24 = o->unk1020;
            t->unk25 = o->unk101F;
            t->unk28 = o->phase;
            t->unk1E = 0;
            func_1AF000(9, &msg, 0, 4);
            break;
        case 6:
            /* everything */
            msg.size = 0x24;
            msg.b.u.k6.state = o->state;
            msg.b.u.k6.pos[0] = o->pos[0];
            msg.b.u.k6.pos[1] = o->pos[1];
            msg.b.u.k6.pos[2] = o->pos[2];
            msg.b.u.k6.dir = o->rot[1];
            msg.b.u.k6.hp = o->hp;
            msg.b.b6 = o->room;
            msg.b.model = o->npcModel;
            msg.b.b7 = o->condition;
            msg.b.u.k6.w = o->phase;
            msg.b.u.k6.b = o->unk113C;
            func_1AF000(9, &msg, 0, 4);
            t->unk30 = o->state;
            t->pos.x = o->pos[0];
            t->pos.y = o->pos[1];
            t->pos.z = o->pos[2];
            t->room = o->room;
            t->unk14 = o->rot[1];
            t->unk16 = o->hp;
            t->unk20 = o->condition;
            t->unk28 = o->phase;
            t->unk1E = 0;
            break;
        case 7:
            /* its place and facing only */
            msg.size = 0x18;
            msg.b.model = o->npcModel;
            msg.b.u.k7.pos[0] = o->pos[0];
            msg.b.u.k7.pos[1] = o->pos[1];
            msg.b.u.k7.pos[2] = o->pos[2];
            msg.b.u.k7.dir = o->rot[1];
            func_1AF000(9, &msg, 0, 2);
            t->pos.x = o->pos[0];
            t->pos.y = o->pos[1];
            t->pos.z = o->pos[2];
            t->unk14 = o->rot[1];
            break;
        }
    }
}

/* Takes news of an NPC from another player's machine (the kinds Npc_SendActionToOthers lists, plus kind 8 from
   send_descriptor_type_8_message) and puts it into the NPC's record and, when the NPC is in our room, the NPC itself.
   It finds the record and the NPC by their model number. News of a record in state 4 or 7 is ignored, and so is our
   own news for kinds 0, 1, 3, 5, 6 and 7. Kinds 2, 4 and 8 (it went to another room) hide the NPC here and set it to
   state 5; kinds 1, 6 and 7 slide it to its new place over 15 frames (Char_StartPush), kind 5 puts it there at once.
   Runs when such a message arrives (dispatch_received_gameplay_message, dispatch_single_gameplay_message).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void apply_auxiliary_actor_descriptor(NpcMsg *msg) {
    u8 kind = msg->kind;
    s32 from = msg->from;
    Npc *found;
    NpcBody *b = &msg->b;
    s32 i;
    Npc *n;
    ActorRec *t = NULL;

    for (i = 0; i < 64; i++) {
        if (b->model == ((ActorRec *)gNpcRecords)[i].model) {
            t = &((ActorRec *)gNpcRecords)[i];
        }
    }
    n = gNpcList;
    found = NULL;
    if (gGame.msgPlaying == 0) {
        while (n != NULL) {
            if (n->active && n->npcModel == b->model) {
                found = n;
                break;
            }
            n = n->next;
        }
    }
    n = found;
    /* a record in state 4 or 7 takes no news */
    if (t != NULL && t->unk30 != 4 && t->unk30 != 7) {
        switch (kind) {
        case 0:
            /* its state, health, room and condition: drawn only when it is in its room */
            if (from == gGame.playerNo) {
                break;
            }
            t->unk30 = b->u.k0.state;
            t->unk28 = b->u.k0.w;
            t->unk16 = b->u.k0.hp;
            t->room = b->b6;
            t->model = b->model;
            t->unk20 = b->b7;
            if (n == NULL) {
                break;
            }
            n->visible = 1; /* drawn */
            if (t->room != n->room) {
                n->visible = 0; /* not drawn */
            }
            n->room = t->room;
            n->hp = t->unk16;
            n->condition = b->b7;
            if (n->state == 5 && t->unk30 != 5) {
                n->status &= ~0x01000000;
            }
            n->phase = t->unk28;
            n->state = t->unk30;
            n->scriptStep[0] = 0;
            n->scriptStep[1] = 0;
            n->scriptStep[2] = 0;
            n->scriptStep[3] = 0;
            t->unk1E = 0;
            break;
        case 1:
        case 5:
            /* its place as it walks: kind 1 slides it there over 15 frames, kind 5 puts it there at once */
            if (from == gGame.playerNo) {
                break;
            }
            t->unk30 = b->u.k1.state;
            t->pos.x = b->u.k1.pos[0];
            t->pos.y = b->u.k1.pos[1];
            t->pos.z = b->u.k1.pos[2];
            t->unk14 = b->u.k1.dir;
            t->model = b->model;
            t->unk24 = *(s8 *)&b->b6;
            t->unk25 = *(s8 *)&b->b7;
            t->unk28 = b->u.k1.w;
            if (n != NULL) {
                n->visible = 1; /* drawn */
                if (t->room != n->room) {
                    n->visible = 0; /* not drawn */
                    n->pos[0] = t->pos.x;
                    n->pos[1] = t->pos.y;
                    n->pos[2] = t->pos.z;
                    n->rot[1] = t->unk14;
                } else if (!(n->status & 0x80000)) {
                    if (kind == 5) {
                        n->pos[0] = t->pos.x;
                        n->pos[1] = t->pos.y;
                        n->pos[2] = t->pos.z;
                        n->rot[1] = t->unk14;
                    } else {
                        Char_StartPush(&n->person, &t->pos, 15);
                        n->pushEndHeading = t->unk14;
                        n->rot[1] = t->unk14;
                    }
                }
                if (n->state == 5 && t->unk30 != 5) {
                    n->status &= ~0x01000000;
                }
                n->unk1020 = t->unk24;
                n->unk101F = t->unk25;
                if (n->phase != t->unk28) {
                    n->phase = t->unk28;
                    n->state = t->unk30;
                    n->scriptStep[0] = 0;
                    n->scriptStep[1] = 0;
                    n->scriptStep[2] = 0;
                    n->scriptStep[3] = 0;
                }
            }
            t->unk1E = 0;
            break;
        case 2:
        case 8:
            /* it went to another room: hidden here and set to state 5 */
            t->pos.x = b->u.k1.pos[0];
            t->pos.y = b->u.k1.pos[1];
            t->pos.z = b->u.k1.pos[2];
            t->model = b->model;
            t->room = b->b6;
            t->unk21 = b->b7;
            t->unk1E = 2;
            if (n == NULL) {
                break;
            }
            n->state = 5;
            n->unk1154 = t->unk21;
            n->room = t->room;
            n->visible = 0; /* not drawn */
            n->scriptStep[0] = 0;
            n->scriptStep[1] = 0;
            n->scriptStep[2] = 0;
            n->scriptStep[3] = 0;
            n->way = 0x10;
            n->status &= ~0x80000;
            break;
        case 3:
            /* its state and two bytes; it is drawn only when it is in its room */
            if (from == gGame.playerNo) {
                break;
            }
            t->unk30 = b->u.k0.state;
            t->unk24 = *(s8 *)&b->b6;
            t->unk25 = *(s8 *)&b->b7;
            t->model = b->model;
            if (n == NULL) {
                break;
            }
            if (t->room != n->room) {
                n->visible = 0; /* not drawn */
            } else {
                n->visible = 1; /* drawn */
            }
            if (n->state == 5 && t->unk30 != 5) {
                n->status &= ~0x01000000;
                n->state = t->unk30;
                n->scriptStep[0] = 0;
                n->scriptStep[1] = 0;
                n->scriptStep[2] = 0;
                n->scriptStep[3] = 0;
            }
            n->room = t->room;
            n->unk1020 = t->unk24;
            n->unk101F = t->unk25;
            break;
        case 4:
            /* it went to another room (no phase): hidden here and set to state 5 */
            t->unk30 = b->u.k1.state;
            t->pos.x = b->u.k1.pos[0];
            t->pos.y = b->u.k1.pos[1];
            t->pos.z = b->u.k1.pos[2];
            t->model = b->model;
            t->room = b->b6;
            t->unk1E = 1;
            if (n == NULL) {
                break;
            }
            n->state = 5;
            n->room = t->room;
            n->visible = 0; /* not drawn */
            n->phase = t->unk28;
            n->scriptStep[0] = 0;
            n->scriptStep[1] = 0;
            n->scriptStep[2] = 0;
            n->scriptStep[3] = 0;
            n->way = 0x10;
            break;
        case 7:
            /* its place: it slides there over 15 frames */
            if (from == gGame.playerNo) {
                break;
            }
            t->pos.x = b->u.k7.pos[0];
            t->pos.y = b->u.k7.pos[1];
            t->pos.z = b->u.k7.pos[2];
            t->model = b->model;
            if (n != NULL) {
                Char_StartPush(&n->person, &t->pos, 15);
            }
            t->unk1E = 0;
            break;
        case 6:
            /* everything: in another room it is put there at once, else it slides there over 15 frames */
            if (from == gGame.playerNo) {
                break;
            }
            t->unk30 = b->u.k6.state;
            t->pos.x = b->u.k6.pos[0];
            t->pos.y = b->u.k6.pos[1];
            t->pos.z = b->u.k6.pos[2];
            t->unk28 = b->u.k6.w;
            t->unk14 = b->u.k6.dir;
            t->unk16 = b->u.k6.hp;
            t->room = b->b6;
            t->model = b->model;
            t->unk20 = b->b7;
            if (n == NULL) {
                break;
            }
            n->visible = 1; /* drawn */
            if (t->room != n->room) {
                n->visible = 0; /* not drawn */
                n->pos[0] = t->pos.x;
                n->pos[1] = t->pos.y;
                n->pos[2] = t->pos.z;
                n->rot[1] = t->unk14;
            } else if (!(n->status & 0x80000)) {
                Char_StartPush(&n->person, &t->pos, 15);
                n->pushEndHeading = t->unk14;
                n->rot[1] = t->unk14;
            }
            n->room = t->room;
            n->hp = t->unk16;
            n->condition = b->b7;
            n->unk113C = b->u.k6.b;
            if (n->state == 5 && t->unk30 != 5) {
                n->status &= ~0x01000000;
            }
            if (n->phase != t->unk28) {
                n->phase = t->unk28;
                n->state = t->unk30;
                n->scriptStep[0] = 0;
                n->scriptStep[1] = 0;
                n->scriptStep[2] = 0;
                n->scriptStep[3] = 0;
            }
            t->unk1E = 0;
            n->scriptStep[2] = 1;
            break;
        }
    }
}

/* File 2 also matches a record's byte 3 when it looks for a descriptor's record. */
#ifdef VERSION_F2
#define SAME_BYTE3(a, b) ((a)->unk2[1] == (b)->unk2[1])
#else
#define SAME_BYTE3(a, b) 1
#endif

/* Message 9 of type 8: an NPC's place and model number, with its new room and one more number. */
typedef struct {
    u8 kind;
    u8 size;
    u8 unk2;
    u8 unk3;
    u16 id;
    u8 a;
    u8 b;
    u8 pad8[4];
    f32 pos[3];
    u8 tail[0x10];
} DescMsg;

/* Sends an NPC on to another room: stores its target room (a) as its room and the next room on its route (b, from
   Room_NextRoomOnRoute) in its record, tells the others (message 9, kind 8: its place, model number, a and b), then
   queues a short mark message for the record with the same model number (in File 2, also the same byte 3). Runs when
   an NPC's route wait ends (NpcMark_UpdateRoute).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void send_descriptor_type_8_message(ActorRec *d, u8 a, u8 b) {
    DescMsg m;
    s32 i;

    m.unk3 = 0;
    m.unk2 = 0;
    m.kind = 8;
    m.size = 0x1C;
    m.pos[0] = d->pos.x;
    m.pos[1] = d->pos.y;
    m.pos[2] = d->pos.z;
    m.id = d->model;
    d->unk21 = b;
    m.b = b;
    d->room = a;
    m.a = a;
    Session_SendMessage(9, (u8 *)&m, 0, 4);
    for (i = 0; i < 64; i++) {
        if (d->model == ((ActorRec *)gNpcRecords)[i].model && SAME_BYTE3(d, &((ActorRec *)gNpcRecords)[i])) {
            queue_actor_message_with_zero_payload(i);
            return;
        }
    }
}
