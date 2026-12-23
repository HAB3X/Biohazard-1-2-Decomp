/* FILE 1 ONLY | include > gamma_hunter_f1.h */
#ifndef GAMMA_HUNTER_F1_H
#define GAMMA_HUNTER_F1_H

/* Helpers the File 1 gamma hunter steps call (File 2's files declare them with other parameter types). */

#include "common.h"
#include "thing.h"

s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void GammaHunter_PlayMotion(Thing *t, s32 motion, f32 start);
void GammaHunter_ChooseAction(Thing *t);
void Actor_SetTrackRestartMarks(Thing *t);

#endif
