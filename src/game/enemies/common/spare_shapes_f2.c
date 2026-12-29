/* FILE 2 ONLY | game > enemies > common > spare_shapes_f2.c */
/* Leftovers that sit among File 2's enemy tables: spheres that take hits (place, size, number; size -1 ends a list),
   each reached from a list elsewhere; a list of nine things nobody has identified; numbers that nothing in the game
   reads; and the bones that enemy type 30's flight uses (type_30/flight.c). */
#include "common.h"
#include "thing.h"
#include "actor_hit_sphere.h"
#include "spare_shapes_f2_decls.h"

/* A character's hit spheres in each of its four states: the same list for all. */
ActorHitSphere *D_0071A870[4] = { D_0071A800, D_0071A800, D_0071A800, D_0071A800 };

/* Nine things of one kind, one after the other. What they are is not known. */
u32 *D_0071A9A0[9] = {
    D_0071A880, D_0071A8A0, D_0071A8C0, D_0071A8E0, D_0071A900, D_0071A920, D_0071A940, D_0071A960, D_0071A980,
};

ActorHitSphere D_0071AA10[5] = {
    { { 0.0f, -5.0f, 0.0f }, 25.0f, 21 },
    { { 0.0f, 0.0f, 0.0f }, 32.0f, 11 },
    { { 0.0f, -20.0f, 0.0f }, 32.0f, 3 },
    { { 0.0f, -72.0f, 0.0f }, 38.0f, 3 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};
ActorHitSphere *D_0071AA80[4] = { D_0071AA10, D_0071AA10, D_0071AA10, D_0071AA10 };
ActorHitSphere D_0071AAB0 = { { 0.0f, 10.0f, 20.0f }, 50.0f, 8 };
ActorHitSphere D_0074E970[2] = {
    { { 0.0f, 0.0f, 0.0f }, 20.0f, 3 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};

/* Unused. Layout not known: the whole numbers and the decimals are how the values read best. */
s16 D_00718640[24] = {
    500, 0, 0, 1000, 1700, 2000, 500, 1000, 2200, 9000, 800, 0, 0, 0, 0, 2000, 0, 0, 0, 0, 0, 0, 0, 0,
};
f32 D_0071C720 = -1.0f;
s16 D_00726D70[8] = { 0, 1, 2, 3, 4, 3, 2, 1 };
f32 D_00735160[10] = { 145.0f, 30.0f, -8.0f, 0.300000012f, 0.0f, -8.0f, 0.300000012f, 0.0f, -8.0f, 0.300000012f };

/* Unused: a number among Thanatos's tables. */
f32 D_0074C900 = 325.0f;

/* Enemy type 30 (flight.c): the second of the two bones each of its places 6 to 9 sits between. */
s32 D_0071CC40[4] = { 8, 5, 9, 6 };
