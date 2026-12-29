/* FILE 2 ONLY | include > regis_licker_tongue_snare_f2_decls.h */
#ifndef REGIS_LICKER_TONGUE_SNARE_F2_DECLS_H
#define REGIS_LICKER_TONGUE_SNARE_F2_DECLS_H

#include "common.h"
#include "thing.h"
typedef struct SndOwner SndOwner;

extern f32 gEnemySpeedsColumn2[][3];
void RegisLicker_StartMotion(Thing *t, s32 motion, f32 start);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
void Attack_StartFromList(SndOwner *owner, s32 id, u8 table);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
#endif
