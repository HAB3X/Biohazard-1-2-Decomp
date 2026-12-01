/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/netdev07.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/types.h"
extern u8 Search_sif[0x28];
extern u8 SifRpcWork_buf[0x20];
int sceSifCallRpc();


// src: MH1 0x00233130
int search_sif_call_rpc(int cmd) {
    int r;

    r = sceSifCallRpc(Search_sif, cmd, 0, SifRpcWork_buf, 0x40, SifRpcWork_buf, 0x40, 0, 0);
    if (r < 0) {
        return -1;
    }
    return r;
}
