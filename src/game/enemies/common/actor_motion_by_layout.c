// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > enemies > common > actor_motion_by_layout.c */
/* The start and advance of an actor's motion. When a character or NPC plays a motion that moves 22 parts or the whole
   model, the parts lose their track numbers while the motion is read, and get them back after it. */

#include "actor_motion_by_layout.h"

/* match: the three helpers here are static, for then the compiler knows which registers they leave alone. */
/* Whether motion n of a character or NPC moves 22 parts (0x16) or all the parts of its model (73 for form 1, else 36).
   It answers yes, too, for any actor when there is no such motion.
   match: the goto; with a plain return 0 in its place 2 of the 74 instructions differ, and with an if for the switch
   the function is one instruction shorter.
   Runs when Motion_StartWithLayout and advance_motion_with_temp_track_ids call it.
   Name: from a fan's label list. */
static s32 Motion_IsLayoutCompatible(Thing *t, s16 n) {
    MotionSlots *set = (MotionSlots *)t->motions[0];
    s16 *m;
    s32 h = set->slot[(n / 100) * 200 + (n % 100) * set->stride - set->first];

    if (h == 0) {
        return 1;
    }
    m = (s16 *)mflRetrieve((u16)h);
    switch (t->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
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

/* Takes the track number from the first parts of t's model, as many as motion n has.
   Both games. */
static void Model_ClearBonePartsForMotion(Thing *t, s16 n) {
    MotionSlots *set = (MotionSlots *)t->motions[0];
    MotionHead *r = (MotionHead *)mflRetrieve(set->slot[(n / 100) * 200 + (n % 100) * set->stride - set->first]);
    u32 i;
    TrackedPart **parts = ((ModelParts *)t->model)->parts;

    for (i = 0; i < r->count; i++) {
        parts[i]->track = 0;
    }
}

/* Gives each part of t's model its track number again.
   Both games. */
static void Model_RestoreBoneParts(Thing *t) {
    u32 i;
    u32 n = 0x24;
    TrackedPart **parts;
    TrackedPart *p;

    if (t->form == 1) {
        n = 0x49;
    }
    parts = ((ModelParts *)t->model)->parts;
    for (i = 0; i < n; i++) {
        p = parts[i];
        if (p != NULL) {
            p->track = gBonePartNumbers[t->form][i];
        }
    }
}

/* Advances the actor's motion by tick frames on every track. Returns whether the main one ended.
   Runs when Char_StepScriptedMotion calls it.
   Name: from a fan's label list. */
s8 advance_motion_with_temp_track_ids(f32 tick, DrawObjFull *o) {
    MotionSlots *set = (MotionSlots *)((Thing *)o)->motions[0];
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
        for (i = set->first + 1; i < set->first + set->stride; i++) {
            advance_track_and_extract_motion((DrawObjFull *)o, i, tick);
        }
        ended = advance_track_and_extract_motion((DrawObjFull *)o, set->first, tick);
    }
    return ended;
}

/* The id of a motion in a set; bit 0x8000 asks for the first track of a set of whole motions. A set keeps 200 slots for
   each hundred motion numbers; inside a hundred, each motion has one slot for each of its tracks (stride).
   Both games. */
static inline u16 find_motion(MotionSlots *set, s16 motion) {
    if (motion & 0x8000) {
        s32 n = motion & 0x7FFF;

        return set->slot[(n / 100) * 200 + n % 100];
    }
    return set->slot[(motion / 100) * 200 + (motion % 100) * set->stride - set->first];
}

/* Starts a motion on every track of the actor, blended in over blend frames, and notes where each one loops.
   Runs when Char_StepScriptedMotion calls it. */
void Motion_StartWithLayout(f32 blend, DrawObjFull *o, s16 motion) {
    MotionSlots *set = (MotionSlots *)((Thing *)o)->motions[0];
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
            Actor_StartWholeModelMotion(o, (u16 *)set->slot, motion, 0.0f, blend);
        }
    } else {
        for (i = 0; i < set->stride; i++) {
            Actor_StartMotionTrack(o, (MotionSet *)set, motion, set->first + i, 0.0f, blend);
            if (motion & 0x8000) {
                id = set->slot[((motion & 0x7FFF) / 100) * 200 + (motion & 0x7FFF) % 100];
            } else {
                id = set->slot[(motion / 100) * 200 + (motion % 100) * set->stride + i];
            }
            o->motionTracks[set->first + i].restart =
                flGetMotionSetLoopInfo((u16)id, &o->motionTracks[set->first + i].unk8);
            if (o->motionTracks[set->first + i].unk8 < 0.0f) {
                o->motionTracks[set->first + i].unk8 = 0.0f;
            }
        }
    }
}
