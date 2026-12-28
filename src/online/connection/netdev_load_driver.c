/* BOTH GAMES | online > connection > netdev_load_driver.c */
/* Network devices: loads the driver module for the device in use.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev13.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"
#include "kernel.h"
#include "online_connection_decls.h"
#include "netdev_load_driver_decls.h"


/* DeviceLoadDriver2: loads the driver program for the network device the player's console uses.

   When the game runs it: while connecting, once the device is known. First it unloads the small program that was
   looking for USB network devices, if it is loaded. For a telephone modem nothing more is needed here. For a network
   (Ethernet) adaptor it loads that adaptor's own driver (one of three kinds: two USB adaptors, AN986 and LANEGG, or
   Sony's own adaptor, SMAP), then the Ethernet part of the network program (AVE, Capcom's network program on the
   console's second processor), and starts the main chip's line to it (rpc_initialize). The settings screens' hardware
   check (yn_hard_type_check) calls it; the player sees nothing. Out: always 1.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00233420
int DeviceLoadDriver2(void) {
    int r;

    /* Take the USB device searcher ("Capcom_USB_Device_Searcher") out of memory if it is there. */
    r = sceSifSearchModuleByName(lit_317_0036CDD0);
    if (0 <= r) {
        module_unload_00232D00(r);
    }
    switch (CurDevice->type) {
    case NET_DEV_MODEM:
        break;
    case NET_DEV_ETHERNET:
        /* The adaptor's driver. Its argument says how urgent its work is to the second processor: "thpri=9" (eight
           bytes with the end mark) for the USB adaptors, "thpri=10" (nine bytes) for Sony's. */
        switch (CurDevice->driver) {
        case NET_DRV_AN986:
            module_loadhigh(INET_AN986_LOCATION, 8, lit_318_0036CDF0, 0, 0);
            break;
        case NET_DRV_LANEGG:
            module_loadhigh(INET_LANEGG_LOCATION, 8, lit_318_0036CDF0, 0, 0);
            break;
        case NET_DRV_SMAP:
            module_loadhigh(INET_SMAP_LOCATION, 9, lit_319_0036CDF8, 0, 0);
            break;
        }
        module_loadhigh(INET_AVE_WRAPE_LOCATION, 0, 0, 0, 0);
        rpc_initialize();
        break;
    case NET_DEV_PPP_OTHER:
        break;
    }
    return 1;
}

/* Where the driver of Sony's network adaptor sits in memory (File 1's and File 2's copies are at different places). */
#ifdef VERSION_F2
s32 INET_SMAP_LOCATION = 0x7D7520;
#else
s32 INET_SMAP_LOCATION = 0x824BA0;
#endif
