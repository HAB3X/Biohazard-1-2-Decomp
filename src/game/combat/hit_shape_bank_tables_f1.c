/* FILE 1 ONLY | game > combat > hit_shape_bank_tables_f1.c */
/* Where the attacks of File 1 hit: the shape of each, a ball, a line or a cone, measured from a bone of the attacker or
   from its body. An attack's record (gAttackDefsMain and the two lists after it) picks its shape from the list of the
   same name at the end of its shapes. */

#include "common.h"
#include "attack_shapes.h"

HitBallDef D_006D60C0 = { { 0.0f, 100.0f, 50.0f }, 60, HIT_FROM_BODY };
HitBallDef D_006D60D0 = { { 0.0f, 0.0f, 0.0f }, 100, HIT_FROM_BODY };
HitLineDef D_006D60E0 = { { 0.0f, 350.0f, 0.0f }, { 0.94f, 0.0f, -0.3f }, 350, 700, HIT_FROM_BODY };
HitLineDef D_006D6100 = { { 0.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f }, 30, 200, HIT_FROM_BODY };

AttackShape gAttackShapesThird[5] = {
    { 1, NULL },
    { 2, &D_006D60C0 },
    { 3, &D_006D60E0 },
    { 2, &D_006D60D0 },
    { 3, &D_006D6100 },
};
HitBallDef D_006E18B0 = { { 0.0f, 40.0f, 50.0f }, 30, 11 };
HitBallDef D_006E18C0 = { { 0.0f, 0.0f, 0.0f }, 30, 19 };
HitBallDef D_006E18D0 = { { 0.0f, 0.0f, 0.0f }, 20, HIT_FROM_BODY };
HitBallDef D_006E18E0 = { { 0.0f, 0.0f, 0.0f }, 20, 13 };
HitBallDef D_006E18F0 = { { 0.0f, 0.0f, 0.0f }, 20, 8 };
HitBallDef D_006E1900 = { { 0.0f, 0.0f, 0.0f }, 20, 35 };
HitBallDef D_006E1910 = { { 0.0f, 0.0f, 30.0f }, 30, 18 };
HitBallDef D_006E1920 = { { -30.0f, 0.0f, -30.0f }, 30, 12 };
HitBallDef D_006E1930 = { { 0.0f, 60.0f, 0.0f }, 30, 17 };
HitBallDef D_006E1940 = { { 0.0f, 0.0f, 0.0f }, 20, 20 };
HitBallDef D_006E1950 = { { 0.0f, 250.0f, 0.0f }, 150, HIT_FROM_BODY };
HitBallDef D_006E1960 = { { 0.0f, 0.0f, 0.0f }, 30, 13 };
HitBallDef D_006E1970 = { { 0.0f, 0.0f, 0.0f }, 20, 8 };
HitBallDef D_006E1980 = { { 0.0f, 0.0f, 0.0f }, 30, 4 };
HitBallDef D_006E1990 = { { 0.0f, 0.0f, 0.0f }, 30, 4 };
HitBallDef D_006E19A0 = { { 0.0f, 0.0f, 0.0f }, 30, 17 };
HitBallDef D_006E19B0 = { { 0.0f, 0.0f, 0.0f }, 60, 3 };
HitBallDef D_006E19C0 = { { 0.0f, 0.0f, 0.0f }, 20, 3 };
HitBallDef D_006E19D0 = { { 0.0f, -20.0f, 0.0f }, 90, 19 };
HitBallDef D_006E19E0 = { { 0.0f, 0.0f, -20.0f }, 40, 40 };
HitBallDef D_006E19F0 = { { 0.0f, 0.0f, 0.0f }, 50, 25 };
HitBallDef D_006E1A00 = { { 0.0f, 0.0f, 0.0f }, 35, HIT_FROM_BODY };
HitBallDef D_006E1A10 = { { 0.0f, 0.0f, 0.0f }, 60, HIT_FROM_BODY };

HitBallDef D_006E1A20[2] = {
    { { 0.0f, 0.0f, 0.0f }, 20, HIT_FROM_BODY },
    { { 0.0f, 0.0f, -80.0f }, 100, 34 },
};
HitBallDef D_006E1A40 = { { 0.0f, -60.0f, 0.0f }, 60, 17 };
HitBallDef D_006E1A50 = { { 0.0f, 100.0f, 380.0f }, 150, HIT_FROM_BODY };
HitBallDef D_006E1A60 = { { 50.0f, 100.0f, 420.0f }, 130, HIT_FROM_BODY };
HitBallDef D_006E1A70 = { { -50.0f, 100.0f, 420.0f }, 130, HIT_FROM_BODY };
HitBallDef D_006E1A80 = { { 0.0f, -30.0f, 0.0f }, 100, 17 };

HitBallDef D_006E1A90[2] = {
    { { -30.0f, -20.0f, 30.0f }, 90, 12 },
    { { 0.0f, 0.0f, 0.0f }, 300, HIT_FROM_BODY },
};
HitBallDef D_006E1AB0 = { { 0.0f, 0.0f, 0.0f }, 50, HIT_FROM_BODY };
HitBallDef D_006E1AC0 = { { 0.0f, 0.0f, 0.0f }, 20, HIT_FROM_BODY };
HitBallDef D_006E1AD0 = { { 0.0f, 40.0f, 25.0f }, 30, 11 };
HitBallDef D_006E1AE0 = { { 0.0f, 0.0f, 0.0f }, 30, 19 };
HitBallDef D_006E1AF0 = { { 0.0f, 0.0f, 0.0f }, 80, 23 };
HitBallDef D_006E1B00 = { { 0.0f, 0.0f, 0.0f }, 100, 10 };
HitBallDef D_006E1B10 = { { 0.0f, -40.0f, 0.0f }, 140, 19 };
HitBallDef D_006E1B20 = { { 0.0f, 0.0f, 0.0f }, 50, 33 };
HitBallDef D_006E1B30 = { { 0.0f, 0.0f, 0.0f }, 50, 36 };
HitBallDef D_006E1B40 = { { 0.0f, -40.0f, 0.0f }, 140, 19 };
HitBallDef D_006E1B50 = { { -70.0f, 0.0f, 0.0f }, 120, 8 };
HitBallDef D_006E1B60 = { { 0.0f, 0.0f, 0.0f }, 50, 34 };
HitBallDef D_006E1B70 = { { 0.0f, 0.0f, 0.0f }, 30, 17 };
HitBallDef D_006E1B80 = { { 0.0f, 40.0f, 50.0f }, 60, 13 };
HitBallDef D_006E1B90 = { { 0.0f, 0.0f, 0.0f }, 70, 24 };
HitBallDef D_006E1BA0 = { { 0.0f, 0.0f, 0.0f }, 30, 34 };
HitBallDef D_006E1BB0 = { { 0.0f, 0.0f, 0.0f }, 20, 16 };
HitBallDef D_006E1BC0 = { { 0.0f, 0.0f, 0.0f }, 20, 9 };
HitBallDef D_006E1BD0 = { { 0.0f, 0.0f, 0.0f }, 40, 19 };
HitBallDef D_006E1BE0 = { { 0.0f, 0.0f, 0.0f }, 100, 17 };
HitBallDef D_006E1BF0 = { { 0.0f, 0.0f, 0.0f }, 60, 16 };
HitBallDef D_006E1C00 = { { 0.0f, 0.0f, 0.0f }, 30, 6 };
HitBallDef D_006E1C10 = { { 0.0f, 0.0f, 0.0f }, 30, 26 };
HitBallDef D_006E1C20 = { { 0.0f, 0.0f, 0.0f }, 30, 31 };
HitBallDef D_006E1C30 = { { 0.0f, 20.0f, 30.0f }, 45, 11 };
HitBallDef D_006E1C40 = { { 0.0f, 120.0f, 80.0f }, 80, 0 };
HitBallDef D_006E1C50 = { { 0.0f, 0.0f, 30.0f }, 60, 19 };
HitBallDef D_006E1C60 = { { 0.0f, 0.0f, 0.0f }, 20, HIT_FROM_BODY };
HitBallDef D_006E1C70 = { { 0.0f, 0.0f, 0.0f }, 70, 3 };
HitBallDef D_006E1C80 = { { 0.0f, 0.0f, 0.0f }, 30, HIT_FROM_BODY };
HitBallDef D_006E1C90 = { { 0.0f, 0.0f, 0.0f }, 40, 11 };
HitBallDef D_006E1CA0 = { { 0.0f, 0.0f, 50.0f }, 70, 17 };
HitBallDef D_006E1CB0 = { { 0.0f, 0.0f, 50.0f }, 70, 17 };
HitBallDef D_006E1CC0 = { { 0.0f, 40.0f, 50.0f }, 30, 9 };
HitBallDef D_006E1CD0 = { { 0.0f, 0.0f, 0.0f }, 30, 17 };
HitBallDef D_006E1CE0 = { { 0.0f, 0.0f, 0.0f }, 80, 32 };
HitBallDef D_006E1CF0 = { { 0.0f, 0.0f, 0.0f }, 30, 19 };
HitBallDef D_006E1D00 = { { 0.0f, 0.0f, 0.0f }, 30, 15 };
HitBallDef D_006E1D10 = { { 0.0f, 0.0f, 0.0f }, 30, 17 };
HitBallDef D_006E1D20 = { { 0.0f, 0.0f, 0.0f }, 30, 13 };

HitBallDef D_006E1D30[3] = {
    { { 0.0f, 30.0f, 40.0f }, 40, 3 },
    { { 0.0f, 0.0f, 0.0f }, 30, HIT_FROM_BODY },
    { { 0.0f, 0.0f, 0.0f }, 0, HIT_FROM_BODY },
};
HitBallDef D_006E1D60 = { { 0.0f, 0.0f, 0.0f }, 200, HIT_FROM_BODY };
HitBallDef D_006E1D70 = { { 0.0f, 0.0f, 0.0f }, 200, HIT_FROM_BODY };
HitBallDef D_006E1D80 = { { 0.0f, 0.0f, 0.0f }, 30, 21 };
HitBallDef D_006E1D90 = { { 0.0f, 0.0f, 0.0f }, 40, 21 };
HitBallDef D_006E1DA0 = { { 0.0f, 0.0f, 0.0f }, 40, 21 };
HitBallDef D_006E1DB0 = { { 0.0f, 0.0f, 0.0f }, 40, 21 };
HitBallDef D_006E1DC0 = { { 0.0f, 10.0f, 60.0f }, 80, 12 };
HitBallDef D_006E1DD0 = { { -30.0f, 0.0f, 30.0f }, 60, 14 };
HitBallDef D_006E1DE0 = { { 0.0f, 0.0f, 50.0f }, 100, 17 };
HitBallDef D_006E1DF0 = { { 0.0f, 0.0f, 0.0f }, 50, 26 };
HitBallDef D_006E1E00 = { { 0.0f, -40.0f, -20.0f }, 50, 29 };
HitBallDef D_006E1E10 = { { 0.0f, 0.0f, 0.0f }, 50, 6 };
HitBallDef D_006E1E20 = { { 0.0f, 40.0f, 30.0f }, 50, HIT_FROM_BODY };
HitBallDef D_006E1E30 = { { 0.0f, 0.0f, 40.0f }, 70, 2 };
HitBallDef D_006E1E40 = { { 0.0f, 20.0f, 10.0f }, 45, 11 };
HitBallDef D_006E1E50 = { { 0.0f, 20.0f, 20.0f }, 30, 21 };
HitBallDef D_006E1E60 = { { 0.0f, 20.0f, 10.0f }, 45, 9 };
HitBallDef D_006E1E70 = { { 0.0f, 20.0f, 20.0f }, 30, 14 };
HitBallDef D_006E1E80 = { { 20.0f, 0.0f, 20.0f }, 30, 19 };
HitBallDef D_006E1E90 = { { -15.0f, 0.0f, -20.0f }, 30, 15 };
HitBallDef D_006E1EA0 = { { 20.0f, 0.0f, 20.0f }, 30, 17 };
HitBallDef D_006E1EB0 = { { 0.0f, 0.0f, 0.0f }, 30, 13 };

HitBallDef D_006E1EC0[2] = {
    { { 0.0f, 0.0f, -30.0f }, 50, 30 },
    { { 0.0f, 0.0f, 20.0f }, 100, 40 },
};
HitBallDef D_006E1EE0 = { { 0.0f, 0.0f, 0.0f }, 90, 1 };
HitBallDef D_006E1EF0 = { { 0.0f, 0.0f, 70.0f }, 90, 2 };
HitBallDef D_006E1F00 = { { 10.0f, 0.0f, 0.0f }, 40, 21 };
HitBallDef D_006E1F10 = { { 0.0f, -10.0f, 0.0f }, 50, 29 };
HitBallDef D_006E1F20 = { { 0.0f, 0.0f, 0.0f }, 50, 26 };
HitBallDef D_006E1F30 = { { 0.0f, 0.0f, 0.0f }, 90, 1 };
HitBallDef D_006E1F40 = { { 0.0f, 0.0f, 0.0f }, 80, 29 };
HitBallDef D_006E1F50 = { { 0.0f, 0.0f, 0.0f }, 90, 21 };
HitBallDef D_006E1F60 = { { 0.0f, 50.0f, 70.0f }, 90, 6 };
HitBallDef D_006E1F70 = { { 0.0f, 0.0f, 0.0f }, 150, 3 };
HitBallDef D_006E1F80 = { { 0.0f, 0.0f, 0.0f }, 70, 5 };
HitLineDef D_006E1F90 = { { 0.0f, 100.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, 50, 300, 0 };
HitLineDef D_006E1FB0 = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, 25, 200, HIT_FROM_BODY };
HitLineDef D_006E1FD0 = { { 0.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f }, 100, 500, HIT_FROM_BODY };
HitLineDef D_006E1FF0 = { { 0.0f, 0.0f, 0.0f }, { 1.0f, 0.4f, 0.0f }, 120, 300, 38 };
HitLineDef D_006E2010 = { { 0.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, 60, 120, 39 };
HitLineDef D_006E2030 = { { 0.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, 80, 50, 38 };

HitLineDef D_006E2050[2] = {
    { { -130.0f, -50.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, 30, 160, 33 },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 50, 200, 3 },
};

AttackShape gAttackShapesSecond[112] = {
    { 2, &D_006E18B0 },
    { 2, &D_006E18C0 },
    { 2, &D_006E18D0 },
    { 2, &D_006E18E0 },
    { 2, &D_006E18F0 },
    { 2, &D_006E1900 },
    { 2, &D_006E1910 },
    { 2, &D_006E1920 },
    { 2, &D_006E1930 },
    { 2, &D_006E1940 },
    { 2, &D_006E1950 },
    { 2, &D_006E1960 },
    { 2, &D_006E1970 },
    { 2, &D_006E1980 },
    { 2, &D_006E1990 },
    { 2, &D_006E19A0 },
    { 2, &D_006E19B0 },
    { 2, &D_006E19C0 },
    { 2, &D_006E19D0 },
    { 2, &D_006E19E0 },
    { 2, &D_006E19F0 },
    { 2, &D_006E1A00 },
    { 2, &D_006E1A10 },
    { 2, D_006E1A20 },
    { 3, D_006E2050 },
    { 2, &D_006E1A40 },
    { 2, &D_006E1A50 },
    { 2, &D_006E1A60 },
    { 2, &D_006E1A70 },
    { 2, &D_006E1A80 },
    { 2, D_006E1A90 },
    { 4, &D_006E1F90 },
    { 2, &D_006E1AB0 },
    { 2, &D_006E1AC0 },
    { 2, &D_006E1AD0 },
    { 2, &D_006E1AE0 },
    { 2, &D_006E1AF0 },
    { 2, &D_006E1B00 },
    { 2, &D_006E1B10 },
    { 2, &D_006E1B20 },
    { 2, &D_006E1B30 },
    { 2, &D_006E1B40 },
    { 2, &D_006E1B50 },
    { 2, &D_006E1B60 },
    { 2, &D_006E1B70 },
    { 2, &D_006E1B80 },
    { 2, &D_006E1B90 },
    { 2, &D_006E1BA0 },
    { 2, &D_006E1BB0 },
    { 2, &D_006E1BC0 },
    { 2, &D_006E1BD0 },
    { 2, &D_006E1BE0 },
    { 2, &D_006E1BF0 },
    { 2, &D_006E1C00 },
    { 2, &D_006E1C10 },
    { 2, &D_006E1C20 },
    { 2, &D_006E1C30 },
    { 2, &D_006E1C40 },
    { 2, &D_006E1C50 },
    { 2, &D_006E1C60 },
    { 2, &D_006E1C70 },
    { 2, &D_006E1C80 },
    { 2, &D_006E1C90 },
    { 2, &D_006E1CA0 },
    { 2, &D_006E1CB0 },
    { 2, &D_006E1CC0 },
    { 2, &D_006E1CD0 },
    { 2, &D_006E1CE0 },
    { 2, &D_006E1CF0 },
    { 2, &D_006E1D00 },
    { 2, &D_006E1D10 },
    { 2, &D_006E1D20 },
    { 2, D_006E1D30 },
    { 3, &D_006E1FB0 },
    { 3, &D_006E1FD0 },
    { 2, &D_006E1D60 },
    { 2, &D_006E1D70 },
    { 2, &D_006E1D80 },
    { 2, &D_006E1D90 },
    { 2, &D_006E1DA0 },
    { 2, &D_006E1DB0 },
    { 2, &D_006E1DC0 },
    { 2, &D_006E1DD0 },
    { 2, &D_006E1DE0 },
    { 2, &D_006E1DF0 },
    { 2, &D_006E1E00 },
    { 2, &D_006E1E10 },
    { 2, &D_006E1E20 },
    { 2, &D_006E1E30 },
    { 2, &D_006E1E40 },
    { 2, &D_006E1E50 },
    { 2, &D_006E1E60 },
    { 2, &D_006E1E70 },
    { 2, &D_006E1E80 },
    { 2, &D_006E1E90 },
    { 2, &D_006E1EA0 },
    { 2, &D_006E1EB0 },
    { 2, D_006E1EC0 },
    { 3, &D_006E2010 },
    { 2, &D_006E1EE0 },
    { 3, &D_006E1FF0 },
    { 2, &D_006E1EF0 },
    { 3, &D_006E2030 },
    { 2, &D_006E1F00 },
    { 2, &D_006E1F10 },
    { 2, &D_006E1F20 },
    { 2, &D_006E1F30 },
    { 2, &D_006E1F40 },
    { 2, &D_006E1F50 },
    { 2, &D_006E1F60 },
    { 2, &D_006E1F70 },
    { 2, &D_006E1F80 },
};
HitBallDef D_006EBC90 = { { 0.0f, 100.0f, 60.0f }, 80, HIT_FROM_BODY };
HitBallDef D_006EBCA0 = { { 0.0f, 100.0f, -50.0f }, 80, HIT_FROM_BODY };
HitBallDef D_006EBCB0 = { { -10.0f, 0.0f, 0.0f }, 30, HIT_FROM_BODY };
HitBallDef D_006EBCC0 = { { 0.0f, 100.0f, 10.0f }, 100, HIT_FROM_BODY };

HitBallDef D_006EBCD0[2] = {
    { { 0.0f, 0.0f, 0.0f }, 50, 11 },
    { { -10.0f, 0.0f, 0.0f }, 30, HIT_FROM_BODY },
};
HitBallDef D_006EBCF0 = { { 0.0f, 0.0f, 0.0f }, 20, HIT_FROM_BODY };
HitBallDef D_006EBD00 = { { 0.0f, 100.0f, 50.0f }, 40, HIT_FROM_BODY };
HitBallDef D_006EBD10 = { { 10.0f, 0.0f, 10.0f }, 20, 15 };
HitBallDef D_006EBD20 = { { 0.0f, 120.0f, 50.0f }, 50, HIT_FROM_BODY };
HitBallDef D_006EBD30 = { { -30.0f, -10.0f, 0.0f }, 50, 19 };
HitBallDef D_006EBD40 = { { -30.0f, -10.0f, 0.0f }, 50, 19 };
HitBallDef D_006EBD50 = { { -30.0f, -10.0f, 0.0f }, 50, 19 };
HitBallDef D_006EBD60 = { { 0.0f, 0.0f, 0.0f }, 200, HIT_FROM_BODY };
HitBallDef D_006EBD70 = { { 0.0f, 0.0f, 0.0f }, 100, HIT_FROM_BODY };
HitBallDef D_006EBD80 = { { 0.0f, 0.0f, 0.0f }, 400, HIT_FROM_BODY };
HitBallDef D_006EBD90 = { { 0.0f, 0.0f, 0.0f }, 100, HIT_FROM_BODY };
HitBallDef D_006EBDA0 = { { 0.0f, 0.0f, 0.0f }, 30, 9 };
HitBallDef D_006EBDB0 = { { 0.0f, 100.0f, 50.0f }, 40, HIT_FROM_BODY };
HitBallDef D_006EBDC0 = { { 0.0f, 0.0f, 0.0f }, 30, 6 };
HitBallDef D_006EBDD0 = { { 0.0f, 0.0f, 0.0f }, 30, HIT_FROM_BODY };
HitLineDef D_006EBDE0 = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, 24, 1000, HIT_FROM_BODY };
HitLineDef D_006EBE00 = { { 40.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 30, 100, HIT_FROM_BODY };
HitLineDef D_006EBE20 = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, 40, 100, HIT_FROM_BODY };
HitLineDef D_006EBE40 = { { 40.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 30, 120, HIT_FROM_BODY };
HitLineDef D_006EBE60 = { { 40.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 30, 120, HIT_FROM_BODY };
HitLineDef D_006EBE80 = { { 0.0f, 0.0f, -60.0f }, { 0.0f, 0.0f, 1.0f }, 40, 60, HIT_FROM_BODY };
HitLineDef D_006EBEA0 = { { 20.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 30, 80, HIT_FROM_BODY };
HitLineDef D_006EBEC0 = { { 40.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 30, 100, HIT_FROM_BODY };
HitLineDef D_006EBEE0 = { { 40.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 30, 120, HIT_FROM_BODY };
HitLineDef D_006EBF00 = { { 40.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 30, 100, HIT_FROM_BODY };
HitLineDef D_006EBF20 = { { 40.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 30, 100, HIT_FROM_BODY };
HitLineDef D_006EBF40 = { { 40.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 30, 100, HIT_FROM_BODY };
HitLineDef D_006EBF60 = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, 200, 1000, HIT_FROM_BODY };
HitLineDef D_006EBF80 = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, 400, 800, HIT_FROM_BODY };

AttackShape gAttackShapesMain[37] = {
    { 3, &D_006EBDE0 },
    { 2, &D_006EBC90 },
    { 2, &D_006EBCA0 },
    { 2, &D_006EBCB0 },
    { 3, &D_006EBE20 },
    { 3, &D_006EBE00 },
    { 3, &D_006EBEA0 },
    { 2, &D_006EBCF0 },
    { 2, &D_006EBD00 },
    { 2, &D_006EBD10 },
    { 4, &D_006EBF60 },
    { 3, &D_006EBE80 },
    { 2, &D_006EBCC0 },
    { 2, &D_006EBD20 },
    { 3, &D_006EBE40 },
    { 3, &D_006EBEA0 },
    { 2, &D_006EBCF0 },
    { 2, &D_006EBD30 },
    { 2, &D_006EBD40 },
    { 2, &D_006EBD50 },
    { 2, &D_006EBD60 },
    { 2, &D_006EBD70 },
    { 2, &D_006EBD80 },
    { 2, &D_006EBD90 },
    { 2, &D_006EBDA0 },
    { 2, &D_006EBDB0 },
    { 4, &D_006EBF80 },
    { 2, &D_006EBDC0 },
    { 3, &D_006EBE60 },
    { 3, &D_006EBEC0 },
    { 3, &D_006EBEE0 },
    { 3, &D_006EBF00 },
    { 3, &D_006EBF20 },
    { 3, &D_006EBF40 },
    { 2, D_006EBCD0 },
    { 2, &D_006EBDD0 },
    { 2, &D_006EBCF0 },
};
