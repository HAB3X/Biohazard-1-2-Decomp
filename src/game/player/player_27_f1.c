/* FILE 1 ONLY | game > player > player_27_f1.c */
/* File 1: two copies of the load-from-hand frame of the reload step, the head turn's last part, a character's matrix
   from its pushes, the online message-skip notice, room script op 0x82's work, NPC model 0x64's script phases, and
   reaction 0x22. Distances are in game units; frames are 30 a second.

   Games: File 1 only.
   Versions: Japanese. */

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

/* A character's two pending pushes, as build_actor_matrix_from_deltas reads them. */
typedef struct {
    u8 padD8[0xD8];
    f32 local[3];
    f32 world[3];
} DeltaView;
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
/* A character's flags word, as Char_UpdateHeadAim reads it. */
typedef struct {
    u8 pad[0xB3C];
    s32 flags;
} FlagView;
s32 Msg_TestLocalAck(u8 slot);
void advance_item_use_motion_b(DrawObjFull *o, ItemSlot *it, u8 nextAct);
void advance_item_use_motion_c(DrawObjFull *o, ItemSlot *it, u8 nextAct);

void Char_SaveStart(Thing *t);

void select_motion_nine(Thing *t);
void steer_motion_seven(Thing *t, s32 index);
void start_random_motion_c_variant(Thing *t, s32 index);
void steer_motion_two(Thing *t);
void Char_SendUpdate(Thing *t, s32 kind);

/* One frame of loading a gun from the hand in Char_StepReload (style 0x38, piece 0x55), the second of two copies. When
   the animation passes its event frame, the item is used (one round goes in; Char_UseItem's answer 3 marks the use as
   done). The animation then moves on. Once the animation's end mark (trackFlags 0x40) is set, the step goes on to piece
   nextAct when the gun is full, the use is done, or this machine's player has let go of the use-item button.
   In: o, the character; it, the gun's slot; nextAct, the next piece. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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

/* The same as advance_item_use_motion_b, the third copy, for piece 0x8D of Char_StepReload (style 0x38).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Finishes a character's head turn for this frame, after all players move (Players_FinishFaces). When a new look was
   asked for (flag 4 of the character's flags), it clears it and starts the look again (Char_UpdateHeadLook: mode 0
   while it looks at kind 2; else, with no look frames left, mode 4 with a fresh count). While look frames are left it
   goes on with mode 4. With none left it stores the head's two angles from the model's head bone (radians turned into
   0x10000 a full turn).
   Name: worked out from what it does.
   How the games differ: File 2's is in player_26_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Builds a character's matrix (its place-and-turn table) for this frame: from its three angles, times its tilt (the
   quaternion at 0xD18) when posture is set; moves it by the local push (turned by the matrix) and the world push,
   clears both pushes, and writes the new position into the matrix. Runs at the end of align_actor_up_and_build_matrix.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Online: tells the other players' machines that this player asked to skip the message on screen (pressed START, in
   Msg_CheckSkipRequest), with message kind 0x10 and the five numbers that name the message. It sends only in session
   modes 1 and 2 and only if this player has not already asked. Then it marks this player's skip here
   (Msg_MarkPlayerAcknowledged).
   Name: worked out from what it does (the name says item; a later rename can say message).
   How the games differ: File 2's is in player_39_f2.c.

   Games: File 1 only.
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

/* Room script op 0x82's work (scripts.c): finds the shown NPC whose set number is who; when its room id is the room in
   gOptionsRoom, finds the shown enemy with the same room id, copies the enemy's pose to the NPC
   (Enemy_CopyPoseAndAdvanceStep), runs func_006511E0 on it, hides the NPC and puts it into action 7. Out: 0 when it did
   that, 1 when either was not found or the room does not match.

   Games: File 1 only.
   Versions: Japanese. */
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

/* NPC model 0x64's script phases (its state 2, Npc64_UpdateNormal), once a frame while it lives. In room 0x64, by its
   phase (0x1150): phases 0 to 13 repeat, for points 0 to 4, a wait (select_motion_nine), a walk (steer_motion_seven)
   and a random motion; phase 14 waits for a character within 300 game units; 20 and 21 make it unhurtable (status
   0x400000) and walk or turn to fixed spots. In any other room it cannot be hit and only waits
   (Npc_StepMotionEightIdle).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Reaction 0x22 (File 1's reaction table): puts the character into action 1, step 0xE1 (using the item in hand at the
   door spot), remembers where it starts and tells the other players' machines (update kind 3).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void enter_actor_action_one_step_e1(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0xE1;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart(t); /* remember where it stands as this begins */
    Char_SendUpdate(t, 3); /* (online) tell the other players' machines (update kind 3) */
}
