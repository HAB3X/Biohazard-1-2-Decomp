/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > cnlbsh.c */
/* NETWK.BIN: how the lobby client builds and reads its messages to and from the lobby server (each one a "packet": a
   12-byte header, then its data), and the server's answers and notices for logging out, shutting down, a cancelled
   match and a full lobby. Start at SetSendCommand, which begins nearly every message the game sends. A request runs in
   a request slot (one of a few places the client keeps a waiting request) and its answer goes to a callback (a function
   the caller handed over to be told the result).

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbsh.c.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"

/* Asks the lobby server to log the player out; cb hears the answer. Answers the request's slot, or -1 when no slot is
   free. Runs in the steps that leave the lobby (ConnectionEnded_RunLeaveSteps).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AD7E0
int cnLBS_LogoutLobbyServer(int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendSet_Logout();
        return slot;
    }
    return -1;
}

/* Handles the server's answer to the log-out request (0x6002): 0 for the callback when it went through, else -1 and the
   server's message is kept. Runs when that answer arrives (the lobby's command table, gLobbyCmdHandler, calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AD8A0 (same shape as _cnet_RecvFromLbs_AnswerShutDown)
void _cnet_RecvFromLbs_AnswerLogOut(void) {
    CNET_RES res;

    /* Only an answer (category 2) counts; result 0 is "done". */
    if (CnetSys_w.rcat == 2) {
        if (CnetSys_w.rres == 0) {
            res.val = 0;
        } else {
            res.val = -1;
            __cnet_Recv_ServerMessage();
        }
        __cnetSub_Return_BgProcess(CNET_RES_PASS(res), 1, 0);
    }
}

/* The server's answer to the request to close the connection (command 0x6006), as _cnet_RecvFromLbs_AnswerLogOut does
   it: the request's function hears 0 when it went through, else -1, with the server's message kept. Runs when that
   answer arrives, while the game leaves the lobby after the connection was lost (Lobby_RequestShutDown sends the
   request).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AD9C0
void _cnet_RecvFromLbs_AnswerShutDown(void) {
    CNET_RES res;

    if (CnetSys_w.rcat == 2) {
        if (CnetSys_w.rres == 0) {
            res.val = 0;
        } else {
            res.val = -1;
            __cnet_Recv_ServerMessage();
        }
        __cnetSub_Return_BgProcess(CNET_RES_PASS(res), 1, 0);
    }
}

/* The server says it is shutting down: keeps its message and raises event 2, whose handler (flag_server_notice_1) has
   the lobby show the notice. Runs when that notice arrives.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 0x005ADAC0
void _cnet_RecvFromLbs_NoticeShutDown(void) {
    __cnet_Recv_ServerMessage();
    _cnetEvent_JumpCallBack(2, 0);
}

/* _cnet_RecvFromLbs_NoticeShutDownOpponent: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server says another player was cut off (notice 0x6004): raises event 6; on the game start screen its handler
   marks the start failed. Runs when that notice arrives.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ADAF0
void _cnet_RecvFromLbs_NoticeShutDownOpponent(void) {
    _cnetEvent_JumpCallBack(6, 0);
}

/* The server cancels the match being set up: keeps its message and raises event 7; on the game start screen its handler
   (mark_mode5_notice_state2) marks the start failed. Runs when that notice arrives.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ADB00
void _cnet_RecvFromLbs_NoticeMatchCancel(void) {
    __cnet_Recv_ServerMessage();
    _cnetEvent_JumpCallBack(7, 0);
}

/* The server says the lobby is full: keeps its message and raises event 8, whose handler (flag_server_notice_2) has the
   lobby show the notice. Runs when that notice arrives.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ADB30
void _cnet_RecvFromLbs_NoticeLobbyFull(void) {
    __cnet_Recv_ServerMessage();
    _cnetEvent_JumpCallBack(8, 0);
}

/* Sets the category byte of the message being built (w): 2 makes it an answer, as SetSendCommand reads it. Runs when
   the game answers the server's challenge as it connects (LobbyConnect_StepAnswerChallenge).
   Name: from Monster Hunter 1's symbols.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AE070
void SetSendCategory(w, v)
SEND_WORK *w;
s8 v; {
    w->cat = v;
}

/* Adds a text of len bytes to the message being built (w is the message being built (send_work for nearly every
   message).): first its length plus 2, then the total of its plain bytes (so the server can check it), then the text
   scrambled with lbs_encode_ex, so it cannot be read on the line. The scrambling uses the message's order number and
   the number the server sent at login. Runs for every text the game sends (room names, passwords, chat lines, mails).
   Name: from Monster Hunter 1's symbols.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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

/* The same code as SetSendStringData2 under its other name: adds len bytes of text, scrambled, after their length and
   total. Runs for the login password and the personal details (name, post code, address, telephone, mail address).
   Name: from Monster Hunter 1's symbols.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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

/* Sends the message w has built to the lobby server: the 12-byte header and then its data (as many bytes as w's total
   says). Runs at the end of every message the game sends.
   Name: from Monster Hunter 1's symbols.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AE300
void Write_Socket(w)
SEND_WORK *w; {
    CpInetTcpSend(CnetSys_w.sock, &w->magic, (s16)(w->total + 0xC));
}

/* cnLBS_Set_RoomRuleFinish: cnLBS_ stands for lobby server request.
   Tells the server a new room's rules are all sent; cb hears the answer. Answers the request's slot, or -1 when no slot
   is free. Runs at the end of setting up a room (__cnet_bgProg_RoomSetRule).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A53E0 (same shape as cnLBS_LogoutLobbyServer)
int cnLBS_Set_RoomRuleFinish(int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_RoomSetFinish();
        return slot;
    }
    return -1;
}

/* Copies the text message in the packet just received into CnetSys_w.srvmsg, cleared first. Runs for the notices above
   and when the lobby screens read a server message.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ADCE0
void __cnet_Recv_ServerMessage(void) {
    memset(CnetSys_w.srvmsg, 0, sizeof(CnetSys_w.srvmsg));
    GetRecvDataOption3(CnetSys_w.srvmsg, sizeof(CnetSys_w.srvmsg), recv_work);
}

/* Starts a new message in w for command cmd: clears its data, looks up the command's two code bytes and its category in
   the command tables, and gives it an order number. An answer (category 2) takes the number of the request it answers;
   anything else takes the next number of the game's own count. Gives back the game's own count as it now stands (for an
   answer, that is not the number the answer carries). Runs first for nearly every message the game sends.
   Name: from Monster Hunter 1's symbols.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ADEE0
u16 SetSendCommand(w, cmd)
SEND_WORK *w;
int cmd; {
    int c;

    /* Clear the data and look up the command's code bytes and category. */
    memset(w->data, 0, sizeof(w->data));
    c = cmd & 0xFFFF;
    w->cmd_h = lbs_command_tbl_h[c];
    w->cmd_l = lbs_command_tbl_l[c];
    w->cat = lbs_category_tbl[c];
    w->total = 0;
    w->len = 0;
    /* 0x81 is the first byte of every message, its mark. */
    w->magic = 0x81;
    /* An answer repeats the request's number; anything else counts on by one. */
    if (w->cat == 2) {
        send_work.seq_h = recv_header[6];
        send_work.seq_l = recv_header[7];
    } else {
        seq_no++;
        w->seq_h = (int)seq_no >> 8;
        w->seq_l = seq_no;
    }
    /* The header's last four bytes are fixed: a 0, then three 0xFF bytes (the code sets them out of order). */
    w->x0D = 0xFF;
    w->x0E = 0xFF;
    w->x0F = 0xFF;
    w->x0C = 0;
    return seq_no;
}

/* Scrambles len bytes from in into out, so they cannot be read on the line. Each byte is mixed twice with XOR (a
   bit-by-bit flip wherever the mixing byte has a 1): once with a letter of the 8-letter key text encrypt_str, and once
   with one sum: extra plus the low byte of key plus the byte's place. Gives back the total of the plain bytes (kept to
   15 bits) for the server to check, or -1 when either place is missing. Runs whenever a text goes into a message (and
   for the lobby's web page requests: http_test_13).
   Name: from Monster Hunter 1's symbols.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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

    if (out == 0 || in == 0) {
        return -1;
    }
    for (i = 0; i < len; i++) {
        c = *in;
        *out = c ^ encrypt_str[i & 7] ^ (extra + ((key & 0xFF) + i));
        sum += c;
        in++;
        out++;
    }
    return sum & 0x7FFF;
}

/* Reads one byte from the message just received into dst. Runs from many readers: the player count and side of a game,
   the room's rule count and its name and password permissions.
   Name: from Monster Hunter 1's symbols.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ADD20
void __cnet_Recv_Byte(dst)
void *dst; {
    GetRecvData8(dst, recv_work);
}

/* Reads two 2-byte numbers from the message just received, the first into first and the second into second. Runs when a
   room's time left arrives (_cnet_RecvFromLbs_AnswerRoomRestTime).
   Name: from Monster Hunter 1's symbols.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ADE10
void __cnet_Recv_WordWord(first, second)
void *first;
void *second; {
    GetRecvData16(second, GetRecvData16(first, recv_work));
}

/* Reads a 2-byte number into first, then a 4-byte number into second, from the message just received. Runs when a
   room's properties arrive (_cnet_RecvFromLbs_BothRoomProperty).
   Name: from Monster Hunter 1's symbols.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ADE50
void __cnet_Recv_WordLong(first, second)
void *first;
void *second; {
    GetRecvData32(second, GetRecvData16(first, recv_work));
}

/* Reads a 2-byte number into first, then one byte into second, from the message just received. Runs when the server
   says whether a room has a password (_cnet_RecvFromLbs_BothRoomPasswordInfo).
   Name: from Monster Hunter 1's symbols.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ADDD0 (same shape as __cnet_Recv_WordLong)
void __cnet_Recv_WordByte(first, second)
void *first;
void *second; {
    GetRecvData8(second, GetRecvData16(first, recv_work));
}
