/* FILE 2 ONLY | game > player > player_39_f2.c */
/* Player. */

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

/* Back to the idle action with its motion. */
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

/* The code menu's work: which digit is selected, and the digits. */

extern void (*D_0074FDB0[])(Job *j);
extern void (*D_00750B30[])(Job *j);
extern void (*D_007510B0[])(Job *j);
extern void (*D_0074FDA0[])(Job *j);
extern void (*D_00750AF0[])(Job *j);
extern void (*D_00751090[])(Job *j);

typedef struct {
    u8 pad0;
    s8 room;
    u8 pad2[6];
    Vec3 pos;
    s16 yaw;
    u8 pad16[0x28 - 0x16];
    s32 unk28;
    u8 pad2C[0x78 - 0x2C];
} SavedRec;
extern SavedRec gNpcRecords[];

#ifdef NON_MATCHING

/* Draft, 2 words off: the original leaves the delay slot of the 130 test empty.
   For an actor in step 2 of its action: with the chance table active (byte 0xBB4),
           rolls against the chance for its health level (or levels 4 and 5 by flags)
   and goes to phase 3 or 4; otherwise, inside the frame window 120 to 130 with flag 0x20 set,
           goes to phase 3 (or 4 below 120) and sends its state.
   Returns 1 when it sent the state.
   File 2 only. */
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

/* Action 0x30 of an actor: walks it to a saved goal position and yaw (the goal moved on by the first motion's travel)
   over 10 or 20 frames, then plays out the motion and returns it to the idle action. A motion change in between ends it
   at once.
   File 2 only. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the goal is moved on through
   x, y, z members, which gives the original's operand order.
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

/* Starts the motion on every track of the actor's bank.
   File 2 only. */
void start_motion_on_all_tracks_set_two(DrawObjFull *o, s32 motion, f32 start,
                                                                           f32 blend) {
    Actor_StartMotionOnAllTracks(o, o->motions[2], motion, start, blend);
}

/* Returns the sum of four 16-bit counters.
   File 2 only. */
u16 PlayerSet_SumCounters(void) {
    u16 total = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        total += gWorldState.countedItemUses[i];
    }
    return total;
}

/* Returns entry i (0 to 11) of a halfword table, or 0 when out of range.
   File 2 only. */
s32 func_005DA920(u8 i) {
    if ((s32)i >= 0 && i < 0xC) {
        return *(s16 *)(D_007530B2 + i * 16);
    }
    return 0;
}

/* Sends the scene acknowledgement tuple (kind 0x10 and five halfwords) when the session sub-mode is 1 or 2 and the
   local slot has not acknowledged, then applies the acknowledgement locally.
   File 2 only. */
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

/* Sets the two flags that tell whether the actor is far from or close to its target, by its motion and the distance.
   File 2 only. */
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

/* Builds the four entries of the code menu's table: a mark that shows the selected one and a glyph for each digit.
   File 2 only. */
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

/* Ends a job: tells the actor it is done when the job's count is 0, clears the player flags it set and clears
   the job.
   File 2 only. */
void Job_End(Job *j, void *o) {
    if (j->count == 0) {
        Actor_QueueReaction(o, 0);
    }
    PlayerFlag_Put(j->args[0], 0, j->player);
    PlayerFlag_Put(j->args[1], 0, j->player);
    Job_Clear(j);
}

/* Runs the job's handler for its kind: from the second table offline for players other than the first.
   File 2 only. */
void Job_DispatchA(Job *j) {
    if (is_session_offline() == 1 && j->player != 0) {
        D_0074FDB0[j->kind](j);
    } else {
        D_0074FDA0[j->kind](j);
    }
}

/* Clears the NPC's counters and command bytes, puts it in action 0 and shows it.
   File 2 only. */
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

/* Saves the NPC's position, facing, room and value unk1150 in its gNpcRecords record.
   File 2 only. */
void Npc_SaveRecordPlace(Npc *n) {
    SavedRec *r = &gNpcRecords[n->slot];

    r->pos = *(Vec3 *)n->pos;
    r->yaw = n->rot[1];
    r->room = n->room;
    r->unk28 = n->phase;
}

/* Runs the job's handler for its kind: from the second table offline for players other than the first.
   File 2 only. */
void Job_DispatchB(Job *j) {
    if (is_session_offline() == 1 && j->player != 0) {
        D_00750B30[j->kind](j);
    } else {
        D_00750AF0[j->kind](j);
    }
}

/* Runs the job's handler for its kind: from the second table offline for players other than the first.
   File 2 only. */
void Job_DispatchC(Job *j) {
    if (is_session_offline() == 1 && j->player != 0) {
        D_007510B0[j->kind](j);
    } else {
        D_00751090[j->kind](j);
    }
}
