/* FILE 2 ONLY | game > not sorted yet > char_motion_and_held_item_f2.c */
/* File 2's character helpers: the steps that choose no action, the end of a slot 7 job, a kill that drops the
   items, four tracks blended, the floor's slope ahead, the forward step's limit, the item shown in the hand, a harmless
   hit, and whether a character is still in play for an enemy. */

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

/* Step 0xD9 of action 1 never chooses a new action: it always returns 0.
   File 2 only. */
s32 Char_ChooseNoActionInStepD9(void) {
    return 0;
}

/* Step 0xDA of action 1 never chooses a new action: it always returns 0.
   File 2 only. */
s32 Char_ChooseNoActionInStepDA(void) {
    return 0;
}

/* Ends the character's kind-1 job in slot 7. Offline each character has its own jobs; online ours are the first.
   File 2 only. */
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

/* Kills a character: puts it down (action 4), makes it drop what it holds and tells the other players.
   File 2 only. */
void Char_KillAndDropItems(DrawObjFull *o) {
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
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

/* Runs the step of a character that is hit (Char_StepStruckF2); the number is not used.
   File 2 only. */
void Char_ForwardSetModel(void *o, u8 model) {
    Char_StepStruckF2(o);
}

/* Runs one helper in two steps of a character: action 1 step 0xBA and action 4 step 9.
   File 2 only. */
void func_005A39E0(Thing *t) {
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0xBA:
            func_005A36D0(t);
            break;
        }
        break;
    case 4:
        switch (t->act[1]) {
        case 9:
            func_005A36D0(t);
            break;
        }
        break;
    }
}

/* Makes a hit harmless when the character holds the charm, or when the difficulty is the lowest and a game option
   is off. Six reactions are turned into the plain one.
   File 2 only. */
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

/* Moves the four motion tracks of an actor on by one step, blends them by the weight given and, for a character,
   notes whether its motion has passed its marked frame.
   File 2 only. */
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

/* Tells which way the floor ahead slopes against the character's heading: 0xFF when there is no suitable floor
   ahead, otherwise 2, 0 or 1 by the turn between them.
   File 2 only. */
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

/* Limits the character's forward step to 10 units. For character 0 in motion 0x67 the root bone moves the
   character, so the bone's travel since the last frame is added first.
   File 2 only. */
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
        if (v->pos < 3.0f - (gOptions.halfRate != 0 ? 1 : 2)) {
            v->start = z;
        }
        if (v->flags & 2) {
            break;
        }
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

/* Shows the item a character holds in its hand. It waits a few frames (3 or 6, or 13 or 26 for the second kind of
   item), makes the item object and then keeps it on the character's hand joint every frame.
   File 2 only. */
void Char_ShowHeldItem(OwnerItemFx *fx) {
    DrawObjFull *owner = fx->owner;
    s16 id;
    u32 flags;
    s16 extra;

    switch (fx->step) {
    case 0:
        fx->step++;
        id = Item_LookUpCombination(&gRoomItems[owner->handItem], 0xC, &extra);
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
    case 1:
        if (--fx->delay < 0) {
            fx->step++;
            fx->obj = ItemActor_New(fx->item, 0);
    case 2:
            Item_FollowBoneBasis(owner, fx, 0xF);
        }
    }
}

/* Runs the step check of the character's action 1 step, unless a status bit that blocks it is set.
   File 2 only. */
void Char_RunActionOneChecks(ActorD *a) {
    if (!(a->unkBBC.word & 4)) {
        func_00631CE0();
        gActionOneStepChecks[a->act[1]](a);
    }
}

/* Tells whether a character is still in play for the enemy that asks: not in status 8 or 0x400, not out of the game
   and not in one special state. The name is a guess: the caller is not named yet.
   File 2 only. */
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
