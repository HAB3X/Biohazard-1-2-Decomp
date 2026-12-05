/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbsh.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/lbnet_proto.h"
#pragma readonly_strings on

typedef struct { s16 a, b, c; } CPLACE3;

typedef struct { s8 val; u8 pad[6]; } R7;

// src: MH1 0x005AD7E0
int cnLBS_LogoutLobbyServer(int arg0) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg0);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendSet_Logout();
        return slot;
    }
    return -1;
}

int __cnet_SendSet_Logout(void);


// src: MH1 0x005AD8A0
void _cnet_RecvFromLbs_AnswerLogOut(void) {
    CNET_RES res;

    if (CnetSys_w.rcat == 2) {
        if (CnetSys_w.rres == 0) {
            res.val = 0;
        } else {
            res.val = -1;
            __cnet_Recv_ServerMessage(CnetSys_w.rcat);
        }
        __cnetSub_Return_BgProcess(res, 1, 0);
    }
}

int cnLBS_ShutDownLobbyServer(int arg0);

int __cnet_SendSet_ShutDown(void);

void _cnet_RecvFromLbs_AnswerShutDown(void);

int cnLBS_Get_ServerMessage(char *d);

void _cnet_RecvFromLbs_RequestLineCheck(void);

void __cnet_SendSet_LineCheck(void);


// src: MH1 0x005ADAC0
void _cnet_RecvFromLbs_NoticeShutDown(void) {
    __cnet_Recv_ServerMessage();
    CNEVT(2, 2);
}


// src: MH1 0x005ADAF0
void _cnet_RecvFromLbs_NoticeShutDownOpponent(void) {
    _cnetEvent_JumpCallBack(6, 0);
}


// src: MH1 0x005ADB00
void _cnet_RecvFromLbs_NoticeMatchCancel(void) {
    __cnet_Recv_ServerMessage();
    CNEVT(7, 6);
}


// src: MH1 0x005ADB30
void _cnet_RecvFromLbs_NoticeLobbyFull(void) {
    __cnet_Recv_ServerMessage();
    CNEVT(8, 7);
}

int GetRecvData8();

int GetRecvData16();

int GetRecvData32();

int GetRecvDataString();

int GetRecvDataOption();

int GetRecvDataOption3();

void __cnet_Recv_ServerMessage(void);

void __cnet_Recv_Byte();

void __cnet_Recv_Word();

void __cnet_Recv_Long();

void __cnet_Recv_ByteString();

void __cnet_Recv_ByteByte();

void __cnet_Recv_WordByte();

void __cnet_Recv_WordWord();

void __cnet_Recv_WordLong();

void __cnet_Recv_ByteByteString();

u16 SetSendCommand();

void Mcs_SetSendCommand();


// src: MH1 0x005AE070
void SetSendCategory(w, v)
SEND_WORK *w;
s8 v; {
    w->cat = v;
}

void SetSendResult();

void SetSendCommandLen();

void SetSendData8();

void SetSendData16();

void SetSendData32();

void SetSendStringData();


// src: MH1 0x005AE1C0
void SetSendStringData2(w, src, len)
SEND_WORK *w;
char *src;
int len; {
    char buf[0x108];
    int n;

    n = lbs_encode_ex(buf, src, (((w->seq_h << 8) & 0xFFFF) + w->seq_l) & 0xFFFF, len & 0xFFFF, CnetSys_w.xfee);
    SetSendData16(w, ((u16)len + 2) & 0xFFFF);
    SetSendData16(w, n & 0xFFFF);
    SetSendStringData(w, buf, len);
}


// src: MH1 0x005AE260
void SetSendEncodeStringData(w, src, len)
SEND_WORK *w;
char *src;
int len; {
    char buf[0x108];
    int n;

    n = lbs_encode_ex(buf, src, (((w->seq_h << 8) & 0xFFFF) + w->seq_l) & 0xFFFF, len & 0xFFFF, CnetSys_w.xfee);
    SetSendData16(w, ((u16)len + 2) & 0xFFFF);
    SetSendData16(w, n & 0xFFFF);
    SetSendStringData(w, buf, len);
}


// src: MH1 0x005AE300
void Write_Socket(w)
u16 *w; {
    CpInetTcpSend(CnetSys_w.sock, (u8 *)w + 4, (*w + 0xC) << 16 >> 16);
}

int lbs_encode_ex();

int write_col_numeric();

int read_col_numeric();

int mmbbc_encode();
