/* FILE 2 ONLY | engine > starting up > enemy_step_lists_f2.c */
/* Lists of enemy step functions the game program uses but File 2 keeps in the main program, because they are small.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "enemy_step_lists_f2_decls.h"

/* The way a monster faces at each of the four fixed spots of its room (player_28_f2.c). A whole turn is 0x10000. */
s16 D_249AC8[4] = { -0x4000, 0, 0, 0x4000 };

/* The same monster's steps for its actions 3 and 4 (player_30_f2.c). */
void (*D_249AD0[2])() = { func_005D7A70, func_005D7B00 };
void (*D_249AD8[1])() = { func_005D7CB0 };

/* Four small numbers no code uses. */
u8 D_00249ADC[4] = { 3, 5, 0, 0 };

/* An action's two steps of the alpha hunter (alpha_hunter_f2.c). */
void (*jtbl_249B48[2])() = { func_005EFB90, func_005EFCD0 };

/* The severed arms' steps: the attack, being hurt (one step), being dead (one step) and being put away. */
void (*gSeveredArmsAttackSteps[2])() = { func_006CB1F0, func_006CB3E0 };
void (*D_0024A250[4])() = { func_006CB800, func_006CB900, func_006CB930, func_006CB930 };
