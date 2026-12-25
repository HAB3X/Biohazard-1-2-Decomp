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

/* File 2's draft of the timed button press of step 0xBE (File 1's, also a draft, is in player_start_action_steps.c).
   In step 0xBE the character steps into a spot and plays one long move there (Char_SlideIntoSpotThenEndAction); during
   it the player can press the action button (confirm, bit 0x20 of the controls) at the right moment. This check runs
   every frame beside the step, in its piece 2: a press between animation frames 120 and 130 (4 to 4.3 seconds into
   the animation at 30 a second) is in time and goes to piece 3, which ends in step 0xBF; an earlier press is too soon
   and goes to piece 4, which ends in step 0xC0; either way the other machines are told. With no press the move ends
   in step 0xC1. A computer partner (unkBB4 set) does not press: it rolls against its chance of success for its
   character and health level (the table D_006D58F0; level 4 while bleeding, 5 while poisoned). Out: 1 when a
   player's press was sent, else 0.
   Name: worked out from what it does.
   Code note: a draft. It does what the original does, but 2 of its machine instructions differ.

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

/* Action 1, step 0xC2 in File 2: the character lines up at a spot a room script saved for it (its place and facing,
   savedPos and savedYaw) and plays one animation there (kept in D_006D5970; others see motion kind 0x30, an
   interaction at a room spot), then stands again. Reaction 0x14 starts it (Player_StartAction1StepC2AndTell in File
   1); which room spots use it is not known yet. Runs every frame while the character is in this step.
   Pieces (act[2]): 0 takes the saved spot as the goal and runs on into 1 (no break); 1 starts the animation and moves
   the goal on by how far the animation itself carries the character over its first 20 frames; 2 slides the character
   onto the goal over 10 frames (a third of a second at 30 a second; 20 frames at 60 a second) while the animation
   plays; 0xFF finishes the room job waiting for this (func_00590380) and goes back to normal standing (action 1, step
   0, the standing animation 0x2050). An animation change ordered from outside ends it at once, standing.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the goal is moved on one direction at a time.
   How the games differ: File 1's is in player_action_30_descriptors.c.

   Games: File 2 only.
   Versions: Japanese. */
void Char_AlignAction30ToGoal(ActorAlign *a) {
    f32 delta[3];
    f32 total;
    s32 i;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    a->unk546 |= 0x1F;
    a->unk32 = 0xFF; /* nothing can hit it */
    /* an animation change ordered from outside: stand again at once */
    if (Char_TakeMotionChange(a) != 0) {
        FINISH_ALIGNMENT(a);
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unk54B = 0x30; /* what others see it doing: motion kind 0x30, an interaction at a room spot */
        a->unkD14 = 1; /* 1 while a special animation is being started */
        Char_SaveStart(a); /* remember where it stands as this begins */
        /* the goal: the saved spot, at the character's own height */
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

/* Starts one animation (number `motion`) of a character's third animation set on all its animation layers, at
   animation frame `start`, blending into it from the old pose over `blend` animation frames. File 2's monster and
   NPC steps use it.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void start_motion_on_all_tracks_set_two(DrawObjFull *o, s32 motion, f32 start,
                                                                           f32 blend) {
    Actor_StartMotionOnAllTracks(o, o->motions[2], motion, start, blend);
}

/* Adds up how many times the four players have used the one item a room puzzle counts (gWorldState.countedItemUses).
   A room puzzle's script step (a "job", one running task of a room script; room_puzzle_jobs_f2.c) uses the total to
   show how many more uses are wanted. Which item it counts is set by the puzzle.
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

/* Answers the first number of row i (0 to 11) of a File 2 table of twelve rows (D_007530B2; each row is 16 bytes),
   or 0 for any other i. What the table holds, and when the game asks, is not known yet: its callers are not in C yet.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_005DA920(u8 i) {
    if ((s32)i >= 0 && i < 0xC) {
        return *(s16 *)(D_007530B2 + i * 16);
    }
    return 0;
}

/* Online: tells the other players' machines that this player asked to skip the message on screen (pressed START), in
   a message of kind 0x10 with the five numbers that name the message on screen. It sends only in an online game
   (session modes 1 and 2) and only if this player has not asked already; then it marks this player's skip here
   (Msg_MarkPlayerAcknowledged).
   Name: worked out from what it does. The name says "Item", but it sends a message skip; it is listed for a rename.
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

/* Picks which of a character's two swappable model parts is drawn (one of two versions of the same piece of the
   model; which piece, such as a hand holding or not holding something, is not known yet). The second version shows
   while animation 0x96 is before its 10th animation frame, while animations 0x12C and 0x12D are on their first frame,
   and through all of animations 0x64 to 0x6A; the first version shows otherwise. What those animations are, and
   when the game asks, is not known yet: its callers are not in C yet.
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

/* Updates the four digits shown on a number-code screen (the screen where the player dials a code, such as a lock's
   four-digit number). For each digit it sets its colour code (0x31 for the digit being changed, 0x37 for the others)
   and the letter to draw, in the screen's list of text pieces (D_0070E2A4): 0 to 9 count on from the letter code of
   "0" (kept at D_24A414), 10 and up from a second letter code (kept at D_24A418). Which rooms use it is not known yet:
   its callers are not in C yet.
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
        /* match: (kept this way to rebuild the original exactly) the letter code is stored as its two halves, each
           cut from the sum again, as the original does. */
        e[0xA] = (u16)g >> 8;
        e[0xB] = (u16)g;
    }
}

/* Ends a room-script job (one running task of a room script, such as waiting for a player to use something): when
   its count of uses is 0 the character stops what it is doing (reaction 0, the "cancel" reaction), then the job's two
   player flags (whose numbers are its first two settings) are cleared for its player, and the job is freed. Runs when
   an interaction job finishes for a player (InteractionJob_FinishForPlayer) and from the job function tables.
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

/* Runs one room job (one running task of a room script) for Showdown 1, 2 and 3 (scenarios 21 to 23; the list of
   room-job functions by scenario, D_006D66F0, points here). The job's kind picks its function from that scenario's
   list (D_0074FDA0); offline, for the computer partners (any player but the first), from a second list (D_0074FDB0).
   Runs for each running job of those scenarios.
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

/* State 0 of an NPC (a computer-run survivor): starts it fresh. Its script steps and its action go back to 0, it is
   set to state 1, and, unless status bit 0x8000000 is on (what that bit is for is not known yet), its way of moving
   (way; 0 is standing) is cleared and it is drawn. Runs from an NPC's state table (func_00703560 in player_30_f2.c)
   (when that state comes up is not shown here).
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

/* Saves an NPC's place, facing, room and phase (the part of its script it has reached) in its record (gNpcRecords),
   which keeps the NPC while it is in another room. Runs when an NPC starts a conversation (Npc_StartConversation) and
   in two NPC steps (func_007038F0, func_007039B0).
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

/* Runs one room job for Underbelly (scenario 10; D_006D66F0 points here): the job's kind picks its function from
   Underbelly's list (D_00750AF0), or offline, for the computer partners, from a second list (D_00750B30). Runs for each
   running job of Underbelly.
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

/* Runs one room job for Training Ground (scenario 20; D_006D66F0 points here): the job's kind picks its function from
   Training Ground's list (D_00751090), or offline, for the computer partners, from a second list (D_007510B0). Runs for
   each running job of Training Ground.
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
