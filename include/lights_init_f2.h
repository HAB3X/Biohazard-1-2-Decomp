/* FILE 2 ONLY | include > lights_init_f2.h */
#ifndef LIGHTS_INIT_F2_H
#define LIGHTS_INIT_F2_H

#include "common.h"
#include "scene.h"
#include "vu0.h"

extern s8 D_0023BF64;
extern u8 D_007131A0[0xE00];
extern u8 D_007123A0[0xE00];
extern u8 D_003062B0[12];
extern u8 D_003062A4[12];
extern u8 gRoomLights[0x80];
extern s8 gLightSlotsUsed;
extern s32 D_0024B1B4;

void flSetRenderState(s32, u32);
void *memset(void *, s32, u32);

void Lights_Init(void);

#endif
