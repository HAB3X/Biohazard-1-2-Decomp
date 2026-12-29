/* FILE 1 ONLY | include > licker_start_reach_f1_decls.h */
#ifndef LICKER_START_REACH_F1_DECLS_H
#define LICKER_START_REACH_F1_DECLS_H

#include "common.h"
#include "thing.h"

void Licker_SetMotion(Thing *t, s32 motion, f32 start);
void Char_StartMotionOnTrack(f32 start, DrawObjFull *o, s32 motion, s32 track, s32 d);
#endif
