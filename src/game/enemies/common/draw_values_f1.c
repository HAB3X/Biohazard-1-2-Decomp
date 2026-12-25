/* FILE 1 ONLY | game > enemies > common > draw_values_f1.c */
/* Enemy body spheres, File 1: for each enemy type, the list of spheres that stand for its body (centre x, y, z, then
   radius), one per variant of the enemy.

   Games: File 1 only.
   Versions: Japanese. */
#include "enemy_draw_values.h"

/* The sphere of an enemy type with none of its own: radius 30 at its centre. (The list gDefaultEnemyDraw in the main
   program points here.) */
Vec4f D_006F4C70 = { { 0.0f, 0.0f, 0.0f, 30.0f } };

/* The scissortail's spheres; its first two variants share one. */
Vec4f D_006DE970 = { { 0.0f,  90.0f,  0.0f, 85.0f } };
Vec4f D_006DE980 = { { 0.0f, 100.0f,  0.0f, 95.0f } };
Vec4f D_006DE990 = { { 0.0f,   0.0f, 20.0f, 65.0f } };

Vec4f *D_006DE9A0[] = { &D_006DE970, &D_006DE970, &D_006DE980, &D_006DE990 };

/* The list for each enemy type, by type number. */
Vec4f **gEnemyDrawValues[61] = {
    /*  0 */ D_0023ACAC, (Vec4f **)D_006E04D0, D_0023ACA0, D_0023A7E0,
    /*  4 */ gDefaultEnemyDraw, D_0023AC70, D_0023B098, D_0023B0F0,
    /*  8 */ gDefaultEnemyDraw, D_0023AB60, D_0023A848, gDefaultEnemyDraw,
    /* 12 */ D_0023A7E4, D_0023AAD8, gDefaultEnemyDraw, gDefaultEnemyDraw,
    /* 16 */ D_0023AC44, (Vec4f **)D_006E04D0, (Vec4f **)D_006DF6E0, D_0023B008,
    /* 20 */ D_0023AC28, gDefaultEnemyDraw, D_0023AB28, D_0023AB70,
    /* 24 */ gDefaultEnemyDraw, gDefaultEnemyDraw, D_0023B0C8, D_0023B014,
    /* 28 */ gDefaultEnemyDraw, D_0023ACD4, D_0023AC40, gDefaultEnemyDraw,
    /* 32 */ D_0023AC88, D_0023AFD4, gDefaultEnemyDraw, gDefaultEnemyDraw,
    /* 36 */ D_006DE9A0, (Vec4f **)D_006E04D0, gDefaultEnemyDraw, gDefaultEnemyDraw,
    /* 40 */ gDefaultEnemyDraw, D_0023A920, gDefaultEnemyDraw, (Vec4f **)D_00707E80,
    /* 44 */ gDefaultEnemyDraw, D_0023AB18, gDefaultEnemyDraw, gDefaultEnemyDraw,
    /* 48 */ gDefaultEnemyDraw, gDefaultEnemyDraw, gDefaultEnemyDraw, gDefaultEnemyDraw,
    /* 52 */ gDefaultEnemyDraw, gDefaultEnemyDraw, gDefaultEnemyDraw, D_0023AC00,
    /* 56 */ gDefaultEnemyDraw, gDefaultEnemyDraw, gDefaultEnemyDraw, gDefaultEnemyDraw,
    /* 60 */ gDefaultEnemyDraw,
};
