/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/netdev14.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#include "mh1/types.h"
typedef struct DEVREC { s32 type; s32 sub; } DEVREC;
extern DEVREC *CurDevice;
extern s32 Device_driver_rollbacked;
extern s32 INET_ATERMAS_LOCATION;
extern s32 INET_ATERMCS_LOCATION;
extern s32 INET_AVEDHCP_LOCATION;
extern s32 INET_AVEPPP_LOCATION;
extern s32 INET_AVE_WRAPM_LOCATION;
extern s32 INET_CXTMDM_LOCATION;
extern s32 INET_DEVGLUE_LOCATION;
extern s32 INET_MINIJPS2_LOCATION;
extern s32 INET_OSTMDM_A_LOCATION;
extern s8 LoadedDeviceType;
extern char lit_317_0036CDD0[];
extern char lit_347_0036CE08[];
void module_load_00232F60();
void module_unload_00232D00();
void rpc_initialize();
int sceSifSearchModuleByName();


// src: MH1 0x00233540
int DeviceLoadDriver(void) {
    int r;

    if (Device_driver_rollbacked != 0) {
        return 1;
    }
    r = sceSifSearchModuleByName(lit_317_0036CDD0);
    if (0 <= r) {
        module_unload_00232D00(r);
    }
    switch (CurDevice->type) {
    case 2:
        switch (CurDevice->sub) {
        case 2:
            module_load_00232F60(INET_CXTMDM_LOCATION, 0, 0, 0, 0);
            break;
        case 4:
            module_load_00232F60(INET_OSTMDM_A_LOCATION, 0, 0, 0, 0);
            break;
        }
        module_load_00232F60(INET_AVEPPP_LOCATION, 1, lit_347_0036CE08, 0, 0);
        module_load_00232F60(INET_AVE_WRAPM_LOCATION, 0, 0, 0, 0);
        rpc_initialize();
        LoadedDeviceType = 2;
        break;
    case 1:
        module_load_00232F60(INET_DEVGLUE_LOCATION, 1, lit_347_0036CE08, 0, 0);
        module_load_00232F60(INET_AVEDHCP_LOCATION, 0, 0, 0, 0);
        module_load_00232F60(INET_AVEPPP_LOCATION, 1, lit_347_0036CE08, 0, 0);
        LoadedDeviceType = 1;
        break;
    case 3:
        switch (CurDevice->sub) {
        case 4:
            module_load_00232F60(INET_OSTMDM_A_LOCATION, 0, 0, 0, 0);
            break;
        default:
            module_load_00232F60(INET_DEVGLUE_LOCATION, 1, lit_347_0036CE08, 0, 0);
            switch (CurDevice->sub) {
            case 7:
                module_load_00232F60(INET_ATERMAS_LOCATION, 0, 0, 0, 0);
                break;
            case 8:
                module_load_00232F60(INET_ATERMCS_LOCATION, 0, 0, 0, 0);
                break;
            case 9:
                module_load_00232F60(INET_MINIJPS2_LOCATION, 0, 0, 0, 0);
                break;
            }
            break;
        }
        module_load_00232F60(INET_AVEPPP_LOCATION, 1, lit_347_0036CE08, 0, 0);
        module_load_00232F60(INET_AVE_WRAPM_LOCATION, 0, 0, 0, 0);
        rpc_initialize();
        LoadedDeviceType = 2;
        break;
    }
    return 1;
}
