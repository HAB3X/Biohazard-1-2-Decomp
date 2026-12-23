// cc: mwcps2-3.0.1-020123 -O3 -str readonly
/* FILE 1 ONLY | online > connection > session_exit_f1.c */
/* File 1: ending the online session before it starts: the empty CngExitSession.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cng03.c. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"
#include "cngnet.h"
#include "collection_f2.h"
#include "online_decls.h"
#include "online_connection_f1_decls.h"
#include "session_exit_f1_decls.h"

/* CngExitSession: in-game network library, exit session.
   Empty function; leaving a session needs nothing in File 1.
   File 1 only. */
// src: MH1 0x0022E430
void CngExitSession() {
    /* empty */
}

/* CngExitSession_online: in-game network library, exit session online.
   Shuts the online network library down.
   File 1 only. */
void CngExitSession_online(void) {
    CnInetNetworkCleanup_online();
}

/* Re-reads the USB device list when the count changed; returns 1 if it did. */
s32 DeviceUpdateStatus(void);
/* draft: 10 words differ at compiler 3.0b52 (the compiler of its neighbours DeviceLoadDriver and bind_rpc_blocking;
   12 at 3.0b38, 28 at this file's 3.0.1): count is kept in s0 and the product id pointer in s4, the original has them
   the other way round. Also tried (2026-12-23) at 3.0b38: a declaration-order climb, the pointer assignments
   reversed, count set in the test, count as an inner-block local, early returns without ret.
   2026-12-23 (ng-B): every order of the five declarations at 3.0b52 and 3.0b38 (best 10: productId first; count
   stays in s0 whatever its place), the three pointers as block locals of the if (20), SifRpcWork_buf[1..3] read
   directly (79 words: nothing is hoisted), with ret (12).
   File 1 only. */
#ifdef NON_MATCHING
s32 DeviceUpdateStatus(void) {
    s32 *productId;
    s32 count;
    s32 i;
    s32 *status;
    s32 *unused;

    if (CurDevice != 0) {
        return 0;
    }
    search_sif_call_rpc(0);
    count = SifRpcWork_buf[0];
    if (count != UsbDeviceNum) {
        status = D_0031834C;
        unused = D_00318348;
        productId = D_00318344;
        for (i = 0; i < 32; i++) {
            SifRpcWork_buf[0] = i;
            search_sif_call_rpc(1);
            if (SifRpcWork_buf[0] == -1) {
                memset(&DeviceWork[i], 0xFF, sizeof(NetDevice));
            } else {
                set_device_no(&DeviceWork[i], SifRpcWork_buf[0], *productId, *unused, *status);
            }
        }
        UsbDeviceNum = count;
        TotalDeviceNum = count;
        for (i = 32; i < 35; i++) {
            if (DeviceWork[i].type != -1) {
                TotalDeviceNum++;
            }
        }
        return 1;
    }
    return 0;
}
#endif

/* Runs the peer-to-peer session each frame: waits for the network, sets the player order, then keeps it up.
   File 1 only. */
// src: MH1 0x0022E450
void CngNetMcsP2PPoll(CNGP2P *p) {
    f32 t;
    s32 i;
    s32 r;

    t = CngNetTimeGet();
    t -= p->start;
    p->delta = t - p->elapsed;
    p->elapsed = t;
    r = CnInetNetworkStatusCheck();
    if (r == 2) {
        switch (p->state) {
        case 1:
            p->state = 2;
            break;
        case 2:
            r = InetConnectStart();
            if (r == 3) {
                p->num = InetGame[0];
                p->me = gNetSelfIndex[0];
                for (i = 0; i < InetGame[0]; i++) {
                    p->order[i] = i;
                }
                p->isHost = gNetSelfIndex[0] == 0 ? 1 : 0;
                p->start = CngNetTimeGet();
                p->elapsed = 0.0f;
                mcsls_init(gConnSocket[0], gNetSelfIndex[0], InetGame[0]);
                mcsls_run_game_move();
                p->state = 3;
            } else if (r == 4) {
                p->state = 5;
            }
            break;
        case 3:
            if (mcsls_move() != 0) {
                p->state = 5;
            }
            break;
        case 4:
        case 5:
            break;
        }
    } else {
        switch (r) {
        case 4:
            p->state = 5;
            break;
        }
    }
}
