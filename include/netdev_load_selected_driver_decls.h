/* BOTH GAMES | include > netdev_load_selected_driver_decls.h */
#ifndef NETDEV_LOAD_SELECTED_DRIVER_DECLS_H
#define NETDEV_LOAD_SELECTED_DRIVER_DECLS_H

#include "common.h"
#include "capcom/net_state.h"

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
s32 module_unload_00232D00(s32 id);
int rpc_initialize(void);
extern NetDevice *CurDevice;
extern s32 Device_driver_rollbacked;
extern char lit_317_0036CDD0[]; /* "Capcom_USB_Device_Searcher" */
extern char lit_347_0036CE08[]; /* "" */

#endif
