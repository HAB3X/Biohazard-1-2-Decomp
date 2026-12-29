/* FILE 1 ONLY | include > char_walk_through_door_f1_decls.h */
#ifndef CHAR_WALK_THROUGH_DOOR_F1_DECLS_H
#define CHAR_WALK_THROUGH_DOOR_F1_DECLS_H

#include "common.h"
#include "thing.h"

extern f32 gDoorTimings[];
s32 Char_TakeMotionChange();
void Char_SaveStart();
s32 Char_StepToDoorSpot();
void or_primary_motion_track_flags_82();
void Char_StartMotion(DrawObjFull *, s16, f32, f32);
void Actor_SetTrackRestartMarks();
s8 Actor_AdvanceMotionTracks(DrawObjFull *, f32);
void Char_SetStopStatus();
void Char_StepWalk();
void Char_StartColorFade();
void actor_action_one_states_09_0a_0b();
void Npc_TakePartnerThroughDoor();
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
