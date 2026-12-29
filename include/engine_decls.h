/* BOTH GAMES | include > engine_decls.h */
#ifndef ENGINE_DECLS_H
#define ENGINE_DECLS_H

#include "common.h"
#include "motion.h"

extern s8 D_00239F90[8];
extern u8 *D_0023BCD0;
extern s32 D_0024AC1C;
extern s32 D_0024ADC0;
extern s32 D_0024B044;
extern u16 gOptionsFontTbp[];
extern u32 D_0030662C[];
extern MotionSet gSharedMotionSet;
extern MotionSet gPlayerMotionSet;
extern u8 D_48C001[];
extern s32 flClayNum;
extern f32 flFogEnd;
extern f32 flFogStart;
extern f32 flPS2ATTENUATION1[3];
extern f32 flPS2Ambient[4];
extern Mat44 flPS2CLIPPROJ;
extern f32 flPS2FadeColor[4];
extern s32 gAssetKeyBase;
extern s32 ps2_v_counter;

#endif
