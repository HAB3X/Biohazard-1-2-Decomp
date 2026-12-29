/* BOTH GAMES | game > enemies > giant spider > surface_vectors.c */
/* The giant spider's fixed offsets and directions. The first two are where its two spits start, from the place of bone
   16 of its skeleton (GiantSpider_SpitStep and GiantSpider_SpitSlowStep). The last two are straight up and straight
   down. */
#include "giant_spider.h"

Vec3 D_006FD158 __attribute__((aligned(8))) = { 0.0f, 20.0f, 20.0f };
Vec3 D_006FD168 __attribute__((aligned(8))) = { 0.0f, 20.0f, 20.0f };
Vec3 D_006FD178 __attribute__((aligned(8))) = { 0.0f, 0.0f, 1.0f };

/* Ends and starts of the four wall traces. */
SpiderTraces D_006FD190 = { {
    { 1000.0f, 0.0f, 0.0f },
    { -1000.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, -1000.0f },
} };

SpiderTraces D_006FD1C0 = { {
    { -100.0f, 0.0f, 0.0f },
    { 100.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, -100.0f },
    { 0.0f, 0.0f, 100.0f },
} };

/* The floor samples are closer and lower in File 2. */
#ifdef VERSION_F2
Vec3 D_006FD1F0 = { 0.0f, 0.0f, 60.0f };
Vec3 D_006FD200 = { 0.0f, 0.0f, -60.0f };
#else
Vec3 D_006FD1F0 = { 0.0f, 20.0f, 85.0f };
Vec3 D_006FD200 = { 0.0f, 20.0f, -85.0f };
#endif
Vec3 D_006FD210 = { 0.0f, 1.0f, 0.0f };
Vec3 D_006FD220 = { 0.0f, -1.0f, 0.0f };
