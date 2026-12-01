/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/mcsls_r02.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/g_alias.h"
#include "mh1/types.h"
#include "mh1/mcsls.h"

void *memset(void *, int, int);
void *memcpy(void *, void *, int);
void *memmove(void *, void *, int);

int CCnNetMsg_CnGetBuffSizeLeft();
int CCnNetMsg_CnGetMsgSize();
int CCnNetMsg_CnGetReadSize();
int CCnNetMsg_CnGetReadTopPtr();
int CCnNetMsg_CnPurgeData();
int CCnNetMsg_CnRead();
f32 CCnNetMsg_CnReadNetTime();
int CCnNetMsg_CnReadSeek();
int CCnNetMsg_CnReadTop();
int CCnNetMsg_CnReadU16();
int CCnNetMsg_CnReadU8();
int CCnNetMsg_CnWrite();
int CCnNetMsg_CnWriteU16();
int CCnNetMsg_CnWriteU8();
int CCnNetMsg_CnClear();
int CCnNetMsg_Construct();
int CnInetMcsReceive();
int CngNet_MSG_Write();
int CpInetTcpSend();
int mcsls_send_size_get();
void mcsls_send_command_ping(int id);
void mcsls_send_command_syncfrag(int flag);
void mcsls_send_command_app_data();
int mcsls_check_syncflag(int flag);
void mcsls_set_status(int st);
void mcsls_set_error(int a, int b, int c);
void mcsls_syssend_command_drop2(int a, int b);
int mcsls_calc_master_id();
int mcsls_app_que_send();
int mcsls_app_que_recv_is_stock();
int mcsls_app_que_recv_rot();

#define MCSLS_ERR_SYNC()                    \
    do {                                    \
        mcsls_set_error(5, 0, 0);           \
        mcsls_w.code = 0x15;                \
        if (mcsls_w.x168 >= MCSLS_SWIN_LIMIT) { \
            mcsls_w.code = 0x10;            \
        }                                   \
    } while (0)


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


// src: MH1 0x002310D0
void mcsls_r0_start_init(void) {
    mcsls_w.x151 = 0;
    mcsls_set_status(5);
}

void mcsls_r0_game_move(void);

void mcsls_r0_user_drop(void);

void mcsls_r0_error(void);

void mcsls_r0_close(void);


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

void mcsls_app_push(int data, int n);

int mcsls_app_que_send(void);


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

int mcsls_app_que_recv_rot(void);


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


// src: MH1 0x00231B60
void mcsls_app_purge(void) {
    CCnNetMsg_CnPurgeData(&app_recv_que, -1);
}

void mcsls_send(void);
