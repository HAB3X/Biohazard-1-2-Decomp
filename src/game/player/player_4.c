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


/* Each frame: the room's switches being worked (their progress at D_00470090 + 0x4700) move
   on (RoomCounter_Decrease), and the switches their zones stand for; online, the changes go out in
   one message (up to 10). */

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

/* Which net player (+ 1, 0xFF: none) has the room a mark's thing is in: a player's (type 0),
   a gNpcRecords record's (1) or an enemy set entry's (2). */

/* An NPC's message: its header, then what each kind carries. */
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

/* Event flag changes, online told to the others; who changed each flag last (0xFF: kept). */

void EventFlagOwner_Set(s32 id, u8 on, s32 player);
void cancel_four_pending_commands(void);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
void service_disconnected_timed_claim_owners(void);
void memcpy(void *dst, const void *src, s32 n);
u8 derive_actor_registry_owner(Mark *m);
void Mark_Update(Mark *m);

/* A mark's thing gets ... by its type (0 a player: single's single_actor_goal_support_no_op, 1 a gNpcRecords
   record, 2 an enemy). */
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

/* A u8 read into a local: the call loads it before m->targetRoom (as the original does). Called by
   EnemySetMark_UpdateRoute, NpcMark_UpdateRoute.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline u32 Identity_U8(u8 v) {
    return v;
}

s32 EnemySet_RunScenarioOp(EnemySet *e, Mark *m, u8 a, s32 b);

/* Plays the motion D_006D5820 of action 0x27, then puts the actor in action 1, step 0xCD. Runs from table
   D_006DED10[0xd6].
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_PlayMotion27ThenIdle(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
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

/* Plays the motion D_006D5920 of action 0x2A, then puts the actor in action 1, step 0xBA. Runs from table
   D_006DED10[0xb9].
   Name: worked out from what it does.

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

/* Plays the motion D_006DC328 of action 0x3B and holds its last frame. Runs from table D_006DED10[0xcc],
   jtbl_006DED10[0xcc].
   Name: worked out from what it does.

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

/* Sets the timers of an NPC's room mark when its state changes: state 1 with operation 1 waits delaySeconds (30 frames
   a second); state 2 waits 150 frames (5 seconds); state 3 clears both and runs the scenario's own handler
   (EnemySet_RunScenarioOp). initialize_scene_record_request calls it.
   Name: worked out from what it does.
   Code note (match): the operation == 1 test is a one-case switch (the original
   branches over a jump).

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

/* Sets the timers of a compact record by its state. Called by initialize_scene_record_request.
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

/* Runs the update for a scene record by its type. Called by Claim_SendChanges.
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

/* A thing mark's step: 1 places it after its wait, 2 moves it round 7 spots every 150 frames (5 seconds). Called by
   Mark_Update.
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

/* An enemy mark's step: 1 after its wait, 3 ... Called by Mark_Update.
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
/* The scenario's own handler for a mark (by gOptions.scenario); 0 when it has none. Called by EnemySetMark_InitTimers,
   EnemySetMark_UpdateRoute, Identity_U8, NpcMark_InitTimers, NpcMark_UpdateRoute.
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
/* Sets a scenario flag's owner byte and, in an online session, sends the change to the others. Called by
   EvFlag_PutAsOurs, EvFlag_PutAsScenario, cancel_four_pending_commands.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void EventFlagOwner_Set(s32 id, u8 on, s32 player) {
    FlagMsg m;

    if (gPlayers[gGame.playerNo].status & 0x5C0) {
        return;
    }
    if (is_session_submode_1_or_2() == 0) {
        gWorldState.flagOwner[id] = player;
        return;
    }
    m.len = 8;
    m.on = on;
    m.type = 0;
    m.id = id;
    Session_SendMessage(5, (NetMsg *)&m, 0, 4);
    if (gWorldState.flagOwner[id] != 0xFF) {
        gWorldState.flagOwner[id] = player;
    }
}

/* Takes or releases a timed claim slot for this player and, in an online session, sends the change to the others.
   Called by InteractionJob_Cancel, InteractionJob_WaitForClaim, Job_End, Job_OfferClaimedChoice, Job_OfferItem135Use
   and others.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Claim_RequestOrRelease(s32 i, s32 take, s16 value) {
    LockMsg m;

    if (is_session_submode_1_or_2() == 1 && is_session_offline() == 0) {
        if (take != 0) {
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

/* Online: tells the others about a thing's holder. Called by Net_RecvFlagMsg, Session_ReleaseGoneSlots,
   service_disconnected_timed_claim_owners.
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

/* Things whose holder is gone (dead offline, out of the session online) are let go. */
#pragma push

#pragma optimization_level 4

/* Releases the timed claims of players who have left the session. Called by func_00820200.
   Name: worked out from what it does.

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

/* Online: drops what players who left were holding. */
#pragma push

#pragma optimization_level 4

#ifdef VERSION_F1   /* File 2 has no timers in WorldState */
/* Cancels the four pending commands of each player slot and tells the others, unless the session is idle. Called by
   service_disconnected_timed_claim_owners.
   Name: worked out from what it does.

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

/* Counts down the timers of claims held by other players and releases a claim when its timer runs out. Called by
   func_00820200.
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

/* Once a frame: for each switch whose value (D_00470090) reached 1, lowers that room counter and, when the switch bit
   is still clear, adds the change to one message that is sent to the others. File 2 has 32 switches (at 0x4F00) and
   sends only the entries it fills. Called by Attacks_UpdateInProgress.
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
/* Moves a held switch's counter by value (a fifth of it for a room's column 1 bit) and tells the others as message 4
   when the switch is still not done. A switch already done (column 0) only has its counter and its running flag
   cleared. Online only. Called by EnemySet_WaitAtDoor, poll_enemy_set_two_way_door.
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

/* Tells the others enemy i's unk2E (v). Called by set_first_matching_record2e, set_first_matching_record2e_and_emit.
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

/* Tells the others three bytes (a, b, c) as message 7. Called by Zone_OnDoorTouched, Zone_StepDoor.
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

/* For a message about our player (its byte 3): show_item_notice_lines with its word at 4 and bytes 2 and 6. Called by
   Char_ReceiveUpdate.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Item_ShowNoticeFromMessage(s32 unused, u8 *m) {
    if (m[3] == gGame.playerNo) {
        show_item_notice_lines(FIELD(m, u16, 0x4), m[2], m[6]);
    }
}

/* Tells whether the room's registry already holds an entry with the given type and id. Called by Room_RegisterActor.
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

/* Adds a type and id to the room's registry of 64 entries, unless it is already there. Called by
   Npc_PlaceFromScenario, Npc_PlaceModel, Partner_ResetBrain, Placement_LoadEnemyList.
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
            m->unk16 = 0;
            m->unk14 = 0;
            m->unk12 = 0;
            m->unk10 = 0;
            m->owner = 0xFF;
            return;
        }
    }
}

/* Returns the owner of a room entity (its room's first owner plus 1), 0xFF when it has none, or 0 for unknown types.
   Called by Claim_SendChanges.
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

/* Once a frame: sends the room marks' changes and the queued 5-byte messages to the other players. Online, it first
   updates the marks no one owns (Mark_Update), then sends each queued message (message 0xA), then the marks whose
   owner changed, as pairs of (mark, owner). Called by GamePhase_PlayMessage and Game_UpdateFrame.
   Name: worked out from what it does. Draft: 122 words against 129: the original keeps the message and payload
   addresses in two registers set after the loop test, and src in its own register through the first loop.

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

/* The mark (type, id) of a player (-1: none), or -1. Called by Room_QueueActorMessage.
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

/* Queues a 5-byte message about that mark: its index and b[0..3]. Called by Enemy_TellOthersFlag,
   Partner_SendRoomMessage, queue_actor_message_with_zero_payload, queue_pair_actor_message.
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

/* One mark's state from a message: kind 0 the four state bytes, kind 1 (unless is_session_up) the owner. Called by
   RoomMark_ReadMessage.
   Name: worked out from what it does.
   Code note (match): PAL File 2's copy moves along the message a byte at a time; the others read the four bytes by
   place.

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

/* A mark-state message: kind 0 carries one mark, otherwise pairs of (id, byte) fill the rest. Called by
   dispatch_received_gameplay_message, dispatch_single_gameplay_message.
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

/* Whether (type, id) is marked by us (owner is the player number plus one). Called by Enemy_PublishNetMessage,
   Npc_SendActionToOthers, Npc_StepBeingPushed, Npc_StopFollowing, Npc_WaitForLifeToSettle and others.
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

/* Player's marks lose their owner (0xFF) when it leaves. Called by Net_RecvFlagMsg,
   invalidate_local_registry_ownership.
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

/* Once a frame: when our character's items (or Yoko's extra items) differ from the copies last sent, sends update 0xC
   (or 0xF) with Char_SendUpdate and keeps the new copy. Called by Game_UpdateFrame.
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
    FIELD(&gGame, u8, 0xA0) = 0;
}

/* Whether o's enemy slot (type 2, id unkB98) has a mark of our player's (owner is the player number plus one). Called
   by Enemy_SendScenarioMessageOnce.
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

/* (Online) tells the others we are leaving the game. Called by GamePhase_Playing, Script_InvalidateRegistryOwnership.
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

/* Where id is in the frame scratch's list of s16s (count at 0x820, ids from 0x824); -1 when it is not there. Called by
   Effect_AllocFromId, Identity_U16, Reciprocal, allocate_render_work, bind_effect_resource_id_model_index.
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
/* Sends an NPC's state (kinds 0-7) to the other players, keeping its gNpcRecords record up to date. Called by
   Npc64_UpdateNormal, Npc65_UpdateNormal, Npc67_UpdateNormal, Npc_DispatchCommandStep, Npc_PlayQueuedTransitionMessage
   and others.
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

/* Receives an NPC's state message (Npc_SendActionToOthers's kinds) into its gNpcRecords record and the NPC. Called by
   dispatch_received_gameplay_message, dispatch_single_gameplay_message, func_00821950.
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
    if (t != NULL && t->unk30 != 4 && t->unk30 != 7) {
        switch (kind) {
        case 0:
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

/* Message 9 of type 8: a descriptor's position and id with two parameter bytes. */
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

/* Sends the descriptor's position and id with two parameter bytes as message 9 (type 8), then publishes the actor
   transition for the gNpcRecords record carrying the same id (in File 2, also the same byte 3). Called by
   NpcMark_UpdateRoute.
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
