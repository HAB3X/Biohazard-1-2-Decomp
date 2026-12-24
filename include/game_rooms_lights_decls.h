/* BOTH GAMES | include > game_rooms_lights_decls.h */
#ifndef GAME_ROOMS_LIGHTS_DECLS_H
#define GAME_ROOMS_LIGHTS_DECLS_H

#include "common.h"

extern u8 D_003062A4[];
extern u8 D_003062B0[];
extern u8 D_007123A0[];
void * allocate_lighting_auxiliary_record(void *src, s32 b);
void clear_light_pairs(void);
void Light_SpawnBlueAt(f32 *pos);
void Light_StepTwoFrameFlash();
void Lights_Init(void);
u8 * Light_AllocRecord(void);
void LightKey_Interpolate(s8 i);
void route_global_light_publication(u8 g, u8 own);
void sample_position_sector(f32 *p);
void scan_sixty_four_auxiliary_lights(f32 *p, s32 group);
void Lights_SetMode(s32 mode);
void select_top_two_eligible_lights(f32 *p, s32 group);
void choose_actor_auxiliary_geometry(DrawObjFull *o);
extern s8 D_003062BE[];
extern u8 D_00306290[];
extern u8 D_0030629C[];
extern Vec3 D_006EC0D8; /* the light's direction before turning */
void RoomLightSet_Select(u8 a);
void RoomLightSet_LightOn(u8 a);

#endif
