/* FILE 1 ONLY | game > enemies > giant moth > hit_shapes_f1.c */
/* The giant moth's shapes: where its shadow falls, and where it can be hit.

   A hit shape is a list of spheres, each tied to one bone of the model: a centre (counted from the bone), a radius, and
   the bone's number. A radius of -1 ends the list. The moth has two lists, one for flying and one for clinging to a
   wall. The pointers the code uses (D_0023AB50 for the shadow, D_0023AB58 and D_0023AB5C for the hit lists) are in the
   main program's data.

   Games: File 1 only.
   Versions: Japanese. */
#include "hit_shapes.h"
#include "actor_hit_sphere.h"
#include "thing.h"

/* The shadow: a sphere of radius 60 at bone 25, moved 20 units back. */
ShadowDef D_006DAF40 = {
    HIT_SHAPE_SPHERE, 60, { 25, NO_BONE }, { NO_BONE, NO_BONE },
    { { 0.0f, 0.0f, -20.0f } },
};

/* One hit list: a single sphere of radius 100 at bone 26. */
ActorHitSphere D_006DAF80[] = {
    { { 0.0f, 0.0f, 0.0f }, 100.0f, 26 },
    { { 0.0f, 0.0f, 0.0f },  -1.0f,  0 },
};

/* The other hit list: four smaller spheres, at bones 25, 32, 36 and 27. */
ActorHitSphere D_006DAFB0[] = {
    { {   0.0f,  15.0f, -10.0f }, 50.0f, 25 },
    { { -15.0f, -10.0f, -15.0f }, 50.0f, 32 },
    { { -15.0f, -10.0f, -15.0f }, 50.0f, 36 },
    { {   0.0f,  15.0f, -10.0f }, 40.0f, 27 },
    { {   0.0f,   0.0f,   0.0f }, -1.0f,  0 },
};

/* Two more spheres (three numbers for the centre, then the radius): 70 units for flying, 45 for the wall. The code
   reaches them through D_006F4CA4 and copies one into the moth each frame. */
Vec4f D_006DB020 = { { 0.0f, 0.0f, -25.0f, 70.0f } };
Vec4f D_006DB030 = { { 0.0f, 0.0f, -25.0f, 45.0f } };
