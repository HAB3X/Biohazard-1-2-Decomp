/* FILE 2 ONLY | include > char_get_step_to_f2.h */
#ifndef CHAR_GET_STEP_TO_F2_H
#define CHAR_GET_STEP_TO_F2_H

#include "common.h"
#include "vu0.h"

/* A character, as far as where it is. */
typedef struct {
    u8 unk0[0x38];
    f32 pos[3];
} SteppingPerson;



f32 Math_SafeSqrt(f32);

void Char_GetStepTo(SteppingPerson *o, f32 *to, f32 *step, u32 frames);

#endif
