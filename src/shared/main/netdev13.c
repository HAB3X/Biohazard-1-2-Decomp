/* Network devices: loads the driver module for the device in use.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/netdev13.c. */
#include "mh1/types.h"

typedef struct DEVREC {
    s32 type;
    s32 sub;
} DEVREC;

extern DEVREC *CurDevice;

extern s32 INET_AN986_LOCATION;

extern s32 INET_AVE_WRAPE_LOCATION;

extern s32 INET_LANEGG_LOCATION;

extern s32 INET_SMAP_LOCATION;

extern char lit_317_0036CDD0[];

extern char lit_318_0036CDF0[];

extern char lit_319_0036CDF8[];

void module_loadhigh();

void module_unload_00232D00();

void rpc_initialize();

int sceSifSearchModuleByName();

/* Unloads any loaded network driver and loads the one for the selected device type. */
// src: MH1 0x00233420
int DeviceLoadDriver2(void) {
    int r;

    r = sceSifSearchModuleByName(lit_317_0036CDD0);
    if (0 <= r) {
        module_unload_00232D00(r);
    }
    switch (CurDevice->type) {
    case 2:
        break;
    case 1:
        switch (CurDevice->sub) {
        case 1:
            module_loadhigh(INET_AN986_LOCATION, 8, lit_318_0036CDF0, 0, 0);
            break;
        case 6:
            module_loadhigh(INET_LANEGG_LOCATION, 8, lit_318_0036CDF0, 0, 0);
            break;
        case 5:
            module_loadhigh(INET_SMAP_LOCATION, 9, lit_319_0036CDF8, 0, 0);
            break;
        }
        module_loadhigh(INET_AVE_WRAPE_LOCATION, 0, 0, 0, 0);
        rpc_initialize();
        break;
    case 3:
        break;
    }
    return 1;
}
