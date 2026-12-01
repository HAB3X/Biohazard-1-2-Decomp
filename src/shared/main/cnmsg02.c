/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/cnmsg02.c.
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
extern s32 _mcs_sock;
extern u8 _mcs_recv_buff[];
extern NM mcs_recv_buff;
extern u8 mcsls_w[];
int CpInetTcpRecv();
void CngNet_MSG_Init();
void CngNet_MSG_Clear(NM *);
void CngNet_MSG_ReadTop(NM *);
int CngNet_MSG_Write();
int CngNet_MSG_Read();
int CngNet_MSG_WriteU16();
int CngNet_MSG_WriteU8();
void CngNet_MSG_WriteFloat32(NM *, f32);
int CngNet_MSG_ReadU16();
int CngNet_MSG_ReadU8();
f32 CngNet_MSG_ReadFloat32(NM *);
int CngNet_MSGBOB_ReadU16();
int CCnNetMsgBob_CnReadU16(void *);
int CCnNetMsg_CnReadU8(void *);
int CCnNetMsgBob_CnReadU8(void *);
void CCnNetMsgBob_Construct(void *, void *);
void *memcpy(void *, void *, u32);
void *memmove(void *, void *, u32);
void mcsls_critical_error(int);
void tmplCCnNetMsg_CnClear(NM *, void *, int);
void CCnNetMsg_CnClear(NM *);
void CCnNetMsg_CnShareMSGDAT(void *, void *);
int CpInetTcpSelect2();
int CCnNetMsg_CnGetReadSize(NM *);
int CCnNetMsg_CnRead();
int CnInetCheckMcsPacket2(void *msg, s32 *len);
void CCnNetMsg_CnPurgeData(NM *, int);
extern u8 m_bTimerInitialized;
extern s32 old_time;
extern f32 total_time;

// src: MH1 0x002306C0
void CCnNetMsg_CnReadSeek(NM *m, int n) {
    if (m->size < m->rd + n) {
        mcsls_critical_error(1);
    } else {
        m->rd = m->rd + n;
    }
}
int CCnNetMsgBob_CnGetReadSize(NM *);
