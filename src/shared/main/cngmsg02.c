/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/cngmsg02.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/g_alias.h"
#include "mh1/types.h"

typedef struct CNGMSG {
    s8 x00;
    u8 pad01[3];
    s32 rd;             /* 0x04 */
    u8 *base;           /* 0x08 */
    s32 wr;             /* 0x0C */
    s32 cap;            /* 0x10 */
} CNGMSG;

typedef struct CNGLIB {
    u8 state;           /* 0x00 last status from CnInetNetworkAveTcpPoll */
    u8 on;              /* 0x01 */
    u8 x02;             /* 0x02 */
    u8 pad03[5];
    s32 x08;            /* 0x08 */
} CNGLIB;
extern CNGLIB cng_net_lib_w;

void *memcpy(void *, const void *, int);
int CnInetNetworkAveTcpEnvSet();
int CnInetNetworkAveTcpPoll();
int mcsls_critical_error();

void CngNet_MSG_Clear(CNGMSG *m);
void CngNet_MSG_Write(CNGMSG *m, u8 *src, int n);
void CngNet_MSG_Read(CNGMSG *m, u8 *dst, int n);
u16 CngNetSwapByteU16(u16 v);
void swapb(u8 *buf, int n);


// src: MH1 0x0022C7D0
void CngNet_MSG_Read(CNGMSG *m, u8 *dst, int n) {
    if (m->wr < m->rd + n) {
        mcsls_critical_error(GV(4, 3));
    }
    memcpy(dst, m->base + m->rd, n);
    m->rd = m->rd + n;
}


// src: MH1 0x0022C850
void CngNet_MSG_ReadTop(CNGMSG *m) {
    m->rd = 0;
}


// src: MH1 0x0022C860
void CngNet_MSG_WriteU8(CNGMSG *m, u8 v) {
    u8 b = v;

    CngNet_MSG_Write(m, &b, 1);
}


// src: MH1 0x0022C890
u8 CngNet_MSG_ReadU8(CNGMSG *m) {
    u8 b;

    CngNet_MSG_Read(m, &b, 1);
    return b;
}


// src: MH1 0x0022C8C0
u32 CngNet_MSG_ReadU32(CNGMSG *m) {
    u32 v;

    CngNet_MSG_Read(m, (u8 *)&v, 4);
    return v;
}


// src: MH1 0x0022C8F0
void CngNet_MSG_WriteU16(CNGMSG *m, u16 v) {
    u16 b = v;

    CngNet_MSG_Write(m, (u8 *)&b, 2);
}


// src: MH1 0x0022C920
u16 CngNet_MSG_ReadU16(CNGMSG *m) {
    u16 v;

    CngNet_MSG_Read(m, (u8 *)&v, 2);
    return v;
}
