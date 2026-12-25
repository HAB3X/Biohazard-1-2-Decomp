// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > common > actor_motion_by_layout_f2.c */
/* File 2's start and advance of an actor's motion: when the motion is made for a smaller skeleton, the model's parts
   lose their track numbers while it is read, and get them back after it. */

#include "common.h"
#include "enums/actor_type.h"
#include "actor_f2.h"
#include "row_views_f2.h"
#include "motion.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "vu0.h"
#include "game_enemies_common_decls.h"
#include "actor_steps_f2.h"
#include "player_13_decls.h"
#include "enemy_motion_change_decls.h"
void *mflRetrieve();

/* A set of motions: how many tracks each has, and their ids by hundreds. */
typedef struct {
    u8 base;
    u8 stride;
    u16 pad2;
    u16 slot[1];
} MotionSlots;

s32 advance_track_and_extract_motion(DrawObjFull *o, u16 track, f32 tick);
s8 Actor_AdvanceMainMotion(DrawObjFull *o, f32 tick);
s32 Actor_StartMotionTrack(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
s8 flGetMotionSetLoopInfo(s32 motion, f32 *out);
void bind_primary_whole_model_motion_with_frame_blend_flags_and_initial_root_delta(DrawObjFull *o, u16 *set, s32 motion,
                                                                                   f32 start, f32 blend);

/* match: the three helpers here are static, for then the compiler knows which registers they leave alone. */
/* Whether motion n is made for the smaller skeleton of a character's or an npc's model (or there is none).
   File 2 only. */
static s32 Motion_IsLayoutCompatible(Thing *t, s16 n) {
    MotionSlots *set = *(MotionSlots **)((u8 *)t + 0x514);
    s16 *m;
    s32 h = set->slot[(n / 100) * 200 + (n % 100) * set->stride - set->base];

    if (h == 0) {
        return 1;
    }
    m = (s16 *)mflRetrieve((u16)h);
    switch (t->type) {
    case ACTOR_TYPE_PLAYER:
    case 1:
        break;
    default:
        goto no;
    }
    if (t->form == 1) {
        switch (m[1]) {
        case 0x16:
        case 0x49:
            return 1;
        }
    } else {
        switch (m[1]) {
        case 0x16:
        case 0x24:
            return 1;
        }
    }
no:
    return 0;
}

/* match: the count is read from the motion each time round. */
#pragma push
#pragma opt_loop_invariants off
/* Takes the track number from each part of t's model that motion n lists.
   File 2 only. */
static void Model_ClearBonePartsForMotion(Thing *t, s16 n) {
    u8 *m = t->motions[0];
    s32 k = ((n / 100) * 200 + (n % 100) * m[1] - m[0]) * 2;
    void *r = mflRetrieve(FIELD(k + (s32)m, u16, 4));
    u32 i;
    void **parts = (void **)((u8 *)t->model + 0x820);

    for (i = 0; i < FIELD(r, s16, 0x2); i++) {
        FIELD(parts[i], s16, 0xC6) = 0;
    }
}
#pragma pop

/* Gives each part of t's model its track number again.
   File 2 only. */
static void Model_RestoreBoneParts(Thing *t) {
    u32 i;
    u32 n = 0x24;
    void **parts;
    void *p;

    if (t->form == 1) {
        n = 0x49;
    }
    parts = (void **)((u8 *)t->model + 0x820);
    for (i = 0; i < n; i++) {
        p = parts[i];
        if (p != NULL) {
            FIELD(p, u16, 0xC6) = D_006D7330[t->form][i];
        }
    }
}

/* Advances the actor's motion by tick frames on every track. Returns whether the main one ended.
   File 2 only. */
s8 advance_motion_with_temp_track_ids(f32 tick, ActorF2 *o) {
    MotionSlots *set = *(MotionSlots **)((u8 *)o + 0x514);
    s8 ended;
    u32 i;

    if (set->stride == 1) {
        if (Motion_IsLayoutCompatible((Thing *)o, o->unk1F2) != 0) {
            Model_ClearBonePartsForMotion((Thing *)o, o->unk1F2);
            ended = advance_track_and_extract_motion((DrawObjFull *)o, 0, tick);
            Model_RestoreBoneParts((Thing *)o);
        } else {
            ended = Actor_AdvanceMainMotion((DrawObjFull *)o, tick);
        }
    } else {
        for (i = set->base + 1; i < set->base + set->stride; i++) {
            advance_track_and_extract_motion((DrawObjFull *)o, i, tick);
        }
        ended = advance_track_and_extract_motion((DrawObjFull *)o, set->base, tick);
    }
    return ended;
}

/* The id of a motion in a set; bit 0x8000 asks for the first track of a set of whole motions.
   File 2 only. */
static inline u16 find_motion(MotionSlots *set, s16 motion) {
    if (motion & 0x8000) {
        s32 n = motion & 0x7FFF;

        return set->slot[(n / 100) * 200 + n % 100];
    }
    return set->slot[(motion / 100) * 200 + (motion % 100) * set->stride - set->base];
}

/* Starts a motion on every track of the actor, blended in over blend frames, and notes where each one loops.
   File 2 only. */
void Motion_StartWithLayout(f32 blend, DrawObjFull *o, s16 motion) {
    MotionSlots *set = *(MotionSlots **)((u8 *)o + 0x514);
    u32 flags;
    s32 id;
    u8 i;

    flags = o->flags;
    if (flags & 2) {
        blend = 0.0f;
        o->flags = flags & ~2;
    }
    if (set->stride == 1) {
        if (Motion_IsLayoutCompatible((Thing *)o, motion) != 0) {
            Model_ClearBonePartsForMotion((Thing *)o, motion);
            Actor_StartMotionTrack(o, (MotionSet *)set, motion, 0, 0.0f, blend);
            Model_RestoreBoneParts((Thing *)o);
            o->motionTracks[0].restart = flGetMotionSetLoopInfo(find_motion(set, motion), &o->motionTracks[0].unk8);
            if (o->motionTracks[0].unk8 < 0.0f) {
                o->motionTracks[0].unk8 = 0.0f;
            }
        } else {
            bind_primary_whole_model_motion_with_frame_blend_flags_and_initial_root_delta(o, (u16 *)set->slot, motion,
                                                                                          0.0f, blend);
        }
    } else {
        for (i = 0; i < set->stride; i++) {
            Actor_StartMotionTrack(o, (MotionSet *)set, motion, set->base + i, 0.0f, blend);
            if (motion & 0x8000) {
                id = set->slot[((motion & 0x7FFF) / 100) * 200 + (motion & 0x7FFF) % 100];
            } else {
                id = set->slot[(motion / 100) * 200 + (motion % 100) * set->stride + i];
            }
            o->motionTracks[set->base + i].restart =
                flGetMotionSetLoopInfo((u16)id, &o->motionTracks[set->base + i].unk8);
            if (o->motionTracks[set->base + i].unk8 < 0.0f) {
                o->motionTracks[set->base + i].unk8 = 0.0f;
            }
        }
    }
}
