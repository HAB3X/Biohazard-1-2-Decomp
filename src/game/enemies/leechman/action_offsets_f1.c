/* FILE 1 ONLY | game > enemies > leechman > action_offsets_f1.c */
/* The Leech Man's fixed offsets: places counted from the Leech Man or its victim (left-right, up-down, front-back).

   Games: File 1 only.
   Versions: Japanese. */
#include "common.h"

/* Leechman_StrikeDoor: where it tests for a surface in its way (110 up, 120 ahead) */
Vec3 D_006D6FD8 __attribute__((aligned(8))) = { 0.0f, 110.0f, 120.0f };
/* the first grab (motions 15 to 18): where it stands from its victim (90 behind) */
Vec3 D_006D6FE8 __attribute__((aligned(8))) = { 0.0f, 0.0f, -90.0f };
/* the second grab (motions 19 to 22): the same place */
Vec3 D_006D6FF8 __attribute__((aligned(8))) = { 0.0f, 0.0f, -90.0f };
/* Leechman_ChooseAction: the same test point as the first line */
Vec3 D_006D7008 __attribute__((aligned(8))) = { 0.0f, 110.0f, 120.0f };
Vec3 D_006D7030 = { 0.0f, 0.0f, 50.0f }; /* Leechman_IsFacingDoor: the point 50 units ahead where it looks for a door */
