/* BOTH GAMES | include > device_and_session_start_decls.h */
#ifndef DEVICE_AND_SESSION_START_DECLS_H
#define DEVICE_AND_SESSION_START_DECLS_H

#include "common.h"
#include "capcom/net_state.h"

extern s32 Device_get_usb_id_r_no;
extern s32 INET_AVETCP_LOCATION;
extern s32 Sce_device_list[];
extern char lit_456_0036CE10[];
void InetSramInitialize();
void CnInetNetworkInitialize_online(void);
void DeviceSelectInitialize();
extern NetDevice DeviceWork[NET_DEV_COUNT];
extern s32 Device_driver_rollbacked;
extern s32 INET_USBSRCH_LOCATION;
extern u8 Search_sif[];
extern char lit_347_0036CE08[];
f32 CngNetTimeGet(void);
extern s8 InetGame[];
extern s32 gConnSocket[];   /* ConnWork + 4: the session's socket */
/* match: no parameter list, as in session_exit_f1_decls.h: the callers pass the two player numbers as full ints. */
void mcsls_init();
void mcsls_run_game_move(void);
s32 DeviceUpdateStatus(void);
void bind_rpc_blocking();
s32 module_loadhigh();
extern u8 aRecvBuff[], aSendBuff[], aRecvUserBuff[];
#ifdef VERSION_F2
void mcsls_preinit(void);
#endif

#endif
