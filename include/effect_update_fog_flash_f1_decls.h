/* FILE 1 ONLY | include > effect_update_fog_flash_f1_decls.h */
#ifndef EFFECT_UPDATE_FOG_FLASH_F1_DECLS_H
#define EFFECT_UPDATE_FOG_FLASH_F1_DECLS_H

#include "common.h"
#include "thing.h"

/* The effect of the fog flash, as far as what it keeps of its own. */
typedef struct {
    u8 unk0[0x44];
    f32 roomFogNear;  /* 0x44: the room's own fog distances */
    f32 roomFogFar;   /* 0x48 */
    u8 unk4C[0xA8 - 0x4C];
    f32 fogNearSaved; /* 0xA8: the fog as this effect left it one frame ago */
    f32 fogFarSaved;  /* 0xAC */
    u8 unkB0[0x10];
    f32 step[3];      /* 0xC0: how much cur changes a frame */
    f32 cur[3];       /* 0xCC: the extra light: red, green, blue */
    f32 fogStep[2];   /* 0xD8 */
} FogFlashEff;

#endif
