// cc: mwcps2-3.0b52-030722 -O4,p
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/cpinet19.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#include "mh1/types.h"
typedef struct SEMAP { int cur, max, init, wait, attr, opt; } SEMAP;
void *memset();
int CreateSema();
extern s32 Cancel_id[3];
extern s32 Err_hno[4];
extern s32 Err_no[4];
extern s32 Fd_tbl[3];
extern s32 Inet_http_static_sema[4];
extern s32 Inet_http_thread_sema[4];


// src: MH1 0x002377F0
void CpInetHttpInitialize(void) {
    SEMAP sp;

    if (Inet_http_static_sema[0] == 0) {
        memset(&sp, 0, 0x18);
        sp.init = 1;
        sp.max = 1;
        Inet_http_static_sema[0] = CreateSema(&sp);
    }
    if (Inet_http_thread_sema[0] == 0) {
        memset(&sp, 0, 0x18);
        sp.max = 1;
        sp.init = 0;
        Inet_http_thread_sema[0] = CreateSema(&sp);
    }
    memset(Fd_tbl, 0xFF, MH2V(0xC, 0x20));
    memset(Cancel_id, 0xFF, MH2V(0xC, 0x20));
    Err_no[0] = 0;
    Err_hno[0] = 0;
}
