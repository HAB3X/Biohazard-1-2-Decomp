/* FILE 2 ONLY | game > enemies > common > draw_values_f2.c */
/* Enemy body spheres, File 2: for each enemy type, the list of spheres that stand for its body (centre x, y, z, then
   radius), one per variant of the enemy. */
#include "enemy_draw_values.h"

/* The sphere of an enemy type with none of its own: radius 30 at its centre. (The list gDefaultEnemyBodySphere in the
   main program points here.) */
Vec4f D_00735030 = { { 0.0f, 0.0f, 0.0f, 30.0f } };

/* The list for each enemy type, by type number. */
Vec4f **gEnemyBodySpheres[68] = {
    /*  0 */ D_00249CCC, (Vec4f **)D_00721230, D_00249CC0, D_002496F8,
    /*  4 */ gDefaultEnemyBodySphere, D_00249C70, D_0024A070, (Vec4f **)D_0073E250,
    /*  8 */ gDefaultEnemyBodySphere, gDefaultEnemyBodySphere, gDefaultEnemyBodySphere, gDefaultEnemyBodySphere,
    /* 12 */ D_00249700, D_00249AE8, gDefaultEnemyBodySphere, gDefaultEnemyBodySphere,
    /* 16 */ D_00249C3C, (Vec4f **)D_00721230, (Vec4f **)D_00720A40, D_0024A008,
    /* 20 */ D_00249C18, gDefaultEnemyBodySphere, D_00249B10, D_00249B60,
    /* 24 */ gDefaultEnemyBodySphere, gDefaultEnemyBodySphere, D_0024A078, gDefaultEnemyBodySphere,
    /* 28 */ gDefaultEnemyBodySphere, D_00249D08, D_00249C30, gDefaultEnemyBodySphere,
    /* 32 */ D_00249CA8, (Vec4f **)D_0073C500, gDefaultEnemyBodySphere, gDefaultEnemyBodySphere,
    /* 36 */ (Vec4f **)D_0071F920, (Vec4f **)D_00721230, gDefaultEnemyBodySphere, gDefaultEnemyBodySphere,
    /* 40 */ gDefaultEnemyBodySphere, (Vec4f **)D_0071A090, gDefaultEnemyBodySphere, (Vec4f **)D_0074CC00,
    /* 44 */ D_0024A608, D_00249B00, gDefaultEnemyBodySphere, gDefaultEnemyBodySphere,
    /* 48 */ gDefaultEnemyBodySphere, D_0024A3FC, gDefaultEnemyBodySphere, gDefaultEnemyBodySphere,
    /* 52 */ gDefaultEnemyBodySphere, gDefaultEnemyBodySphere, gDefaultEnemyBodySphere, D_00249BF0,
    /* 56 */ gDefaultEnemyBodySphere, gDefaultEnemyBodySphere, gDefaultEnemyBodySphere, gDefaultEnemyBodySphere,
    /* 60 */ gDefaultEnemyBodySphere, gDefaultEnemyBodySphere, gDefaultEnemyBodySphere, gDefaultEnemyBodySphere,
    /* 64 */ (Vec4f **)D_00720A40, D_00249CC0,
};
