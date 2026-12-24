/* FILE 1 ONLY | game > player > player_27_f1.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "item.h"
#include "game.h"
#include "enemy.h"
#include "zone.h"
#include "vu0.h"
#include "actor_step.h"
#include "gamedecl.h"
#include "shared_decls.h"
#include "game_player_types.h"
#include "crow_actions.h"
#include "game_player_f1_decls.h"
#include "game_items_item_actions_decls.h"
#include "player_27_f1_decls.h"
#include "ctrl_bits.h"

typedef struct {
    u8 padD8[0xD8];
    f32 local[3];
    f32 world[3];
} DeltaView;
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
typedef struct {
    u8 pad[0xB3C];
    s32 flags;
} FlagView;
s32 Msg_TestLocalAck(u8 slot);
/* The motion fields of an actor using an item: the event frame and the track flags. */

/* Advances an item use: uses the item when the motion's event frame is crossed and moves on to the next action once
   the motion has played out and the stack is used up or the local player lets go. */
void advance_item_use_motion_b(DrawObjFull *o, ItemSlot *it, u8 nextAct);

/* Advances an item use: uses the item when the motion's event frame is crossed and moves on to the next action once
   the motion has played out and the stack is used up or the local player lets go. */
void advance_item_use_motion_c(DrawObjFull *o, ItemSlot *it, u8 nextAct);

void Char_SaveStart(Thing *t);

void select_motion_nine(Thing *t);
void steer_motion_seven(Thing *t, s32 index);
void start_random_motion_c_variant(Thing *t, s32 index);
void steer_motion_two(Thing *t);
void Char_SendUpdate(Thing *t, s32 kind);

/* Plays an item-use motion: uses the item at the event frame and advances the motion; when the track ends the
   actor moves on to the next step if the item is at its maximum count, the use is done or the player lets go of
   the button.
   File 1 only. */
void advance_item_use_motion_b(DrawObjFull *o, ItemSlot *it, u8 nextAct) {
    UseMotionView *v = (UseMotionView *)o;

    if (Motion_PassesFrame(o, 1, v->eventFrame, 1.0f) != 0) {
        switch (Char_UseItem(o, 0, it->index, o->items[o->loadPlace], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
    if (v->trackFlags & 0x40) {
        if (it->count == ItemSlot_GetInfo(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        } else if (o->kind == gGamePlayerNo[0] && !(o->ctrl.cur & CTRL_USE_ITEM)) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
            /* Written this way so it rebuilds the original exactly; the game plays the same. match: keeps the branch
               into this arm with an empty delay slot. */
            return;
        }
    }
}

/* Plays an item-use motion: uses the item at the event frame and advances the motion; when the track ends the
   actor moves on to the next step if the item is at its maximum count, the use is done or the player lets go of
   the button.
   File 1 only. */
void advance_item_use_motion_c(DrawObjFull *o, ItemSlot *it, u8 nextAct) {
    UseMotionView *v = (UseMotionView *)o;

    if (Motion_PassesFrame(o, 1, v->eventFrame, 1.0f) != 0) {
        switch (Char_UseItem(o, 0, it->index, o->items[o->loadPlace], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
    if (v->trackFlags & 0x40) {
        if (it->count == ItemSlot_GetInfo(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        } else if (o->kind == gGamePlayerNo[0] && !(o->ctrl.cur & CTRL_USE_ITEM)) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
            /* Written this way so it rebuilds the original exactly; the game plays the same. match: keeps the branch
               into this arm with an empty delay slot. */
            return;
        }
    }
}

/* Finishes a head-look request: when the flag at 0xB3C bit 2 is set it clears it and re-runs Char_UpdateHeadLook
   (mode 0 while 0xB48 is 2, else mode 4 and the frame counter reset to -1); with no frames left it stores the head
   angles from the 0x34 target's two floats.
   File 1 only. */
void Char_UpdateHeadAim(DrawObjFull *o) {
    FlagView *v = (FlagView *)o;
    s32 flags = v->flags;
    u8 *m;

    if (flags & 4) {
        v->flags = flags & ~4;
        if (o->lookAtKind == 2) {
            Char_UpdateHeadLook(o, 0);
            return;
        }
        if (o->lookFrames == 0) {
            o->lookMode = 0;
            o->lookTime = 0;
            o->lookFrames = -1;
            Char_UpdateHeadLook(o, 4);
            return;
        }
    }
    if (o->lookFrames != 0) {
        if (o->lookFrames == -1) {
            Char_UpdateHeadLook(o, 4);
            return;
        }
        o->lookMode = 0;
        o->lookTime = 0;
        Char_UpdateHeadLook(o, 4);
        o->lookFrames = -1;
        return;
    }
    m = (u8 *)o->model;
    o->headAngle[0] = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x110) / kTwoPi;
    o->headAngle[1] = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x114) / kTwoPi;
}

/* Rebuilds the actor matrix from its rotation (times the quaternion at 0xD18 when 0xBA3 is set), moves the position
   by the local delta (rotated) plus the world delta, clears both deltas and writes the position into the matrix.
   File 1 only. */
void build_actor_matrix_from_deltas(Thing *t) {
    f32 w[3];
    f32 q[16];
    f32 *m = t->mtx;
    DeltaView *d = (DeltaView *)t;

    flmatInit(m);
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
    if (t->posture != 0) {
        flQuatCnv((f32 *)((u8 *)t + 0xD18), q);
        flmatMul33_2(m, q);
    }
    flvecApplyMat33(w, d->local, m);
    t->pos[0] = t->pos[0] + (w[0] + d->world[0]);
    t->pos[1] = t->pos[1] + (w[1] + d->world[1]);
    t->pos[2] = t->pos[2] + (w[2] + d->world[2]);
    d->local[2] = 0.0f;
    d->local[1] = 0.0f;
    d->local[0] = 0.0f;
    d->world[2] = 0.0f;
    d->world[1] = 0.0f;
    d->world[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

/* Sends the scene acknowledgement tuple (kind 0x10 and five halfwords) when the session sub-mode is 1 or 2 and the
   local slot has not acknowledged, then applies the acknowledgement locally.
   File 1 only. */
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

/* Finds the active entry of the first list (gNpcList) whose character byte is who. If its id (0x1E2) is the current
   one in gOptionsRoom, finds the active entry of the second list with that id, copies the pose across, hides the first
   one and restarts it in action 7. Returns 0 when it did that, 1 otherwise.
   File 1 only. */
s32 func_00652820(s32 who) {
    Thing *a;
    Thing *b;
    u16 id;

    for (a = gNpcList; a != NULL; a = a->next) {
        if ((a->active & a->visible) && a->set == who) {
            break;
        }
    }
    if (a == NULL) {
        return 1;
    }
    id = a->room;
    if (id != gOptionsRoom[0]) {
        return 1;
    }
    for (b = gEnemyList; b != NULL; b = b->next) {
        if ((b->active & b->visible) && b->room == id) {
            break;
        }
    }
    if (b == NULL) {
        return 1;
    }
    Enemy_CopyPoseAndAdvanceStep(a, b);
    func_006511E0(a);
    a->visible = 0; /* not drawn */
    a->act[0] = 7;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a); /* remember where it stands as this begins */
    return 0;
}

/* In room 0x64, runs the handler for the NPC's script phase (0x1150): phases 0 to 13 repeat a wait, a walk and a
   random motion for points 0 to 4, and 14, 20 and 21 have their own. Elsewhere it only runs the motion 8 wait.
   File 1 only. */
void dispatch_class64_script_phases(Thing *t) {
    u32 phase;

    if (FIELD(t, u16, 0xBB4) == 0x64) {
        phase = FIELD(t, u32, 0x1150);
        switch (phase) {
        case 0:
        case 3:
        case 6:
        case 9:
        case 12:
            select_motion_nine(t);
            return;
        case 1:
        case 4:
        case 7:
        case 10:
        case 13:
            steer_motion_seven(t, (s32)(phase - 1) / 3);
            return;
        case 2:
        case 5:
        case 8:
        case 11:
            start_random_motion_c_variant(t, (s32)(phase - 2) / 3);
            return;
        case 14:
            Npc_WaitForCharacterWithin300(t);
            return;
        case 20:
            FIELD(t, s32, 0xBA0) |= 0x400000;
            steer_motion_two(t);
            return;
        case 21:
            FIELD(t, s32, 0xBA0) |= 0x400000;
            recompute_near_fixed_position_motion_e_state_and_stage_second_point_candidate(t);
            return;
        }
    } else {
        FIELD(t, s32, 0xBA0) |= 0x400000;
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        Npc_StepMotionEightIdle(t);
    }
}

/* Puts the actor in action 1, substate 0xE1, saves its start state and publishes the change.
   File 1 only. */
void enter_actor_action_one_step_e1(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0xE1;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart(t); /* remember where it stands as this begins */
    Char_SendUpdate(t, 3); /* (online) tell the other players' machines (update kind 3) */
}
