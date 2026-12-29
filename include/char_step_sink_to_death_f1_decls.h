/* FILE 1 ONLY | include > char_step_sink_to_death_f1_decls.h */
#ifndef CHAR_STEP_SINK_TO_DEATH_F1_DECLS_H
#define CHAR_STEP_SINK_TO_DEATH_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "struck_f2.h"

typedef struct {
    u8 pad0[0x70];
    f32 offset[3];          /* 0x70 */
} SinkRoot;
extern u8 D_006D59B8[];
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void or_primary_motion_track_flags_82(DrawObjFull *o);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void InteractionJob_FinishForPlayer(DrawObjFull *o);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
#endif
