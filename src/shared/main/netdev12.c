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
f32 func_001CC130(void);
void CnInetNetworkInitialize_online(void);
extern s8 InetGame[];
extern u8 ConnWork[];
void mcsls_session_init(s32 sock, s32 me, s32 num);
void clear_network_service_request_byte(void);

void DeviceSelectInitialize();

void DeviceUpdateStatus();

void bind_rpc_blocking();

void module_load_00232F60();

void module_loadhigh();

int sceSifSearchModuleByName();

#define DW(o) (*(s32 *)(DeviceWork + (o)))

/* Loads the network device driver modules and waits until they are ready. */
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
#ifdef VERSION_F2
void f2_func_001CC130(void);
extern u8 aRecvBuff[], aSendBuff[], aRecvUserBuff[];     /* File 2's message buffers */

/* Sets up the three message buffers of a peer-to-peer session and resets its state. */
void CngNetMcsP2PInit(CNGP2P *p) {
    f2_func_001CC130();
    CngNet_MSG_Init(&p->rxm, aRecvBuff, 0x2000);
    CngNet_MSG_Init(&p->txm, aSendBuff, 0x2000);
    CngNet_MSG_Init(&p->usrm, aRecvUserBuff, 0x2000);
    p->state = 0;
    p->id = -1;
    p->ip[0] = 0;
    p->x17C = 0;
}
#else
/* Sets up the three message buffers of a peer-to-peer session and resets its state. */
void CngNetMcsP2PInit(CNGP2P *p) {
    CngNet_MSG_Init(&p->rxm, D_0031C3B0, 0x2000);
    CngNet_MSG_Init(&p->txm, D_0031A3B0, 0x2000);
    CngNet_MSG_Init(&p->usrm, D_003183B0, 0x2000);
    p->state = 0;
    p->id = -1;
    p->ip[0] = 0;
    p->x17C = 0;
}
#endif

/* Joins the session the server set up: the members in order, ourselves, and the mcs session on its socket. */
// src: mh1-xbox CngSessionStart_online
#ifdef NON_MATCHING /* 11 differ: the host flag compiles to a compare here, to movn in the original; registers in the member loop */
void CngSessionStart_online(CNGP2P *p) {
    int i;

    p->t0 = func_001CC130();
    p->t1 = func_001CC130();
    p->t2 = func_001CC130();
    CnInetNetworkInitialize_online();
    p->count = InetGame[0];
    p->id = InetGame[1];
    for (i = 0; i < ((char *)InetGame)[0]; i++) {
        p->ids[i] = i;
    }
    p->host = (InetGame[1] != 0) ? 0 : 1;
    p->t0 = func_001CC130();
    p->t1 = 0;
    mcsls_session_init(*(s32 *)(ConnWork + 4), InetGame[1], InetGame[0]);
    clear_network_service_request_byte();
    p->state = 3;
}
#endif
