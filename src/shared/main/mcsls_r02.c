// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* mcs session: waiting for the start, choosing the master player and handing received data to the game.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/mcsls_r02.c. */
/* The donor's name for a symbol the game's lists name otherwise. */
#ifdef VERSION_F2
#define send_health_ans D_0024AE20
#else
#define send_health_ans D_0023BBE4
#endif

#include "mh1/g_alias.h"
#include "mh1/types.h"
#include "mh1/mcsls.h"

/* The send window's stall count that is a critical error (File 2 keeps it in a variable). */
#ifdef VERSION_F2
extern s32 D_0024955C;
#define SWIN_LIMIT D_0024955C
#else
#define SWIN_LIMIT 0x384
#endif

extern f32 D_003181F4[], D_00239C90;
int mcsls_app_que_send(void);

#define MCSLS_ERR_SYNC()                                                                                               \
    do {                                                                                                               \
        mcsls_set_error(5, 0, 0);                                                                                      \
        mcsls_w.code = 0x15;                                                                                           \
        if (mcsls_w.x168 >= SWIN_LIMIT) {                                                                                   \
            mcsls_w.code = 0x10;                                                                                       \
        }                                                                                                              \
    } while (0)

extern CNMSG D_003120B0[];
#ifdef VERSION_F2
extern s32 D_0024AE1C;
extern s32 D_00325940[];
extern u8 D_003065AC[], D_003065AA[], D_003137BD[], D_003137BB[];
#endif
void mcsls_set_error(int a, int b, int c);
int CCnNetMsg_CnWriteU16();
int CCnNetMsg_CnWrite();
int CCnNetMsg_CnWriteU8();
void func_001CAB50(CNMSG *dst, CNMSG *src);
void mcsls_send_command_app_data(u8 *data, int n, int tag);
int CCnNetMsg_CnReadTop();
int CCnNetMsg_CnReadU8();
int CCnNetMsg_CnClear();
void mcsls_syssend_command_drop2(int a, int b);
int mcsls_send_size_get(CNMSG *q);
int CpInetTcpSend();
void *memmove(void *, void *, u32);
void *memcpy(void *, const void *, u32);

int CCnNetMsg_CnGetBuffSizeLeft();

int CCnNetMsg_CnGetMsgSize();

int CCnNetMsg_CnGetReadSize();

int CCnNetMsg_CnGetReadTopPtr();

int CCnNetMsg_CnPurgeData();

int CCnNetMsg_CnReadSeek();

int CCnNetMsg_CnReadU16();

void mcsls_send_command_syncfrag(int flag);

int mcsls_check_syncflag(int flag);

void mcsls_set_status(int st);

/* Waits at the start of an online session until the sync command has gone out and the players are ready. */
// src: MH1 0x00231050
void mcsls_r0_wait_start(void) {
    switch (mcsls_w.x07) {
    case 0:
        if (mcsls_w.x150 == 0) {
            mcsls_w.x07++;
            mcsls_send_command_syncfrag(2);
        case 1:
            if (mcsls_check_syncflag(2) != 0) {
                mcsls_set_status(4);
            }
        }
        break;
    }
}

/* Clears the start flag and moves the session to status 5. */
// src: MH1 0x002310D0
void mcsls_r0_start_init(void) {
    mcsls_w.x151 = 0;
    mcsls_set_status(5);
}

/* Once a timer passes its limit, runs a check and resets the timer when the check succeeds. */
void send_queued_app_data_on_timer(void) {
    if (D_003181F4[0] >= D_00239C90) {
        if (mcsls_app_que_send() != 0) {
            D_003181F4[0] = 0.0f;
        }
    }
}

/* Tells whether the send queue has room for n bytes of application data. */
// src: MH1 0x00231160
int mcsls_app_push_is_ready(int n) {
    if (mcsls_w.state == 5 && CCnNetMsg_CnGetMsgSize(&app_send_que) > 0xC8) {
        return 0;
    }
    if (CCnNetMsg_CnGetBuffSizeLeft(&app_send_que) > n + 2) {
        return 1;
    }
    return 0;
}

/* Appends an app message (n bytes, tagged with our player number) to the outgoing queue; error 5 when it does
   not fit. */
// src: mh1-xbox mcsls_app_push
void mcsls_app_push(int data, int n) {
    if (CCnNetMsg_CnGetBuffSizeLeft(&app_send_que) <= n + 2) {
        MCSLS_ERR_SYNC();
        return;
    }
    CCnNetMsg_CnWriteU16(&app_send_que, ((mcsls_w.me << 12) | (n & 0xFFF)) & 0xFFFF);
    CCnNetMsg_CnWrite(&app_send_que, data, n);
#ifdef VERSION_F2
    {
        s32 max = D_0024AE1C;
        s32 size = CCnNetMsg_CnGetReadSize(&app_send_que);

        if (max < size) {
            D_0024AE1C = size;
            D_00325940[0] = (D_003065AC[0] | (D_003137BD[0] << 8)) + (D_003065AA[0] | (D_003137BB[0] << 8)) * 1000;
        }
    }
#endif
    mcsls_w.napp++;
}

/* Moves waiting app messages (up to 0xC8 bytes, splitting a longer one into fragments) into app data packets,
   when the send window and our own queue have room. */
// src: mh1-xbox mcsls_app_que_send
int mcsls_app_que_send(void) {
    CNMSG q;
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

    if (mcsls_w.f10 <= mcsls_w.f144) {
        d = mcsls_w.f144 - mcsls_w.f10;
        mcsls_w.i14C = (u32)(600.0f * d);
        if (!(d <= D_00239C90)) {
            return 0;
        }
    }
    me = mcsls_w.me;
    room_t = CCnNetMsg_CnGetBuffSizeLeft(&tcp_send_buff);
    room_r = CCnNetMsg_CnGetBuffSizeLeft(&D_003120B0[me]);
    if (mcsls_w.pl[me].stock + mcsls_w.pl[me].nfrag < 8 && room_t > 0xC8 && room_r > 0xC8) {
        len = 0;
        over = 0;
        if (CCnNetMsg_CnGetMsgSize(&app_send_que) != 0) {
            func_001CAB50(&q, &app_send_que);
            while (CCnNetMsg_CnGetReadSize(&q) != 0) {
                h = CCnNetMsg_CnReadU16(&q) & 0xFFFF;
                n = h & 0xFFF;
                CCnNetMsg_CnReadSeek(&q, n);
                if (n + 4 + len < 0xC9) {
                    len += n + 2;
                    if (((h >> 12) & 0xF) != 0xF) {
                        break;
                    }
                } else {
                    if (len == 0) {
                        over = n - 0xC4;
                        len = 0xC6;
                    }
                    break;
                }
            }
        }
        if (len != 0) {
            if (over != 0) {
                mcsls_send_command_app_data(app_send_que.buf, len, 0x50);
                rest = app_send_que.size - len;
                memmove(app_send_que.buf + 2, app_send_que.buf + len, rest);
                app_send_que.size = rest + 2;
                app_send_que.rd = 0;
                head = (over & 0xFFF) | 0xF000;
                memcpy(app_send_que.buf, &head, 2);
            } else {
                mcsls_send_command_app_data(app_send_que.buf, len, 0x40);
                CCnNetMsg_CnPurgeData(&app_send_que, len);
            }
        }
        return 1;
    }
    return 0;
}

/* Tells whether any live player has received data waiting. */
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

/* Returns the index of the first live player, who acts as the master, or -1. */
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

/* Moves the next packet of each player's received queue to the game's queue, joining a fragmented one, and drops a
   player who left once its last packet is taken; 0 when nothing is ready or a packet is broken. */
// src: mh1-xbox mcsls_app_que_recv_rot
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
    for (i = 0; i < mcsls_w.num; i++) {
        if (mcsls_w.pl[i].stock != 0) {
            CCnNetMsg_CnReadTop(&D_003120B0[i]);
            if (mcsls_w.pl[i].fragsize != 0) {
                CCnNetMsg_CnReadSeek(&D_003120B0[i], mcsls_w.pl[i].fragsize);
            }
            len0 = CCnNetMsg_CnReadU8(&D_003120B0[i]) & 0xFF;
            v = CCnNetMsg_CnReadU8(&D_003120B0[i]) & 0xFF;
            switch (v & 0xF0) {
            case 0x40:
                if (mcsls_w.pl[i].alive == 2 && mcsls_w.pl[i].stock == 1) {
                    mcsls_w.pl[i].alive = 0;
                    mcsls_w.alive--;
                    mcsls_w.master = mcsls_calc_master_id();
                    mcsls_syssend_command_drop2(i & 0xFF, mcsls_w.master);
                    CCnNetMsg_CnClear(&D_003120B0[i]);
                    mcsls_w.pl[i].npull++;
                    mcsls_w.pl[i].stock = 0;
                    mcsls_w.pl[i].fragsize = 0;
                    mcsls_w.pl[i].nfrag = 0;
                    break;
                }
                CCnNetMsg_CnReadTop(&D_003120B0[i]);
                if (mcsls_w.pl[i].nfrag != 0) {
                    for (j = 0; j < mcsls_w.pl[i].nfrag; j++) {
                        v = CCnNetMsg_CnReadU8(&D_003120B0[i]) & 0xFF;
                        CCnNetMsg_CnReadU8(&D_003120B0[i]);
                        if (j > 0) {
                            CCnNetMsg_CnReadU16(&D_003120B0[i]);
                            v = (v - 2) & 0xFF;
                        }
                        t = (v & 0xFF) - 2;
                        CCnNetMsg_CnWrite(&app_recv_que, CCnNetMsg_CnGetReadTopPtr(&D_003120B0[i]), t);
                        CCnNetMsg_CnReadSeek(&D_003120B0[i], t);
                    }
                    l = CCnNetMsg_CnReadU8(&D_003120B0[i]) & 0xFF;
                    CCnNetMsg_CnReadU8(&D_003120B0[i]);
                    CCnNetMsg_CnReadU16(&D_003120B0[i]);
                    l = l & 0xFF;
                    if (l < 5) {
                        MCSLS_ERR_SYNC();
                        return 0;
                    }
                    t = l - 4;
                    if (t > 0) {
                        CCnNetMsg_CnWrite(&app_recv_que, CCnNetMsg_CnGetReadTopPtr(&D_003120B0[i]), t);
                        CCnNetMsg_CnReadSeek(&D_003120B0[i], t);
                    }
                } else {
                    l = CCnNetMsg_CnReadU8(&D_003120B0[i]) & 0xFF;
                    CCnNetMsg_CnReadU8(&D_003120B0[i]);
                    t = (l & 0xFF) - 2;
                    if (t != 0) {
                        CCnNetMsg_CnWrite(&app_recv_que, CCnNetMsg_CnGetReadTopPtr(&D_003120B0[i]), t);
                        CCnNetMsg_CnReadSeek(&D_003120B0[i], t);
                    }
                }
                CCnNetMsg_CnPurgeData(&D_003120B0[i], -1);
                mcsls_w.pl[i].npull++;
                mcsls_w.pl[i].stock--;
                mcsls_w.pl[i].fragsize = 0;
                mcsls_w.pl[i].nfrag = 0;
                if (mcsls_w.pl[i].stock != 0 || mcsls_w.pl[i].nfrag != 0) {
                    if (D_003120B0[i].size == 0) {
                        MCSLS_ERR_SYNC();
                        return 0;
                    }
                }
                break;
            case 0x50:
                mcsls_w.pl[i].fragsize += len0 & 0xFF;
                mcsls_w.pl[i].nfrag++;
                mcsls_w.pl[i].stock--;
                if ((mcsls_w.pl[i].stock != 0 || mcsls_w.pl[i].nfrag != 0) && D_003120B0[i].size == 0) {
                    MCSLS_ERR_SYNC();
                    return 0;
                }
                break;
            default:
                MCSLS_ERR_SYNC();
                return 0;
            }
            CCnNetMsg_CnReadTop(&D_003120B0[i]);
        }
    }
    return 1;
}

/* Reads one tagged piece of application data from the receive queue; returns 0 when it is empty. */
// src: MH1 0x00231AC0
int mcsls_app_pull(s32 *data, s32 *tag) {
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

/* Discards everything in the receive queue. */
// src: MH1 0x00231B60
void mcsls_app_purge(void) {
    CCnNetMsg_CnPurgeData(&app_recv_que, -1);
}

/* Empty handler for a player dropping out. */
void mcsls_r0_user_drop(void) {
}

/* Empty handler for an error. */
void mcsls_r0_error(void) {
}

/* Empty handler for closing the session. */
void mcsls_r0_close(void) {
}

/* Sends the queued bytes to the server, as many whole packets as mcsls_send_size_get allows; a keep-alive packet first
   when nothing has gone out for a second or the server asked for one. */
// src: mh1-xbox mcsls_send
void mcsls_send(void) {
    int n;
    int r;
    f32 d;

    if (mcsls_w.state == 7) {
        return;
    }
    if ((CCnNetMsg_CnGetMsgSize(&tcp_send_buff) == 0 && (mcsls_w.time - mcsls_w.t_send) > 1.0f) ||
        send_health_ans != 0) {
        CCnNetMsg_CnWriteU8(&tcp_send_buff, 2);
        CCnNetMsg_CnWriteU8(&tcp_send_buff, ((mcsls_w.me & 0xF) | 0xF0) & 0xFF);
        send_health_ans = 0;
    }
    while ((n = mcsls_send_size_get(&tcp_send_buff)) != 0) {
        if (n != 0) {
            r = CpInetTcpSend(mcsls_w.sock, tcp_send_buff.buf, (s16)n);
            if (r < -1) {
                mcsls_set_error(2, r, 0);
                mcsls_w.code = 4;
                if (mcsls_w.x168 >= SWIN_LIMIT) {
                    mcsls_w.code = 0x10;
                }
                return;
            }
            mcsls_w.nsent += n;
            mcsls_w.nsent16 += n;
            d = (f32)n * mcsls_w.f148;
#ifdef VERSION_F2
            if (!(mcsls_w.f10 <= mcsls_w.f144)) {
#else
            if (mcsls_w.f10 < mcsls_w.f144) {
#endif
                mcsls_w.f144 = mcsls_w.f10 + d;
            } else {
                mcsls_w.f144 = mcsls_w.f144 + d;
            }
            CCnNetMsg_CnPurgeData(&tcp_send_buff, n);
            mcsls_w.t_send = mcsls_w.time;
        }
    }
}
