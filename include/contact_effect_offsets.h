/* BOTH GAMES | include > contact_effect_offsets.h */
#ifndef CONTACT_EFFECT_OFFSETS_H
#define CONTACT_EFFECT_OFFSETS_H

#include "common.h"

/* Where a contact effect starts from its bone (MotEvent_Effect, kind 0). */
typedef struct {
    f32 ry;             /* 0x00: how it is turned, in radians */
    f32 rx;             /* 0x04 */
    f32 dy;             /* 0x08: how far out it is */
    f32 ofs[3];         /* 0x0C: a shift from the bone */
} ContactEffectOffset;  /* 0x18 */

extern ContactEffectOffset gContactEffectOffsets[];

#endif
