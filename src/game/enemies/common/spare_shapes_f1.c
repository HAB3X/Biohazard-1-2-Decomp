/* FILE 1 ONLY | game > enemies > common > spare_shapes_f1.c */
/* Spheres round an enemy's or a character's middle (place, then size), each reached from a list kept in the main
   program, and numbers that sit among the enemy tables with nothing in the game reading them.
   Games: File 1 only.
   Versions: Japanese. */
#include "common.h"
#include "thing.h"

Vec4f D_006DA9C0 = { { 0.0f, 0.0f, 0.0f, 50.0f } };
Vec4f D_006DCFB0 = { { 0.0f, 0.0f, 0.0f, 200.0f } };
Vec4f D_006FC0D0 = { { 0.0f, 0.0f, 0.0f, 18.0f } };

/* The sphere of a character run by the game (D_0023AE88 points here). What the fifth number is for is not known. */
f32 D_006E7820[5] = { 0.0f, 0.0f, 0.0f, 40.0f, 150.0f };

/* Unused. Layout not known: the whole numbers and the decimals are how the values read best. */
s16 D_006D6510[24] = {
    500, 0, 0, 1000, 1700, 2000, 500, 1000, 2200, 3000, 500, 0, 0, 0, 0, 2000, 0, 0, 0, 0, 0, 0, 0, 0,
};
s16 D_006E5640[8] = { 0, 1, 2, 3, 4, 3, 2, 1 };
f32 D_006F4D90[10] = { 145.0f, 30.0f, -8.0f, 0.300000012f, 0.0f, -8.0f, 0.300000012f, 0.0f, -8.0f, 0.300000012f };

/* Unused: a number among Thanatos's tables. */
f32 D_00707B80 = 325.0f;
