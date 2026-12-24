/* BOTH GAMES | include > effect_update_fog_flash_f1_decls.h */
#ifndef EFFECT_UPDATE_FOG_FLASH_F1_DECLS_H
#define EFFECT_UPDATE_FOG_FLASH_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    u8 unk0[0xA8];
    f32 fogNearSaved; /* 0xA8 */
    f32 fogFarSaved;  /* 0xAC */
    u8 unkB0[0x10];
    f32 step[3];      /* 0xC0 */
    f32 cur[3];       /* 0xCC */
    f32 fogStep[2];   /* 0xD8 */
} FogFlashEff;

#endif
