/* FILE 1 ONLY | game > enemies > zombie > zombie_shape_lists_f1.c */
/* The zombie's hit shapes and shadows, which Zombie_Init picks from. It also reads the third shape (D_006DFD50) and the
   fifth and sixth shadows (D_006E0460), which are in menus/in_game/game_ptr_tables_f1.c right after these. */
#include "common.h"
#include "zombie_shape_lists_f1_decls.h"

void *gZombieHitShapes[2] = { D_006DFC80, D_006DFCD0 };
void *gZombieShadows[4] = { D_006E02D0, D_006E0310, D_006E0350, D_006E0390 };
