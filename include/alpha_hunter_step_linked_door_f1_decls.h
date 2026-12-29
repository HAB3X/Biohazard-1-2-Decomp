/* FILE 1 ONLY | include > alpha_hunter_step_linked_door_f1_decls.h */
#ifndef ALPHA_HUNTER_STEP_LINKED_DOOR_F1_DECLS_H
#define ALPHA_HUNTER_STEP_LINKED_DOOR_F1_DECLS_H

#include "common.h"
#include "thing.h"

void Actor_SetTrackRestartMarks(DrawObjFull *o);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
#endif
