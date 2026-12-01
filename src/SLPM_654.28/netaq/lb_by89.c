/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/b/lb_by89.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define XM_lbShop lbShop
#include "mh1/lobby_s.h"
#include "mh1/lbsys_g.h"


// src: MH1 0x00536710
void Lb_shop_init(void) {
    memset(&lbShop, 0, LBSHOP_SIZE);
}
