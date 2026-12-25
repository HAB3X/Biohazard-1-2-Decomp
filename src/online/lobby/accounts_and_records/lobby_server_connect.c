/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > accounts and records > lobby_server_connect.c */
/* NETWK.BIN: connecting to the servers. LobbyServer_Connect connects to the lobby server of the chosen account; the
   LobbyConnect_ steps connect to the game server when a match starts, and retry when the connection fails. Words: a
   "socket" is one network connection; TCP is the kind of connection used (status 4 is "open"); a "message" is one block
   the server and the game send each other, with a 12-byte header. Times are in frames (the game runs 30 frames a
   second, so 300 frames is 10 seconds). gInetRetry holds the game-server connection's notes: a its step, b the frames
   left to wait, c the tries made. D_31F843 is set to 5 on each failure (a mark the lobby reads; not named yet).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "lobby_talking_to_the_server_decls.h"
#include "lobby_server_connect_decls.h"

s32 CpInetTcpRecv(s32, void *, s16);

/* Reads one lobby message from sock: the 12 header bytes into hdr, then the body (its length is header bytes 4 and 5,
   high byte first) into data, part by part when it is longer than max bytes. Out: -1 on a socket error, 1 when the
   message is complete, the part number when data filled up, else 0 (wait for more); -1 also when the connection is not
   open (its state is not 4). D_0031E83A is the count of bytes waiting to be read, from the connection's status. The
   receive state is the one LobbyRecv_Reset clears. The game runs it every frame while it waits for a message.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 receive_lobby_packet(s32 sock, u8 *hdr, u8 *data, u32 max) {
    s32 got;
    s32 n;
    s32 r;

    if (CpInetTcpGetStatus(sock, gLobbyTcpStatus) < 0) {
        return -1;
    }
    if (gLobbyTcpStatus[0] != 4) {
        return -1;
    }
    /* The header first, once 12 bytes have come in (D_0031E83A counts the bytes waiting). */
    if (gLobbyRecvHdrDone == 0 && D_0031E83A[0] >= 0xCU) {
        if (CpInetTcpRecv(sock, hdr, 0xC) != 0xC) {
            return -1;
        }
        gLobbyRecvHdrDone = 1;
        gLobbyRecvSize = (u16)(hdr[4] << 8);
        gLobbyRecvSize += hdr[5];
        gLobbyRecvSize = (u16)gLobbyRecvSize;
        D_0031E83A[0] -= 0xC;
        gLobbyRecvGot = 0;
    }
    /* Then the body: as much as has come in, up to the space left in data. */
    if (gLobbyRecvHdrDone != 0) {
        got = gLobbyRecvGot;
        n = gLobbyRecvSize - got;
        if (n == 0) {
            LobbyRecv_Reset();
            return 1;
        }
        if (D_0031E83A[0] < n) {
            n = D_0031E83A[0];
        }
        if (max - got < n) {
            n = max - got;
        }
        if (0 < n) {   /* Code note: written this way round to rebuild the original's code */
            r = CpInetTcpRecv(sock, data + got, n);
            if (r < 0) {
                return -1;
            }
            gLobbyRecvGot += r;
            if (gLobbyRecvSize == gLobbyRecvGot) {
                LobbyRecv_Reset();
                return 1;
            }
            if (gLobbyRecvGot == max) {
                gLobbyRecvGot = 0;
                gLobbyRecvSize -= max;
                return ++gLobbyRecvPart;
            }
        }
    }
    return 0;
}

/* Clears the state of LobbyServer_Connect's steps (8 bytes from D_0023C200: its step, wait and check count), so the
   next connection starts from its first step. Called before a connection to the lobby server starts.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void LobbyConnect_Reset(void) {
    memset(D_0023C200, 0, 8);
}

s32 LobbyServer_Connect(s32);

/* Runs one step of the connection to the lobby server, a frame at a time: answers 1 once it is connected, 0 while it is
   still working and -1 on failure. The front end's connect step runs it every frame while the "connecting" window shows
   (LobbyServer_ConnectStep, Menu_State3Step).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 poll_lobby_connect(void) {
    switch (LobbyServer_Connect(1)) {
    case -1:
        return -1;
    case -2:
        return 0;
    case 0:
        return 1;
    default:
        return -1;
    }
}

/* Connects to the lobby server of the chosen account, one step a frame: reads the account's "host:port" text, looks the
   host up, opens the connection and checks every 60 frames (2 seconds at 30 a second) whether it has opened, giving up
   at the 21st check, about 40 seconds on. Out: 0 once connected, -1 on failure and -2 while working. poll_lobby_connect
   runs it every frame while the "connecting" window shows. Its notes: D_0023C200 its step; D_006A7C90 the server's
   "host:port" text (the host part once the port is read off); D_0023C1D4 the port number; D_0023C206 and D_0023C1D8 the
   name lookup's own step and timer; D_0023C202 the frames to the next check; D_0023C204 the checks made.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 LobbyServer_Connect(s32 unused) {
    u32 addr = 0;
    u8 *p;
    s32 i;

    switch (*(s16 *)D_0023C200) {
    case 0:
        /* Step 0: find the chosen account among the ten (by its 12-letter name), copy its server text (up to 64
           letters), and read the port number after the ':'. */
        D_006A7C90[0] = 0;
        D_0023C1D4 = 0;
        D_0023C1D8 = 0;
        D_0023C206 = 0;
        memset(D_006A7C90, 0, 0x40);
        for (i = 0; i < 10; i++) {
            if (strncmp((char *)gChosenAccount, gAccountTexts + i * 0x101 + 0x603, 0xC) == 0) {
                strncpy((char *)D_006A7C90, gAccountTexts + i * 0x62 + 0x22F, 0x40);
#ifdef VERSION_F2
                memcpy(D_008B90AC, gAccountList + i * 0x104 + 0xD, 0x40);
#endif
                break;
            }
        }
        for (p = D_006A7C90;; p++) {
            if (*p == ':') {
                break;
            }
            if (*p == 0) {
                break;
            }
        }
        if (*p == ':') {
            *p++ = 0;
            while (*p != ' ' && *p != 0) {
                D_0023C1D4 *= 10;
                D_0023C1D4 += (u16)(*p++ - '0');
            }
        }
        *(s16 *)D_0023C200 = 1;
        return -2;
    case 1:
        /* Step 1: look the host's name up (a DNS lookup: the internet's name-to-number service), then open the
           connection (the port with its two bytes swapped, as the network wants). */
        switch (InetDnsGetIPAddress(&D_0023C206, &D_0023C1D8, &addr, D_006A7C90)) {
        case 0:
            return -2;
        case 1:
            D_0023C206 = 0;
            break;
        case -1:
            D_0023C206 = 0;
            return -1;
        }
        if ((gConnSocket[0] = connect_ps2(addr, (u16)(((D_0023C1D4 << 8) & 0xFF00) | ((D_0023C1D4 >> 8) & 0xFF)),
                0)) < 0) {
            return -1;
        }
        D_0023C204 = 0;
        *(s16 *)D_0023C200 = 2;
        D_0023C202 = 0x3C;
        return -2;
    case 2:
        /* Step 2: every 60 frames (2 seconds), check whether it is open (AVE's connection state 4); give up when the
           count passes 20, at the 21st check (about 40 seconds). */
        if (0 < --D_0023C202) {
            return -2;
        }
        D_0023C202 = 0x3C;
        D_0023C204++;
        if (D_0023C204 > 0x14) {
            CpInetTcpAbort(gConnSocket[0]);
            CpInetTcpDelete(gConnSocket);
            D_0023C202 = 0;
            D_0023C204 = 0;
            return -1;
        }
        if (CpInetTcpGetStatus(gConnSocket[0], gLobbyTcpStatus) < 0) {
            CpInetTcpAbort(gConnSocket[0]);
            CpInetTcpDelete(gConnSocket);
            return -1;
        }
        if (gLobbyTcpStatus[0] != 4) {
            return -2;
        }
        D_0023C202 = 0;
        D_0023C204 = 0;
        *(s16 *)D_0023C200 = 0;
        return 0;
    }
    return -1;
}

/* Clears the game-server connection's step and retry counters (8 bytes), so the next connection starts from step 0.
   Called before the game connects to the game server (the game start screen). Despite "Lobby" in its name it is for the
   game server, the one a match is played through; Capcom's name for these steps starts with Lobby too.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void LobbyConnect_ResetRetries(void) {
    memset(&gInetRetry, 0, 8);
}

/* Connection step 0: counts the attempt (on to step 1), resets the wait (gInetRetry's b) and the tries (its c),
   and closes any old socket (network connection).
   Name: worked out from what it does. Runs for one frame at the start of each connection attempt.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void LobbyConnect_StepStart(void) {
    gInetRetry.a++;
    gInetRetry.b = 0;
    gInetRetry.c = 0;
    CpInetTcpAbort(gConnSocket[0]);
    CpInetTcpDelete(gConnSocket);
}

/* Connection step 1: when its wait runs out, opens a connection to the game server's address and waits up to 300 frames
   (10 seconds) for it (step 2 watches it); after three tries it gives up (step 99). Runs every frame while a match
   starts.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void LobbyConnect_StepOpenSocket(void) {
    u32 addr;
    u16 port;

    if (--gInetRetry.b <= 0) {
        gInetRetry.c++;
        gInetRetry.b = 0;
        if (gInetRetry.c > 3) {
            gInetRetry.a = 0x63;
            gInetRetry.b = 0;
            D_31F843[0] = 5;
            gInetRetry.c = 0;
        } else {
            cnLBS_Get_GameServerAddress(&addr, &port);
            if ((gConnSocket[0] = connect_ps2(addr, port, 0)) < 0) {
                gInetRetry.b = 0x12C;
            } else {
                gInetRetry.a++;
                gInetRetry.b = 0x12C;
            }
        }
    }
}

void LobbyToMcsInit(s8, s8, u8 *);

/* Connection step 3: starts the lobby's message exchange on the new socket (LobbyToMcsInit, given the player count,
   D_0023C0B4 and D_0062E752: two lobby values not named yet) and allows 1,800 frames (1 minute) for the server's
   challenge.
   Name: worked out from what it does. Runs for one frame once the socket is open.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void LobbyConnect_StepStartMessages(void) {
    gInetRetry.a++;
    LobbyToMcsInit(gNetFrontVars.playerCount, D_0023C0B4, D_0062E752);
    LobbyToMcsInitSocket(gConnSocket[0]);
    gInetRetry.b = 0x708;
}

s32 receive_lobby_packet(s32, u8 *, u8 *, u32);
void mmbbc_encode(u8 *, u8 *, u16);

/* Connection step 4: waits for the server's challenge (message 0x1031: the server checks the game is allowed in by
   asking it to scramble a secret with a number it chooses) and answers it with the account's secret text (D_008B5BC1),
   scrambled (mmbbc_encode) with the number the server sent (header bytes 6 and 7). Gives up (step 99) when the time
   runs out, on a read error or on a short send. Runs every frame until the answer is sent.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void LobbyConnect_StepAnswerChallenge(void) {
    u8 out[32];
    u8 coded[16];
    s32 size;

    if (gInetRetry.b-- < 0) {
        gInetRetry.a = 0x63;
        D_31F843[0] = 5;
        return;
    }
    switch (receive_lobby_packet(gConnSocket[0], recv_header, recv_work, 0x600)) {
    case 1:
    default:
        break;
    case 0:
        return;
    case -1:
        gInetRetry.a = 0x63;
        D_31F843[0] = 5;
        return;
    }
    /* By the message's kind (header bytes 2 and 3). */
    switch ((u16)((u16)(recv_header[2] << 8) | recv_header[3])) {
    case 0x1031:
        /* The answer: the secret encoded (10 bytes), in a message of the same kind and number, sent as one block
           (header and body). */
        mmbbc_encode(coded, D_008B5BC1, (u16)(recv_header[6] << 8) + recv_header[7]);
        Mcs_SetSendCommand(&send_work, 0x1031);
        SetSendCategory(&send_work, 2);
        send_work.head[6] = recv_header[6];
        send_work.head[7] = recv_header[7];
        SetSendStringData(&send_work, coded, 0xA);
        SetSendCommandLen(&send_work);
        memcpy(out, send_work.head, 0xC);
        memcpy(out + 0xC, send_work.body, send_work.len);
        size = send_work.len + 0xC;
        if (CpInetTcpSend(gConnSocket[0], out, size) != size) {
            gInetRetry.a = 0x63;
            D_31F843[0] = 5;
        } else {
            gInetRetry.a++;
        }
        break;
    }
}

/* Connection step 5: moves on to step 6, so the game starts one frame after the challenge was answered. Why the
   original waits that frame is not known.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void LobbyConnect_StepAdvance(void) {
    gInetRetry.a = (s16) (gInetRetry.a + 1);
}

/* Connection step 6: the connection is ready, so it starts the game from the lobby; the match begins. Name: worked out
   from what it does.
   Runs for one frame, once the connection is ready.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void LobbyConnect_StepStartGame(void) {
    start_game_from_lobby();
}

/* Connection failed (step 99): sets the lobby's avatars (the players' figures), widgets and keyboard up again and sends
   the account screens back to their first state; the player is back in the lobby menus. It also sets D_008B910C to 3 (a
   value not known yet; func_008244F0 sets it too) and D_0023C290 to 1, which makes the account screens open the account
   page next. Runs when the connection fails.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void LobbyConnect_StepFailed(void) {
    D_008B910C[0] = 3;
    D_0023C290 = 1;
    release_models_and_motion_caches();
    init_lobby_avatar_workspace();
    clear_overlay_callback_pool();
    register_unique_render_callback_up(draw_overlay_pool_and_avatars);
    Lobby_InitKeyboard();
    Lobby_LoadFontAndDictionary();
    AccountScreens_Restart();
}

void LobbyConnect_StepStart(void);
void LobbyConnect_StepOpenSocket(void);
void LobbyConnect_StepStartMessages(void);
void LobbyConnect_StepAdvance(void);
void LobbyConnect_StepStartGame(void);
void LobbyConnect_StepFailed(void);
void LobbyServer_WaitConnect(void);
void LobbyConnect_StepAnswerChallenge(void);

/* Runs the connection step the step counter (gInetRetry.a) names, one a frame while a match starts: 0 start, 1 open, 2
   wait for it to open, 3 start the messages, 4 answer the challenge, 5 on, 6 start the game, 99 failed. Out: 1 after
   step 6 has run, else 0. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 LobbyConnect_RunStep(void) {
    switch (*(s16 *)&gInetRetry) {
    case 0:
        LobbyConnect_StepStart();
        break;
    case 1:
        LobbyConnect_StepOpenSocket();
        break;
    case 2:
        LobbyServer_WaitConnect();
        break;
    case 3:
        LobbyConnect_StepStartMessages();
        break;
    case 4:
        LobbyConnect_StepAnswerChallenge();
        break;
    case 5:
        LobbyConnect_StepAdvance();
        break;
    case 6:
        LobbyConnect_StepStartGame();
        return 1;
    case 99:
        LobbyConnect_StepFailed();
        return 0;
    }
    return 0;
}

/* Connection step 2: waits for the connection to open (on to step 3). When the wait runs out or the socket fails, it
   closes the socket and steps back to step 1, which tries again after 10 frames (a third of a second; 10 frames more
   than the wait left, on a failure). Runs every frame while the connection opens.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void LobbyServer_WaitConnect(void) {
    if (--gInetRetry.b <= 0) {
        gInetRetry.a--;
        gInetRetry.b = 0xA;
        CpInetTcpAbort(gConnSocket[0]);
        CpInetTcpDelete(gConnSocket);
    } else if (CpInetTcpGetStatus(gConnSocket[0], gLobbyTcpStatus) < 0) {
        gInetRetry.a--;
        gInetRetry.b += 0xA;
        CpInetTcpAbort(gConnSocket[0]);
        CpInetTcpDelete(gConnSocket);
    } else if (gLobbyTcpStatus[0] == 4) {
        gInetRetry.b = 0;
        gInetRetry.c = 0;
        gInetRetry.a++;
    }
}
