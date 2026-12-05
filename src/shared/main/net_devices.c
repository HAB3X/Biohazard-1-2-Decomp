/* The network devices in use: listing them and starting and stopping the Ethernet device.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_devices.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define gNetDevSeenCount UsbDeviceNum
#define gNetDevCount TotalDeviceNum
#define NetTcp_Term CpInetTerminate
#define Irx_Unload module_unload_00232D00
#define NetDev_ClearList DeviceSelectInitialize
#define NetDev_Refresh DeviceUpdateStatus
#define NetPpp_GetStatus CpInetPppGetStatus
#define Net_GetDeviceState DeviceGetOptionalStatus
#define Net_LoadIrx module_loadhigh
#define Net_StopDevice DeviceRollbackDriver
#define SifRpc_BindWait bind_rpc_blocking
#define gNetDevCur CurDevice
#define gNetDevRpc Search_sif
#define gNetDevs DeviceWork
#define gNetIrxUsbsrch INET_USBSRCH_LOCATION
#define gNetStopReq Device_driver_rollbacked

#include "mh2/common.h"
#include "mh2/sif.h"
#include "mh2/yn.h"                /* NetDevice, gNetDevs */
#include "mh2/net_tcp.h"
#include "mh2/net_devices.h"
#include "mh2/net_settings.h"
#include "mh2/libkernl.h"
#pragma optimization_level 4

void * memset(void *p, s32 c, u32 n);

extern s32 gNetDevCount;

extern s32 gNetDevSeenCount;

extern NetDevice *gNetDevCur;

#pragma rodata on
#pragma rodata off

extern s16 gUsbKbReady;

/*
 * The device in use, for the lobby: its vendor and product ids, whether the USB keyboard
 * is ready, and for modem-type devices (types 2 and 3) the link speed / 100 (otherwise 0).
 */
// src: MH2 0x00309B90
// src: MH1 0x00232C50
void Net_GetDeviceState(s16 *outVendor, s16 *outProduct, s16 *outKbReady, s16 *outSpeed) {
    NetConnInfo info;

    *outVendor = gNetDevCur->vendorId;
    *outProduct = gNetDevCur->productId;
    *outKbReady = gUsbKbReady & 1;
    *outSpeed = 0;
    switch (gNetDevCur->type) {
    case NET_DEV_MODEM:
    case NET_DEV_PPP_OTHER:
        NetPpp_GetStatus(&info);
        *outSpeed = info.speed / 100;
        break;
    }
}

void Irx_Unload(s32 modId);

void Net_LoadIrx(char *path, s32 argc, char *argv, s32 startResult, s32 tries);

extern SifClientData gNetDevRpc;

/*
 * When no device is in use, clears the device list and sets both counts to -1, so the next
 * NetDev_Refresh reads it again. Only the first 32 bytes of gNetDevs are filled with 255.
 */
// src: MH2 0x00309FD0
// src: MH1 0x00233280
void NetDev_ClearList(void) {
    if (gNetDevCur == 0) {
        memset(&gNetDevs, 255, 32U);
        gNetDevSeenCount = -1;
        gNetDevCount = -1;
    }
}

extern s32 gNetStopReq;

extern char *gNetIrxUsbsrch;

#pragma rodata on

extern char D_0046A560[23];

extern char D_0046A580[19];

extern char D_0046A5A0[17];

#pragma rodata off

/*
 * Releases the Ethernet device in use (sets gNetStopReq). For the LANEGG or SMAP driver
 * kinds it unloads the AVE TCP wrapper module, stops the TCP layer, unloads the driver
 * module, reloads the USB device searcher, binds its RPC server again, forgets the device and
 * re-reads the device list. Returns 0, or -1 for modem-type devices and the AN986 driver kind.
 */
// src: MH2 0x0030A140
// src: MH1 0x002332C0
s32 Net_StopDevice(void) {
    s32 modId;

    gNetStopReq = 1;
    switch (gNetDevCur->type) {
    case NET_DEV_MODEM:
        return -1;
    case NET_DEV_ETHERNET:
        switch (gNetDevCur->driver) {
        case NET_DRV_AN986:
            return -1;
        }
        if (0 <= (modId = sceSifSearchModuleByName(D_0046A560))) {
            Irx_Unload(modId);
        }
        modId = -1;
        NetTcp_Term();
        switch (gNetDevCur->driver) {
        case NET_DRV_LANEGG:
            modId = sceSifSearchModuleByName(D_0046A580);
            break;
        case NET_DRV_SMAP:
            modId = sceSifSearchModuleByName(D_0046A5A0);
            break;
        }
        if (0 <= modId) {
            Irx_Unload(modId);
        }
        Net_LoadIrx(gNetIrxUsbsrch, 0, 0, 0, 0);
        SifRpc_BindWait(&gNetDevRpc, 0x1270010);
        gNetDevCur = 0;
        NetDev_ClearList();
        NetDev_Refresh();
        break;
    case NET_DEV_PPP_OTHER:
        return -1;
    }
    return 0;
}

#pragma rodata on
#pragma rodata off
#pragma rodata on
#pragma explicit_zero_data on
#pragma explicit_zero_data reset
#pragma rodata off

s32 NetDev_Refresh(void);

void SifRpc_BindWait(SifClientData *client, u32 serverId);

#pragma rodata on
#pragma rodata off

extern char *gNetIrxUsbsrch;
