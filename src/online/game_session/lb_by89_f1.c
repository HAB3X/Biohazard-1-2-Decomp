/* FILE 1 JP/US ONLY | online > game session > lb_by89_f1.c */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/b/lb_by89.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names. Everything else of MH1's file is a declaration here.
   Games: File 1 JP/US only.
   Versions: Japanese. */
#include "capcom/lobby_s.h"
#include "capcom/lbsys_g.h"


/* Lb_shop_init: wipes the record of the four players of an online game before a new game is set up (Lb: lobby code from
   Monster Hunter). The name is Monster Hunter's, where this memory (lbShop) belongs to the lobby's shop; Outbreak keeps
   the game's four players there (aq_shop.h). Runs when the lobby hands a room's players over to the game about to start
   (Match_TakeRoomMembers calls it by its address, func_823FD0).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 only.
   Versions: Japanese; File 1's USA release has it too.
   Not in the PAL release. */
// src: MH1 0x00536710
void Lb_shop_init(void) {
#ifdef VERSION_F1_US
    memset(&lbShop, 0, 0xB0);           /* four slots with 16-byte user ids */
#else
    memset(&lbShop, 0, LBSHOP_SIZE);
#endif
}
