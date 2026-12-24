/* BOTH GAMES | game > enemies > queen leech > action_data.c */
/* The Queen Leech (enemy type 19): where the bursts of its death go off, and the tables it picks its next move from.

   Games: Both games.
   Versions: Japanese. */
#include "enemy_ai.h"

/* Eight places round the dying body (sideways, along) for the bursts on the water. */
EffectOffset D_006FB8E0[8] = {
    { 30, -170}, {-25, -150}, { 40, -130}, {-28, -160},
    {-42, -180}, { 37, -175}, {-30, -190}, { 28, -245},
};

/* The waiting step to take next, 8 choices a row; QueenLeech_ChooseStep picks one at random. Rows: 0 not reared up, no
   player near; 1 not reared up, a player near; 2 reared up, no player near; 3 reared up, a player near. */
u8 D_006FB900[4][8] = {
    {0, 0, 0, 0, 4, 4, 4, 4},
    {3, 3, 3, 3, 3, 3, 3, 3},
    {4, 4, 4, 4, 4, 4, 4, 4},
    {4, 4, 4, 4, 4, 4, 4, 0},
};

/* Sixteen choices of (action, step) for QueenLeech_PickRandomAction. A step listed more often is picked more often: 7
   wind-up strikes, 6 strikes, 2 spits and 1 rest. */
u8 D_006FB920[16][4] = {
    {2, 0}, {2, 0}, {2, 0}, {2, 0},
    {2, 0}, {2, 0}, {2, 0}, {2, 1},
    {2, 1}, {2, 1}, {2, 1}, {2, 1},
    {2, 1}, {2, 2}, {2, 2}, {1, 0, 0, 1},
};
