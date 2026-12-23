/* BOTH GAMES | online > connection > netdev_load_driver.c */
/* Network devices: loads the driver module for the device in use.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev13.c. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"
#include "kernel.h"
#include "online_connection_decls.h"
#include "netdev_load_driver_decls.h"


/* Unloads the USB device searcher; for an Ethernet device then loads its adapter's driver and AVE's wrapper
   module, and starts the network library. Returns 1.
   Both games. */
// src: MH1 0x00233420
int DeviceLoadDriver2(void) {
    int r;

    r = sceSifSearchModuleByName(lit_317_0036CDD0);
    if (0 <= r) {
        module_unload_00232D00(r);
    }
    switch (CurDevice->type) {
    case NET_DEV_MODEM:
        break;
    case NET_DEV_ETHERNET:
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
