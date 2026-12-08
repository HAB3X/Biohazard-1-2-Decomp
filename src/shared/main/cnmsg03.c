/* Lobby messages: the 'Bob' (byte-swapped) readers and the mcs execute state.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cnmsg03.c. */
/* The donor's name for a symbol the game's lists name otherwise. */
#ifdef VERSION_F2
#define send_health_ans D_0024AE20
#else
#define send_health_ans D_0023BBE4
#endif

#ifdef VERSION_F2   /* File 2's addresses */
#define D_003181B0 D_003257B0
#define D_003179B0 D_00324FB0
#define D_00317190 D_00324790
#define D_00317170 D_00324770
#define D_00316D70 D_00324370
#define D_00316D50 D_00324350
#define D_00316950 D_00323F50
#define D_00316130 D_00323730
#define D_00312110 D_0031F710
#define D_0030E0B0 D_0031B6B0
#define D_00239C8C D_00249114
#endif
#include "mh1/types.h"
#include "mh1/mcsls.h"
extern u8 D_00318320[16];


int CngNet_MSGBOB_ReadU16();

int CCnNetMsg_CnReadU8(void *);
f32 func_001CC130(void);
void func_001C9D60(void);
void mcsls_send(void);
void mcsls_set_error(int a, int b, int c);
int CpInetTcpGetStatus();
extern void (*D_002186A0[])(void);
#ifdef VERSION_F2
extern s32 D_0024AE1C, D_0024AE18, D_00249560;
extern s32 D_00325940[];
#else
extern s32 D_0023BBEC, D_0023BBE8;
#endif
extern CNMSG D_003181B0, D_00317170, D_00316D50, D_003120B0[];
extern u8 D_003179B0[], D_00317190[], D_00316D70[], D_00316950[], D_00316130[], D_00312110[];
extern u8 D_0030E0B0[][0x1000];
extern f32 D_00239C8C;
void *memset(void *, int, u32);
void tmplCCnNetMsg_CnClear(CNMSG *m, void *buf, int size);
int CnInetMcsInitialize(int sock);
void mcsls_session_init(int sock, s8 me, u8 num);

/* Reads a 16-bit value from a byte-swapped message. */
// src: MH1 0x00230710
int CCnNetMsgBob_CnReadU16(void *a) {
    return CngNet_MSGBOB_ReadU16(a);
}

/* Reads one byte from a byte-swapped message. */
// src: MH1 0x00230720
int CCnNetMsgBob_CnReadU8(void *a) {
    return CCnNetMsg_CnReadU8(a);
}

/* Returns the session's execute state. */
// src: MH1 0x00230730
int mcsls_get_execute_state(void) {
    return mcsls_w.x151;
}

/* Clears the byte that holds the pending network service request. */
void clear_network_service_request_byte(void) {
    D_00318320[0] = 0;
}

/* One frame of the session: the clock, receiving, the current state's step, sending, ageing the byte counters
   each second and watching for a stalled session or a shrinking send window. -1 once the session has ended. */
// src: mh1-xbox mcsls_move
int mcsls_run_frame(void) {
    s32 st[2];
    f32 now;
    f32 dt;
    f32 t;
    u16 w;

    now = func_001CC130();
    mcsls_w.time = now;
    dt = now - mcsls_w.t_prev;
    mcsls_w.t_prev = now;
    mcsls_w.dt = dt;
    mcsls_w.f10 = (f32)(mcsls_w.f10 + mcsls_w.dt);
    func_001C9D60();
    D_002186A0[mcsls_w.state]();
    mcsls_send();
    t = mcsls_w.t_sec + mcsls_w.dt;
    mcsls_w.t_sec = t;
    if (!(t <= 1.0f)) {
        mcsls_w.t_sec = t - 1.0f;
        mcsls_w.nsent_prev = mcsls_w.nsent16;
        mcsls_w.nrecv_prev = mcsls_w.nrecv16;
        mcsls_w.nsent16 = 0;
        mcsls_w.nrecv16 = 0;
    }
    t = mcsls_w.t_que + mcsls_w.dt;
    mcsls_w.t_que = t;
    if (!(t <= 50.0f)) {
        mcsls_set_error(4, mcsls_w.state, mcsls_w.x07);
        mcsls_w.code = 0x12;
        if (mcsls_w.x168 >= 0x384) {
            mcsls_w.code = 0x10;
        }
    } else {
        if (CpInetTcpGetStatus(mcsls_w.sock, st) != 0) {
            mcsls_set_error(4, mcsls_w.state, mcsls_w.x07);
            mcsls_w.code = 0x13;
        } else {
            w = (u16)st[1];
            if (w > 0x1F38) {
                mcsls_w.x168 = 0;
            } else if (w < 0x1ECB) {
                if (mcsls_w.x168 < 0xFFFF) {
                    mcsls_w.x168++;
                }
            } else if (mcsls_w.x168 != 0) {
                mcsls_w.x168--;
            }
            if (mcsls_w.x168 >= 0x384) {
                mcsls_set_error(4, mcsls_w.state, mcsls_w.x07);
                mcsls_w.code = 0x10;
            }
        }
    }
    return -(mcsls_w.state == 7);
}

/* Sets up the mcs session over sock for num players (we are me): the state cleared, every player alive, the byte
   queues and the clocks. */
// src: mh1-xbox mcsls_init
void mcsls_session_init(int sock, s8 me, u8 num) {
    int i;
    int j;
    f32 t;

    memset(&mcsls_w, 0, 0x16C);
    mcsls_w.me = me;
    mcsls_w.sock = sock;
#ifdef VERSION_F2
    mcsls_w.num = num;
    send_health_ans = 0;
    mcsls_w.alive = num;
    D_0024AE1C = 0;
    D_0024AE18 = D_00249560;
    mcsls_w.x151 = 1;
    mcsls_w.x150 = 1;
    D_00325940[0] = 0;
    D_00325940[1] = 0;
    D_00325940[2] = 0;
    D_00325940[3] = 0;
#else
    D_0023BBEC = 0;
    mcsls_w.num = num;
    D_0023BBE8 = 0;
    mcsls_w.alive = num;
    send_health_ans = 0;
    mcsls_w.x151 = 1;
    mcsls_w.x150 = 1;
#endif
    for (i = 0; i < mcsls_w.num; i++) {
        mcsls_w.pl[i].alive = 1;
    }
    tmplCCnNetMsg_CnClear(&D_003181B0, D_003179B0, 0x800);
    tmplCCnNetMsg_CnClear(&tcp_send_buff, D_00317190, 0x800);
    tmplCCnNetMsg_CnClear(&D_00317170, D_00316D70, 0x400);
    tmplCCnNetMsg_CnClear(&D_00316D50, D_00316950, 0x400);
    tmplCCnNetMsg_CnClear(&app_send_que, D_00316130, 0x800);
    tmplCCnNetMsg_CnClear(&app_recv_que, D_00312110, 0x4000);
    for (j = 0; j < mcsls_w.num; j++) {
        tmplCCnNetMsg_CnClear(&D_003120B0[j], D_0030E0B0[j], 0x1000);
    }
    CnInetMcsInitialize(sock);
    t = func_001CC130();
    mcsls_w.t_prev = t;
    mcsls_w.time = t;
    for (i = 0; i < mcsls_w.num; i++) {
        mcsls_w.pl[i].t_recv = mcsls_w.time;
    }
    mcsls_w.f148 = D_00239C8C;
}
