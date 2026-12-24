/* FILE 2 ONLY | game > enemies > common > draw_values_f2.c */
/* Enemy body spheres, File 2: for each enemy type, the list of spheres that stand for its body (centre x, y, z, then
   radius), one per variant of the enemy.

   Games: File 2 only.
   Versions: Japanese. */
#include "enemy_draw_values.h"

/* The sphere of an enemy type with none of its own: radius 30 at its centre. (The list gDefaultEnemyDraw in the main
   program points here.) */
Vec4f D_00735030 = { { 0.0f, 0.0f, 0.0f, 30.0f } };

/* The list for each enemy type, by type number. */
Vec4f **gEnemyDrawValues[66] = {
    /*  0 */ D_00249CCC, (Vec4f **)D_00721230, D_00249CC0, D_002496F8,
    /*  4 */ gDefaultEnemyDraw, D_00249C70, D_0024A070, (Vec4f **)D_0073E250,
    /*  8 */ gDefaultEnemyDraw, gDefaultEnemyDraw, gDefaultEnemyDraw, gDefaultEnemyDraw,
    /* 12 */ D_00249700, D_00249AE8, gDefaultEnemyDraw, gDefaultEnemyDraw,
    /* 16 */ D_00249C3C, (Vec4f **)D_00721230, (Vec4f **)D_00720A40, D_0024A008,
    /* 20 */ D_00249C18, gDefaultEnemyDraw, D_00249B10, D_00249B60,
    /* 24 */ gDefaultEnemyDraw, gDefaultEnemyDraw, D_0024A078, gDefaultEnemyDraw,
    /* 28 */ gDefaultEnemyDraw, D_00249D08, D_00249C30, gDefaultEnemyDraw,
    /* 32 */ D_00249CA8, (Vec4f **)D_0073C500, gDefaultEnemyDraw, gDefaultEnemyDraw,
    /* 36 */ (Vec4f **)D_0071F920, (Vec4f **)D_00721230, gDefaultEnemyDraw, gDefaultEnemyDraw,
    /* 40 */ gDefaultEnemyDraw, (Vec4f **)D_0071A090, gDefaultEnemyDraw, (Vec4f **)D_0074CC00,
    /* 44 */ D_0024A608, D_00249B00, gDefaultEnemyDraw, gDefaultEnemyDraw,
    /* 48 */ gDefaultEnemyDraw, D_0024A3FC, gDefaultEnemyDraw, gDefaultEnemyDraw,
    /* 52 */ gDefaultEnemyDraw, gDefaultEnemyDraw, gDefaultEnemyDraw, D_00249BF0,
    /* 56 */ gDefaultEnemyDraw, gDefaultEnemyDraw, gDefaultEnemyDraw, gDefaultEnemyDraw,
    /* 60 */ gDefaultEnemyDraw, gDefaultEnemyDraw, gDefaultEnemyDraw, gDefaultEnemyDraw,
    /* 64 */ (Vec4f **)D_00720A40, D_00249CC0,
};
