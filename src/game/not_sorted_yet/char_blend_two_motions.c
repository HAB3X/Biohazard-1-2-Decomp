/* BOTH GAMES | game > not sorted yet > char_blend_two_motions.c */
/* Two motions blended on a character, and the blood an enemy drips (each game its own copy).
   Games: Both games.
   Versions: Japanese. */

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
#include "motion_ref.h"
#include "crow_actions.h"
#include "game_not_sorted_yet_types.h"
#include "batch_gameplay_step.h"
#include "game_player_decls.h"
#include "char_blend_two_motions_decls.h"



void Char_UnpackMotionRef(DrawObjFull *o, MotInfoCopy *info, MotRefCopy *m);
void *Char_GetMotionSet(DrawObjFull *o, s8 set);

#ifdef VERSION_F2
void func_005A5000(DrawObjFull *o, void *ref, s32 a, f32 b, f32 c);
#endif

/* Starts motion ref1 on a character's main tracks, starts motion ref2 (its set and two frames) on the other tracks,
   and blends the two by weight w. Char_HeldAtBone calls it every frame while a character is held, and so do
   Char_StepPairedGrab18 (File 1) and the code at 0x0061BC80 (File 2).
   Name: worked out from what it does.
   How the games differ: File 2 starts ref1 with its own routine (func_005A5000), passing 0xFF as well.
   Games: Both games.
   Versions: Japanese. */
void Char_BlendTwoMotions(DrawObjFull *o, void *ref1, void *ref2, f32 w) {
    MotInfoCopy info;
    void *set;
    f32 inv;

#ifdef VERSION_F2
    func_005A5000(o, ref1, 0xFF, 0.0f, 0.0f);   /* File 2's version takes one more argument */
#else
    Char_ApplyMotionRef(o, ref1, 0.0f, 0.0f);
#endif
    o->unk4E4[0] = 0;
    o->unk4E4[1] = 0;
    o->unk4E4[2] = 0;
    Char_UnpackMotionRef(o, &info, ref2);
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

#ifdef VERSION_F1
/* File 1's copy: counts down a timer (a signed byte, one a frame) on an enemy and, when it passes 0, starts a drip
   of blood (effect 0x69) on one of its bones: bone 0x11 for kind 0, 0x12 for kind 2, 0x18 for kind 0x16, with a life
   of 16, 18 or 14; then a new wait of 5 to 89 frames (about a sixth of a second to 3 seconds at 30 a second). The
   alpha hunter's steps call it every frame (AlphaHunter_Idle, AlphaHunter_ChaseTarget and others).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2's copy is below.
   Games: File 1 only.
   Versions: Japanese. */
void Enemy_DripBlood(Thing *o, u8 *counter) {
    s8 *cnt = (s8 *)counter;
    s32 bone;
    u16 idx;
    s32 dur;
    Obj250L *e;

    if (*cnt < 0) {
        switch (o->kind) {
        case 0:
            bone = 0x11;
            idx = random_number(1) & 3;
            dur = 0x10;
            break;
        case 2:
            bone = 0x12;
            idx = (random_number(1) & 3) + 4;
            dur = bone;
            break;
        case 0x16:
            bone = 0x18;
            idx = (random_number(1) & 3) + 8;
            dur = 0xE;
            break;
        default:
            return;
        }
        e = Effect_Spawn(
            NULL, &D_006D7C60[idx].x, 0xFFFE, 0x69, 0, 0x1A593, Effect_RunStepByType);
        if (e != NULL) {
            u32 bones = (u32)((Slot1468 *)o->model)->blockTable;
            e->visible = 0; /* not drawn */
            e->unk4 = idx;
            e->timer3 = dur;
            e->target = *(void **)(bones + bone * 4);
            *(Thing **)e->unk28 = o;
            e->unk5 = bone;
            e->unk92 = D_006D7CF0[e->unk4];
        }
        *cnt = (random_number(1) % 85) + 5;
    } else {
        (*cnt)--;
    }
}
#else
/* File 2's copy of Enemy_DripBlood (File 1's is above): the same drip, but each kind's bone, effects, life and wait
   come from the table D_00719C80, and kind 0x21 drips too. The alpha hunter's steps call it every frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_DripBlood(Thing *o, u8 *counter) {
    s8 *cnt = (s8 *)counter;
    s32 kind;
    u32 bone;
    u16 idx;
    Obj250L *e;

    if (*cnt < 0) {
        switch (o->kind) {
        case 0:
            kind = 0;
            break;
        case 2:
            kind = 1;
            break;
        case 0x16:
            kind = 2;
            break;
        case 0x21:
            kind = 3;
            break;
        default:
            return;
        }
        bone = D_00719C80[kind].bone;
        idx = D_00719C80[kind].first + (random_number(1) & 3);
        e = Effect_Spawn(NULL, &D_00719BA0[idx].x, 0xFFFE, 0x69, 0, 0x1A593, Effect_RunStepByType);
        if (e != NULL) {
            u32 bones = (u32)((Slot1468 *)o->model)->blockTable;
            e->visible = 0; /* not drawn */
            e->unk4 = idx;
            e->timer3 = D_00719C80[kind].dur;
            e->target = *(void **)(bones + bone * 4);
            *(Thing **)e->unk28 = o;
            e->unk5 = bone;
            e->unk92 = D_00719C60[e->unk4];
            e->owner = (DrawObjFull *)o;
        }
        *cnt = (random_number(1) % 85) + D_00719C80[kind].wait;
    } else {
        (*cnt)--;
    }
}
#endif
