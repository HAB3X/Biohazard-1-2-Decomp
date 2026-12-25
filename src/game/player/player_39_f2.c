/* FILE 2 ONLY | game > player > player_39_f2.c */
/* File 2: player and NPC odds and ends: the timed-press draft, lining up with a goal (step 0xC2), the message-skip
   notice, the item-use count, which model part shows, the number-code screen, three scenarios' room jobs, and NPC
   reset and save. Frames are 30 a second.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "vu0.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "options.h"
#include "object.h"
#include "job.h"
#include "motion.h"
#include "engine_models_and_animation_decls.h"
#include "game_game_flow_game_setup_decls.h"
#include "game_player_types.h"
#include "shared_types.h"
#include "game_setup.h"
#include "prompt_wait_step.h"
#include "room_model_turn.h"
#include "enemy_message_send_f1_decls.h"
#include "menus_in_game_decls.h"
#include "player_39_f2_decls.h"



s32 Char_TakeMotionChange(void *a);
void Char_SaveStart(void *a);
void Char_StartMotion(void *a, s32 motion, f32 start, f32 blend);
void Char_StartMotionRef(void *a, f32 start, f32 blend, void *ref);
void or_primary_motion_track_flags_82(void *a);
void Actor_SetTrackRestartMarks(void *a);
s8 Actor_AdvanceMotionTracks(void *a, f32 speed);
void func_00590380(void *a);

typedef struct {
    f32 x, y, z;
} VecXyz;

/* Ends the line-up: back to normal standing (action 1, step 0, piece 1) with the standing animation 0x2050. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: a macro, as the original
   writes it out in both places. */
#define FINISH_ALIGNMENT(a) \
    do { \
        (a)->unk54B = 0; \
        (a)->unk544 &= ~1; \
        (a)->act[0] = 1; \
        (a)->act[1] = 0; \
        (a)->act[2] = 1; \
        (a)->act[3] = 0; \
        Char_SaveStart(a); \
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f); \
        Actor_SetTrackRestartMarks(a); \
    } while (0)

void Actor_SetTrackRestartMarks(void *a);
s8 Actor_AdvanceMotionTracks(void *a, f32 speed);
s32 Msg_TestLocalAck(u8 slot);

extern void (*D_0074FDB0[])(Job *j);
extern void (*D_00750B30[])(Job *j);
extern void (*D_007510B0[])(Job *j);
extern void (*D_0074FDA0[])(Job *j);
extern void (*D_00750AF0[])(Job *j);
extern void (*D_00751090[])(Job *j);

/* One NPC's saved record (gNpcRecords): where it was left, as Npc_SaveRecordPlace writes it. */
typedef struct {
    u8 pad0;
    s8 room;
    u8 pad2[6];
    Vec3 pos;
    s16 yaw;
    u8 pad16[0x28 - 0x16];
    s32 unk28; /* its phase */
    u8 pad2C[0x78 - 0x2C];
} SavedRec;
extern SavedRec gNpcRecords[];

#ifdef NON_MATCHING

/* File 2's draft of the control check of step 0xBE, a timed button press (File 1's, also a draft, is in
   player_start_action_steps.c). In piece 2: a computer partner (unkBB4 set) rolls against its chance for its health
   level (D_006D58F0; level 4 while bleeding, 5 while poisoned) and goes to piece 3 or 4. A player who presses (flag
   0x20) while the animation is before frame 130 goes to piece 3 between frames 120 and 130 (in time), else to piece 4
   (too soon), and the change is sent to the other machines. Out: 1 when a player's press was sent, else 0.
   Name: worked out from what it does.
   Code note: a draft (NON_MATCHING), 2 words off: the original leaves the delay slot of the 130 test empty.

   Games: File 2 only.
   Versions: Japanese. */
s32 choose_step_3_or_4_by_chance_or_frames(ActorM *a) {
    s32 level;

    if (a->act[2] != 2) {
        return 0;
    }
    if (a->unkBB4 != 0) {
        if (a->unkBB8 & 1) {
            level = 4;
        } else if (a->unkBB8 & 2) {
            level = 5;
        } else {
            level = Player_GetHealthLevel(a->kind);
        }
        if ((f32)(random_number(1) % 100) < D_006D58F0[a->unkBB1][level]) {
            a->act[2] = 3;
        } else {
            a->act[2] = 4;
        }
    } else if (a->unk1E4 < 130.0f && (a->unkF88 & 0x20)) {
        if (!(a->unk1E4 < 120.0f) && a->unk1E4 < 130.0f) {
            a->act[2] = 3;
            Char_SendUpdate((DrawObjFull *)a, 1);
        } else {
            a->act[2] = 4;
            Char_SendUpdate((DrawObjFull *)a, 1);
        }
        return 1;
    }
    return 0;
}
#endif

/* Action 1, step 0xC2 in File 2 (action_tables_f2.c; reaction 0x14 starts it): the character lines up with a saved goal
   spot and heading, then plays out its animation. Piece 0 sets the goal from the saved place; piece 1 starts the
   animation (D_006D5970) and moves the goal on by the animation's own travel over 20 animation frames; piece 2 eases
   the character to the goal over 10 frames (a third of a second at 30 a second; 20 at 60 a second) while the animation
   plays; piece 0xFF ends it back in normal standing (action 1, step 0, motion 0x2050). An animation change ordered from
   outside ends it at once.
   Name: worked out from what it does.
   Code note: the goal is moved on through x, y, z members, which gives the original's operand order; written this way
   so it rebuilds the original exactly.
   How the games differ: File 1's is in player_action_30_descriptors.c.

   Games: File 2 only.
   Versions: Japanese. */
void Char_AlignAction30ToGoal(ActorAlign *a) {
    f32 delta[3];
    f32 total;
    s32 i;

    a->unk546 |= 0x1F;
    a->unk32 = 0xFF;
    if (Char_TakeMotionChange(a) != 0) {
        FINISH_ALIGNMENT(a);
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unk54B = 0x30;
        a->unkD14 = 1;
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->unk4E4[0] = 0.0f;
        a->unk4E4[1] = 0.0f;
        a->unk4E4[2] = 0.0f;
        a->goal[0] = a->savedPos[0];
        a->goal[2] = a->savedPos[2];
        a->goal[1] = a->pos[1];
        a->goalYaw = a->savedYaw;
    case 1:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotionRef(a, 0.0f, 10.0f, D_006D5970);
        *(Vec3Copy *)a->start = *(Vec3Copy *)a->pos;
        a->startYaw = a->yaw;
        a->timer = (*(u8 *)0x3137AC != 0) ? 0xA : 0x14;
        flCalcTransVelocity(0.0f, 20.0f, delta, *(void **)((u8 *)a->model + 0x824));
        flvecRotY(delta, kWheelTwoPi * (f32)(s32)a->goalYaw / 65536.0f);
        ((VecXyz *)a->goal)->x += ((VecXyz *)delta)->x;
        ((VecXyz *)a->goal)->y += ((VecXyz *)delta)->y;
        ((VecXyz *)a->goal)->z += ((VecXyz *)delta)->z;
        break;
    case 2:
        if (a->timer != 0) {
            total = (*(u8 *)0x3137AC != 0) ? 0xA : 0x14;
            a->timer--;
            interpolate_position_smooth(a->pos, a->start, a->goal, total - (f32)a->timer, total);
            Angle_Ease(&a->yaw, &a->startYaw, (s16 *)&a->goalYaw, total - (f32)a->timer, total);
            a->unk4E4[0] = 0.0f;
            a->unk4E4[1] = 0.0f;
            a->unk4E4[2] = 0.0f;
            if (a->timer == 0) {
                *(Vec3Copy *)a->pos = *(Vec3Copy *)a->goal;
                a->yaw = *(s16 *)&a->goalYaw;
            }
        }
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_00590380(a);
        FINISH_ALIGNMENT(a);
        break;
    }
}

/* Starts animation motion on every animation layer of a character from its third animation set (motions[2]), from
   frame start with a blend of blend animation frames. File 2's enemy and NPC steps use it.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void start_motion_on_all_tracks_set_two(DrawObjFull *o, s32 motion, f32 start,
                                                                           f32 blend) {
    Actor_StartMotionOnAllTracks(o, o->motions[2], motion, start, blend);
}

/* Adds up how many times the four players used the item the room counts (gWorldState.countedItemUses). A room puzzle
   job (room_puzzle_jobs_f2.c) shows how many are still wanted.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
u16 PlayerSet_SumCounters(void) {
    u16 total = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        total += gWorldState.countedItemUses[i];
    }
    return total;
}

/* Answers entry i (0 to 11) of the 16-byte rows at D_007530B2, or 0 for any other i. Its callers are not in C yet.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_005DA920(u8 i) {
    if ((s32)i >= 0 && i < 0xC) {
        return *(s16 *)(D_007530B2 + i * 16);
    }
    return 0;
}

/* Online: tells the other players' machines that this player asked to skip the message on screen (pressed START), with
   message kind 0x10 and the five numbers that name the message. It sends only in session modes 1 and 2 and only if this
   player has not already asked; then it marks this player's skip here (Msg_MarkPlayerAcknowledged).
   Name: worked out from what it does (the name says item; a later rename can say message).
   How the games differ: File 1's is in player_27_f1.c.

   Games: File 2 only.
   Versions: Japanese. */
void Item_SendAck(u16 *ack) {
    u8 m[16];

    if (is_session_submode_1_or_2() == 1 && Msg_TestLocalAck(gGamePlayerNo[0]) == 0) {
        m[0] = 0;
        m[1] = 0x10;
        *(u16 *)(m + 4) = ack[0];
        *(u16 *)(m + 6) = ack[1];
        *(u16 *)(m + 8) = ack[2];
        *(u16 *)(m + 10) = ack[3];
        *(u16 *)(m + 12) = ack[4];
        Session_SendMessage(6, m, 0, 4);
    }
    Msg_MarkPlayerAcknowledged(gGamePlayerNo[0], ack);
}

/* Picks which of a character's two model parts shows (partShown 0 or 1), by its animation: part 1 for motion 0x96
   before frame 10, motions 0x12C and 0x12D before frame 1, and motions 0x64 to 0x6A; part 0 otherwise. Its callers are
   not in C yet.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_SetPartVisibility(DrawObjFull *o) {
    switch (o->motionTracks[0].motion) {
    case 0x96:
        if (o->motionTracks[0].frame < 10.0f) {
            o->partShown[0] = 0;
            o->partShown[1] = 1;
        } else {
            o->partShown[0] = 1;
            o->partShown[1] = 0;
        }
        break;
    case 0x12C:
    case 0x12D:
        if (o->motionTracks[0].frame < 1.0f) {
            o->partShown[0] = 0;
            o->partShown[1] = 1;
        } else {
            o->partShown[0] = 1;
            o->partShown[1] = 0;
        }
        break;
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
        o->partShown[0] = 0;
        o->partShown[1] = 1;
        break;
    default:
        o->partShown[0] = 1;
        o->partShown[1] = 0;
        break;
    }
}

/* Draws the four digits of a number-code entry screen: for each it writes the mark (0x31 on the selected digit, 0x37 on
   the others) and the digit's letter into the screen's table D_0070E2A4 (digits 0 to 9 from the letters at D_24A414, 10
   and up from D_24A418). Its callers are not in C yet.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void CodeMenu_UpdateDisplay(CodeMenu *m) {
    s32 i;
    u8 *tbl;
    u8 *e;
    s32 mark;
    u16 base;
    u16 g;
    s16 v;

    tbl = D_0070E2A4[0];
    for (i = 0; i < 4; i++) {
        mark = 0x37;
        if (i == m->cursor) {
            mark = 0x31;
        }
        e = tbl + i * 6;
        e[8] = mark;
        v = m->digit[i];
        if (v < 10) {
            base = (u16)(D_24A414[0] << 8) | D_24A414[1];
            g = base + (u8)v;
        } else {
            base = (u16)(D_24A418[0] << 8) | D_24A418[1];
            g = base + (u8)(v - 10);
        }
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the casts mask the
           16-bit sum again for each store, as the original does. */
        e[0xA] = (u16)g >> 8;
        e[0xB] = (u16)g;
    }
}

/* Ends a room-script job: when its count is 0 it tells the character (reaction 0), clears the job's two player flags
   (args[0] and args[1]) for its player and clears the job.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Job_End(Job *j, void *o) {
    if (j->count == 0) {
        Actor_QueueReaction(o, 0);
    }
    PlayerFlag_Put(j->args[0], 0, j->player);
    PlayerFlag_Put(j->args[1], 0, j->player);
    Job_Clear(j);
}

/* The room job of File 2's scenarios 21 to 23 (D_006D66F0, the room job by scenario): runs the job's kind from
   D_0074FDA0; offline, for players other than the first, from D_0074FDB0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Job_DispatchA(Job *j) {
    if (is_session_offline() == 1 && j->player != 0) {
        D_0074FDB0[j->kind](j);
    } else {
        D_0074FDA0[j->kind](j);
    }
}

/* State 0 of an NPC (func_00703560): clears its script steps and its action, sets it to state 1, and, unless status bit
   0x8000000 is on, clears its way and shows it.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Npc_Reset(Npc *n) {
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
    if (!(n->status & 0x8000000)) {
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
}

/* Saves an NPC's position, heading, room and phase in its record (gNpcRecords).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Npc_SaveRecordPlace(Npc *n) {
    SavedRec *r = &gNpcRecords[n->slot];

    r->pos = *(Vec3 *)n->pos;
    r->yaw = n->rot[1];
    r->room = n->room;
    r->unk28 = n->phase;
}

/* The room job of File 2's scenario 10 (D_006D66F0): runs the job's kind from D_00750AF0; offline, for players other
   than the first, from D_00750B30.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Job_DispatchB(Job *j) {
    if (is_session_offline() == 1 && j->player != 0) {
        D_00750B30[j->kind](j);
    } else {
        D_00750AF0[j->kind](j);
    }
}

/* The room job of File 2's scenario 20 (D_006D66F0): runs the job's kind from D_00751090; offline, for players other
   than the first, from D_007510B0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Job_DispatchC(Job *j) {
    if (is_session_offline() == 1 && j->player != 0) {
        D_007510B0[j->kind](j);
    } else {
        D_00751090[j->kind](j);
    }
}
