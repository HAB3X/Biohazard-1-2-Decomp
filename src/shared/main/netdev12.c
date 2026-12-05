/* Network devices: loads the network IOP modules and reads the device list (blocking).
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/netdev12.c. */
#include "mh1/types.h"

#include "cngnet.h"

extern u8 DeviceWork[];

extern s32 Device_driver_rollbacked;

extern s32 Device_get_usb_id_r_no;

extern s32 INET_AVETCP_LOCATION;

extern s32 INET_USBSRCH_LOCATION;

extern s32 Sce_device_list[];

extern u8 Search_sif[];

extern char lit_347_0036CE08[];

extern char lit_456_0036CE10[];

void InetSramInitialize();

void DeviceSelectInitialize();

void DeviceUpdateStatus();

void bind_rpc_blocking();

void module_load_00232F60();

void module_loadhigh();

int sceSifSearchModuleByName();

#define DW(o) (*(s32 *)(DeviceWork + (o)))

// src: MH1 0x00233A00
int DeviceModuleInitialize_blocking(void) {
    InetSramInitialize();
    DeviceSelectInitialize();
    Device_driver_rollbacked = 0;
    Device_get_usb_id_r_no = 0;
    module_load_00232F60(INET_AVETCP_LOCATION, 1, lit_347_0036CE08, 0, 0);
    if (0 <= sceSifSearchModuleByName(lit_456_0036CE10)) {
        DW(0x3B8) = Sce_device_list[0];
        DW(0x3BC) = Sce_device_list[1];
        DW(0x3C0) = Sce_device_list[2];
        DW(0x3C4) = Sce_device_list[3];
        DW(0x3CC) = Sce_device_list[5];
        DW(0x3D0) = Sce_device_list[6];
        DW(0x3C8) = 0x21;
    }
    module_loadhigh(INET_USBSRCH_LOCATION, 0, 0, 0, 0);
    bind_rpc_blocking(Search_sif, 0x01270010);
    DeviceUpdateStatus();
    return 0;
}

extern u8 D_003183B0[], D_0031A3B0[], D_0031C3B0[];

/* Sets up the peer-to-peer session's three message queues (8 KiB each) and clears its state. */
void CngNetMcsP2PInit(CNGP2P *p) {
    CngNet_MSG_Init(&p->rxm, D_0031C3B0, 0x2000);
    CngNet_MSG_Init(&p->txm, D_0031A3B0, 0x2000);
    CngNet_MSG_Init(&p->usrm, D_003183B0, 0x2000);
    p->state = 0;
    p->id = -1;
    p->ip[0] = 0;
    p->x17C = 0;
}
