/* BOTH GAMES | include > online_connection_f1_decls.h */
#ifndef ONLINE_CONNECTION_F1_DECLS_H
#define ONLINE_CONNECTION_F1_DECLS_H

#include "common.h"
#include "capcom/net_state.h"

void CnInetNetworkCleanup_online(void);
extern s32 UsbDeviceNum;
extern s32 TotalDeviceNum;
extern s32 D_00318344[];
extern s32 D_00318348[];
extern s32 D_0031834C[];
int search_sif_call_rpc(int cmd);
s32 set_device_no(NetDevice *out, s32 vendor, s32 product, s32 unused, s32 status);
s32 CnInetNetworkStatusCheck(void);
s32 mcsls_move(void);
s32 InetConnectStart(void);
extern s8 gNetSelfIndex[];

#endif
