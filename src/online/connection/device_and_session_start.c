/* BOTH GAMES | online > connection > device_and_session_start.c */
/* Start-up of the network devices (loading the IOP modules and reading the device list, blocking), and the start of
   the peer-to-peer session of an online game (CngNetMcsP2PInit, CngSessionStart_online).
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev12.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"

#include "cngnet.h"
#include "capcom/net_state.h"
#include "kernel.h"
#include "device_and_session_start_decls.h"

void module_load_00232F60();


/* DeviceModuleInitialize_blocking: gets the network devices ready when the online side starts. The game waits while
   it runs.

   It resets the saved network settings and the device choice, loads the network program itself (AVE's TCP module),
   notes Sony's own network adaptor in the device table if its driver is loaded, loads the small program that looks
   for USB network devices, links to it, and reads which devices are plugged in. Out: always 0.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00233A00
int DeviceModuleInitialize_blocking(void) {
    /* Clear the saved settings and the device choice. */
    InetSramInitialize();
    DeviceSelectInitialize();
    Device_driver_rollbacked = 0;
    Device_get_usb_id_r_no = 0;
    /* Load the network program, with no arguments (lit_347_0036CE08 is an empty text). */
    module_load_00232F60(INET_AVETCP_LOCATION, 1, lit_347_0036CE08, 0, 0);
    /* lit_456_0036CE10 is "dev9", the driver of the slot Sony's network adaptor sits in: when it is loaded, the
       adaptor goes in the device table. */
    if (0 <= sceSifSearchModuleByName(lit_456_0036CE10)) {
        DeviceWork[NET_DEV_SCE_SLOT].type = Sce_device_list[0];
        DeviceWork[NET_DEV_SCE_SLOT].driver = Sce_device_list[1];
        DeviceWork[NET_DEV_SCE_SLOT].vendorId = Sce_device_list[2];
        DeviceWork[NET_DEV_SCE_SLOT].productId = Sce_device_list[3];
        DeviceWork[NET_DEV_SCE_SLOT].vendor = (char *)Sce_device_list[5];
        DeviceWork[NET_DEV_SCE_SLOT].product = (char *)Sce_device_list[6];
        DeviceWork[NET_DEV_SCE_SLOT].status = 0x21;   /* what 0x21 says is not known yet (unknowns.tsv) */
    }
    /* Load the USB device searcher and link to it: 0x01270010 is the number it answers calls on. Then read which
       devices are plugged in. */
    module_loadhigh(INET_USBSRCH_LOCATION, 0, 0, 0, 0);
    bind_rpc_blocking(Search_sif, 0x01270010);
    DeviceUpdateStatus();
    return 0;
}

/* CngNetMcsP2PInit: gets the link between the players' consoles ready for a new online game: three empty message
   stores of 8 KB each (received, to send, and received for the game), state 0, and "which player am I" not yet known
   (-1). In: p, the link's notes. File 2 first calls mcsls_preinit, which does nothing.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Runs when the game readies its online message queues (CngNetAQInit), before an online game starts.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022E2D0
void CngNetMcsP2PInit(CNGP2P *p) {
#ifdef VERSION_F2
    mcsls_preinit();
#endif
    CngNet_MSG_Init(&p->rxm, aRecvBuff, 8192);
    CngNet_MSG_Init(&p->txm, aSendBuff, 8192);
    CngNet_MSG_Init(&p->usrm, aRecvUserBuff, 8192);
    p->state = 0;
    p->me = -1;
    p->ip[0] = 0;
    p->x17C = 0;
}

/* match: (kept this way to rebuild the original exactly) the compiler's reuse of values read earlier is switched off
   here, so InetGame's two bytes are read again each time. */
#pragma push
#pragma opt_common_subs off
/* CngSessionStart_online: starts the online game's session once the lobby server has put the players together (Cng:
   in-game network library).

   In: p, the link's notes. It starts the clocks, switches the online library on, notes how many players there are
   and which one this console is (InetGame's two bytes), sets the order of play, makes this console the host if it is
   player 0, starts the session on the game's connection and marks the link as running (state 3).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Runs once, when the online game's message queues start their session (CngNetAQSessionInit_online).

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022E350
void CngSessionStart_online(CNGP2P *p) {
    int i;

    p->start = CngNetTimeGet();
    p->elapsed = CngNetTimeGet();
    p->delta = CngNetTimeGet();
    CnInetNetworkInitialize_online();
    p->num = InetGame[0];
    p->me = InetGame[1];
    for (i = 0; i < ((char *)InetGame)[0]; i++) {
        p->order[i] = i;
    }
    p->isHost = (InetGame[1] == 0) ? CNG_TRUE : CNG_FALSE;
    p->start = CngNetTimeGet();
    p->elapsed = 0;
    mcsls_init(gConnSocket[0], InetGame[1], InetGame[0]);
    mcsls_run_game_move();
    p->state = 3;
}
#pragma pop
