/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z148.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define fixed_bd D_0023B834
#define fixed_bl D_0023B830
#include "mh1/lobby_a.h"
extern s32 fixed_bd;
extern s32 fixed_bl;
extern char fixed_tl[];
extern char fixed_td[];


// src: MH1 0x005ED350
s32 inflate_trees_fixed(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    (*(int *)arg0) = fixed_bl;
    (*(int *)arg1) = fixed_bd;
    (*(int *)arg2) = (int)&fixed_tl;
    (*(int *)arg3) = (int)&fixed_td;
    return 0;
}
