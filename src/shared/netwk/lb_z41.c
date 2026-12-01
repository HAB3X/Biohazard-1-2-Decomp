/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z41.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define ParseArg D_0023C080
#define ParseReq D_0023C088
#define ParseRet D_0023C07C
#include "mh1/lobby_f.h"
extern s32 ParseArg;
extern s32 ParseRet;
extern u8 ParseReq;


// src: MH1 0x005D93C0
void BsParseStart(s32 arg0) {
    if (ParseReq == 0) {
        parsetag_ready();
        ParseArg = arg0;
        ParseReq = 1U;
        ParseRet = 0;
    }
}
