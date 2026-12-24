/* BOTH GAMES | game > other characters > scripted jobs > scripted_jobs.c */
/* The room's NPCs (survivors and such): 0x1170-byte objects from the pool gNpcPool, placed
   from the 64 NPC records gNpcRecords. */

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

/* Starts NPC n's next step: unkFD0 cleared, the step count up.
   File 1 only. */
void Job_AdvanceNpcStep(Npc *n) {
    n->scriptStep[0] = 0;
    n->phase++;
    n->scriptStep[2] = 0;
    n->scriptStep[3] = 0;
}
void Npc_StepConversationTurn(Npc *n, NpcCycle *b);
s32 Npc_GetLifeStatus(Npc *n);

/* Whether the NPC is within 170 of spot i.
   File 1 only. */
s32 Npc_IsNearSpot(Npc *n, s32 i) {
    NpcSpots t = D_006FB650;

    return 170.0f > Char_GetDistance(n, &t.p[i].x);
}

/* NOT USED BY FILE 2: its own is in game/other_characters/scripted_jobs/scripted_jobs_walk_f2.c. */
/* Whether it has a player to follow: online only for its owner (Room_ActorIsOurs), it looks
   (Npc_FindWantedTarget) every 8 frames and takes the one found.
   File 1 only. */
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
/* The player it follows (0x1020, 1-based; 0 none): while held (0xBA0 & 0x80000) the one holding
   it (0xC66), else it lets go of one that's down (0xBA0 & 0x1E0) unless
   refresh_script_target_cooldown_8 says.
   File 2 keeps it at 0x1022 and its held bit is 0x8000000.
   Both games. */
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

/* Lets go of its player once they're in different rooms; always 1.
   File 1 only. */
s32 Npc_LetGoOfPlayer(Npc *n) {
    DrawObjFull *p = &gPlayers[n->unk1020 - 1];

    if (n->room != p->room) {
        NPC_WAKE(n);
        n->unk1020 = 0;
    }
    return 1;
}

/* Always 1 (a byte tested against 0x20000000).
   File 1 only. */
s32 motion_kind_bit_29_clear(Npc *n, DrawObjFull *p) {
    return !(p->motionKind & 0x20000000);
}

/* Stops following (telling the others if it's ours) and isn't held any more.
   Both games. */
void Npc_StopFollowing(Npc *n) {
    if (Room_ActorIsOurs(1, n->slot)) {
        Npc_SendActionToOthers(n, 3);
    }
#ifdef VERSION_F2
    FIELD(n, u8, 0x103E) = 0;
    n->status &= ~0x8000000;
#else
    n->unk1020 = 0;
    n->status &= ~0x80000;
#endif
}

/* Walking up to player p: aims at where they stand (or, past a wall or with the 0x78th part
   flag, Nav_NextPoint's way round), and stops within 100 or blocked.
   File 1 only. */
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

/* Walking to `to`: as Npc_WalkToPlayer, stopping within 50.
   Both games. */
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

/* Follows the tracked player into a door or room transition, or walks to the nearer side of the doorway.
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
                n->noHitTimer = 0xFF;
                *(Vec3 *)n->walkGoal = *(Vec3 *)p->pos;
                Char_FindPosePlace(VER(n->doorTarget, n->f2_doorTarget), (Character *)n, n->walkGoal, &angle1, 0);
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
            /* match: integer field address keeps doorSide in a saved register across the two pose lookups. */
            *(Vec3 *)n->walkGoal = *(Vec3 *)p->pos;
            Char_FindPosePlace((s32)VER(n->doorTarget, n->f2_doorTarget), (Character *)n, n->walkGoal, &angle2,
                               *(u8 *)((s32)p + (s32)&((Character *)0)->doorSide));
            n->walkHeading = angle2;
            p1 = *(Vec3 *)p->pos;
            Char_FindPosePlace((s32)VER(n->doorTarget, n->f2_doorTarget), (Character *)n, &p1.x, &angle2,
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
                n->noHitTimer = 0xFF;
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

/* Following its player (0x1020): stays put near (100), walks up (Npc_WalkToPlayer) further away,
   and gives up past 300.
   File 1 only. */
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

/* An NPC's scripted job (0x1150): each step calls Job_AdvanceNpcStep once it's done.
   File 1 only. */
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
            n->hp = 0;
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

/* The per-frame update of a scripted NPC: the step of its current state (0 to 7), then its reduced player step,
   its queued message and what it tells the other players.
   File 1 only. */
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

/* State 0: its record marked, everything reset, then state 1 (shown unless it is gone).
   Both games. */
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
        n->visible = 1;
    }
    n->phase = 0;
}

/* Whether the NPC's record lets it go on in the network modes: File 2 waits until the record's byte 3 is clear.
   Both games. */
static inline s32 Npc_RecordAllowsStep(NpcRecord *r) {
#ifdef VERSION_F2
    return r->unk2[1] == 0;
#else
    return 1;
#endif
}

/* State 1: on to state 2 (in the network modes once Room_ActorIsOurs allows it).
   Both games. */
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
            n->visible = 1;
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
        n->visible = 1;
    }
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + VER(0x10A4, 0x10C0)));
}

/* Sets the NPC's no-hit timer to 0xFF, then restores its saved pose step by step.
   File 1 only. */
void set_no_hit_timer_and_restore_saved_pose(Npc *n) {
    n->noHitTimer = 0xFF;
    Npc_StepRestoreSavedPose(n);
}

/* Runs the NPC's route-endpoint and room-transfer sequence.
   File 1 only. */
void Npc_StepRoomTransfer(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
}

/* Waits for the NPC's life to settle.
   File 1 only. */
void step_wait_for_life_to_settle(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* Turns the NPC through its conversation cycle stored at offset 0x10A4.
   File 1 only. */
void step_conversation_turn_with_cycle(Npc *n) {
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* State 4, which step_command_by_life_status picks for a dead NPC: does nothing.
   File 1 only. */
void Npc_StepDead(Npc *n) {
}

/* State 2: alive (Npc_GetLifeStatus 0), or on to state 3 (1) or 4 (dead).
   File 1 only. */
void step_command_by_life_status(Npc *n) {
    s32 r = Npc_GetLifeStatus(n);

    if (r == 0) {
        Npc_StepScriptedJob(n);
        Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + 0x10A4));
        return;
    }
    if (r == 1) {
        n->state = 3;
    } else {
        n->state = 4;
        n->hp = 0;
        queue_actor_message_with_zero_payload(n->slot);
    }
    Npc_SendActionToOthers(n, 0);
}
