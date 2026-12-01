/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbsh.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define encrypt_str D_0023B810
#define seq_no D_0023C054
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


// src: MH1 0x005ADCE0
void __cnet_Recv_ServerMessage(void) {
    memset(CnetSys_w.srvmsg, 0, 0x300);
    GetRecvDataOption3(CnetSys_w.srvmsg, 0x300, recv_work);
}

void __cnet_Recv_Byte();

void __cnet_Recv_Word();

void __cnet_Recv_Long();

void __cnet_Recv_ByteString();

void __cnet_Recv_ByteByte();

void __cnet_Recv_WordByte();

void __cnet_Recv_WordWord();

void __cnet_Recv_WordLong();

void __cnet_Recv_ByteByteString();


// src: MH1 0x005ADEE0
u16 SetSendCommand(w, cmd)
SEND_WORK *w;
int cmd; {
    int c;

    memset(w->data, 0, 0x300);
    c = cmd & 0xFFFF;
    w->cmd_h = lbs_command_tbl_h[c];
    w->cmd_l = lbs_command_tbl_l[c];
    w->cat = lbs_category_tbl[c];
    w->total = 0;
    w->len = 0;
    w->magic = 0x81;
    if (w->cat == 2) {
        send_work.seq_h = recv_header[6];
        send_work.seq_l = recv_header[7];
    } else {
        seq_no++;
        w->seq_h = (int)seq_no >> 8;
        w->seq_l = seq_no;
    }
    w->x0D = 0xFF;
    w->x0E = 0xFF;
    w->x0F = 0xFF;
    w->x0C = 0;
    return seq_no;
}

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


// src: MH1 0x005AE320
int lbs_encode_ex(out, in, key, len, extra)
u8 *out;
u8 *in;
int key;
int len;
int extra; {
    u8 c;
    int i;
    int sum = 0;

    if (out == 0 || in == 0) return -1;
    for (i = 0; i < len; i++) {
        c = *in;
        *out = c ^ encrypt_str[i & 7] ^ (extra + ((key & 0xFF) + i));
        sum += c;
        in++;
        out++;
    }
    return sum & 0x7FFF;
}

int write_col_numeric();

int read_col_numeric();

int mmbbc_encode();
