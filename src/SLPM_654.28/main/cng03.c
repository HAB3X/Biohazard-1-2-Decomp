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
