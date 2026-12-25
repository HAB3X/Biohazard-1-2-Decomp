// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | online > connection > mcs_session_start.c */
/* The mcs session (the part of online play that keeps the four players' games in step during a game): waiting for the
   start, choosing the master player (the one whose game leads), and passing the game's data between the players. The
   game's messages ("app data") wait in a send queue (app_send_que); they go out in packets of at most 200 bytes through
   the connection to the server (tcp_send_buff), and what comes in is sorted into one queue per player (mcs_recv_que),
   then into the game's receive queue (app_recv_que), where mcsls_app_pull reads it. Each packet starts with a length
   byte and a byte whose low 4 bits are the sender's player number and high 4 bits its kind (0x40 a whole message, 0x50
   a piece of a longer one). Sizes are in bytes, times in seconds.

   Words used here: a packet is one bundle of bytes sent over the network at once; a queue is a waiting line of
   messages kept in memory; a buffer is a block of memory that holds data on its way out or in.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/main/net/mcsls_r02.c.

   Games: Both games.
   Versions: Japanese. */

#include "capcom/g_alias.h"
#include "capcom/types_4.h"
#include "capcom/mcsls.h"
#include "collection_f2.h"
#include "open_source_newlib_decls.h"
#include "mcs_session_start_decls.h"


int mcsls_app_que_send(void);

#define MCSLS_ERR_SYNC()                                                                                               \
    do {                                                                                                               \
        mcsls_set_error(5, 0, 0);                                                                                      \
        mcsls_w.code = 0x15;                                                                                           \
        if (mcsls_w.stallFrames >= MCSLS_STALL_LIMIT) {                                                                \
            mcsls_w.code = 0x10;                                                                                       \
        }                                                                                                              \
    } while (0)

int CCnNetMsg_CnWrite();

/* The session's start: once the start hold is let go (mcsls_run_game_move, right after mcsls_init), tells the others
   once (sync flag 2), then waits until every live player has said the same, and moves on to the start step. Runs every
   frame while a game is starting online. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00231050
void mcsls_r0_wait_start(void) {
    switch (mcsls_w.step) {
    case 0:
        if (mcsls_w.holdStart != 0) {
            break;
        }
        mcsls_w.step++;
        mcsls_send_command_syncfrag(2);
        /* fallthrough */
    case 1:
        if (mcsls_check_syncflag(2) != 0) {
            mcsls_set_status(MCSLS_ST_START_INIT);
        }
        break;
    }
}

/* Marks the session as past its start and moves it to status 5 (the game is running). It runs once, the frame after
   every player has said they are ready (mcsls_r0_wait_start moves the session to this step). Name: from Monster
   Hunter 1's decomp (mh1-xbox).
   Games: File 1 only.
   Versions: Japanese. */
// src: MH1 0x002310D0
void mcsls_r0_start_init(void) {
    mcsls_w.starting = 0;
    mcsls_set_status(MCSLS_ST_GAME);
}

/* Sends the queued game messages, at most every fifteenth of a second; when the send window has no room it tries again
   the next frame. Runs every frame of an online game. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void mcsls_r0_game_move(void) {
    if (mcsls_w.t_que >= kOneFifteenth) {
        if (mcsls_app_que_send() != 0) {
            mcsls_w.t_que = 0.0f;
        }
    }
}

/* Says whether the send queue has room for n more bytes of game messages (during a game, also no more than 200 bytes
   waiting). Out: 1 when it has, else 0. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called every frame of an online game, before the game queues a message (CngGetTrafficLevel).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00231160
int mcsls_app_push_is_ready(int n) {
    if (mcsls_w.state == MCSLS_ST_GAME && CCnNetMsg_CnGetMsgSize(&app_send_que) > 200) {
        return 0;
    }
    if (CCnNetMsg_CnGetBuffSizeLeft(&app_send_que) > n + 2) {
        return 1;
    }
    return 0;
}

/* Adds a game message (n bytes, at most 4,095) to the send queue, behind a two-byte head that holds our player number
   and the message's length (kept as player number x 4,096 + length); a full queue is error 5 (the session's sync
   error). Runs each time the game sends something to the others.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   How the games differ: File 2 also notes the largest the queue has been, and where (room and scenario), in
   gMcsPeakQueueSize and gMcsSendPeaks.

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002311E0
void mcsls_app_push(u8 *data, int n) {
    if (CCnNetMsg_CnGetBuffSizeLeft(&app_send_que) <= n + 2) {
        MCSLS_ERR_SYNC();
        return;
    }
    CCnNetMsg_CnWriteU16(&app_send_que, ((mcsls_w.me << 12) | (n & 0xFFF)) & 0xFFFF);
    CCnNetMsg_CnWrite(&app_send_que, data, n);
#ifdef VERSION_F2
    {
        s32 max = gMcsPeakQueueSize;
        s32 size = CCnNetMsg_CnGetReadSize(&app_send_que);

        /* A new largest queue: keep its size and where it happened (scenario x 1,000 + room; D_003137BB and
           D_003137BD are the second bytes of the scenario and room numbers). */
        if (max < size) {
            gMcsPeakQueueSize = size;
            gMcsSendPeaks[0] = (gOptionsRoom[0] | (D_003137BD[0] << 8)) + (gOptionsScenario[0]
                    | (D_003137BB[0] << 8)) * 1000;
        }
    }
#endif
    mcsls_w.napp++;
}

/* Moves waiting game messages into one packet (200 bytes at most) and sends it, when the sending budget, the server
   connection's buffer and our own receive queue all have room. A message longer than a packet goes in pieces. Out: 1
   when it had room (sent or not), 0 when it must wait. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Runs every frame of an online game.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002312C0
int mcsls_app_que_send(void) {
    CCnNetMsg q;
    s16 head;
    f32 d;
    int me;
    int room_r;
    int rest;
    int room_t;
    int len;
    int over;
    int n;
    int h;

    /* The sending budget (600 bytes a second): wait while more than a fifteenth of a second of it is still owed. */
    if (mcsls_w.clock <= mcsls_w.sendFreeAt) {
        d = mcsls_w.sendFreeAt - mcsls_w.clock;
        mcsls_w.bytesOwed = (u32)(600.0f * d);
        if (!(d <= kOneFifteenth)) {
            return 0;
        }
    }
    me = mcsls_w.me;
    room_t = CCnNetMsg_CnGetBuffSizeLeft(&tcp_send_buff);
    room_r = CCnNetMsg_CnGetBuffSizeLeft(&mcs_recv_que[me]);
    /* Room: fewer than 8 of our own packets waiting, and over 200 bytes free in both buffers. */
    if (mcsls_w.pl[me].stock + mcsls_w.pl[me].nfrag < 8 && room_t > 200 && room_r > 200) {
        len = 0;
        over = 0;
        if (CCnNetMsg_CnGetMsgSize(&app_send_que) != 0) {
            CCnNetMsg_Construct(&q, &app_send_que);
            /* Take whole messages while they fit in 200 bytes, up to the end of a message that is not a piece (tag 0xF
               marks a piece going on). */
            while (CCnNetMsg_CnGetReadSize(&q) != 0) {
                h = CCnNetMsg_CnReadU16(&q) & 0xFFFF;
                n = h & 0xFFF;
                CCnNetMsg_CnReadSeek(&q, n);
                if (n + 4 + len < 0xC9) {   /* 0xC9 is 201: the message and its 2-byte head stay within 200 bytes */
                    len += n + 2;
                    if (((h >> 12) & 0xF) != 0xF) {
                        break;
                    }
                } else {
                    if (len == 0) {
                        over = n - 0xC4;    /* 0xC4 is 196: 196 data bytes go now; this many are left for later */
                        len = 0xC6;         /* 0xC6 is 198: the message's 2-byte head and those 196 bytes */
                    }
                    break;
                }
            }
        }
        if (len != 0) {
            /* A message too long: send its first 196 bytes as a piece (kind 0x50) and leave the rest at the queue's
               front, under a new head tagged 0xF with the bytes left. */
            if (over != 0) {
                mcsls_send_command_app_data(app_send_que.buf, len, 0x50);
                rest = app_send_que.size - len;
                memmove(app_send_que.buf + 2, app_send_que.buf + len, rest);
                app_send_que.size = rest + 2;
                app_send_que.rd = 0;
                head = (over & 0xFFF) | 0xF000;
                memcpy(app_send_que.buf, &head, 2);
            } else {
                /* Else send the whole messages (kind 0x40) and remove them from the queue. */
                mcsls_send_command_app_data(app_send_que.buf, len, 0x40);
                CCnNetMsg_CnPurgeData(&app_send_que, len);
            }
        }
        return 1;
    }
    return 0;
}

/* Says whether any live player has packets waiting in their own line of received messages (1 yes, 0 no). Name: from
   Monster Hunter 1's decomp (mh1-xbox).
   Called every frame of an online game.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00231570
int mcsls_app_que_recv_is_stock(void) {
    int i;

    for (i = 0; i < mcsls_w.num; i++) {
        if (mcsls_w.pl[i].alive != 0 && mcsls_w.pl[i].stock != 0) {
            return 1;
        }
    }
    return 0;
}

/* Finds the master player (the one whose console leads the session from then on): the first player still in the
   game. Out: their number, or -1 when none is left. It is called only when a player drops out or goes silent
   (mcsls_recv and mcsls_app_que_recv_rot), to pick the new master.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002315D0
int mcsls_calc_master_id(void) {
    int i;

    for (i = 0; i < mcsls_w.num; i++) {
        if (!mcsls_w.pl[i].alive) {
            continue;
        }
        return i;
    }
    return -1;
}

/* Hands each player's next waiting packet on to the game's receive queue, joining the pieces of a long message, and
   lets a player who left go once their last packet is taken. Runs every frame of an online game (mcsls_recv). Out: 0
   when nothing is waiting or a packet is broken (the session's sync error), else 1. Name: from Monster Hunter 1's
   decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00231630
int mcsls_app_que_recv_rot(void) {
    int i;
    int j;
    int len0;
    int l;
    int t;
    int v;

    if (mcsls_app_que_recv_is_stock() == 0) {
        return 0;
    }
    /* Each player with packets waiting: read the next one's length and kind (after the pieces already counted). */
    for (i = 0; i < mcsls_w.num; i++) {
        if (mcsls_w.pl[i].stock != 0) {
            CCnNetMsg_CnReadTop(&mcs_recv_que[i]);
            if (mcsls_w.pl[i].fragsize != 0) {
                CCnNetMsg_CnReadSeek(&mcs_recv_que[i], mcsls_w.pl[i].fragsize);
            }
            len0 = CCnNetMsg_CnReadU8(&mcs_recv_que[i]) & 0xFF;
            v = CCnNetMsg_CnReadU8(&mcs_recv_que[i]) & 0xFF;
            switch (v & 0xF0) {
            case 0x40:
                /* A whole message, or the last piece of one. */
                /* A player leaving (alive 2) whose last packet this is: let them go, choose the master again and tell
                   the others. */
                if (mcsls_w.pl[i].alive == 2 && mcsls_w.pl[i].stock == 1) {
                    mcsls_w.pl[i].alive = 0;
                    mcsls_w.alive--;
                    mcsls_w.master = mcsls_calc_master_id();
                    mcsls_syssend_command_drop2(i & 0xFF, mcsls_w.master);
                    CCnNetMsg_CnClear(&mcs_recv_que[i]);
                    mcsls_w.pl[i].npull++;
                    mcsls_w.pl[i].stock = 0;
                    mcsls_w.pl[i].fragsize = 0;
                    mcsls_w.pl[i].nfrag = 0;
                    break;
                }
                CCnNetMsg_CnReadTop(&mcs_recv_que[i]);
                /* After pieces: copy each piece's data (less its heads), then this last one's. */
                if (mcsls_w.pl[i].nfrag != 0) {
                    for (j = 0; j < mcsls_w.pl[i].nfrag; j++) {
                        v = CCnNetMsg_CnReadU8(&mcs_recv_que[i]) & 0xFF;
                        CCnNetMsg_CnReadU8(&mcs_recv_que[i]);
                        if (j > 0) {
                            CCnNetMsg_CnReadU16(&mcs_recv_que[i]);
                            v = (v - 2) & 0xFF;
                        }
                        t = (v & 0xFF) - 2;
                        CCnNetMsg_CnWrite(&app_recv_que, CCnNetMsg_CnGetReadTopPtr(&mcs_recv_que[i]), t);
                        CCnNetMsg_CnReadSeek(&mcs_recv_que[i], t);
                    }
                    l = CCnNetMsg_CnReadU8(&mcs_recv_que[i]) & 0xFF;
                    CCnNetMsg_CnReadU8(&mcs_recv_que[i]);
                    CCnNetMsg_CnReadU16(&mcs_recv_que[i]);
                    l = l & 0xFF;
                    if (l < 5) {
                        MCSLS_ERR_SYNC();
                        return 0;
                    }
                    t = l - 4;
                    if (t > 0) {
                        CCnNetMsg_CnWrite(&app_recv_que, CCnNetMsg_CnGetReadTopPtr(&mcs_recv_que[i]), t);
                        CCnNetMsg_CnReadSeek(&mcs_recv_que[i], t);
                    }
                } else {
                    /* A single packet: copy its data. */
                    l = CCnNetMsg_CnReadU8(&mcs_recv_que[i]) & 0xFF;
                    CCnNetMsg_CnReadU8(&mcs_recv_que[i]);
                    t = (l & 0xFF) - 2;
                    if (t != 0) {
                        CCnNetMsg_CnWrite(&app_recv_que, CCnNetMsg_CnGetReadTopPtr(&mcs_recv_que[i]), t);
                        CCnNetMsg_CnReadSeek(&mcs_recv_que[i], t);
                    }
                }
                /* Remove what was taken; packets still counted with an empty queue are a sync error. */
                CCnNetMsg_CnPurgeData(&mcs_recv_que[i], -1);
                mcsls_w.pl[i].npull++;
                mcsls_w.pl[i].stock--;
                mcsls_w.pl[i].fragsize = 0;
                mcsls_w.pl[i].nfrag = 0;
                if (mcsls_w.pl[i].stock != 0 || mcsls_w.pl[i].nfrag != 0) {
                    if (mcs_recv_que[i].size == 0) {
                        MCSLS_ERR_SYNC();
                        return 0;
                    }
                }
                break;
            case 0x50:
                /* A piece: count it and wait for the rest. */
                mcsls_w.pl[i].fragsize += len0 & 0xFF;
                mcsls_w.pl[i].nfrag++;
                mcsls_w.pl[i].stock--;
                if ((mcsls_w.pl[i].stock != 0 || mcsls_w.pl[i].nfrag != 0) && mcs_recv_que[i].size == 0) {
                    MCSLS_ERR_SYNC();
                    return 0;
                }
                break;
            default:
                /* Any other kind (not 0x40, a whole message, or 0x50, a piece): a sync error. */
                MCSLS_ERR_SYNC();
                return 0;
            }
            CCnNetMsg_CnReadTop(&mcs_recv_que[i]);
        }
    }
    return 1;
}

/* Takes the next game message from the game's receive queue: *data is set to where the message sits in the queue (it
   is not copied) and *tag to the sender's player number, read from the message's two-byte head. Out: its length in
   bytes, or 0 when the queue is empty. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called each time the game reads a message from the other players (CngRecvMsg).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00231AC0
int mcsls_app_pull(u8 **data, int *tag) {
    int h;
    int n;

    if (CCnNetMsg_CnGetReadSize(&app_recv_que) == 0) {
        return 0;
    }
    h = CCnNetMsg_CnReadU16(&app_recv_que) & 0xFFFF;
    *tag = (h >> 12) & 0xF;
    n = h & 0xFFF;
    *data = CCnNetMsg_CnGetReadTopPtr(&app_recv_que);
    CCnNetMsg_CnReadSeek(&app_recv_que, n);
    return n;
}

/* Removes the game messages already read from the game's line of received messages and moves what is left to the
   front. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called after the game reads messages from the other players.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00231B60
void mcsls_app_purge(void) {
    CCnNetMsg_CnPurgeData(&app_recv_que, -1);
}

/* The handler for a player dropping out: does nothing. Name: from Monster Hunter 1's decomp (mh1-xbox).
   An entry of the session's table of handlers (_jump_tbl).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00231130
void mcsls_r0_user_drop(void) {
}

/* The handler for an error: does nothing. Name: from Monster Hunter 1's decomp (mh1-xbox).
   An entry of the session's table of handlers (_jump_tbl).
   Games: File 1 only.
   Versions: Japanese. */
// src: MH1 0x00231140
void mcsls_r0_error(void) {
}

/* The handler for closing the session: does nothing. Name: from Monster Hunter 1's decomp (mh1-xbox).
   An entry of the session's table of handlers (_jump_tbl).
   Games: File 1 only.
   Versions: Japanese. */
// src: MH1 0x00231150
void mcsls_r0_close(void) {
}

/* mcsls_send: mcsls_ stands for keeping online players in step.
   Sends what is waiting for the server, as many whole packets as mcsls_send_size_get allows; first a keep-alive packet
   (kind 0xF0, a tiny message that only says "still here") when nothing has gone out for a second or the server asked
   whether we are there. Each send adds to the sending budget, a limit on bytes a second so the link is not flooded.
   Runs every frame of an online game. A failed send is error 2 (code 4; 0x10 when the game has stalled too long). Name:
   from Monster Hunter 1's decomp (mh1-xbox).

   How the games differ: File 1's budget test is the wrong way round (see the @bug note); File 2's is right.

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00231B70
void mcsls_send(void) {
    int n;
    int r;
    f32 d;

    if (mcsls_w.state == MCSLS_ST_ERROR) {
        return;
    }
    /* The keep-alive packet: 2 bytes, our number and kind 0xF0. */
    if ((CCnNetMsg_CnGetMsgSize(&tcp_send_buff) == 0 && (mcsls_w.time - mcsls_w.t_send) > 1.0f) ||
        send_health_ans != 0) {
        CCnNetMsg_CnWriteU8(&tcp_send_buff, 2);
        CCnNetMsg_CnWriteU8(&tcp_send_buff, ((mcsls_w.me & 0xF) | 0xF0) & 0xFF);
        send_health_ans = 0;
    }
    /* Code note: the second test of n repeats the loop's own test; the original's machine code has it too. */
    /* Send each packet; count the bytes and add their time to the sending budget. */
    while ((n = mcsls_send_size_get(&tcp_send_buff)) != 0) {
        if (n != 0) {
            r = CpInetTcpSend(mcsls_w.sock, tcp_send_buff.buf, (s16)n);
            if (r < -1) {
                mcsls_set_error(2, r, 0);
                mcsls_w.code = 4;
                if (mcsls_w.stallFrames >= MCSLS_STALL_LIMIT) {
                    mcsls_w.code = 0x10;
                }
                return;
            }
            mcsls_w.nsent += n;
            mcsls_w.nsent16 += n;
            d = (f32)n * mcsls_w.byteTime;
#ifdef VERSION_F2
            if (!(mcsls_w.clock <= mcsls_w.sendFreeAt)) {
                mcsls_w.sendFreeAt = mcsls_w.clock + d;
            } else {
                mcsls_w.sendFreeAt = mcsls_w.sendFreeAt + d;
            }
#else
            /* @bug: the test is the wrong way round (File 2 and Monster Hunter have it right). While the send budget is
               still in use, its end is restarted from now and the bytes still owed are forgotten; once it is free,
               the bytes are added to an end time already past, so the budget seldom holds back the next send. */
            if (mcsls_w.clock < mcsls_w.sendFreeAt) {
                mcsls_w.sendFreeAt = mcsls_w.clock + d;
            } else {
                mcsls_w.sendFreeAt = mcsls_w.sendFreeAt + d;
            }
#endif
            CCnNetMsg_CnPurgeData(&tcp_send_buff, n);
            mcsls_w.t_send = mcsls_w.time;
        }
    }
}

/* Reads what came in from the server and sorts it. Runs every frame of an online game. Then lets go of each player who
   has been silent for MCSLS_DROP_TIMEOUT seconds (and chooses the master again), and hands the waiting packets on to
   the game. Name: from Monster Hunter 1's decomp (mh1-xbox).
     Kinds (high 4 bits of a packet's second byte):
     0xF0  keep-alive: nothing to do
     0x60  from the server: 0x1021 asks whether we are there (answered by the next send)
     0x90  a start-up point: 4 adds one to the player's count of point 4, 0 asks us to send point 1, others are
           marked as reached
     0x20  a ping: sent back to its sender as kind 0x30
     0x30  our ping's answer: its time there and back, in thousandths of a second
     0x40, 0x50  game data (whole or a piece): into the player's own line of received messages
     0x70, 0x80  game data in another form: stored as 0x40 / 0x50 without its extra byte
   A packet from a player number out of range is the session's sync error; so is one that claims to be from ourselves,
   except kind 0x60 (from the server).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 mcsls_recv (mh1-xbox mcsls_r0_nm.c): the same steps; Outbreak's differences written from the assembly
void mcsls_recv(void) {
    CCnNetMsg *rb = &tcp_recv_buff;
    CNMSGB msg;
    int v;
    int l;
    int cmd;
    int id;
    int k;
    int n;
    int i;
    int pid;
    f32 f;
    CCnNetMsg *q;

    if (mcsls_w.state == MCSLS_ST_ERROR) {
        return;
    }
    for (;;) {
        /* Read the connection when the buffer is empty; nothing more: stop. An error from the read ends the session
           (error 2, code 3). */
        v = rb->size;
        if (v == 0) {
            v = CnInetMcsReceive((s8 *)rb->buf, rb->cap);
            if (v > 0) {
                mcsls_w.pl[mcsls_w.me].t_recv = mcsls_w.time;
            }
        }
        if (v == 0) {
            break;
        }
        if (v > 0) {
        rb->size = v;
        mcsls_w.nrecv += v;
        mcsls_w.nrecv16 += v;
        CCnNetMsg_CnReadTop(&tcp_recv_buff);
        while (CCnNetMsg_CnGetReadSize(&tcp_recv_buff) != 0) {
            CCnNetMsg_Construct(&msg, &tcp_recv_buff);
            l = CCnNetMsg_CnReadU8(&msg) & 0xFF;
            v = CCnNetMsg_CnReadU8(&msg) & 0xFF;
            id = v & 0xF;
            cmd = v & 0xF0;
            /* The sender's number must be a player's, and not ours; packets of players gone are skipped. */
            if (id < 0 || id >= mcsls_w.num) {
                MCSLS_ERR_SYNC();
                return;
            }
            if (cmd != 0x60) {
                if (id == mcsls_w.me) {
                    MCSLS_ERR_SYNC();
                    return;
                }
                if (mcsls_w.pl[id].alive == 0) {
                    CCnNetMsg_CnReadSeek(&tcp_recv_buff, l & 0xFF);
                    continue;
                }
            }
            if (cmd != 0x60) {
                mcsls_w.pl[id].nrecv++;
                mcsls_w.pl[id].t_recv = mcsls_w.time;
            }
            /* By the packet's kind (see the list above). */
            switch (cmd) {
            case 0xF0:
                break;
            case 0x60:
                CCnNetMsg_CnRead(&msg, &msg.code, 2);
                CCnNetMsg_CnRead(&msg, &msg.code, 2);
                switch (((msg.code << 8) & 0xFF00) | ((msg.code >> 8) & 0xFF)) {
                case 0x1032:
                    break;
                case 0x1021:
                    send_health_ans = 1;
                    break;
                }
                break;
            case 0x90:
                k = CCnNetMsg_CnReadU8(&msg) & 0xFF;
                switch (k) {
                case 4:
                    mcsls_w.pl[id].sync_lv++;
                    break;
                case 0:
                    mcsls_send_command_syncfrag(1);
                    break;
                default:
                    mcsls_w.pl[id].sync |= (1 << k) & 0xFF;
                    break;
                }
                break;
            case 0x20:
                CCnNetMsg_CnWriteU8(&tcp_send_buff, ((l & 0xFF) + 1) & 0xFF);
                CCnNetMsg_CnWriteU8(&tcp_send_buff, ((mcsls_w.me & 0xF) | 0x30) & 0xFF);
                CCnNetMsg_CnWriteU8(&tcp_send_buff, id & 0xFF);
                CngNet_MSG_Write(&tcp_send_buff, CCnNetMsg_CnGetReadTopPtr(&msg.m), (l & 0xFF) - 2);
                break;
            case 0x30:
                if (mcsls_w.me == (CCnNetMsg_CnReadU8(&msg) & 0xFF)) {
                    pid = CCnNetMsg_CnReadU8(&msg) & 0xFF;
                    f = mcsls_w.time - CCnNetMsg_CnReadNetTime(&msg);
                    mcsls_w.pl[id].ping[pid] = (u32)(1000.0f * f);
                    mcsls_w.pl[id].ping_id = pid;
                }
                break;
            case 0x40:
            case 0x50:
                mcsls_w.pl[id].sent++;
                CCnNetMsg_CnWrite(&mcs_recv_que[id], CCnNetMsg_CnGetReadTopPtr(&tcp_recv_buff), l & 0xFF);
                mcsls_w.pl[id].stock++;
                break;
            case 0x70:
            case 0x80:
                n = l & 0xFF;
                mcsls_w.pl[id].sent++;
                q = &mcs_recv_que[id];
                CCnNetMsg_CnWriteU8(q, (n - 1) & 0xFF);
                CCnNetMsg_CnWriteU8(q, ((cmd - 0x30) | id) & 0xFF);
                CCnNetMsg_CnWrite(q, CCnNetMsg_CnGetReadTopPtr(&tcp_recv_buff) + 2, n - 3);
                mcsls_w.pl[id].stock++;
                break;
            }
            CCnNetMsg_CnReadSeek(&tcp_recv_buff, l & 0xFF);
        }
        CCnNetMsg_CnPurgeData(&tcp_recv_buff, -1);
        } else {
            mcsls_set_error(2, v, 0);
            mcsls_w.code = 3;
            if (mcsls_w.stallFrames >= MCSLS_STALL_LIMIT) {
                mcsls_w.code = 0x10;
            }
            break;
        }
    }
    /* Let go of players silent too long, and choose the master again. */
    for (i = 0; i < mcsls_w.num; i++) {
        if (i != mcsls_w.me && mcsls_w.pl[i].alive == 1 && (mcsls_w.time - mcsls_w.pl[i].t_recv) > MCSLS_DROP_TIMEOUT) {
            mcsls_w.pl[i].alive = 0;
            mcsls_w.alive--;
            mcsls_w.master = mcsls_calc_master_id();
            mcsls_syssend_command_drop2(i & 0xFF, mcsls_w.master);
        }
    }
    /* Hand every waiting packet on to the game. */
    while (mcsls_app_que_recv_rot() != 0) {
    }
}
