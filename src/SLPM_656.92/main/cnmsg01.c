/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/main/cnmsg01.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/cnmsg01.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/types.h"
typedef struct NM {             /* CCnNetMsg, 0x18 bytes */
    s32 x00;
    s32 rd;                     /* 0x04 read position */
    u8 *buf;                    /* 0x08 */
    s32 size;                   /* 0x0C bytes stored */
    s32 cap;                    /* 0x10 capacity */
    s32 x14;                    /* 0x14 cleared by CnClear / CnReadTop */
} NM;
void CngNet_MSG_ReadTop(NM *);
void CCnNetMsg_CnReadTop(NM *m);
f32 CCnNetMsg_CnReadNetTime(NM *m);

void func_001CE750(NM *m);

// src: MH1 0x002305A0
void func_001CE750(NM *m) {
    CngNet_MSG_ReadTop(m);
    m->x14 = 0;
}
