/* FILE 1 ONLY | game > enemies > knockback_pairs_f1.c */
/* Enemies shaking from a blow, File 1: the tables Enemy_RunKnockbacks reads, one per enemy type. Each table has two
   entries (one per "shake" slot of an enemy); an entry gives the push sideways, the push forwards, and the number of
   frames over which it dies away.

   Games: File 1 only.
   Versions: Japanese. */
#include "enemy_knock.h"

KnockDef D_006D62D8[2] __attribute__((aligned(8))) = {
    { 4000, 2000, 6 },
    { -4000, -2000, 6 },
};

KnockDef D_006D64E0[2] = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

KnockDef D_006D6FC8[2] __attribute__((aligned(8))) = {
    { 3000, 1875, 6 },
    { -4000, -1875, 6 },
};

KnockDef D_006D7F78[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

KnockDef D_006DAD40[2] = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

KnockDef D_006DBC98[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

KnockDef D_006DE6A8[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

KnockDef D_006E4C78[2] __attribute__((aligned(8))) = {
    { 3000, 1875, 6 },
    { -4000, -1875, 6 },
};

KnockDef D_006FC1D8[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

KnockDef D_006FD148[2] __attribute__((aligned(8))) = {
    { 2000, 1000, 6 },
    { -2000, -1000, 6 },
};
