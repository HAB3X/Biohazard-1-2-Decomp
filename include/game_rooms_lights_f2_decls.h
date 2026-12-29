/* FILE 2 ONLY | include > game_rooms_lights_f2_decls.h */
#ifndef GAME_ROOMS_LIGHTS_F2_DECLS_H
#define GAME_ROOMS_LIGHTS_F2_DECLS_H

#include "common.h"

void Light_StepTwoFrameFlash();
extern s8 gPulseFramesLeft[];
extern u8 gPulseColour[];
extern s32 D_0023BF58;
void Task_FlickerLightThenFade();
void func_005A90B0(void*);

#endif
