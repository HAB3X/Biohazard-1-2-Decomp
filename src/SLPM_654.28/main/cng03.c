/* File 1: ending the online session before it starts: the empty CngExitSession.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cng03.c. */
#include "mh1/types.h"
void CnInetNetworkCleanup_online(void);

/* Empty function; leaving a session needs nothing in File 1. */
// src: MH1 0x0022E430
void CngExitSession() {
    /* empty */
}

/* Shuts the online network library down. */
void CngExitSession_online(void) {
    CnInetNetworkCleanup_online();
}

typedef struct DevRec {
    s32 state; /* -1: no device in this slot */
    u8 unk04[0x18];
} DevRec;

extern s32 CurDevice;
extern s32 UsbDeviceNum;
extern s32 TotalDeviceNum;
extern DevRec DeviceWork[];
extern s32 SifRpcWork_buf[8];
extern s32 D_00318344[];
extern s32 D_00318348[];
extern s32 D_0031834C[];
int search_sif_call_rpc(int cmd);
void *memset(void *s, int c, unsigned int n);
s32 set_device_no(DevRec *out, s32 vendor, s32 product, s32 unused, s32 status);

/* Re-reads the USB device list when the count changed; returns 1 if it did. */
s32 DeviceUpdateStatus(void);
#ifdef NON_MATCHING   /* 12 words differ: count is kept in s0 and the vendor pointer in s4; the original has them the other way round (count s4, vendor s0) */
s32 DeviceUpdateStatus(void) {
    s32 count;
    s32 *status;
    s32 i;
    s32 *vendor;
    s32 *product;
    s32 ret;

    if (CurDevice != 0) {
        return 0;
    }
    search_sif_call_rpc(0);
    count = SifRpcWork_buf[0];
    ret = 0;
    if (count != UsbDeviceNum) {
        vendor = D_00318344;
        product = D_00318348;
        status = D_0031834C;
        for (i = 0; i < 0x20; i++) {
            SifRpcWork_buf[0] = i;
            search_sif_call_rpc(1);
            if (SifRpcWork_buf[0] == -1) {
                memset(&DeviceWork[i], 0xFF, sizeof(DevRec));
            } else {
                set_device_no(&DeviceWork[i], SifRpcWork_buf[0], *vendor, *product, *status);
            }
        }
        UsbDeviceNum = count;
        TotalDeviceNum = count;
        for (i = 0x20; i < 0x23; i++) {
            if (DeviceWork[i].state != -1) {
                TotalDeviceNum++;
            }
        }
        ret = 1;
    }
    return ret;
}
#endif

typedef struct McsP2P {
    s32 state;          /* 0x00 */
    u8 pad04[0x3C];
    s32 me;             /* 0x40 */
    s8 isHost;          /* 0x44 */
    u8 pad45[3];
    s32 num;            /* 0x48 */
    s32 order[8];       /* 0x4C */
    f32 start;          /* 0x6C */
    f32 elapsed;        /* 0x70 */
    f32 delta;          /* 0x74 */
} McsP2P;

s32 CnInetNetworkStatusCheck(void);
void clear_network_service_request_byte(void);
f32 func_001CC130(void);
s32 mcsls_run_frame(void);
void mcsls_session_init(s32 sock, s8 me, s8 num);
s32 net_supervisor_ready_stub_001CCE30(void);
extern s32 D_0031E814[];
extern s8 D_0031F841[];
extern s8 InetGame[];
void CngNetMcsP2PPoll(McsP2P *p);
#ifdef NON_MATCHING   /* same length as the original (94 words), 48 differ: the original sets the host flag with a conditional move (movn) before the clock call and keeps the loop counter in v1; this version branches for the flag and keeps the counter in a1 */
void CngNetMcsP2PPoll(McsP2P *p) {
    f32 t;
    s32 i;
    s32 r;

    t = func_001CC130();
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
            r = net_supervisor_ready_stub_001CCE30();
            if (r == 3) {
                p->num = InetGame[0];
                p->me = D_0031F841[0];
                i = 0;
                while (i < InetGame[0]) {
                    p->order[i] = i;
                    i++;
                }
                if (D_0031F841[0] != 0) {
                    p->isHost = 0;
                } else {
                    p->isHost = 1;
                }
                p->start = func_001CC130();
                p->elapsed = 0.0f;
                mcsls_session_init(D_0031E814[0], D_0031F841[0], InetGame[0]);
                clear_network_service_request_byte();
                p->state = 3;
            } else if (r == 4) {
                p->state = 5;
            }
            break;
        case 3:
            if (mcsls_run_frame() != 0) {
                p->state = 5;
            }
            break;
        case 4:
        case 5:
            break;
        }
    } else if (r == 4) {
        p->state = 5;
    }
}
#endif
