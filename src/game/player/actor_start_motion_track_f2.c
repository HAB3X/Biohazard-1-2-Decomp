// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > actor_start_motion_track_f2.c */
/* Starting a motion on one layer of a character, in File 2. File 1's copy is actor_start_track_of_bank_f1.c. */

#include "common.h"
#include "actor_start_motion_track_f2.h"

/* Starts motion number motion of a set on one layer of o's model: clears the layer, gives it the motion's length, the
   frame it loops back to (not below 0) and whether it loops, and poses the model at frame start. A model has two
   skeletons, each with its own bank of twelve layers; bank picks the first (0) or the second (1), which is for the
   motion being blended in. Nothing happens when that skeleton or the motion is missing.
   How the motion's own number is found: sets of kind 0 and 2 have 200 numbers for every hundred motions, count to a
   motion, from layer first on; sets of kind 1 have a list of places (at), one for each motion. Layer 2 of a kind 1 set
   without a motion is taken off the skeleton instead.
   @bug: the loop mark (restart) is rounded down to an even number like the length, which always clears it.
   Runs when Char_BlendTwoMotions, Char_StartMotionOnTrack, Char_StartAimPose and one more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Actor_StartTrackOfBank(f32 start, DrawObjFull *o, void *motions, s32 motion, s32 layer, s32 bank) {
    MotionIdSet *set = motions;
    void ***skeletons = (void ***)o->model;
    s32 first = !bank;
    void *root;
    MotionTrack *t;
    u32 id;
    void **firstSkeleton;

    if (first) {
        root = *skeletons[0];
    } else {
        root = *skeletons[1];
    }
    if (first) {
        t = &o->motionTracks[(u16)layer];
    } else {
        t = &o->motionTracks2[(u16)layer];
    }
    firstSkeleton = skeletons[0];
    switch (set->kind) {
    case 0:
    case 2:
        id = set->id[(u16)layer - set->first + ((u32)motion / 100 * 200 + (u32)motion % 100 * set->count)];
        break;
    case 1:
        id = set->id[(((MotionIdSetTail *)&set->id[motion & 0x7FFF])->at & 0x7FFF) + (u16)layer];
        if (id == 0 && (u16)layer == 2) {
            find_and_clear_animation_track_links(*firstSkeleton, layer);
            memset(t, 0, sizeof(MotionTrack));
            return;
        }
        break;
    }
    if (root != NULL && id != 0) {
        memset(t, 0, sizeof(MotionTrack));
        id &= 0xFFFF;
        t->motion = motion;
        t->frame = start;
        t->endFrame = flGetMotionSetTime(id);
        t->restart = flGetMotionSetLoopInfo(id, &t->loopFrame);
        if (t->loopFrame < 0.0f) {
            t->loopFrame = 0.0f;
        }
        if ((s32)t->endFrame % 2 != 0) {
            t->endFrame -= 1.0f;
        }
        if (t->restart % 2 != 0) {
            t->restart -= 1.0f;
        }
        flSetMotionEx(root, id, layer);
        Anim_PoseLayer(start, root, layer);
    }
}
