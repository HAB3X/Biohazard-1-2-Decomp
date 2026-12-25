/* FILE 1 ONLY | game > enemies > caterpillar > hit_shapes_f1.c */
/* The giant caterpillar's hit lists and collision sphere, File 1. The list D_0023A840 points at them: [0] its hit
   sphere, [1] the empty list it gets when it dies, [2] the collision sphere. A list is a run of spheres ended by one
   of radius -1.

   Games: File 1 only.
   Versions: Japanese. */
#include "actor_hit_sphere.h"
#include "thing.h"

/* While alive: one sphere of radius 30, 20 above its feet. */
ActorHitSphere D_006D63C0[] = {
    { { 0.0f, 20.0f, 0.0f }, 30.0f, 0 },
    { { 0.0f,  0.0f, 0.0f }, -1.0f, 0 },
};

/* Once dead: nothing to hit. */
ActorHitSphere D_006D63F0[] = {
    { { 0.0f, 0.0f, 0.0f },  0.0f, 0 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};

/* Its collision sphere: centre at its feet, radius 30. */
Vec4f D_006D6420 = { { 0.0f, 0.0f, 0.0f, 30.0f } };
