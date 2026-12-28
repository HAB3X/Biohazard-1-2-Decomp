/* BOTH GAMES | game > other characters > scripted jobs > scripted_jobs.c */
/* GAME.BIN: the scripted non-player characters (survivors and such: 0x1170-byte objects from the pool gNpcPool,
   placed from the 64 records gNpcRecords): their per-frame update by state, their scripted job, and how they
   follow a player, walk to a point and follow through doors.
   Games: Both games.
   Versions: Japanese. */

#define D_0023AE88_IS_ARRAY
#define ROOM_ACTOR_ID_IS_INT
#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "model.h"
#include "item.h"
#include "gamedecl.h"
#include "thing.h"
#ifdef VERSION_F2
#include "scripted_jobs_f2_names.h"
#endif
#ifndef VERSION_F2
#include "npc_door_f1.h"
#include "actor_step.h"
#include "crow_actions.h"
#include "game_player_commands_decls.h"
#include "game_player_decls.h"
#endif

typedef struct {
    u8 active;          /* 0x00 */
    u8 scenario;        /* 0x01 */
    u8 unk2[2];
    u16 model;          /* 0x04: its NPC model (gNpcModelTable) */
    u8 mark;            /* 0x06: put a map mark on it */
    u8 flags;           /* 0x07: 1 placed, 8 ..., 0x10 ... */
    f32 pos[3];         /* 0x08 */
    u16 heading;        /* 0x14 */
    u16 hp;             /* 0x16 */
    u8 unk18[0x1E - 0x18];
    u8 state;           /* 0x1E: 1, 2 ... */
    s8 only;            /* 0x1F: only in this random variant (+1; 0: always) */
    u8 unk20;
    u8 unk21;           /* 0x21 */
    u16 flags2;         /* 0x22: 0x10 ..., 0x20 ... */
    s8 unk24;           /* 0x24 */
    u8 unk25[3];
    s32 unk28;          /* 0x28 */
    u8 unk2C[4];
    s32 unk30;          /* 0x30 */
    s8 variant;         /* 0x34 */
    u8 unk35[3];
    s32 unk38[3];       /* 0x38 */
    u8 unk44[4];
    u8 unk48[4];        /* 0x48 */
    u8 unk4C[4];        /* 0x4C */
    u8 item;            /* 0x50: the item it holds */
    u8 unk51[0x78 - 0x51];
} NpcRecord;            /* 0x78 */

/* An NPC's turn in a conversation (at 0x10A4). */
typedef struct {
    s8 state;           /* 0x0 */
    u8 unk1[7];
    s16 timer;          /* 0x8 */
    u8 unkA[2];
    s16 wait;           /* 0xC */
} NpcCycle;

typedef struct {
    Vec3 p[3];
} NpcSpots;

/* Unless held (0xBA0 & 0x80000): its mode 0xFB7 becomes m (restarting its actions if it changes),
   and it's shown. */
#define NPC_MODE(n, m) NPC_MODE_HELD(n, m, 0x80000)

/* The same with the held bit given. */
#define NPC_MODE_HELD(n, m, held)           \
    if (!((n)->status & (held))) {          \
        if ((n)->way != (m)) {           \
            (n)->act[0] = 0;                \
            (n)->act[1] = 0;                \
            (n)->act[2] = 0;                \
            (n)->act[3] = 0;                \
            (n)->wayStep[0] = 0;             \
        }                                   \
        (n)->way = (m);                  \
        (n)->visible = 1;                   \
    }

#define NPC_WAKE(n) NPC_MODE(n, 0)

extern NpcRecord gNpcRecords[0x40];
extern DrawObjFull gPlayers[];
extern NpcSpots D_006FB650;     /* the spots Npc_IsNearSpot checks */
void ScriptedNpc_Update(Npc *n);

/* The NPCs' update: by state, then the common parts. */

void Npc_SendActionToOthers(Npc *o, u8 kind);
void Job_AdvanceNpcStep(Npc *n);
f32 Char_GetDistance(Npc *n, f32 *pos);
s32 test_near_position_or_event_flag8(Npc *n);
void Npc_WalkToScriptPosition(Npc *n, s32 a);
void start_scripted_motion(Npc *n, s32 a);
s32 test_near_script_position(Npc *n);
s32 Npc_IsAtScriptGoal(Npc *n, s32 a);
s32 test_actor_signed_fcc_equals_zero(Npc *n);
s32 Npc_AtGoalOrFlag20000(void *n);
void Npc_StepFollowPlayer(Npc *n);
s32 finish_near_point_or_send_to_others(Npc *n);
s32 test_character_one_present_in_room(Actor *n);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);

/* The next point on the way from b to a through the room's route nodes (defined in game/rooms/rooms.c). */
s8 Nav_NextPoint(f32 *out, f32 *a, f32 *b);

void Player_StepReduced(Npc *n);
void reset_command_steps_and_mark_record(Npc *n);
void reset_command_steps_to_two_and_send(Npc *n);
void set_no_hit_timer_and_restore_saved_pose(Npc *n);
void Npc_StepRoomTransfer(Npc *n);
void step_wait_for_life_to_settle(Npc *n);
void step_conversation_turn_with_cycle(Npc *n);
void Npc_StepDead(Npc *n);
void step_command_by_life_status(Npc *n);
void Npc_StepRestoreSavedPose(Npc *n);
void Npc_WaitForLifeToSettle(Npc *n);
void queue_actor_message_with_zero_payload(u8 slot);

/* Moves a scripted non-player character on to the next phase of its scripted job (Npc_StepScriptedJob) and clears
   the phase's own step counters.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Job_AdvanceNpcStep(Npc *n) {
    n->scriptStep[0] = 0;
    n->phase++;
    n->scriptStep[2] = 0;
    n->scriptStep[3] = 0;
}
void Npc_StepConversationTurn(Npc *n, NpcCycle *b);
s32 Npc_GetLifeStatus(Npc *n);

/* Answers 1 when the computer-run character is within 170 game units of spot i of its job (three set places, given as
   across, height, along: (9470, 500, 13160), (7960, 900, 13120), (8730, 1500, 12530); D_006FB650), else 0.
   Npc_StepScriptedJob uses it every frame to see when the character has arrived.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Npc_IsNearSpot(Npc *n, s32 i) {
    NpcSpots t = D_006FB650;

    return 170.0f > Char_GetDistance(n, &t.p[i].x);
}

/* NOT USED BY FILE 2: its own is in game/other_characters/scripted_jobs/scripted_jobs_walk_f2.c. */
/* Answers 1 when the computer-run character has a player to follow, else 0. On the machine that runs it
   (Room_ActorIsOurs) it looks for one (Npc_FindWantedTarget, its setting 4); when the player found changes, it notes
   the new one, tells the others, and waits 8 frames (about a quarter of a second) before it looks again. While nothing
   changes it looks again every frame. When it finds no one, it also makes the character stand (way 0). On the other
   machines it keeps the player it was told, and stands when that is no one. File 2's copy is in
   scripted_jobs_walk_f2.c.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 refresh_script_target_cooldown_8(Npc *n) {
    s32 p;

    if (Room_ActorIsOurs(1, n->slot)) {
        if (n->lookWait2 == 0) {
            n->findKind = 4;
            Npc_FindWantedTarget(n);
            if (n->found == NULL) {
                p = 0;
                NPC_WAKE(n);
            } else {
                p = n->found->kind + 1;
            }
            if (p != n->unk1020) {
                n->unk1020 = p;
                Npc_QueueTransitionMessage(n, 3);
                n->lookWait2 = 8;
            }
            if (p == 0) {
                return 0;
            }
        } else {
            n->lookWait2--;
            return 0;
        }
    } else if (n->unk1020 == 0) {
        NPC_WAKE(n);
        return 0;
    }
    return 1;
}

#ifdef VERSION_F2
#define FOLLOW_HELD 0x8000000
#define FOLLOWED unk1022
#else
#define FOLLOW_HELD 0x80000
#define FOLLOWED unk1020
#endif
/* Answers which player the computer-run character follows (1 to 8: the place in the list of eight player records, which
   holds the four players and four spare; 0 none). While it is held (a scripted action running: status bit 0x80000 in
   File 1) it is the player holding it (byte 0xC66, plus 1). Otherwise, when it follows no one, or the one it follows is
   dying, dead or down (that player's status bits 0x1E0), it looks again (refresh_script_target_cooldown_8); finding no
   one, it stands (way 0) and follows no one. Npc_FollowPlayer asks it every frame.
   Name: worked out from what it does.

   How the games differ: File 2 keeps the player it follows at byte 0x1022 (File 1 0x1020) and tests status bit
   0x08000000 (File 1 0x80000).

   Games: Both games.
   Versions: Japanese. */
u8 Npc_GetFollowedPlayer(Npc *n) {
    u8 i;

    if (n->status & FOLLOW_HELD) {
        s32 v = (u16)n->unkC66 + 1;

        if (n->FOLLOWED == v) {
            return n->FOLLOWED;
        }
        n->FOLLOWED = v;
    } else {
        i = n->FOLLOWED & 0xFF;
        if (n->FOLLOWED == 0) {
            if (!refresh_script_target_cooldown_8(n)) {
                NPC_MODE_HELD(n, 0, FOLLOW_HELD);
                n->FOLLOWED = 0;
            }
        } else if ((gPlayers[i - 1].status & 0x1E0)
                && !refresh_script_target_cooldown_8(n)) {
            NPC_MODE_HELD(n, 0, FOLLOW_HELD);
            n->FOLLOWED = 0;
        }
    }
    return n->FOLLOWED;
}
#undef FOLLOW_HELD
#undef FOLLOWED

/* Lets go of the followed player once the two are in different rooms: the character stands (way 0) and follows no one.
   It always answers 1, so Npc_FollowPlayer goes on.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Npc_LetGoOfPlayer(Npc *n) {
    DrawObjFull *p = &gPlayers[n->unk1020 - 1];

    if (n->room != p->room) {
        NPC_WAKE(n);
        n->unk1020 = 0;
    }
    return 1;
}

/* Answers whether bit 0x20000000 of the followed player's motion kind is clear. The motion kind is kept in one byte, so
   that bit is never set and it always answers 1: the test does nothing in the game. Npc_FollowPlayer asks it every
   frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 motion_kind_bit_29_clear(Npc *n, DrawObjFull *p) {
    return !(p->motionKind & 0x20000000);
}

/* Stops the computer-run character following its player (telling the other players when it runs on this machine): it
   follows no one and its "held" status bit is cleared. Npc_FollowPlayer calls it when the player gets more than 300
   game units away; RoomMark_ReadMessage when another machine says so.
   Name: worked out from what it does.

   How the games differ: File 2 clears the player it follows at byte 0x103E and status bit 0x08000000; File 1 the player
   at byte 0x1020 and bit 0x80000.

   Games: Both games.
   Versions: Japanese. */
void Npc_StopFollowing(Npc *n) {
    if (Room_ActorIsOurs(1, n->slot)) {
        Npc_SendActionToOthers(n, 3);
    }
#ifdef VERSION_F2
    FIELD(n, u8, CHR(0x103E)) = 0;
    n->status &= ~0x8000000;
#else
    n->unk1020 = 0;
    n->status &= ~0x80000;
#endif
}

/* One frame of a computer-run character walking up to player p. It heads for where p stands; when a wall is in the way
   (Coll_IsBlockedOnGrid0, the 0x4FFFF mark picking which kinds of surface count) or its body part mark 1 (byte 0x16C)
   is set, it heads instead for the next point of the room's walking routes toward p (Nav_NextPoint). Within 100 game
   units of that point, or blocked again, it looks at p afresh next frame. Npc_FollowPlayer calls it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc_WalkToPlayer(Npc *n, DrawObjFull *p) {
    s32 hit;

    switch ((u8)n->scriptStep[3]) {
    case 0:
        *(Vec3 *)n->walkGoal = *(Vec3 *)p->pos;
        if (Coll_IsBlockedOnGrid0(n->pos, n->walkGoal, 0x4FFFF, 0, &hit) != 1 && !(n->unkF4[0x16C - 0xF4] & 1)) {
            break;
        }
        n->scriptStep[3] = 1;
        Nav_NextPoint(n->walkGoal, n->walkGoal, n->pos);
    case 1:
        if (Coll_IsBlockedOnGrid0(n->pos, n->walkGoal, 0x4FFFF, 0, &hit) == 1 || (n->unkF4[0x16C - 0xF4] & 1)) {
            n->scriptStep[3] = 0;
        }
        if (Char_GetDistance(n, n->walkGoal) < 100.0f) {
            n->scriptStep[3] = 0;
        }
        break;
    }
}

/* One frame of a computer-run character walking to the place to. It heads straight there; when a wall is in the way
   (the 0x4FFFF mark picks which kinds of surface count) or its body part mark 1 (byte 0x16C) is set, it heads instead
   for the next point of the room's walking routes (Nav_NextPoint). Within 50 game units of that point, or blocked
   again, it looks at the place afresh next frame. The scene steps (walks, patrols, walking in to a waiting place) call
   it every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Npc_WalkTo(Npc *n, f32 *to) {
    s32 hit;

    switch ((u8)n->scriptStep[3]) {
    case 0:
        *(Vec3 *)n->walkGoal = *(Vec3 *)to;
        if (Coll_IsBlockedOnGrid0(n->pos, to, 0x4FFFF, 0, &hit) != 1 && !(n->unkF4[0x16C - 0xF4] & 1)) {
            break;
        }
        n->scriptStep[3] = 1;
        Nav_NextPoint(n->walkGoal, to, n->pos);
    case 1:
        if (Coll_IsBlockedOnGrid0(n->pos, n->walkGoal, 0x4FFFF, 0, &hit) == 1 || (n->unkF4[0x16C - 0xF4] & 1)) {
            n->scriptStep[3] = 0;
        }
        if (Char_GetDistance(n, n->walkGoal) < 50.0f) {
            n->scriptStep[3] = 0;
        }
        break;
    }
}

/* When the followed player goes through a door, makes the computer-run character follow. Through a door to another room
   (when its model is loaded there and the rooms are next to each other): it starts its room change (state 6, nothing
   can hit it) toward the door's standing place (Char_FindPosePlace) and walks (way 1). Through a doorway inside the
   room: it works out the near side of the doorway and a point 160 game units on along the door's facing
   (func_00347240); when the near side is nearer it walks there (way 1), and when the far point is nearer it starts its
   room change (state 6) instead. Answers 1 when it set off, else 0. Npc_FollowPlayer calls it while the player is at a
   door (status bit 0x10000).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Npc_FollowThroughDoor(Npc *n) {
    u8 kind;
    u8 room;
    u8 bit;
    s32 angle1;
    s32 angle2;
    Vec3 p1;
    Vec3 p2;
    Character *p;

    kind = 0;
    p = &gPlayers[VER(n->followedPlayer, n->unk1022) - 1];
    VER(n->doorTarget, n->f2_doorTarget) = *(u8 *)&p->doorId;
    if (read_zone_link_endpoint(VER(n->doorTarget, n->f2_doorTarget), &kind, &room, &bit) == 1) {
        if (kind != 0) {
            if (Npc_IsRecordModelLoaded(n->slot, room) >= 0 &&
                Room_NodeNamesNeighbour((s8)n->room, (s8)VER(n->doorTarget, n->f2_doorTarget)) == 1) {
                n->state = 6;
                n->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
                *(Vec3 *)n->walkGoal = *(Vec3 *)p->pos;
                Char_FindPosePlace(VER(n->doorTarget, n->f2_doorTarget), (DrawObjFull *)n, n->walkGoal, &angle1, 0);
                n->walkHeading = angle1;
                if (kind != 0) {
                    queue_pair_actor_message((s32)n->slot, room, 0);
                }
                if (n->way != 1) {
                    NPC_MODE_HELD(n, 1, VER(0x80000, 0x8000000));
                    Npc_QueueTransitionMessage(n, 1);
                }
                n->status &= ~VER(0x80000, 0x8000000);
                return 1;
            }
        } else {
            /* match: (kept this way to rebuild the original exactly) the door side is read through its place written as
               a number, which keeps it in one of the processor's registers across the two lookups. */
            *(Vec3 *)n->walkGoal = *(Vec3 *)p->pos;
            Char_FindPosePlace((s32)VER(n->doorTarget, n->f2_doorTarget), (DrawObjFull *)n, n->walkGoal, &angle2,
                               *(u8 *)((s32)p + (s32)&((Character *)0)->doorSide));
            n->walkHeading = angle2;
            p1 = *(Vec3 *)p->pos;
            Char_FindPosePlace((s32)VER(n->doorTarget, n->f2_doorTarget), (DrawObjFull *)n, &p1.x, &angle2,
                               *(u8 *)((s32)p + (s32)&((Character *)0)->doorSide));
            p2 = p1;
            VER(func_00347240, func_0034A530)(160.0f, &p2.x, n->walkHeading);
            if (Char_GetDistance(n, &p1.x) < Char_GetDistance(n, &p2.x)) {
                *(Vec3 *)n->walkGoal = p1;
                n->walkHeading = angle2;
            } else {
                Npc_QueueTransitionMessage(n, 1);
                n->state = 6;
                n->lookWait2 = 0;
                n->status &= ~VER(0x1000000, 0x4000);
                n->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
                return 1;
            }
            if (n->way != 1) {
                NPC_MODE_HELD(n, 1, VER(0x80000, 0x8000000));
                Npc_QueueTransitionMessage(n, 1);
            }
            n->status &= ~VER(0x80000, 0x8000000);
            return 1;
        }
    }
    return 0;
}

/* Every frame a computer-run character follows its player: when the two are in different rooms it lets go
   (Npc_LetGoOfPlayer); more than 300 game units away it stops following and stands; when the player is at a door
   (status bit 0x10000) it follows through (Npc_FollowThroughDoor); more than 100 away it walks up (Npc_WalkToPlayer);
   nearer it stands still. The scripted job's follow phases call it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Npc_FollowPlayer(Npc *n) {
    DrawObjFull *p;
    f32 d;

    n->followDistance = 300.0f;
    if (Npc_GetFollowedPlayer(n)) {
        p = &gPlayers[n->unk1020 - 1];
        if (Npc_LetGoOfPlayer(n) && motion_kind_bit_29_clear(n, p)) {
            d = Char_GetDistance(n, p->pos);
            if (d > 300.0f) {
                Npc_StopFollowing(n);
                NPC_WAKE(n);
            } else if (!(p->status & 0x10000) || !Npc_FollowThroughDoor(n)) {
                if (d > 100.0f) {
                    NPC_MODE(n, 1);
                    Npc_WalkToPlayer(n, p);
                    return;
                }
                NPC_WAKE(n);
            }
        }
    }
}

/* Every frame of a scripted computer-run character that is alive (from step_command_by_life_status): runs the phase of
   its job, a set list of 16; each phase moves on (Job_AdvanceNpcStep) when its test passes. The character follows the
   player to three spots, walks to three set places and turns at each, waits on flags, and at the end, when Mark is in
   the room, sets event flag 0x35, loses all its health and dies (Npc_SetAction, action 4, dead). Which scenario this
   job is in is not shown here. "Room 5's mark 8" below is bit 8 of room 5's first state word (gWorldState.rooms, kept
   for each room; what it stands for is not known yet). Phases: 0 follow to spot 0; 1 follow until near a place or event
   flag 3 is set (and 0x11 is not); 2 walk to place 0; 3 turn there; 4 stand until near a place or event flag 0x11; 5
   follow until near a point; 6 and 7 walk to place 1 and turn (then event flag 0x3E), both ended early when room 5's
   mark 8 clears; 8 wait for that mark to clear; 9 follow to spot 1; 10 to 12 walk to place 2 and turn, ended by event
   flag 0xD; 13 follow to spot 2; 14 wait for Mark; 15 done.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Npc_StepScriptedJob(Npc *n) {
    switch (n->phase) {
    case 0:
        Npc_FollowPlayer(n);
        if (Npc_IsNearSpot(n, 0)) {
            Job_AdvanceNpcStep(n);
            return;
        }
        break;
    case 1:
        Npc_FollowPlayer(n);
        if (test_near_position_or_event_flag8(n)) {
            Job_AdvanceNpcStep(n);
        }
        break;
    case 2:
        Npc_WalkToScriptPosition(n, 0);
        if (test_near_script_position(n)) {
            Job_AdvanceNpcStep(n);
        } else if (Npc_IsAtScriptGoal(n, 0)) {
            Job_AdvanceNpcStep(n);
        }
        break;
    case 3:
        start_scripted_motion(n, 0);
        if (test_near_script_position(n)) {
            Job_AdvanceNpcStep(n);
        } else if (test_actor_signed_fcc_equals_zero(n)) {
            Job_AdvanceNpcStep(n);
        }
        break;
    case 4:
        NPC_WAKE(n);
        if (Npc_AtGoalOrFlag20000(n)) {
            Job_AdvanceNpcStep(n);
        }
        break;
    case 5:
        Npc_StepFollowPlayer(n);
        if (finish_near_point_or_send_to_others(n)) {
            Job_AdvanceNpcStep(n);
        }
        break;
    case 6:
        Npc_WalkToScriptPosition(n, 1);
        if (!(gWorldState.rooms[5][0] & 8)) {
            Npc_SendActionToOthers(n, 1);
            Job_AdvanceNpcStep(n);
        } else if (Npc_IsAtScriptGoal(n, 1)) {
            Job_AdvanceNpcStep(n);
        }
        break;
    case 7:
        start_scripted_motion(n, 1);
        if (!(gWorldState.rooms[5][0] & 8)) {
            Npc_SendActionToOthers(n, 1);
            Job_AdvanceNpcStep(n);
        } else if (test_actor_signed_fcc_equals_zero(n)) {
            EvFlag_PutAsOurs(0x3E, 1);
            Job_AdvanceNpcStep(n);
        }
        break;
    case 8:
        NPC_WAKE(n);
        if (!(gWorldState.rooms[5][0] & 8)) {
            Job_AdvanceNpcStep(n);
        }
        break;
    case 9:
        Npc_FollowPlayer(n);
        if (Npc_IsNearSpot(n, 1)) {
            Job_AdvanceNpcStep(n);
        }
        break;
    case 10:
        Npc_WalkToScriptPosition(n, 2);
        if (gWorldState.flagBanks[6][0] & 0x2000) {
            Job_AdvanceNpcStep(n);
        } else if (Npc_IsAtScriptGoal(n, 2)) {
            Job_AdvanceNpcStep(n);
        }
        break;
    case 11:
        start_scripted_motion(n, 2);
        if (gWorldState.flagBanks[6][0] & 0x2000) {
            Job_AdvanceNpcStep(n);
        } else if (test_actor_signed_fcc_equals_zero(n)) {
            Job_AdvanceNpcStep(n);
        }
        break;
    case 12:
        NPC_WAKE(n);
        if (gWorldState.flagBanks[6][0] & 0x2000) {
            Job_AdvanceNpcStep(n);
        }
        break;
    case 13:
        Npc_FollowPlayer(n);
        if (Npc_IsNearSpot(n, 2)) {
            Job_AdvanceNpcStep(n);
        }
        break;
    case 14:
        NPC_WAKE(n);
        if (test_character_one_present_in_room(&n->actor)) {
            EvFlag_PutAsOurs(0x35, 1);
            n->hp = 0; /* no health left */
            Npc_SetAction(n, 4);
            Job_AdvanceNpcStep(n);
        }
        break;
    case 15:
        NPC_WAKE(n);
        break;
    }
}
void actor_command_post_update_original_noop(Npc *n);
void send_periodic_actions_to_others(Npc *n);

/* Every frame of a scripted computer-run character (Npc_PlaceFromScenario gives it this update when the scenario places
   it; which people get it is in the scenario's data): runs the step for its state (0 reset, 1 start, 2 alive, 3 hurt, 4
   dead, 5 back to its saved pose, 6 room change, 7 a turn in a conversation), then moves its body (Player_StepReduced,
   the same step a player's character takes, cut down), plays any message waiting for it, sends its actions to the other
   players online, and runs an empty step the original keeps.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void ScriptedNpc_Update(Npc *n) {
    switch (n->state) {
    case 0:
        reset_command_steps_and_mark_record(n);
        break;
    case 1:
        reset_command_steps_to_two_and_send(n);
        break;
    case 2:
        step_command_by_life_status(n);
        break;
    case 3:
        step_wait_for_life_to_settle(n);
        break;
    case 5:
        set_no_hit_timer_and_restore_saved_pose(n);
        break;
    case 6:
        Npc_StepRoomTransfer(n);
        break;
    case 7:
        step_conversation_turn_with_cycle(n);
        break;
    case 4:
        Npc_StepDead(n);
        break;
    }
    Player_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* State 0 of a scripted computer-run character, once, when it is placed: sets mark 1 on its saved record (record byte
   flags2; what it stands for is not known yet), resets its scene steps, actions and way (standing), shows it (unless it
   is held), starts phase 0 and moves it on to state 1. ScriptedNpc_Update runs it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void reset_command_steps_and_mark_record(Npc *n) {
    NpcRecord *r = &gNpcRecords[n->slot];

    r->flags2 |= 1;
    n->scriptStep[3] = 0;
    n->scriptStep[2] = 0;
    n->scriptStep[1] = 0;
    n->scriptStep[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->wayStep[0] = 0;
    n->way = 0;
    n->state = 1;
    if (!(n->status & VER(0x80000, 0x8000000))) {
        if (n->way != 0) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = 0;
        n->visible = 1; /* drawn */
    }
    n->phase = 0;
}

/* Answers whether the character's saved record lets reset_command_steps_to_two_and_send use the owner's check in the
   online modes where it counts (is_session_submode_1_or_2). When it answers 0 the caller does not wait: it starts the
   character at once on every machine, with no owner check.
   Name: worked out from what it does.

   How the games differ: File 2 answers 1 only while the record's byte 3 is clear; File 1 always answers 1.

   Games: Both games.
   Versions: Japanese. */
static inline s32 Npc_RecordAllowsStep(NpcRecord *r) {
#ifdef VERSION_F2
    return r->unk2[1] == 0;
#else
    return 1;
#endif
}

/* State 1 of a scripted computer-run character: resets its steps and moves it on to state 2, shown. In the online modes
   where it counts (is_session_submode_1_or_2), when Npc_RecordAllowsStep agrees, only the machine that runs it
   (Room_ActorIsOurs) does this, and tells the others; otherwise (other modes, or File 2's record byte 3 set) every
   machine starts it at once, with no owner check. Then its turn in a conversation runs. ScriptedNpc_Update runs it
   every frame while the character is in this state.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2 reads the conversation record at byte 0x10C0 (File 1 0x10A4).

   Games: Both games.
   Versions: Japanese. */
void reset_command_steps_to_two_and_send(Npc *n) {
    NpcRecord *r = &gNpcRecords[n->slot];

    if (is_session_submode_1_or_2() == 1 && Npc_RecordAllowsStep(r)) {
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
            Npc_SendActionToOthers(n, 0);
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
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + VER(0x10A4, 0x10C0)));
}

/* State 5: makes the character impossible to hit (no-hit timer 0xFF) and restores its saved pose step by step.
   ScriptedNpc_Update runs it every frame while the non-player character is in this state.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void set_no_hit_timer_and_restore_saved_pose(Npc *n) {
    n->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    Npc_StepRestoreSavedPose(n);
}

/* State 6: walks the character along its route into the next room (Npc_WalkRouteToNextRoom). ScriptedNpc_Update runs
   it every frame while the non-player character is in this state.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Npc_StepRoomTransfer(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
}

/* State 3: waits for the character's life to settle (Npc_WaitForLifeToSettle). ScriptedNpc_Update runs it every
   frame while the non-player character is in this state.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void step_wait_for_life_to_settle(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* State 7 of a scripted computer-run character: runs its turn in a conversation (Npc_StepConversationTurn, with the
   character's conversation record, kept from byte 0x10A4). ScriptedNpc_Update runs it every frame while the character
   is in this state.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void step_conversation_turn_with_cycle(Npc *n) {
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + CHR(0x10A4)));
}

/* State 4, a dead character: does nothing. ScriptedNpc_Update runs it every frame while the non-player character is
   in this state.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Npc_StepDead(Npc *n) {
}

/* State 2 of a scripted computer-run character, every frame: while it is well (Npc_GetLifeStatus answers 0) it runs its
   scripted job and its turn in a conversation. When it is hurt (1) it goes to state 3; when it is dying or dead (any
   other answer), to state 4 with no health left, and the others are told.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void step_command_by_life_status(Npc *n) {
    s32 r = Npc_GetLifeStatus(n);

    if (r == 0) {
        Npc_StepScriptedJob(n);
        Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + CHR(0x10A4)));
        return;
    }
    if (r == 1) {
        n->state = 3;
    } else {
        n->state = 4;
        n->hp = 0; /* no health left */
        queue_actor_message_with_zero_payload(n->slot);
    }
    Npc_SendActionToOthers(n, 0);
}
