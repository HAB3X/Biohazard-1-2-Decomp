/* BOTH GAMES | online > connection > net_devices.c */
/* The network devices (the console's network adaptor, a USB modem or a USB Ethernet adaptor): telling the lobby which
   one is in use, clearing the list of them, and taking an Ethernet driver back out. A driver is the small program on
   the console's second processor (the IOP) that runs a device; a module is one such program file.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_devices.c.

   Games: Both games.
   Versions: Japanese. */

#include "capcom/common_9.h"
#include "capcom/sif_2.h"
#include "capcom/yn.h"                /* NetDevice */
#include "capcom/net_tcp.h"
#include "capcom/net_devices.h"
#include "capcom/net_settings.h"
#include "capcom/libkernl_2.h"
#include "collection_f2.h"
#include "online_connection_decls.h"
#include "shared_decls.h"
#include "net_devices_decls.h"




/* Tells the lobby about the device in use, at login (LobbyLogin_RunStep): its maker and product numbers, whether the
   USB keyboard is ready (1) or not (0), and for a modem-type device (NET_DEV_MODEM, NET_DEV_PPP_OTHER) the link speed
   in hundreds of bits a second (0 for any other device). The player sees nothing; the lobby server is told.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00309B90
// src: MH1 0x00232C50
void DeviceGetOptionalStatus(s16 *outVendor, s16 *outProduct, s16 *outKbReady, s16 *outSpeed) {
    NetConnInfo info;

    *outVendor = CurDevice->vendorId;
    *outProduct = CurDevice->productId;
    *outKbReady = gUsbKbReady & 1;
    *outSpeed = 0;
    switch (CurDevice->type) {
    case NET_DEV_MODEM:
    case NET_DEV_PPP_OTHER:
        CpInetPppGetStatus(&info);
        *outSpeed = info.speed / 100;
        break;
    }
}

/* Clears the list of network devices (modems and adapters) when none is in use, so the next DeviceUpdateStatus reads
   them again: the list's first 32 bytes are filled with 255 (0xFF, the "empty" mark) and both counts become -1 (not
   read yet). Runs when the network programs on the PlayStation 2's input/output chip are started (the driver modules:
   the programs that work each device), when the connection is closed, and after a driver is taken out.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00309FD0
// src: MH1 0x00233280
void DeviceSelectInitialize(void) {
    if (CurDevice == 0) {
        memset(&DeviceWork, 255, 32U);
        UsbDeviceNum = -1;
        TotalDeviceNum = -1;
    }
}

/* Takes the Ethernet driver in use back out, when the connection is closed (shutdown_net_interface) or from
   CnInetNetworkAveTcpPoll, and notes that it did (Device_driver_rollbacked). The player sees nothing; the next try
   finds the adapter afresh. The network programs run on the PlayStation 2's second chip (the IOP, input/output
   processor) as modules, small programs loaded by name. For every Ethernet driver except the AN986 it unloads the
   network program ("Capcom_AVE_TCP_Wrapper"), stops the network code (TCP, the internet's way of sending data), unloads
   the driver's own program (only LANEGG and SMAP have one), loads the USB device searcher again, waits until the main
   chip can call it again (binds its service number), forgets the device and reads the device list again. Returns 0, or
   -1 for modem-type devices and the AN986 driver.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x0030A140
// src: MH1 0x002332C0
s32 DeviceRollbackDriver(void) {
    s32 modId;

    Device_driver_rollbacked = 1;
    /* Modems and the AN986 keep their driver: -1. */
    switch (CurDevice->type) {
    case NET_DEV_MODEM:
        return -1;
    case NET_DEV_ETHERNET:
        switch (CurDevice->driver) {
        case NET_DRV_AN986:
            return -1;
        }
        /* Unload the network program ("Capcom_AVE_TCP_Wrapper") when it is loaded, then stop the network code. */
        if (0 <= (modId = sceSifSearchModuleByName(lit_295_0036CD70))) {
            module_unload_00232D00(modId);
        }
        modId = -1;
        CpInetTerminate();
        /* The driver's own program: "INET_LANEGG_driver" or "INET_SMAP_driver"; unload it when found. */
        switch (CurDevice->driver) {
        case NET_DRV_LANEGG:
            modId = sceSifSearchModuleByName(lit_296_0036CD90);
            break;
        case NET_DRV_SMAP:
            modId = sceSifSearchModuleByName(lit_297_0036CDB0);
            break;
        }
        if (0 <= modId) {
            module_unload_00232D00(modId);
        }
        /* Load the USB device searcher again and wait until the main chip can call it (0x1270010 is the searcher's
           service number on the IOP), then forget the device and read the list again. */
        module_loadhigh(INET_USBSRCH_LOCATION, 0, 0, 0, 0);
        bind_rpc_blocking(&Search_sif, 0x1270010);
        CurDevice = 0;
        DeviceSelectInitialize();
        DeviceUpdateStatus();
        break;
    case NET_DEV_PPP_OTHER:
        return -1;
    }
    return 0;
}
