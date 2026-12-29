/* FILE 1 ONLY | include > char_wait_by_goal_f1_decls.h */
#ifndef CHAR_WAIT_BY_GOAL_F1_DECLS_H
#define CHAR_WAIT_BY_GOAL_F1_DECLS_H

#include "common.h"
#include "thing.h"

extern u8 D_006D5978[];
extern u8 D_006D5990[];
s32 Char_TakeMotionChange(DrawObjFull *o);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void Char_SaveStart(DrawObjFull *o);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
extern f32 kGpTwoPi;
void or_primary_motion_track_flags_82(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
/* Lets the character stand again, its motion blended in over so many frames. */
#define STAND_AGAIN(o, blend) \
    do { \
        (o)->motionKind = 0; \
        (o)->actionFlags &= ~1; \
        (o)->act[0] = 1; \
        (o)->act[1] = 0; \
        (o)->act[2] = 1; \
        (o)->act[3] = 0; \
        Char_SaveStart(o); \
        Char_StartMotion(o, 0x2050, 0.0f, blend); \
        Actor_SetTrackRestartMarks(o); \
    } while (0)
#endif
