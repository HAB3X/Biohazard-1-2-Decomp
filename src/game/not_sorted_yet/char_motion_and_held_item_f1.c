/* FILE 1 ONLY | game > not sorted yet > char_motion_and_held_item_f1.c */
/* File 1's character helpers: a motion started with a second one's first frames, four tracks blended, the floor's
   slope ahead, the item shown in the hand, a sound that follows a place, a door light, effect 130 on a character,
   and the run of a character's type function. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "effect.h"
#include "sprite2d.h"
#include "job.h"
#include "vu0.h"
#include "model.h"
#include "actor_step.h"
#include "crow_actions.h"
#include "effect_parts.h"
#include "gamedecl.h"
#include "actor_motion_step.h"
#include "engine_maths_decls.h"
#include "engine_sound_decls.h"
#include "game_items_inventory_decls.h"
#include "game_not_sorted_yet_types.h"
#include "batch_gameplay_step.h"
#include "prompt_wait_step.h"
#include "alpha_hunter_actions.h"
#include "game_player_decls.h"
#include "char_motion_and_held_item_f1_decls.h"
#include "enums/actor_type.h"

extern u16 D_0023A8E8[2];

MotRefCopy *Char_GetMotionRef(DrawObjFull *o, s16 id);
void Char_UnpackMotionRef(DrawObjFull *o, MotInfoCopy *info, MotRefCopy *m);
void *Char_GetMotionSet(DrawObjFull *o, s8 set);
void Char_StartMotion(DrawObjFull *o, s32 id, f32 a, f32 b);

/* The smoothing block of a positional sound task: gain and pan move from their old value to a new one over four
   updates. */
typedef struct SoundSmoothing {
    s16 gainFrames; /* 0x00: updates left for the gain */
    s16 panFrames; /* 0x02 */
    s32 gain; /* 0x04: the value sent to the sound */
    s32 pan; /* 0x08 */
    s32 gainTarget; /* 0x0C */
    s32 panTarget; /* 0x10 */
    f32 gainStep; /* 0x14 */
    f32 panStep; /* 0x18 */
    s16 id; /* 0x1C: the sound */
} SoundSmoothing;

typedef struct PositionalSoundTask {
    u8 pad00[8];
    u8 step; /* 0x08 */
    u8 pad09[0xC - 0x9];
    s16 id; /* 0x0C */
    u8 pad0E[0x70 - 0xE];
    f32 pos[3]; /* 0x70: where the sound is */
    u8 pad7C[0x80 - 0x7C];
    SoundSmoothing smooth; /* 0x80 */
} PositionalSoundTask;

extern s32 D_00217084[];
s32 compute_placed_sound_volume_pan(f32 *pos, s32 a, s32 *out1, s32 *out2);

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
void Char_ShowHeldItem(OwnerItemFx *fx);

typedef struct {
    f32 color[4];
    f32 unk10[4];
    f32 pos[3];
    f32 range;
    f32 reach;
} AnchorLight;

typedef struct {
    u8 pad0[8];
    u8 state;
    u8 pad9[0x28 - 9];
    s32 record;
    u8 pad2C[0x70 - 0x2C];
    f32 pos[3];
} LightAnchorTask;

typedef struct {
    u8 pad0[0xABB];
    u8 sel;
    u8 padABC[0xAD1 - 0xABC];
    u8 sub;
} AnchorView;

typedef struct {
    u8 pad0[0x44];
    s32 subPose;
    u8 subDir;
    u8 pad49[0x4C - 0x49];
    s32 pose;
    u8 pad50[4];
    u8 dir;
} AnchorDoor;

typedef struct {
    f32 m[16];
} AnchorMat;

typedef struct {
    u8 pad0[0xB20];
    AnchorMat pose[1];
} AnchorPoses;

typedef struct {
    u8 pad[0x10E0];
} AnchorViewSlot;

extern AnchorLight D_006D7A20;
extern AnchorPoses D_470090;
u8 Room_FindModelIndex(u8 sel);
void *Zone_FindDoor(u8 id, u8 sub);
void *Zone_FindDoorSub(u8 id, u8 sub);
s32 allocate_lighting_primary_record(AnchorLight *def, u8 group, u8 kind);
s32 Light_FreeSlot();

extern void (*D_00708290[])(Thing *);
extern void (*D_00708230[])(Thing *);

/* Starts motion id on a character, loads the first frames of motion id2's two motion tracks from its motion set and
   blends the two motions by the weight w.
   File 1 only. */
void start_motion_with_second_motion(DrawObjFull *o, s16 id,
        s16 id2, f32 w) {
    MotInfoCopy info;
    MotRefCopy m;
    void *set;
    f32 inv;

    o->prevCondition = o->condition;
    if (o->status & 8) {
        o->condition = 3;
        o->prevCondition = 3;
    }
    Char_StartMotion(o, id, 0.0f, 0.0f);
    o->unk4E4[0] = 0;
    o->unk4E4[1] = 0;
    o->unk4E4[2] = 0;
    m = *Char_GetMotionRef(o, id2);
    Char_UnpackMotionRef(o, &info, &m);
    o->motion = id2;
    set = Char_GetMotionSet(o, info.set);
    if (set != NULL) {
        initialize_actor_animation_channel_in_selected_node_bank_candidate(0.0f, o, set, info.frame1, 1, 1);
        initialize_actor_animation_channel_in_selected_node_bank_candidate(0.0f, o, set, info.frame0, 0, 1);
        o->unk1F8 = w;
        inv = 1.0f - w;
        o->unk218 = w;
        Actor_BlendTracks(o, 1, w, inv);
        Actor_BlendTracks(o, 0, w, inv);
    }
}

/* Advances the four motion tracks of a character by a speed, blends them by the weight w and sets its motion flags
   (the mark frame passed, and for the local player a control held).
   File 1 only. */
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

/* Tells how the floor ahead of a character slopes against its heading: 0xFF when there is no kind-1 floor ahead,
   else 2, 0 or 1 by the turn between the two.
   File 1 only. */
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

/* Per-frame task: after a short delay (shorter with the half-rate option) it creates the object for the item the
   owner holds and keeps it on bone 15 of the owner's model; it ends at once when the item is of no matching kind.
   File 1 only. */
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

/* Per-frame task of a sound tied to a position: the first call starts the sound at the volume and pan its position
   gives; later calls ease the volume and pan to the new values over four updates.
   File 1 only. */
void Sound_StepPositional(PositionalSoundTask *t) {
    SoundSmoothing *s = &t->smooth;
    s32 gain;
    s32 pan;
    s32 update;
    s16 left;

    switch (t->step) {
    case 0:
        t->step++;
        s->id = t->id;
        compute_placed_sound_volume_pan(t->pos, D_00217084[0], &s->gainTarget, &s->panTarget);
        s->gain = s->gainTarget;
        s->pan = s->panTarget;
        play_bank_sound(2, (u16)s->id, 0, s->gainTarget, s->panTarget, -1, 0);
        change_bank_sound(2, (u16)s->id, 0, s->gainTarget, s->panTarget, 0x2000);
        t->id = 4;
    case 1:
        compute_placed_sound_volume_pan(t->pos, D_00217084[0], &gain, &pan);
        if (s->gainTarget != gain) {
            s->gain = s->gainTarget;
            s->gainTarget = gain;
            s->gainFrames = 4;
            s->gainStep = (f32)(s->gainTarget - s->gain) / 4.0f;
        }
        if (s->panTarget != pan) {
            s->pan = s->panTarget;
            s->panTarget = pan;
            s->panFrames = 4;
            s->panStep = (f32)(s->panTarget - s->pan) / 4.0f;
        }
        update = 0;
        if (s->gainFrames != 0) {
            left = s->gainFrames - 1;
            s->gainFrames = left;
            if (left == 0) {
                s->gain = s->gainTarget;
            } else {
                s->gain = (f32)s->gain + s->gainStep;
            }
            update = 1;
        }
        if (s->panFrames != 0) {
            left = s->panFrames - 1;
            s->panFrames = left;
            if (left == 0) {
                s->pan = s->panTarget;
            } else {
                s->pan = (f32)s->pan + s->panStep;
            }
            update = 1;
        }
        if (update != 0) {
            change_bank_sound(2, (u16)s->id, 0, s->gain, s->pan, 0x2000);
        }
        return;
    }
}

/* Makes a light from a preset and places it at the door the selected view points at: at the door model's position
   moved by the door's offset. The task frees its light when that flag clears.
   File 1 only. */
void Task_PlaceDoorLight(LightAnchorTask *t) {
    AnchorView *v = (AnchorView *)(gPlayers + D_003AEF74[0] * sizeof(AnchorViewSlot));
    AnchorLight l = D_006D7A20;
    s32 id;
    s32 idx;
    AnchorMat *m;
    u8 dir;
    f32 delta[3];
    u8 sub;

    if (D_003AEF74[1] == 0) {
        Light_FreeSlot(t->record);
        Task_Free(t);
        return;
    }
    switch (t->state) {
    case 0:
        id = Room_FindModelIndex(v->sel) & 0xFF;
        if (v->sub == 0xFF) {
            AnchorDoor *d = Zone_FindDoor(id, v->sub);
            idx = d->pose;
            dir = d->dir;
            m = &D_470090.pose[idx];
        } else {
            AnchorDoor *d = Zone_FindDoorSub(id, v->sub);
            idx = d->subPose;
            dir = d->subDir;
            m = &D_470090.pose[idx];
        }
        flmatGetTrans(t->pos, m);
        flvecApplyMat33(delta, D_006D79F0[dir], (f32 *)m);
        Vec3_Add(t->pos, t->pos, delta);
        *(Vec3 *)l.pos = *(Vec3 *)t->pos;
        find_floor_with_local_scratch(t->pos, &sub, 0);
        t->record = allocate_lighting_primary_record(&l, sub, 4);
        t->state++;
        break;
    case 1:
        break;
    }
}

/* Makes effect 130 on a character; with mode 2 it makes two more at half size, each a random height (0 to 31) above
   it.
   File 1 only. */
void Effect_Spawn82Cluster(DrawObjFull *o, s32 mode) {
    Obj250L *fx;
    s32 big = mode >= 2;
    f32 p[3];

    fx = Effect_Spawn(NULL, o->pos, 0, 0x82, big, 0x1A193,
            Effect_UpdateSimple);
    if (fx != NULL) {
        fx->unk23E = 0x100;
        fx->scale = big == 1 ? 0.5f : 1.0f;
    }
    if (mode == 2) {
        p[0] = o->pos[0];
        p[2] = o->pos[2];
        p[1] = o->pos[1] + (f32)(random_number(1) & 0xFFFF & 0x1F);
        fx = Effect_Spawn(NULL, p, 0, 0x82, big, 0x1A193, Effect_UpdateSimple);
        if (fx != NULL) {
            fx->unk23E = 0x100;
            fx->scale = 0.5f;
        }
        p[1] = o->pos[1] + (f32)(random_number(1) & 0xFFFF & 0x1F);
        fx = Effect_Spawn(NULL, p, 0, 0x82, big, 0x1A193, Effect_UpdateSimple);
        if (fx != NULL) {
            fx->unk23E = 0x100;
            fx->scale = 0.5f;
        }
    }
}

/* Runs the function for the character's type: from the offline table when the game is offline and the character has
   a part set, from the normal table otherwise.
   File 1 only. */
void Char_RunHandlerForType(Thing *t) {
    if (is_session_offline() == 1 && t->parts[12] != 0) {
        D_00708290[t->type](t);
        return;
    }
    D_00708230[t->type](t);
}

