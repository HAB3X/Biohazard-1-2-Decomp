/* mcs session: waiting for the start, choosing the master player and handing received data to the game.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/mcsls_r02.c. */
#include "mh1/g_alias.h"
#include "mh1/types.h"
#include "mh1/mcsls.h"

extern f32 D_003181F4[], D_00239C90;
int func_001C9320(void);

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

void func_001C9150(void) {
    if (D_003181F4[0] >= D_00239C90) {
        if (func_001C9320() != 0) {
            D_003181F4[0] = 0.0f;
        }
    }
}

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

void mcsls_r0_user_drop(void) {
}

void mcsls_r0_error(void) {
}

void mcsls_r0_close(void) {
}
