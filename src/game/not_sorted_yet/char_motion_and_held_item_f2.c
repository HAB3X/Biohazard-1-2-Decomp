/* FILE 2 ONLY | game > not sorted yet > char_motion_and_held_item_f2.c */
/* File 2's character helpers: two step checks that never start an action, the end of the pose job in slot 7, an
   instant kill that drops the items, the four-track motion blend, the slope ahead, the forward step's limit, the
   item shown in the hand, the hit softened on Easy or by the charm, and whether an enemy may still pick a character.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "model.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "job.h"
#include "actor_f2.h"
#include "motion.h"
#include "motionm.h"
#include "talkcond.h"
#include "zone.h"
#include "vu0.h"
#include "task.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamecond.h"
#include "collection_f2.h"
#include "effect_pool.h"
#include "enemy_update.h"
#include "partner_ai_file2.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "game_items_inventory_decls.h"
#include "shared_decls.h"
#include "game_not_sorted_yet_types.h"
#include "actor_motion_step.h"
#include "room_model_turn.h"
#include "engine_not_sorted_yet_f2_decls.h"
#include "game_talk_speech_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "game_enemies_scissortail_decls.h"
#include "game_player_decls.h"
#include "game_partner_ai_decls.h"
#include "game_items_item_actions_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "enemy_frames_and_small_tasks_f2_decls.h"
#include "enums/difficulty.h"
#include "enums/character.h"
#include "enums/item_id.h"
#include "enums/actor_type.h"

void Char_SendUpdate(DrawObjFull *o, u8 kind);
/* The hit a character has to answer. */
typedef struct {
    u8 pad0[0x13D];
    u8 reaction;        /* 0x13D: the action 3 step it answers with */
    u8 pad13E[2];
    u8 unk140;          /* 0x140 */
    u8 pad141[2];
    u8 flags;           /* 0x143 */
} HitView;
extern u16 D_0023A8E8[2];
typedef struct {
    u8 unk0[4];
    s8 unk4;
    u8 unk5[3];
    u8 step;            /* 0x08 */
    u8 unk9[5];
    s16 delay;          /* 0x0E: frames before the item object is made */
    u16 item;           /* 0x10 */
    u8 unk12[0x28 - 0x12];
    DrawObjFull *owner; /* 0x28 */
    s32 obj;            /* 0x2C */
} OwnerItemFx;
s32 ItemActor_New(u16 id, s32 a);
typedef struct {
    u8 unk0[0x1E4];
    f32 pos;            /* 0x1E4: layer 0's frame */
    f32 unk1E8;
    f32 end;            /* 0x1EC: its last frame */
    u8 unk1F0;
    s8 flags;           /* 0x1F1 */
    u16 motion;         /* 0x1F2 */
    u8 unk1F4[0x4EC - 0x1F4];
    f32 move;           /* 0x4EC */
    u8 unk4F0[0xCEC - 0x4F0];
    f32 start;          /* 0xCEC */
} StepView;
extern void (*gActionOneStepChecks[])(ActorD *);
void func_00631CE0(void);
u8 Char_IsOutOfGame(DrawObjFull *t, s32 a);

/* A step check that never starts a new action: it always answers 0. The game runs it every frame while a character
   is in action 1, step 0xD9 (row 217 of the step-check table gActionOneStepChecks).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Char_ChooseNoActionInStepD9(void) {
    return 0;
}

/* A step check that never starts a new action: it always answers 0. The game runs it every frame while a character
   is in action 1, step 0xDA (row 218 of the step-check table gActionOneStepChecks).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Char_ChooseNoActionInStepDA(void) {
    return 0;
}

/* Finishes the character's pose job: when job slot 7 holds an active job of kind 1 for this character, it sets its
   count to 1 and ends it (Job_FinishPose). Offline every character has its own job list; online the local player's
   list (row 0) is used. Scenario_RunSpecialStep calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_EndSlot7Job(Thing *o) {
    Job *j;

    if (is_session_offline() == 1) {
        j = &gJobs[o->kind][7];
    } else {
        j = &gJobs[0][7];
    }
    if (o->kind == j->player && j->active != 0 && j->slot == 7 && j->kind == 1) {
        j->count = 1;
        Job_FinishPose(j, o);
    }
}

/* Kills a character at once: on its first frame it sets health to 0, drops everything it holds, starts action 4
   (down) with what others see set to 0xA0 (dying), and, online, sends the change to the other players' machines. The
   code at 0x0059CC00 runs it each frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_KillAndDropItems(DrawObjFull *o) {
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    /* first frame: no health, drop the items, lie down, tell the others */
    case 0:
        o->status |= 0x210000;
        o->hp = 0; /* no health left */
        o->status |= 0x40;
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        break;
    }
}

/* Runs the step of a character that is hit (Char_StepStruckF2); the second number is not used. The code at
   0x0059CC00 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_ForwardSetModel(void *o, u8 model) {
    Char_StepStruckF2(o);
}

/* Runs Char_PlaceOnHoldingEnemy for a character that is in action 1 step 0xBA or in action 4 step 9; nothing in any
   other step. Players_PoseSkeletons calls it every frame for each player.
   Games: File 2 only.
   Versions: Japanese. */
void func_005A39E0(Thing *t) {
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0xBA:
            Char_PlaceOnHoldingEnemy(t);
            break;
        }
        break;
    case 4:
        switch (t->act[1]) {
        case 9:
            Char_PlaceOnHoldingEnemy(t);
            break;
        }
        break;
    }
}

/* Softens a hit the character is about to answer: when it carries the charm, or when the difficulty is Easy and game
   option bit 8 (gGame.unkC6) is off, six heavy reactions (0x45, 0x48, 0x4B, 0x4C, 0x51, 0x54) become the plain one
   (0). Char_TakePendingHit calls it before the hit reaction starts.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_CancelHitReactionOnEasy(HitView *o) {
    if (Char_FindItemSlot((DrawObjFull *)o, ITEM_CHARM) != 0 ||
        (!(gGame.unkC6 & 8) && gGame.difficulty == DIFFICULTY_EASY)) {
        switch (o->reaction) {
        case 0x45:
        case 0x48:
        case 0x4B:
        case 0x4C:
        case 0x51:
        case 0x54:
            o->reaction = 0;
            o->unk140 = 2;
            o->flags &= 0xF7;
            break;
        }
    }
}

/* Moves a character's four motion tracks on by one frame at the given speed, blends them by weight w (w for the new
   motion, 1 - w for the old) and, for a player, notes whether the motion has passed its marked frame (bit 0x80) and,
   for our own player, whether a move button is held (bit 0x40). Answers what the last track step answers (2 at the
   motion's end). Char_HeldAtBone and the code at 0x0061BC80 call it every frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
s32 advance_four_tracks_then_blend(DrawObjFull *o,
        f32 speed, f32 w) {
    s32 r;
    Actor_RunMotionEvents(o, speed);
    Actor_AdvanceTrackAndEvaluate(o, 1, speed, 1);
    Actor_AdvanceTrackAndEvaluate(o, 0, speed, 1);
    Actor_AdvanceTrackAndEvaluate(o, 1, speed, 0);
    r = (u8)Actor_AdvanceTrackAndEvaluate(o, 0, speed, 0);
    o->unk1F8 = w;
    o->unk218 = w;
    Actor_BlendTracks(o, 1, w, 1.0f - w);
    Actor_BlendTracks(o, 0, o->unk1F8, 1.0f - o->unk1F8);
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (o->motionMark != 0) {
            o->motionPassed = o->unk1E4 >= o->motionMark ? 0x80 : 0;
            if (o->kind == gGamePlayerNo[0]) {
                o->motionPassed |= (o->ctrl.cur & 0xF3F) ? 0x40 : 0;
            }
        } else {
            o->motionPassed = 0;
        }
    }
    return r;
}

/* Tells which way the slope ahead of the character runs against its heading: 0xFF when there is no floor of kind 1
   ahead; otherwise 2, 0 or 1 as the turn between the slope and the heading is below the first limit, below the
   second, or above both (D_0023A8E8; 0x10000 is a full turn). Char_StartWalkMotion asks it when a walk starts.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
u8 Char_ClassifyFloorSlope(DrawObjFull *o) {
    f32 n[4];
    f32 p[4];
    f32 m[16];
    f32 v[3];
    u32 i;
    s32 d;
    u8 r = 0xFF;

    if (Char_IsFloorKind1Ahead(o, p) == 1) {
        Coll_PutOnFloor(p, m, 0xFF);
        v[1] = 1.0f;
        v[0] = 0.0f;
        v[2] = 0.0f;
        flvecApplyMat33(n, v, m);
        if (n[0] == 0.0f) {
            n[0] = kTinyX;
        }
        d = (s16)flAbs((s16)(o->rot[1] - (s16)flConvertRtoS(flArcTan2(n[0], n[2])))) & 0xFFFF;
        for (i = 0; i < 2; i++) {
            if (d < D_0023A8E8[i]) {
                break;
            }
        }
        switch (i) {
        case 0:
            r = 2;
            break;
        case 1:
            r = 0;
            break;
        case 2:
            r = 1;
            break;
        }
    }
    return r;
}

/* Limits a walking or running character's forward step (0x4EC, game units a frame) to 10 game units. For Kevin it
   does this only in motion 0x67, where his root bone carries him: it first adds how far that bone moved since the
   last frame (0 to 10) and puts the bone back. Char_StepWalk and Char_StepRun call it every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_TakeStepMove(DrawObjFull *o) {
    StepView *v = (StepView *)o;
    FlBone *root = (FlBone *)o->model->unk828;
    f32 z = root->local[3][2];
    f32 *t = root->local[3];

    if (o->character != CHARACTER_KEVIN) {
        if (!(v->move < 10.0f)) {
            v->move = 10.0f;
        }
        return;
    }
    /* Kevin: in motion 0x67 the root bone carries him */
    switch (v->motion) {
    case 0x65:
        break;
    case 0x67:
        if (v->flags & 0x20) {
            break;
        }
        if (!(v->pos <= v->end)) {
            break;
        }
        /* the motion's first frames: note where the bone starts */
        if (v->pos < 3.0f - (gOptions.halfRate != 0 ? 1 : 2)) {
            v->start = z;
        }
        if (v->flags & 2) {
            break;
        }
        /* add the bone's travel to the step and put the bone back */
        z -= v->start;
        v->start = t[2];
        t[2] = 0.0f;
        v->move += z;
        if (!(v->move < 10.0f)) {
            v->move = 10.0f;
        }
        if (v->move < 0.0f) {
            v->move = 0.0f;
        }
        break;
    }
}

/* A task that shows the item a character is putting in its hand: it finds the item's model (kind 0xC), waits 3
   frames (0.1 seconds at 30 a second; 6 in 60ths of a second) for an item flagged 0x400, or 13 frames (about 0.43
   seconds) for one flagged 0x800, then makes the item's model and keeps it on the hand bone (0xF) every frame. Any
   other item ends the task at once. Task_KeepItemInHand starts it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void Char_ShowHeldItem(OwnerItemFx *fx) {
    DrawObjFull *owner = fx->owner;
    s16 id;
    u32 flags;
    s16 extra;

    switch (fx->step) {
    /* first frame: find the model and how long to wait (falls through to the wait) */
    case 0:
        fx->step++;
        id = Item_FindComboByKind(&gRoomItems[owner->handItem], 0xC, &extra);
        if (id <= 0) {
            fx->step = 0xFF;
            return;
        }
        fx->item = id;
        flags = gItemInfo[Item_TypeOfId(id)].flags;
        if (flags & 0x400) {
            fx->delay = gOptionsHalfRate[0] != 0 ? 3 : 6;
            fx->unk4 = 0;
        } else if (flags & 0x800) {
            fx->delay = gOptionsHalfRate[0] != 0 ? 0xD : 0x1A;
            fx->unk4 = 1;
        } else {
            fx->step = 0xFF;
            return;
        }
    /* wait, then make the model (falls through to keeping it on the hand) */
    case 1:
        if (--fx->delay < 0) {
            fx->step++;
            fx->obj = ItemActor_New(fx->item, 0);
    /* every frame after: keep the item on the hand bone */
    case 2:
            Item_FollowBoneBasis(owner, fx, 0xF);
        }
    }
}

/* Runs the step check of the character's action 1 step (gActionOneStepChecks, by step number) every frame, unless
   status bit 4 (unkBBC) holds it back. It is row 1 of the action check table D_006DEC90.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_RunActionOneChecks(ActorD *a) {
    if (!(a->unkBBC.word & 4)) {
        func_00631CE0();
        gActionOneStepChecks[a->act[1]](a);
    }
}

/* Tells an enemy whether a character can still be picked: 0 when the character has status bit 0x400 or 8, is out of
   the game, or is in motion 0x41; otherwise 1. The code at 0x006B3030 asks it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u8 Char_IsAvailableToEnemy(DrawObjFull *t) {
    if ((u32)t->status & 0x400) {
        return 0;
    }
    if (Char_IsOutOfGame(t, 0)) {
        return 0;
    }
    if ((u32)t->status & 8) {
        return 0;
    }
    return !Char2_IsInMotion41(t);
}
