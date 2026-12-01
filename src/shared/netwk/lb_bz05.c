/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/b/lb_bz05.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define CNFile D_0035E270
#include "mh1/g_alias.h"
#include "mh1/lobby_f.h"
extern char Friend_data[];
extern char tmp_friend_data[];
extern char CNFile[];

s32 tk_sw_on_ck(s32 arg0);

s32 tk_sw_new_ck(s32 arg0);


// src: MH1 0x005B25B0
void cpn_GetCNData(void) {
    memcpy(&Friend_data, &CNFile, 0x960);
    memcpy(&tmp_friend_data, &CNFile, MH2V(GV(0x960, 192), 0xC0));
}
