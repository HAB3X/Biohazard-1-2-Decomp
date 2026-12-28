/* FILE 1 ONLY | game > enemies > zombie > zombie_choose_by_home_f1.c */
/* Zombie (type 1), File 1 only: Zombie_ChooseStepByHomeDistance chooses between idling and going home by how far
   the zombie is from home. It is a NON_MATCHING draft.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "zombie_f1.h"
#include "game_enemies_zombie_types.h"
#include "enums/act_zombie.h"
#ifdef NON_MATCHING

/* Not rebuilt exactly yet: the length is right, but 8 machine words come out in another order (the sums that turn
   whole numbers into decimals). */
typedef struct {
    u8 pad0[0xBA0];
    u8 unkBA0; /* 0xBA0 */
    u8 padBA1[6];
    u8 home;   /* 0xBA7 */
} HomeView;

/* Hands back the number it is given. Zombie_ChooseStepByHomeDistance passes the home circle's numbers through it.
   Code note: written as the original seems to do; the rebuilt program still differs (see the note above).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline f32 Identity_F32(f32 x) {
    return x;
}

#endif
