/* BOTH GAMES | online > connection > mcs_session_update.c */
/* The mcs session (the layer that keeps the players of an online game in step with each other): setting it up
   (mcsls_init) and its update each frame (mcsls_move), which runs the current state's step from _jump_tbl. Also two
   readers of a byte-swapped ("Bob") message: one whose numbers have their bytes stored in the other order.

   The states, in order: 0 mcsls_r0_init, 1 mcsls_r0_wait_attend, 2 mcsls_r0_pingpong, 3 mcsls_r0_wait_start, 4
   mcsls_r0_start_init, 5 mcsls_r0_game_move (the game running), 6 mcsls_r0_user_drop, 7 mcsls_r0_error, 8
   mcsls_r0_close; they are in mcs_session_start.c and mcs_session_attend.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/main/net/cnmsg03.c.

   Games: Both games.
   Versions: Japanese. */

#include "capcom/types_4.h"
#include "capcom/mcsls.h"
#include "capcom/net_tcp.h"
#include "collection_f2.h"
#include "mcs_session_update_decls.h"

int CngNet_MSGBOB_ReadU16();

extern void (*_jump_tbl[])(void);
void tmplCCnNetMsg_CnClear(CCnNetMsg *m, void *buf, int size);
void mcsls_init(int sock, s8 me, u8 num);

/* Reads a two-byte number (0 to 65,535) from a byte-swapped message, putting its two bytes back in the right order.
   The session's message check (CnInetCheckMcsPacket2) uses it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230710
int CCnNetMsgBob_CnReadU16(void *a) {
    return CngNet_MSGBOB_ReadU16(a);
}

/* Reads one byte from a byte-swapped message (a single byte has no order to undo, so it is a plain read). The
   session's message check uses it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230720
int CCnNetMsgBob_CnReadU8(void *a) {
    return CCnNetMsg_CnReadU8(a);
}

/* mcsls_get_execute_state: mcsls_ stands for keeping online players in step.
   Answers 1 while the session is still starting up, 0 once the game runs. The traffic check (CngGetTrafficLevel) asks
   it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230730
int mcsls_get_execute_state(void) {
    return mcsls_w.starting;
}

/* Lets the session start: clears the hold that mcsls_r0_wait_start waits on. Both callers (CngSessionStart_online and
   CngNetMcsP2PPoll) run it straight after mcsls_init, so in this game the hold never delays the start.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230740 (same body, and the same place just after mcsls_get_execute_state)
void mcsls_run_game_move(void) {
    mcsls_w.holdStart = 0;
}

#ifdef VERSION_F2
/* Readies the session before it starts; it does nothing. CngNetMcsP2PInit runs it first.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 2 only.
   Versions: Japanese. */
// src: MH1 mcsls_preinit (same empty body, the same place just after mcsls_run_game_move)
void mcsls_preinit(void) {
}
#endif

/* One frame of the session, run each frame of an online game (CngNetMcsP2PPoll): moves the clock on, takes in what
   came, runs the current state's step, sends, and once a second keeps the byte counts of the last second. It ends the
   session with an error code: 0x12 "timed out" when nothing is passed on for too long (File 1: 50 seconds), 0x13
   "link failed" when the link's state cannot be read, and 0x10 "stalled" when the time-out comes while the link's
   send room has stayed low for MCSLS_STALL_LIMIT frames (File 1: 900, 30 seconds; File 2: a setting the server's
   timing message gives, 450 frames, 15 seconds, until then). Answers -1 once the session is in its error
   state, else 0.

   How the games differ: File 2's time limit and stall limit are settings (mcsls_timeout_default, gStallLimitFrames);
   its stall count rises while the send room does not grow, not under a fixed mark; and it keeps the busiest second's
   send count with the scenario and room it happened in (gMcsSendPeaks).

   Name: from Monster Hunter G's symbols (mh1-xbox's MHG symbol list).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230990
int mcsls_move(void) {
    NetTcpStatus st;
    f32 now;
    f32 dt;
    f32 t;
    u16 w;

    /* Move the clock on by the time since the last frame (seconds). */
    now = CngNetTimeGet();
    mcsls_w.time = now;
    dt = now - mcsls_w.t_prev;
    mcsls_w.t_prev = now;
    mcsls_w.dt = dt;
    mcsls_w.clock = mcsls_w.clock + mcsls_w.dt;
    /* Take in, run this state's step, send. */
    mcsls_recv();
    _jump_tbl[mcsls_w.state]();
    mcsls_send();
    /* Once a second: keep the last second's sent and received counts and start again. */
    t = mcsls_w.t_sec + mcsls_w.dt;
    mcsls_w.t_sec = t;
    if (!(t <= 1.0f)) {
        mcsls_w.t_sec = t - 1.0f;
        mcsls_w.nsent_prev = mcsls_w.nsent16;
        mcsls_w.nrecv_prev = mcsls_w.nrecv16;
        mcsls_w.nsent16 = 0;
        mcsls_w.nrecv16 = 0;
#ifdef VERSION_F2
        /* A new busiest second: keep its count and where it happened (scenario times 1,000 plus room). */
        if (mcsls_w.nsent_prev > gMcsSendPeaks[1]) {
            gMcsSendPeaks[1] = mcsls_w.nsent_prev;
            gMcsSendPeaks[2] = (gOptionsScenario[0] | (D_003137BB[0] << 8)) * 1000 + (gOptionsRoom[0]
                    | (D_003137BD[0] << 8));
        }
#endif
    }
    /* Too long since the queue was last passed on: end the session (0x12, or 0x10 when it was stalled). */
    t = mcsls_w.t_que + mcsls_w.dt;
    mcsls_w.t_que = t;
#ifdef VERSION_F2
    if (!(t <= mcsls_timeout_default)) {
        mcsls_set_error(4, mcsls_w.state, mcsls_w.step);
        mcsls_w.code = 0x12;
        if (mcsls_w.stallFrames >= MCSLS_STALL_LIMIT) {
            mcsls_w.code = 0x10;
        }
    } else {
        /* The link's state cannot be read: end the session (0x13). */
        if (CpInetTcpGetStatus(mcsls_w.sock, &st.state) != 0) {
            mcsls_set_error(4, mcsls_w.state, mcsls_w.step);
            mcsls_w.code = 0x13;
        } else {
            /* The send room (of 8,192 bytes): plenty clears the stall count; no growth adds to it. D_0024AE18 is how
               many bytes may wait unsent before the count starts: 8 while the session starts, 100 once the game runs
               (func_001CCAF0). */
            w = st.sendSpace;
            if (w > 8192 - D_0024AE18) {
                mcsls_w.stallFrames = 0;
            } else if (w <= mcsls_w.lastSendSpace) {
                if (mcsls_w.stallFrames < 0xFFFF) {
                    mcsls_w.stallFrames++;
                }
            } else if (mcsls_w.stallFrames != 0) {
                mcsls_w.stallFrames--;
            }
            mcsls_w.lastSendSpace = w;
            if (mcsls_w.stallFrames >= MCSLS_STALL_LIMIT) {
                mcsls_set_error(4, mcsls_w.state, mcsls_w.step);
                mcsls_w.code = 0x10;
            }
        }
    }
#else
    if (!(t <= 50.0f)) {
        mcsls_set_error(4, mcsls_w.state, mcsls_w.step);
        mcsls_w.code = 0x12;
        if (mcsls_w.stallFrames >= MCSLS_STALL_LIMIT) {
            mcsls_w.code = 0x10;
        }
    } else {
        /* The link's state cannot be read: end the session (0x13). */
        if (CpInetTcpGetStatus(mcsls_w.sock, &st.state) != 0) {
            mcsls_set_error(4, mcsls_w.state, mcsls_w.step);
            mcsls_w.code = 0x13;
        } else {
            /* The send room: over 7,992 bytes free clears the stall count, under 7,883 adds to it, between takes one
               off. */
            w = st.sendSpace;
            if (w > 7992) {
                mcsls_w.stallFrames = 0;
            } else if (w < 7883) {
                if (mcsls_w.stallFrames < 0xFFFF) {
                    mcsls_w.stallFrames++;
                }
            } else if (mcsls_w.stallFrames != 0) {
                mcsls_w.stallFrames--;
            }
            if (mcsls_w.stallFrames >= MCSLS_STALL_LIMIT) {
                mcsls_set_error(4, mcsls_w.state, mcsls_w.step);
                mcsls_w.code = 0x10;
            }
        }
    }
#endif
    return -(mcsls_w.state == MCSLS_ST_ERROR);
}

/* mcsls_init: mcsls_ stands for keeping online players in step.
   Sets the mcs session (the part that keeps the players' consoles in step) up over the network link sock for num
   players (this console is me): every state cleared, every player marked as still in the game, the byte queues (memory
   for messages waiting to go or be read) emptied, and the clocks started. Runs as the online game starts
   (CngSessionStart_online, CngNetMcsP2PPoll).
   Name: from Monster Hunter G's symbols (mh1-xbox's MHG symbol list).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230760
void mcsls_init(int sock, s8 me, u8 num) {
    int i;
    int j;
    f32 t;

    /* Clear everything; note the link and the player count; the session is starting and held. */
    memset(&mcsls_w, 0, sizeof(mcsls_w));
    mcsls_w.me = me;
    mcsls_w.sock = sock;
#ifdef VERSION_F2
    mcsls_w.num = num;
    send_health_ans = 0;
    mcsls_w.alive = num;
    gMcsPeakQueueSize = 0;
    /* The bytes that may wait unsent before the link counts as stalled: 8 (D_00249560's first number) until the
       game runs. */
    D_0024AE18 = D_00249560;
    mcsls_w.starting = 1;
    mcsls_w.holdStart = 1;
    gMcsSendPeaks[0] = 0;
    gMcsSendPeaks[1] = 0;
    gMcsSendPeaks[2] = 0;
    gMcsSendPeaks[3] = 0;
#else
    /* D_0023BBEC and D_0023BBE8: two File 1 counts cleared here; nothing else in the code uses them yet. */
    D_0023BBEC = 0;
    mcsls_w.num = num;
    D_0023BBE8 = 0;
    mcsls_w.alive = num;
    send_health_ans = 0;
    mcsls_w.starting = 1;
    mcsls_w.holdStart = 1;
#endif
    /* Every player is still in. */
    for (i = 0; i < mcsls_w.num; i++) {
        mcsls_w.pl[i].alive = 1;
    }
    /* Empty the queues: the link's own (2,048 or 1,024 bytes), the game's (2,048 to send, 16,384 received) and one per
       player (4,096). */
    tmplCCnNetMsg_CnClear(&tcp_recv_buff, _tcp_recv_buff, 2048);
    tmplCCnNetMsg_CnClear(&tcp_send_buff, _tcp_send_buff, 2048);
    tmplCCnNetMsg_CnClear(&udp_send_buff, _udp_send_buff, 1024);
    tmplCCnNetMsg_CnClear(&rudp_send_buff, _rudp_send_buff, 1024);
    tmplCCnNetMsg_CnClear(&app_send_que, _app_send_que, 2048);
    tmplCCnNetMsg_CnClear(&app_recv_que, _app_recv_que, 16384);
    for (j = 0; j < mcsls_w.num; j++) {
        tmplCCnNetMsg_CnClear(&mcs_recv_que[j], _mcs_recv_que[j], 4096);
    }
    /* Start the link's layer and the clocks: each player's last message time is now. */
    CnInetMcsInitialize(sock);
    t = CngNetTimeGet();
    mcsls_w.t_prev = t;
    mcsls_w.time = t;
    for (i = 0; i < mcsls_w.num; i++) {
        mcsls_w.pl[i].t_recv = mcsls_w.time;
    }
    mcsls_w.byteTime = mcsls_byte_send_time;
}
