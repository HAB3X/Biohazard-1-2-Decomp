/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > net_login.c */
/* NETWK.BIN: the lobby server's messages while the player logs in: the account's user IDs, the end of the login, the
   top information (the news the lobby shows at its start) and a warning to the player. The login runs as burst job 0
   (CnetSys_w.burst[0]: a request that takes several messages); its callback (the function that asked for it) hears an
   event number for each part: 1 the user IDs came, 4 a warning came, 0 the login is over. A long message comes in parts
   of up to 0x600 (1,536) bytes, gathered in a buffer (CnetSys_w.xff8, size xff4, xff0 bytes so far) until the last.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_login.c.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "capcom/lbnet_proto.h"
#include "net_login_decls.h"

/* What 0x614C's answer holds: the top information and who sees it. */
typedef struct {
    u8 level;                       /* 0x0: which players are shown it (check_top_information_level) */
    u8 unk1[3];
    char text[0x1000];              /* 0x4 */
} NetLoginInfo;

/* What the server's 0x6105 holds: a warning to the player and how serious it is. */
typedef struct {
    u8 level;                       /* 0x0: how serious (MH1 tests it with check_warning_level) */
    u16 unk2;                       /* 0x2 */
    char text[0x1000];              /* 0x4 */
} NetLoginNotice;


/* _cnet_RecvFromLbs_NoticeUserId: _cnet_RecvFromLbs_ stands for message from the lobby server.
   Handles the server's notice 0x6131, the account's user IDs and handles (the names other players see): reads them and
   gives event 1 to the login's callback. Ignored when no login is running. Runs when that notice arrives (the lobby's
   command table, gLobbyCmdHandler).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007072D0
// src: MH1 0x005AA690
void _cnet_RecvFromLbs_NoticeUserId(void) {
    CNET_RES res;

    if (CnetSys_w.burst[0].state != 0) {
        __cnet_Recv_UserIDandHandle();
        res.val = 0;
        res.id = 1;
        CnetSys_w.burst[0].cb(res, &res);
    }
}

/* Handles the server's news that the login is over (command 0x6104): ends the login job (__cnet_Login_Return), when one
   is running, so the login screens move on to the connection step. Runs when that message arrives (the lobby's table of
   message readers calls it).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00707730
void LobbyNotify_LoginDone(void) {
    if (CnetSys_w.burst[0].state != 0) {
        __cnet_Login_Return();
    }
}

/* __cnet_Login_Return: __cnet_ stands for lobby client.
   Ends the login job and gives event 0 to its callback, when a login is running. Runs for notice 0x6104.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00707C30
// src: MH1 0x005AADE0
void __cnet_Login_Return(void) {
    CNET_RES res;

    if (CnetSys_w.burst[0].state != 0) {
        res.val = 0;
        CnetSys_w.burst[0].state = 0;
        res.id = 0;
        CnetSys_w.burst[0].x21 = 0;
        CnetSys_w.burst[0].cb(res, &res);
    }
}

/* _cnet_RecvFromLbs_AnswerTopInformation: _cnet_RecvFromLbs_ stands for message from the lobby server.
   Handles the server's answer with the top information (command 0x614C; the news notice shown after the login). The
   answer can come in parts of up to 0x600 bytes (1,536): each part is added to the gathering space (the login buffer:
   CnetSys_w.xff0 counts the bytes so far, xff4 is the space's size, 4,096 bytes). When the last part is in, it reads
   which players are shown the notice (a byte; check_top_information_level tests it) and its text (up to 4,096 bytes).
   Then, or when the answer reports an error, the code that asked hears the result. Runs when that message arrives (the
   lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void _cnet_RecvFromLbs_AnswerTopInformation(void) {
    NetLoginInfo *info;
    u16 n;
    s32 len;
    int r;

    if (CnetSys_w.rres == 0) {
        /* More parts follow: this one is a full 0x600 bytes; the last one is what is left of the length in the header.
           */
        if ((u32)CnetSys_w.rlen >= 2) {
            n = 0x600;
        } else {
            n = recv_header[4] << 8;
            n += recv_header[5];
            n -= CnetSys_w.xff0;
        }
        /* Never past the buffer's end (one byte is kept free). */
        if ((u32)(CnetSys_w.xff4 - CnetSys_w.xff0) <= n) {
            n = CnetSys_w.xff4 - CnetSys_w.xff0 - 1;
        }
        len = n;
        memcpy(CnetSys_w.xff8 + CnetSys_w.xff0, recv_work, len);
        CnetSys_w.xff0 += len;
        /* Not the last part yet: wait for the next. */
        if (CnetSys_w.rlen != 1) {
            return;
        }
        /* The last part is in: read the whole notice from the start of the gathered message. */
        info = (NetLoginInfo *)&CnetSys_w.topinfo;
        r = GetRecvData8(&info->level, (u8 *)&CnetSys_w.loginbuf);
        GetRecvDataString(info->text, r);
    }
    _cnet_Return_CallBack(0);
}

/* _cnet_RecvFromLbs_RequestWarningMessage: _cnet_RecvFromLbs_ stands for message from the lobby server.
   Handles the server's warning to the player during the login (command 0x6105; for example, maintenance coming):
   gathers its parts as _cnet_RecvFromLbs_AnswerTopInformation does and, when the last is in, reads how serious it is (a
   byte), a 2-byte number (not known yet) and two texts (the second written over the first). Then it passes the login
   job's function news 4, and the login warning screen shows it. Ignored when no login is running. Runs when that
   message arrives (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Code note: n is built in three statements; as one expression the original's registers come out different.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void _cnet_RecvFromLbs_RequestWarningMessage(void) {
    NetLoginNotice *notice;
    u16 n;
    s32 len;
    int r;
    CNET_RES res;

    if (CnetSys_w.burst[0].state != 0) {
        /* The part's length, as above. */
        if ((u32)CnetSys_w.rlen >= 2) {
            n = 0x600;
        } else {
            n = recv_header[4] << 8;
            n += recv_header[5];
            n -= CnetSys_w.xff0;
        }
        if ((u32)(CnetSys_w.xff4 - CnetSys_w.xff0) <= n) {
            n = CnetSys_w.xff4 - CnetSys_w.xff0 - 1;
        }
        len = n;
        memcpy(CnetSys_w.xff8 + CnetSys_w.xff0, recv_work, len);
        CnetSys_w.xff0 += len;
        /* The last part: read the whole warning. */
        if (CnetSys_w.rlen == 1) {
            notice = (NetLoginNotice *)&CnetSys_w.warnmsg;
            r = GetRecvData8(&notice->level, (u8 *)&CnetSys_w.loginbuf);
            r = GetRecvData16(&notice->unk2, r);
            r = GetRecvDataString(notice->text, r);
            GetRecvDataString(notice->text, r);
            res.val = 0;
            res.id = 4;
            CnetSys_w.burst[0].cb(res, &res);
        }
    }
}
