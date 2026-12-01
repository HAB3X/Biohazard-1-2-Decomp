/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbsh.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/lbnet_proto.h"
#pragma readonly_strings on

typedef struct { s16 a, b, c; } CPLACE3;

typedef struct { s8 val; u8 pad[6]; } R7;

int cnLBS_LogoutLobbyServer(int arg0);

int __cnet_SendSet_Logout(void);

void _cnet_RecvFromLbs_AnswerLogOut(void);

int cnLBS_ShutDownLobbyServer(int arg0);

int __cnet_SendSet_ShutDown(void);

void _cnet_RecvFromLbs_AnswerShutDown(void);

int cnLBS_Get_ServerMessage(char *d);

void _cnet_RecvFromLbs_RequestLineCheck(void);

void __cnet_SendSet_LineCheck(void);

void _cnet_RecvFromLbs_NoticeShutDown(void);

void _cnet_RecvFromLbs_NoticeShutDownOpponent(void);

void _cnet_RecvFromLbs_NoticeMatchCancel(void);

void _cnet_RecvFromLbs_NoticeLobbyFull(void);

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

void SetSendCategory();

void SetSendResult();

void SetSendCommandLen();

void SetSendData8();

void SetSendData16();

void SetSendData32();

void SetSendStringData();

void SetSendStringData2();

void SetSendEncodeStringData();

void Write_Socket();

int lbs_encode_ex();

int write_col_numeric();


// src: MH1 0x005AE7F0
int read_col_numeric(str, n)
char *str;
int n; {
    int v = 0;
    int i;
    int d;

    for (i = 0; i < n; i++) {
        char c = *str;
        if (c >= 0x30 && c < 0x3A) {
            d = c - 0x30;
            v = v * 10;
            v += d;
        }
        str++;
    }
    return v;
}

int mmbbc_encode();
