/* FILE 1 ONLY | include > get_revived_f1_decls.h */
#ifndef GET_REVIVED_F1_DECLS_H
#define GET_REVIVED_F1_DECLS_H

#include "common.h"
#include "thing.h"

extern u16 D_0038968C[];
extern u8 D_006DC328[];
DrawObjFull *Char_GetLinked(DrawObjFull *o);
s32 is_locally_controlled_actor(DrawObjFull *o);
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 start, f32 blend);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
void or_primary_motion_track_flags_82(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
extern u8 D_0071DE40[];
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
s32 Char_ChangeHealthIfOurs(DrawObjFull *o, u16 dmg, s32 a);
#endif
