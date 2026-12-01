/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/netwk/cnlbsf_mh1.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbsf.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/lbnet_proto.h"
#pragma readonly_strings on

int func_005563B0(CNET_B1004 *d);

// src: MH1 0x005AAC40
int func_005563B0(CNET_B1004 *d) {
    *d = CnetSys_w.topinfo;
    return 0;
}
