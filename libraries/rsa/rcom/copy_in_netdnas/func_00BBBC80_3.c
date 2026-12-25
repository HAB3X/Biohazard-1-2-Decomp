// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BBBC80_3.c */
/* netdnas: works out a memory-scrambling plan. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Works out a mixing plan from a 32-bit number for the DNAS check's memory scrambling (it scrambles and unscrambles
   stretches of the program's memory in several mixing steps). The plan keeps seven step numbers, each 0 to 7, in the
   number's lower 28 bits (one per 4 bits), and puts the count of steps to run (1 to 7; 5 when the number gives 0) in
   the top 4 bits. open-bn's copy of the DNAS code has the same routine; its scramble and unscramble routines then run
   that many steps, each picking one of its mixing routines by the step number. Out: the plan. One of four identical
   copies in this program.
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBBC80.c func_00BBBC80
s32 func_00742968(s32 selection) {
    return wordTransformSchedule(selection);
}
