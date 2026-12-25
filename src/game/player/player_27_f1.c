/* FILE 1 ONLY | game > player > player_27_f1.c */
/* File 1: small pieces of the player's and NPCs' actions: two copies of the frame where a character pushes rounds into
   a gun one at a time while the player holds the use-item button, the last part of a head turn, a character's place and
   turn for the frame, the online notice that a player asked to skip a message, a room script's job that swaps an NPC
   for an enemy, NPC model 0x64's scripted walk, and reaction 0x22. Distances are in game units; frames are 30 a second.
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

/* One frame of a character pushing rounds into its gun one at a time, while the player holds the use-item button. It
   runs in reloading (action 1, step 0x38) at part 0x55: the round-by-round part for guns of loading style 0x40 given
   loose rounds. The player sees the character push a round in each time the hands' animation comes round.
   Each frame: when the animation passes the frame where the round goes in, one round goes from the box into the gun
   (Char_UseItem; its answer 3 says no more can go in). Then the animation moves on one frame. When the animation has
   played out, the character goes on to part nextAct (the last animation) if the gun is full, no more rounds can go in,
   or this machine's player has let go of the use-item button; else the animation comes round again.
   In: o, the character; it, the gun's place in the room's items; nextAct, the part that comes next. Out: nothing.
   advance_item_use_motion_c is the same code for another gun style.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the early return keeps the compiler's jump into
   this arm the same.

   Games: File 1 only.
   Versions: Japanese. */
void advance_item_use_motion_b(DrawObjFull *o, ItemSlot *it, u8 nextAct) {
    UseMotionView *v = (UseMotionView *)o;

    /* The animation has reached the frame where a round goes in: put one in. */
    if (Motion_PassesFrame(o, 1, v->eventFrame, 1.0f) != 0) {
        switch (Char_UseItem(o, 0, it->index, o->items[o->loadPlace], 1)) {
        case 3:
            /* 3: nothing more can go in; mark the loading as done. */
            o->act[3] = 0xFF;
            break;
        }
    }
    Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
    /* The animation has played out (its end mark). */
    if (v->trackFlags & 0x40) {
        /* Gun full, or nothing more to load: go on to the next part. */
        if (it->count == ItemSlot_GetInfo(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        } else if (o->kind == gGamePlayerNo[0] && !(o->ctrl.cur & CTRL_USE_ITEM)) {
            /* This machine's player has let go of the use-item button: stop after this round. */
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
            /* match: the early return keeps the jump into this arm as the original has it. */
            return;
        }
    }
}

/* The same as advance_item_use_motion_b (one round into the gun each time the hands' animation comes round, while the
   player holds the use-item button), for part 0x8D of reloading step 0x38: guns of loading style 0x100, which take
   loose rounds only. The two functions are copies of the same code; the game keeps both.
   In: o, the character; it, the gun's place in the room's items; nextAct, the part that comes next. Out: nothing.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the early return keeps the compiler's jump into
   this arm the same.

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
            /* match: the early return keeps the jump into this arm as the original has it. */
            return;
        }
    }
}

/* Finishes a character's head turn for this frame, once a frame while a cutscene (message scene) plays
   (Players_FinishFaces). The player sees the character's head turn to look at what the scene points it at. When the
   scene asks for a new look (bit 4 of the character's flags), it clears the bit; a look at kind 2 (not worked out yet)
   sends the head back to straight ahead (look mode 0); with no look time set, it starts look mode 4 (look at the
   scene's target) with no end (look time -1). A look that has time left is started again in mode 4 once, then marked as
   running (-1); a running look goes on in mode 4. With no look at all, it copies the head's two turns from the model's
   head bone, which keeps them in radians (two pi is a full turn), into the character's own, where 0x10000 is a full
   turn.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 2's is in player_26_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Char_UpdateHeadAim(DrawObjFull *o) {
    FlagView *v = (FlagView *)o;
    s32 flags = v->flags;
    u8 *m;

    /* The scene asked for a new look. */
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
    /* A look is set: keep the head on it (mode 4). */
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
    /* No look: copy the head bone's turns, changed from radians to 0x10000 a full turn. */
    m = (u8 *)o->model;
    o->headAngle[0] = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x110) / kTwoPi;
    o->headAngle[1] = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x114) / kTwoPi;
}

/* Works out where a character stands and how it is turned for this frame, and stores it in its matrix (a 4 by 4 table
   of numbers the game draws the model with). It starts from the character's three turn angles; when the character is
   tilted (posture set, as on a slope or lying down), it adds the tilt kept with it. Then it moves the character by the
   two moves asked for this frame: one along the way it faces (as a walk or a push from an animation) and one in room
   directions (as being pushed by another character), clears both, and writes the new place into the matrix.
   Runs every frame at the end of align_actor_up_and_build_matrix (File 1, action 1, step 0xF); the player sees the
   character in its new place.
   In: t, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void build_actor_matrix_from_deltas(Thing *t) {
    f32 w[3];
    f32 q[16];
    f32 *m = t->mtx;
    DeltaView *d = (DeltaView *)t;

    flmatInit(m);
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
    /* A tilted character: add the tilt (stored as a quaternion, four numbers for a turn). */
    if (t->posture != 0) {
        flQuatCnv((f32 *)((u8 *)t + 0xD18), q);
        flmatMul33_2(m, q);
    }
    /* Turn the facing-way move into room directions, and add both moves to the place. */
    flvecApplyMat33(w, d->local, m);
    t->pos[0] = t->pos[0] + (w[0] + d->world[0]);
    t->pos[1] = t->pos[1] + (w[1] + d->world[1]);
    t->pos[2] = t->pos[2] + (w[2] + d->world[2]);
    /* Both moves are used up. */
    d->local[2] = 0.0f;
    d->local[1] = 0.0f;
    d->local[0] = 0.0f;
    d->world[2] = 0.0f;
    d->world[1] = 0.0f;
    d->world[0] = 0.0f;
    /* Put the new place into the matrix. */
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

/* Online: tells the other players' machines that this player pressed START to skip the message (cutscene) on screen,
   then marks this player's skip here (Msg_MarkPlayerAcknowledged). Runs from Msg_CheckSkipRequest when the player
   presses START during a message; the message ends once every player has skipped. It sends network message 0x10 with
   the five numbers that name the message, only when the session's sub-mode (gOptions.unk3B) is 1 or 2 (which play modes
   those are is not worked out yet) and this player has not already asked.
   In: ack, the five numbers of the message on screen. Out: nothing.
   Name: worked out from what it does (a name chosen early; it is about skipping a message, not an item).

   How the games differ: File 2's is in player_39_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Item_SendAck(u16 *ack) {
    u8 m[16];

    /* Send only online and only once per message. */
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

/* Room script op 0x82's job (Scr_NpcAction in scripts.c): swaps an NPC for an enemy that stands in its place. The
   player sees the NPC vanish and an enemy carry on from the NPC's pose. It finds the shown NPC whose number (set) is
   who; the script passes the NPC's model number. When that NPC is in the room the player is in, it finds a shown enemy
   in the same room, copies the NPC's pose to the enemy (Enemy_CopyPoseAndAdvanceStep), takes the NPC out of the room's
   NPC list (func_006511E0, player_f1.c), hides it and puts it in action 7.
   In: who, the NPC's model number. Out: 0 when it swapped them; 1 when the NPC or the enemy was not found, or the NPC
   is not in this room.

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
    /* Find a shown enemy in the same room. */
    for (b = gEnemyList; b != NULL; b = b->next) {
        if ((b->active & b->visible) && b->room == id) {
            break;
        }
    }
    if (b == NULL) {
        return 1;
    }
    /* The enemy takes over the NPC's pose; the NPC leaves the list and is hidden. */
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

/* The scripted job of NPC model 0x64 (100), once a frame while it is well (Npc64_UpdateNormal, its state 2). The player
   sees this NPC wait for someone to come near, walk from spot to spot and make a move at the person it found. Its phase
   (the number at 0x1150, moved on by each phase's job when it is done) picks the job:
     0, 3, 6, 9, 12   wait until a character comes within 300 game units (select_motion_nine)
     1, 4, 7, 10, 13  walk to spot 0 to 4 of five fixed spots (steer_motion_seven)
     2, 5, 8, 11      make one of four moves, picked at random, at the character it found
        (start_random_motion_c_variant)
     14               wait for a character within 300 game units (Npc_WaitForCharacterWithin300)
     20               walk to one more fixed spot (steer_motion_two)
     21               a job not turned into C yet (its working name says it moves near a fixed spot)
   In phases 20 and 21 it also sets status bit 0x400000 (what that bit does is not worked out yet). An NPC of another
   model (Npc64_UpdateNormal also runs model 0x6A) cannot be hit and only waits for a signal (Npc_StepMotionEightIdle).
   In: t, the NPC. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void dispatch_class64_script_phases(Thing *t) {
    u32 phase;

    /* Model 0x64 (the NPC's model number, kept at 0xBB4): do its phases. */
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
        /* Any other model: it cannot be hit and only waits. */
        FIELD(t, s32, 0xBA0) |= 0x400000;
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        Npc_StepMotionEightIdle(t);
    }
}

/* Reaction 0x22 in File 1's reaction table (game_extra_tables_f1.c): starts the character on action 1, step 0xE1 from
   its first part, remembers where it stands as the step begins and sends the other players' machines the door it is
   going through (update kind 3). Runs when the game hands a character reaction 0x22; the player sees step 0xE1 play
   (what it shows is not worked out yet).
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
