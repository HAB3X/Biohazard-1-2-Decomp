/* File 2: CpInet start-up, the same C as File 1's src/SLPM_654.28/main/cpinet01.c. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/cpinet01.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/types.h"

extern u8 Inet_device_change_flag[16];

extern s32 Inet_device_change_num[4];

extern s32 Inet_interface_problem_disable[4];

extern s32 Inet_interface_status[4];

int Ave_SifBindRpc();

int func_001C8C00(void);

/* likely: CpInetInitialize (high; same code as File 1's function of that name) */
// src: MH1 0x00235260
int func_001C8C00(void) {
    Inet_device_change_flag[0] = 0;
    Inet_device_change_num[0] = 0;
    Inet_interface_status[0] = 0;
    Inet_interface_problem_disable[0] = 0;
    Ave_SifBindRpc();
    return 0;
}
