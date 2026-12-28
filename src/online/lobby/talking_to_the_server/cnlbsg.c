/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > cnlbsg.c */
/* NETWK.BIN: more of the lobby client, the code that talks to the lobby server (the computer that runs the online
   lobby). Words used here:
     - each message starts with its command number (0x6101 and the like; include/capcom/lobby_cmd.h lists them), then
       its data. Each message the game sends also gets an order number (SetSendCommand counts them), so its answer can
       be matched to it.
     - a request is a message that waits for an answer; it holds one of 128 request slots until then, with the
       function the asker gave (its callback), which hears the answer. Other messages from the server are news (a
       "notice"): each raises an event, a number the lobby screens listen for (LobbyLogin_RunStep says which screen
       code hears each number; a number with no listener is dropped).
     - a burst job is a job of several messages, run a step at a time, one step each frame (30 a second): the login is
       job 0, reading the game's information job 7, reading the player's record job 8.
     - the category of a received message: 2 is an answer, 0x10 (16) is news.
   What is here:
     - the login: the key and password pair, the first data, the user id, the echo (a packet the server sends back, to
       time the line) and "login finished".
     - chat: messages and binary data (data that is not text) to everyone or to one user (cnLBS_Get_ChatMessage,
       cnLBS_Get_ChatBinary).
     - the player's record: its header, its data and its text.
     - patches (updates to the game's online code that the server sends at login): the start notice, the parts and
       the end (cnLBS_Get_PatchInformation).
     - changing the player's personal details (__cnet_SendReq_PersonalDataChange).
     - games: joining, sides, the game rule, the game's code, the game server's address and the start
       (cnLBS_MatchStart).
     - the request slots (__cnetSub_Run_BgProcess runs them each frame; _cnet_Return_CallBack ends one).

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbsg.c.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "common.h"
#include "capcom/lbnet_proto.h"
#include "netwk_ver.h"
#include "lobby_talking_to_the_server_types.h"
#include "cnlbsg_decls.h"
#include "capcom/lobby_cmd.h"

/* __cnet_SendSet_ConnectionPair: __cnet_ stands for lobby client.
   Answers the server's request for the login key (command 0x6101) with the key and the password of the login. The key
   goes as a 10-character code made from the key and this message's order number (mmbbc_encode), so it is different each
   time; the password goes scrambled (SetSendEncodeStringData). Runs early in the login, when the server asks for the
   key.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AB430
void __cnet_SendSet_ConnectionPair(void) {
    char code[16];

    SetSendCommand(&send_work, LOBBY_CMD_CONNECTION_PAIR);
    mmbbc_encode(code, CnetSys_w.login.key, (((send_work.seq_h << 8) & 0xFFFF) + send_work.seq_l) & 0xFFFF);
    SetSendData16(&send_work, 0xA);
    SetSendStringData(&send_work, code, 0xA);
    SetSendEncodeStringData(&send_work, CnetSys_w.login.pass, strlen(CnetSys_w.login.pass) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Tells the server that the login is done (command 0x6141), so the player moves on from the login screens into the
   lobby. Runs at the end of the login (cnLBS_Send_LoginFinish).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AB680
void __cnet_SendSet_LoginFinish(void) {
    SetSendCommand(&send_work, LOBBY_CMD_LOGIN_FINISH);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* __cnet_SendSet_TelephoneNumber: __cnet_ stands for lobby client.
   Answers the server's request (command 0x6102) with the telephone number from the login settings (the online service's
   accounts were tied to a telephone line). Runs during the login, when the server asks.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AB6C0
void __cnet_SendSet_TelephoneNumber(void) {
    SetSendCommand(&send_work, LOBBY_CMD_TELEPHONE_NUMBER);
    SetSendStringData2(&send_work, CnetSys_w.login.tel, strlen(CnetSys_w.login.tel) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Saves the player's short profile on the server (command 0x6190): len bytes of data, scrambled. Gives back the
   message's order number. Runs when the game saves the profile (cnLBS_Send_UserMiniData, File 2's
   PersonalData_RequestSendF2).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AB720
int __cnet_SendSet_MiniDataRegist(int data, int len) {
    int seq = SetSendCommand(&send_work, LOBBY_CMD_MINI_DATA_REGIST) & 0xFFFF;
    SetSendStringData2(&send_work, data, len);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* __cnet_SendReq_EchoPacket: __cnet_SendReq_ stands for request to the lobby server.
   Sends an echo (command 0x600E): a test message the server sends straight back, holding the text "0". It first sets
   the receive counter to 0, so the time until the echo returns can be read from it. Runs during the login, when the
   game times the line.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AB7A0
void __cnet_SendReq_EchoPacket(void) {
    CnetSys_w.rcnt = 0;
    SetSendCommand(&send_work, LOBBY_CMD_ECHO);
    SetSendStringData2(&send_work, D_005F2E20 /* "0" */, 1);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}


/* Reads the accounts the server lists for this player, 3 at most: for each, its id (8 bytes), its handle (16 bytes; the
   name others see) and its short profile (240 bytes). Always gives back 0. Runs when the server sends the list during
   the login (_cnet_RecvFromLbs_NoticeUserId), before the player picks an account.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 NetLogin_ReadCharas
int __cnet_Recv_UserIDandHandle(void) {
    u8 n;
    int i;
    int p;

    memset(CnetSys_w.login_users, 0, sizeof(CnetSys_w.login_users));
    p = GetRecvData8(&n, recv_work);
    if (n > 3) {
        n = 3;
    }
    CnetSys_w.n_login_user = n;
    for (i = 0; i < n; i++) {
        p = GetRecvDataOption3(CnetSys_w.login_users[i].id, 8, p);
        p = GetRecvDataOption3(CnetSys_w.login_users[i].handle, 0x10, p);
        p = GetRecvDataOption3(CnetSys_w.login_users[i].mini, 0xF0, p);
    }
    return 0;
}

/* _cnet_RecvFromLbs_AnswerPersonalDataChange: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server's answer to changing the player's personal details (name, address, telephone and the like; command
   0x6181): passes the result back to the code that asked. Runs when that message arrives (the lobby's table of message
   readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void _cnet_RecvFromLbs_AnswerPersonalDataChange(void) {
    _cnet_Return_CallBack(0);
}

/* Signs the player up for the game about to start in their room (enter 1), or takes the sign-up back (enter 0). The
   function cb hears the server's answer. Gives back the number of the waiting request, or -1 when all 128 are in use.
   Runs when the player says yes or no to the game on the room screens.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
int Lobby_AskMatchEntry(int enter, int cb) {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_MatchEntry(enter);
        return slot;
    }
    return -1;
}

/* _cnet_RecvFromLbs_MatchBattleCode: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The answer with the game's code (command 0x6915; a text the game servers use to tell games apart): keeps the text in
   the game's information, then asks for the game's rules. Messages that are news are left alone.Part of reading the
   game's information (burst job 7): it acts only while that job runs. A refused answer keeps the server's message and
   ends the job with -1 (the game is refused). Runs when that message arrives (the lobby's table of message readers
   calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AC690 (same shape as MH1's _cnet_RecvFromLbs_MatchBattleCode; calls __cnet_SendReq_MatchGameRule)
void _cnet_RecvFromLbs_MatchBattleCode(void) {
    CNET_RES res;

    if (CnetSys_w.burst[7].state != 0 && CnetSys_w.rcat != 0x10) {
        if (CnetSys_w.rcat == 2) {
            if (CnetSys_w.rres == 0) {
                /* Keep the code text in the game's information, 2 bytes in. */
                GetRecvDataString(CNWP(0x30312), recv_work);
            } else {
                res.val = -1;
                __cnet_Recv_ServerMessage();
                __cnet_Return_MatchInformation(res);
                return;
            }
        }
        __cnet_SendReq_MatchGameRule();
    }
}


/* _cnet_RecvFromLbs_MatchGameRule: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The answer with the game's rules (command 0x6914, a text): keeps the text in the game's information, then asks for
   the game server's address. Messages that are news are left alone.Part of reading the game's information (burst job
   7): it acts only while that job runs. A refused answer keeps the server's message and ends the job with -1 (the game
   is refused). Runs when that message arrives (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AC720 (same shape as MH1's _cnet_RecvFromLbs_MatchGameRule; calls __cnet_SendReq_MatchMcsIpAddr)
void _cnet_RecvFromLbs_MatchGameRule(void) {
    CNET_RES res;

    if (CnetSys_w.burst[7].state != 0 && CnetSys_w.rcat != 0x10) {
        if (CnetSys_w.rcat == 2) {
            if (CnetSys_w.rres == 0) {
                /* Keep the rules text in the game's information, 0x13 bytes (19) in. */
                GetRecvDataString(CNWP(0x30323), recv_work);
            } else {
                res.val = -1;
                __cnet_Recv_ServerMessage();
                __cnet_Return_MatchInformation(res);
                return;
            }
        }
        __cnet_SendReq_MatchMcsIpAddr();
    }
}

/* The server's answer to a chat line sent to one player (TU: "to user"): passes the result back to the code that asked.
   Runs when that answer arrives, after the player sends a private line.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ABD10
void _cnet_RecvFromLbs_AnswerChatMessageTU(void) {
    _cnet_Return_CallBack(0);
}

/* _cnet_RecvFromLbs_MatchStart: _cnet_RecvFromLbs_ stands for message from the lobby server.
   News that the game is starting: raises event 1, which the room screens hear (File 1's listener is
   ServerMessage_BlockOnScreens, File 2's RoomScreen_NoteUpdate). Runs when that message arrives (the lobby's table of
   message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ABF80
void _cnet_RecvFromLbs_MatchStart(void) {
    _cnetEvent_JumpCallBack(1, 0);
}

/* __cnet_SendReq_PersonalDataChange: __cnet_SendReq_ stands for request to the lobby server.
   Asks to start changing the player's personal details (command 0x6181: name, post code, address, telephone, age and
   mail address follow as their own messages). Gives back the message's order number. Runs when the player changes their
   details (cnLBS_RequestPersonalDataChange).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A3470
int __cnet_SendReq_PersonalDataChange(void) {
    int seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_PERSONAL_DATA_CHANGE, 0xB1)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* _cnet_RecvFromLbs_NoticePatchStart: _cnet_RecvFromLbs_ stands for message from the lobby server.
   News that the server starts to send a patch (an update to the game's online code, sent at login). While the login job
   runs and the message is news, reads the patch's details (__cnet_Recv_PatchStart) and sets the download to start at
   the beginning of the patch space the login settings name, with no parts counted yet. Runs when that message arrives
   (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ACC20
void _cnet_RecvFromLbs_NoticePatchStart(void) {
    if (CnetSys_w.burst[0].state != 0) {
        if (CnetSys_w.rcat == 16) {
            __cnet_Recv_PatchStart();
            CnetSys_w.patch_cnt = 0;
            CnetSys_w.x1004 = 0;
            CnetSys_w.patch_ptr = CnetSys_w.login.patch_buf;
            return;
        }
        /* Code note: this test changes nothing, but without it the original's second comparison is missing. */
        if (CnetSys_w.rcat == 2) {
            return;
        }
    }
}

/* Reads a patch's details from the message just received: a text holding its two names, a 2-byte number (what it holds
   is not known yet), its version and its size in bytes (4-byte numbers). The text's first 4 characters are the second
   name and the next 10 the first name. Runs when the patch starts to arrive (_cnet_RecvFromLbs_NoticePatchStart).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ACCA0
void __cnet_Recv_PatchStart(void) {
    char b[24];

    memset(b, 0, 0x18);
    GetRecvData32(&CnetSys_w.patch_size, GetRecvData32(&CnetSys_w.patch_ver,
        GetRecvData16(&CnetSys_w.patch_x, GetRecvDataString(b, recv_work))));
    memset(CnetSys_w.patch_b, 0, sizeof(CnetSys_w.patch_b));
    memcpy(CnetSys_w.patch_b, b, 4);
    memset(CnetSys_w.patch_a, 0, sizeof(CnetSys_w.patch_a));
    memcpy(CnetSys_w.patch_a, b + 4, 0xA);
}

/* Adds one part of a patch to the download space: reads two 2-byte numbers (the second is the part's length in bytes;
   the first is not used here), copies that many bytes and moves the place to write on past them. Runs for each part
   that arrives during the login.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ACD90
void __cnet_Recv_PatchData(void) {
    u16 a;
    u16 b;

    GetRecvDataOption(CnetSys_w.patch_ptr, GetRecvData16(&a, GetRecvData16(&b, recv_work)), a);
    CnetSys_w.patch_ptr += a;
}

/* _cnet_RecvFromLbs_RequestPatchFinish: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server says the whole patch is sent. While the login job runs, checks the patch's checksum (a total of its bytes
   that proves it arrived whole): when it is right, tells the login job's function news 3 (the login screen moves to the
   patch screen); when it is wrong, a refusal with news 9, which ends the connection. Runs when that message arrives
   (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ACEB0
void _cnet_RecvFromLbs_RequestPatchFinish(void) {
    CNET_RES res;

    if (CnetSys_w.burst[0].state != 0) {
        if (__cnet_CheckCheckSum(CnetSys_w.login.patch_buf, CnetSys_w.patch_ver, CnetSys_w.patch_size) != 0) {
            res.val = 0;
            res.id = 3;
            CnetSys_w.burst[0].cb(res, &res);
            return;
        }
        res.val = -1;
        res.id = 9;
        CnetSys_w.burst[0].cb(res, &res);
    }
}

/* cnLBS_Get_PatchInformation: cnLBS_ stands for lobby server request.
   Gives the patch's details in p (28 bytes, cleared first): its version (4 bytes), then its first name (10 characters)
   and its second name (4 characters). Always gives back 0. Runs on the patch screen (LobbyPatch_RunStep), which shows
   them.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ACFC0
int cnLBS_Get_PatchInformation(u8 *p) {
    memset(p, 0, 0x1C);
    strncpy(p + 4, CnetSys_w.patch_a, 0xA);
    strncpy(p + 0x14, CnetSys_w.patch_b, 4);
    *(int *)p = CnetSys_w.patch_ver;
    return 0;
}

/* _cnet_Return_CallBack: _cnet_ stands for lobby client.
   Finishes reading a message from the server. News (category 0x10) raises event arg for the lobby screens (nothing when
   arg is 0). An answer (category 2) ends its waiting request: the request's function hears 0 when the server's result
   is good, or -1 with the server's message kept. Runs at the end of most message readers.
   Name: from Monster Hunter 1's symbols.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AD1B0
void _cnet_Return_CallBack(arg)
int arg; {
    CNET_RES res;

    if (CnetSys_w.rcat == 0x10) {
        if (arg != 0) {
            _cnetEvent_JumpCallBack(arg, 0);
        }
        return;
    }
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

/* Clears all 12 burst jobs (the jobs of several messages, such as the login). Runs when the online session is reset
   (reset_net_session_state, NetFront_ResetBackground).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AD260
void cnLBS_Init_LobbyBgBurstProcess(void) {
    memset(CnetSys_w.burst, 0, sizeof(CnetSys_w.burst));
}
#if defined(VERSION_F1_US) || defined(CNET_WEST_F2)
/* US File 1 takes the result by address, copies it, and matches the reply's command as well as its sequence.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
int __cnetSub_Return_BgProcess(CNET_RES *pres, int mode, int slot) {
    CNET_RES res = *pres;

    if (mode == 1) {
        for (slot = 0; slot < 128; slot++) {
            if (mode == 1 && CnetSys_w.rseq == CnetSys_w.bg[slot].cmd
                && (u16)CnetSys_w.rcmd == CnetSys_w.bg[slot].rcmd) {
                CnetSys_w.bg[slot].state = 0;
                CnetSys_w.bg[slot].x19 = 0;
                CnetSys_w.bg[slot].rcmd = 0;
                if (CnetSys_w.bg[slot].done != 0) {
                    CnetSys_w.bg[slot].done(&res, &res);
                }
                return slot;
            }
        }
    } else if (mode == 2) {
        CnetSys_w.bg[slot].state = 0;
        CnetSys_w.bg[slot].x19 = 0;
        if (CnetSys_w.bg[slot].done != 0) {
            CnetSys_w.bg[slot].done(&res, &res);
        }
        return slot;
    }
    return -1;
}
#else

/* Ends a waiting request: frees it and gives its function the answer res. Mode 1 finds the request whose order number
   the message carries back; mode 2 takes request number slot. Gives back the request's number, or -1 when none is
   found. Runs when an answer arrives (from _cnet_Return_CallBack and the log-out and shut-down readers).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AD310
int __cnetSub_Return_BgProcess(CNET_RES res, int mode, int slot) {
    if (mode == 1) {
        for (slot = 0; slot < 128; slot++) {
            /* Code note: the mode is already known here; without this test the original's comparison is missing. */
            if (mode == 1 && CnetSys_w.rseq == CnetSys_w.bg[slot].cmd) {
                CnetSys_w.bg[slot].state = 0;
                CnetSys_w.bg[slot].x19 = 0;
                if (CnetSys_w.bg[slot].done != 0) {
                    CnetSys_w.bg[slot].done(res, &res);
                }
                return slot;
            }
        }
    } else if (mode == 2) {
        CnetSys_w.bg[slot].state = 0;
        CnetSys_w.bg[slot].x19 = 0;
        if (CnetSys_w.bg[slot].done != 0) {
            CnetSys_w.bg[slot].done(res, &res);
        }
        return slot;
    }
    return -1;
}
#endif

/* Runs one step of the lobby client's background work, each frame (30 a second): every waiting request whose state is 2
   (it has a step to run while it waits) and every burst job that is running. Runs from the lobby client's frame
   (cnLBS_RecvData).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AD440
void __cnetSub_Run_BgProcess(void) {
    int i;

    /* The 128 waiting requests: run the function of each one waiting for its next step. */
    for (i = 0; i < 128; i++) {
        if (CnetSys_w.bg[i].state == 2) {
            if (CnetSys_w.bg[i].cb != 0) {
                CnetSys_w.bg[i].cb(i);
            }
        }
    }
    /* The 12 burst jobs: run the step function of each one that is running. */
    for (i = 0; i < CNET_BURSTS; i++) {
        if (CnetSys_w.burst[i].state == 1) {
            if (CnetSys_w.burst[i].run != 0) {
                CnetSys_w.burst[i].run(i);
            }
        }
    }
}

/* __cnet_SendReq_MatchRejection: __cnet_SendReq_ stands for request to the lobby server.
   Tells the server the game is refused (command 0x6918). Gives back the message's order number. Runs when reading the
   game's information fails (__cnet_Return_MatchInformation).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ACB00
int __cnet_SendReq_MatchRejection(void) {
    int seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_MATCH_REJECTION, 0xAC)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Code note: _cnet_RecvFromLbs_MatchJoin and _cnet_RecvFromLbs_MatchPlSide use a 7-byte result (R7); with the usual
   8-byte one (CNET_RES) their code comes out different from the original. */

/* _cnet_RecvFromLbs_AnswerPersonalRecordHeader: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The header of the player's record (the answer that starts it; part of burst job 8, which reads the record): how many
   types of entry it has, and the type of each. With more than 2 it keeps the count and every type; otherwise it keeps
   2. Either way the first two types are then set to 1 and 0x11. Then marks the job's step done. Runs when that message
   arrives (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AAFC0
void _cnet_RecvFromLbs_AnswerPersonalRecordHeader(void) {
    u8 n;
    int r;
    int i;

    if (CnetSys_w.burst[8].state != 0) {
        if (CnetSys_w.rcat == 2 && CnetSys_w.rres == 0) {
            /* The count of entry types and each type, into the record's header in CnetSys_w; at least 2. */
            r = GetRecvData8(&n, recv_work);
            if (n > 2) {
                CNW(u8, 0x30CAC) = n;
                for (i = 0; i < n; i++) {
                    r = GetRecvData8(CNWP(0x30CAD) + i, r);
                }
            } else {
                CNW(u8, 0x30CAC) = 2;
            }
            /* The first two types are always 1 and 0x11, whatever the server sent. */
            CNW(s8, 0x30CAD) = 1;
            CNW(s8, 0x30CAE) = 0x11;
        }
        CnetSys_w.burst[8].res = 1;
    }
}

/* _cnet_RecvFromLbs_AnswerPersonalRecordData: _cnet_RecvFromLbs_ stands for message from the lobby server.
   One row of the player's record (part of burst job 8). It reads which part (a) and row (b) it is, then the row's
   numbers (nine 4-byte numbers and one byte; what each counts is not known yet), into that row's 0x118-byte place (280
   bytes) in the record. For part 1, when the message is longer than 0x27 bytes (39), it also reads the three players
   listed under the row, now and before: for each a state byte, a team byte, an 8-byte id and a 16-byte handle. Then
   counts the row as received. Runs when that message arrives (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 0x005AB0C0
void _cnet_RecvFromLbs_AnswerPersonalRecordData(void) {
    u8 a;
    u8 b;
    int r;
    int i;
    u8 *p;

    if (CnetSys_w.burst[8].state != 0) {
        if (CnetSys_w.rcat == 2 && CnetSys_w.rres == 0) {
            /* The row's place in the record: part a (48 rows of 0x118 bytes each, 0x3480 a part), row b. */
            r = GetRecvData8(&b, GetRecvData8(&a, recv_work));
            p = CNWP(0x30CB8) + a * 0x3480 + b * 0x118;
            p[0] = a;
            p[1] = b;
            r = GetRecvData32(p + 0x28, GetRecvData32(p + 0x24, GetRecvData32(p + 0x20, GetRecvData32(p + 0x1C,
                GetRecvData32(p + 0x18, GetRecvData32(p + 0x14, GetRecvData8(p + 0xC, GetRecvData32(p + 8,
                GetRecvData32(p + 4, GetRecvData32(p + 0x10, r))))))))));
            if (a == 1) {
                if (CnetSys_w.rseq2 > 0x27) {
                    for (i = 0; i < 3; i++) {
                        r = GetRecvDataOption3(p + 0x91 + i * 0x11, 0x10, GetRecvDataOption3(p + 0x79 + i * 8, 8,
                            GetRecvData8(p + 0x76 + i, GetRecvData8(p + 0x73 + i, r))));
                    }
                    for (i = 0; i < 3; i++) {
                        r = GetRecvDataOption3(p + 0xE2 + i * 0x11, 0x10, GetRecvDataOption3(p + 0xCA + i * 8, 8,
                            GetRecvData8(p + 0xC7 + i, GetRecvData8(p + 0xC4 + i, r))));
                    }
                }
            }
        }
        CnetSys_w.burst[8].res++;
    }
}

/* The rest of one row of the player's record (part of burst job 8): reads which part and row it is, then a text and six
   single bytes into that row (what they hold is not known yet; "Vide" is Capcom's word). Then counts the answer as
   received. Runs when that message arrives (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 0x005AB310
void _cnet_RecvFromLbs_AnswerPersonalRecordVide(void) {
    u8 a;
    u8 b;
    int r;
    u8 *p;

    if (CnetSys_w.burst[8].state != 0) {
        if (CnetSys_w.rcat == 2 && CnetSys_w.rres == 0) {
            r = GetRecvData8(&b, GetRecvData8(&a, recv_work));
            p = CNWP(0x30CB8) + a * 0x3480 + b * 0x118;
            GetRecvData8(p + 0x72, GetRecvData8(p + 0x71, GetRecvData8(p + 0x70, GetRecvData8(p + 0x6F,
                GetRecvData8(p + 0x6E, GetRecvData8(p + 0x6D, GetRecvDataString(p + 0x2C, r)))))));
        }
        CnetSys_w.burst[8].res++;
    }
}

/* __cnet_SendSet_FirstData: __cnet_ stands for lobby client.
   Answers the server's request for the login's first data (command 0x6103): three single bytes, the game's version text
   (10 characters, scrambled) and eight 2-byte numbers (among them the keyboard and network details the login gathered
   and the line's average echo time). Runs during the login, after the echoes when the line is timed.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AB4F0
void __cnet_SendSet_FirstData(void) {
    CNET_FIRSTDATA *first = &CnetSys_w.firstdata;

    SetSendCommand(&send_work, LOBBY_CMD_FIRST_DATA);
    SetSendData8(&send_work, first->x00[0]);
    SetSendData8(&send_work, first->x00[1]);
    SetSendData8(&send_work, first->x00[2]);
    SetSendStringData2(&send_work, first->version, 0xA);
    SetSendData16(&send_work, first->state[0]);
    SetSendData16(&send_work, first->state[1]);
    SetSendData16(&send_work, first->state[2]);
    SetSendData16(&send_work, first->state[3]);
    SetSendData16(&send_work, first->state[4]);
    SetSendData16(&send_work, first->state[5]);
    SetSendData16(&send_work, first->state[6]);
    SetSendData16(&send_work, first->state[7]);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* __cnet_SendReq_UserID: __cnet_SendReq_ stands for request to the lobby server.
   Sends the id (6 characters) and handle of the account logging in (command 0x6132). The account logging in is the
   fourth entry of the login's user list (cnLBS_Send_LoginUserAccount keeps it there). Runs when the player picks an
   account on the login screen.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AB600
void __cnet_SendReq_UserID(void) {
    SetSendCommand(&send_work, LOBBY_CMD_USER_ID);
    SetSendStringData2(&send_work, CnetSys_w.login_users[3].id, 6);
    SetSendStringData2(&send_work, CnetSys_w.login_users[3].handle, strlen(CnetSys_w.login_users[3].handle) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Reads the 8-byte id the server gives the account logging in, into the fourth entry of the login's user list. Always
   gives back 0. Runs when the server accepts the account (_cnet_RecvFromLbs_AnswerUserId).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AB8D0
int __cnet_Recv_UserID(void) {
    GetRecvDataOption3(CnetSys_w.login_users[3].id, 8, &recv_work);
    return 0;
}

/* __cnet_SendSet_ChatMessage: __cnet_ stands for lobby client.
   Sends a chat line: the text (len bytes, scrambled), then its kind (a byte from the caller, which the chat code sets).
   Runs when the player sends a line in the lobby chat (cnLBS_Send_ChatMessage, File 2's Chat_Send).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AB960
void __cnet_SendSet_ChatMessage(int kind, int text, int len) {
    SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_CHAT_MESSAGE, 0xE3));
    SetSendStringData2(&send_work, text, len);
    SetSendData8(&send_work, kind);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* cnLBS_MatchStart: cnLBS_ stands for lobby server request.
   Tells the server to start the room's game (command 0x6508). Always gives back 0. Runs when the room's players start
   the game from the room screens (also for an automatic room choice).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AC090
int cnLBS_MatchStart(void) {
    SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_MATCH_START, 0xA0));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return 0;
}

/* Starts reading the information of the game about to start, as burst job 7: clears the game's information, sends the
   first question (how many players the game has: __cnet_SendReq_MatchJoin) and gives the job the function cb, which
   hears how it went. The answers then ask the next questions in turn. Gives back 0 when started, -1 when the job is
   already running. Runs as the game starts (read_match_info).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AC0D0
int cnLBS_Read_MatchInfomation(int cb) {
    if (CnetSys_w.burst[7].state == 0) {
        memset(&CnetSys_w.matchinfo, 0, sizeof(CnetSys_w.matchinfo));
        __cnet_SendReq_MatchJoin();
        CnetSys_w.burst[7].cb = (void *)cb;
        CnetSys_w.burst[7].state = 1;
        CnetSys_w.burst[7].x21 = 0;
        CnetSys_w.burst[7].run = 0;
        return 0;
    }
    return -1;
}

/* _cnet_RecvFromLbs_MatchJoin: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The answer with the number of players in the game (command 0x6911): keeps it as the first byte of the game's
   information, then asks for the player's side. Part of reading the game's information (burst job 7): it acts only
   while that job runs. A refused answer keeps the server's message and ends the job with -1 (the game is refused). Runs
   when that message arrives (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AC150
void _cnet_RecvFromLbs_MatchJoin(void) {
    u8 v;
    R7 res;

    if (CnetSys_w.burst[7].state != 0) {
        if (CnetSys_w.rcat == 2) {
            if (CnetSys_w.rres == 0) {
                /* The player count: the game's information's first byte. */
                __cnet_Recv_Byte(&v);
                CNW(u8, 0x30310) = v;
            } else {
                res.val = -1;
                __cnet_Recv_ServerMessage();
                __cnet_Return_MatchInformation(res);
                return;
            }
        }
        __cnet_SendReq_MatchPlSide(0);
    }
}

/* The answer with the player's side in the game (command 0x6912): the server counts sides from 1, the game from 0, so
   it takes 1 off (0 stays 0) and keeps it as the second byte of the game's information. Then sets the count of players
   asked about to 1 and asks about the first player. Part of reading the game's information (burst job 7): it acts only
   while that job runs. A refused answer keeps the server's message and ends the job with -1 (the game is refused). Runs
   when that message arrives (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AC1E0
void _cnet_RecvFromLbs_MatchPlSide(void) {
    u8 v;
    R7 res;

    if (CnetSys_w.burst[7].state != 0) {
        if (CnetSys_w.rcat == 2) {
            if (CnetSys_w.rres == 0) {
                __cnet_Recv_Byte(&v);
                if (v != 0) {
                    v -= 1;
                }
                /* The side: the game's information's second byte. */
                CNW(u8, 0x30311) = v;
            } else {
                res.val = -1;
                __cnet_Recv_ServerMessage();
                __cnet_Return_MatchInformation(res);
                return;
            }
        }
        pl_infoget_ctr = 1;
        __cnet_SendReq_MatchOpponentInfo(1);
    }
}

/* The answer with the game server's address and port (the number that picks the program on that computer; command
   0x6916): keeps both, then ends the reading of the game's information with 0 (done), so the game can connect to that
   server. Part of reading the game's information (burst job 7): it acts only while that job runs. A refused answer
   keeps the server's message and ends the job with -1 (the game is refused). Runs when that message arrives (the
   lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AC7B0
void _cnet_RecvFromLbs_MatchGameServerAddr(void) {
    CNET_RES res;

    if (CnetSys_w.burst[7].state != 0) {
        if (CnetSys_w.rcat == 2) {
            if (CnetSys_w.rres == 0) {
                res.val = 0;
                GetRecvDataString(CnetSys_w.gsport, GetRecvDataString(CnetSys_w.gsaddr, recv_work));
            } else {
                res.val = -1;
                __cnet_Recv_ServerMessage();
                __cnet_Return_MatchInformation(res);
                return;
            }
        }
        res.val = 0;
        __cnet_Return_MatchInformation(res);
    }
}

/* __cnet_SendReq_MatchJoin: __cnet_SendReq_ stands for request to the lobby server.
   Asks how many players the game has (command 0x6911), the first question when the game's information is read. Gives
   back the message's order number. Runs from cnLBS_Read_MatchInfomation.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AC8D0
int __cnet_SendReq_MatchJoin(void) {
    int seq = SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_MATCH_JOIN, 0xA2)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* Asks for the player's side in the game (command 0x6912), sending side (its only caller sends 0). What a side is in
   Outbreak is not known yet. Runs when the player count arrives (_cnet_RecvFromLbs_MatchJoin).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AC920
void __cnet_SendReq_MatchPlSide(int side) {
    SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_MATCH_PL_SIDE, 0xA4));
    SetSendData8(&send_work, side);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Asks for the details of one player of the game (command 0x6913), by the player's place in the game's list (counting
   from 1; what the details hold is not known yet). Runs while the game's information is read, once for each player.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AC980
void __cnet_SendReq_MatchOpponentInfo(int index) {
    SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_MATCH_OPPONENT_INFO, 0xA8));
    SetSendData8(&send_work, index);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Copies the game's information into d: the player count, the player's side, the game's code and rules, and each
   player's details. Always gives back 0. Runs once the game's information is read, as the game starts (TakeMatchInfo).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ACB50
int cnLBS_Get_MatchInfomation(CNET_W5D4 *d) {
    *d = CnetSys_w.matchinfo;
    return 0;
}

/* cnLBS_Get_GameServerAddress: cnLBS_ stands for lobby server request.
   Gives the game server's address and port, in the form the network library wants: the address's four bytes put
   together with the first in the lowest place, and the port with its two bytes swapped. Runs when the game opens its
   connection to the game server (LobbyConnect_StepOpenSocket).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ACB90
void cnLBS_Get_GameServerAddress(u32 *addr, u16 *port) {
    int p;
    u32 v;
    u32 a, b, c;
    a = CnetSys_w.gsaddr[0];
    b = (CnetSys_w.gsaddr[1] << 8) & 0xFF00;
    a = a | b;
    c = (CnetSys_w.gsaddr[2] << 16) & 0xFF0000;
    c = c | a;
    v = (CnetSys_w.gsaddr[3] << 24) & 0xFF000000;
    v = v | c;
    *addr = v;
    p = (CnetSys_w.gsport[1] + (CnetSys_w.gsport[0] << 8)) & 0xFFFF;
    *port = (p << 8 & 0xFF00) | (p >> 8 & 0xFF);
}

/* cnLBS_Get_ChatMessage: cnLBS_ stands for lobby server request.
   Copies the last chat line received into d: the sender, the text and four more bytes. Runs when the chat window shows
   a new line (event 5: Chat_FetchMessage in File 1, Chat_ShowPushedLine in File 2).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AB920
void cnLBS_Get_ChatMessage(CNET_CHAT *d) {
    *d = CnetSys_w.chat;
}

/* _cnet_RecvFromLbs_NoticeChatMessage: _cnet_RecvFromLbs_ stands for message from the lobby server.
   A chat line from another player: keeps the sender's 8-byte id, a 16-byte field (not known yet), the text (up to 256
   bytes) and four single bytes after it (not known yet), then raises event 5, so the chat window shows the line. Runs
   when that message arrives (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AB9F0
void _cnet_RecvFromLbs_NoticeChatMessage(void) {
    memset(&CnetSys_w.chat, 0, sizeof(CnetSys_w.chat));
    GetRecvData8(&CnetSys_w.chat.d, GetRecvData8(&CnetSys_w.chat.c, GetRecvData8(&CnetSys_w.chat.b,
        GetRecvData8(&CnetSys_w.chat.a, GetRecvDataOption3(CnetSys_w.chat.msg, 0x100,
        GetRecvDataOption3(CnetSys_w.chat.x, 0x10, GetRecvDataOption3(CnetSys_w.chat.from, 8, recv_work)))))));
    _cnetEvent_JumpCallBack(5, 0);
}

/* cnLBS_Get_ChatBinary: cnLBS_ stands for lobby server request.
   Copies the last data message received into d (a chat message that carries data, not text, from one game to another).
   Runs when one arrives (event 0xC: ChatBinary_OnReceive).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ABAC0
void cnLBS_Get_ChatBinary(CNET_CHATBIN *d) {
    *d = CnetSys_w.chatbin;
}

/* A data message from another player (a chat message that carries data, not text): keeps the sender's 8-byte id and the
   0x300 bytes (768) of data, then raises event 0xC (ChatBinary_OnReceive reads it). Runs when that message arrives (the
   lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 0x005ABB70
void _cnet_RecvFromLbs_NoticeChatBinary(void) {
    GetRecvDataOption3(&CnetSys_w.chatbin.b[8], 0x300, GetRecvDataOption3(&CnetSys_w.chatbin, 8, &recv_work));
    _cnetEvent_JumpCallBack(0xC, 0);
}

/* A chat line sent to the player alone (TU: "to user"): keeps it as _cnet_RecvFromLbs_NoticeChatMessage does (sender,
   16-byte field, text, four bytes after it), then raises event 0x2A, which no screen listens for. Runs when that
   message arrives (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005ABD20
void _cnet_RecvFromLbs_NoticeChatMessageTU(void) {
    memset(&CnetSys_w.chat, 0, sizeof(CnetSys_w.chat));
    GetRecvData8(&CnetSys_w.chat.d, GetRecvData8(&CnetSys_w.chat.c, GetRecvData8(&CnetSys_w.chat.b,
        GetRecvData8(&CnetSys_w.chat.a, GetRecvDataOption3(CnetSys_w.chat.msg, 0x100,
        GetRecvDataOption3(CnetSys_w.chat.x, 0x10, GetRecvDataOption3(CnetSys_w.chat.from, 8, recv_work)))))));
    _cnetEvent_JumpCallBack(0x2A, 0);
}

/* __cnet_Return_MatchInformation: __cnet_ stands for lobby client.
   Ends the reading of the game's information (burst job 7) and tells the job's function res (0 done, -1 failed). On a
   failure it first tells the server the game is refused. Runs when the last answer arrives or any answer fails.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AC860
void __cnet_Return_MatchInformation(CNET_RES res) {
    if (res.val == -1) {
        __cnet_SendReq_MatchRejection();
    }
    if (CnetSys_w.burst[7].cb != 0) {
        CnetSys_w.burst[7].state = 0;
        CnetSys_w.burst[7].x21 = 0;
        CnetSys_w.burst[7].cb(res, &res);
    }
}
