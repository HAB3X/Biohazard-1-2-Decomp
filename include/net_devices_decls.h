/* BOTH GAMES | include > net_devices_decls.h */
#ifndef NET_DEVICES_DECLS_H
#define NET_DEVICES_DECLS_H

#include "common.h"
#include "capcom/net_state.h"
#include "capcom/sif_2.h"

extern s32 TotalDeviceNum;
extern NetDevice *CurDevice;
/* The device table, 35 entries. yn.h declares it under the name gNetDevs; the lobby files give it other types. */
extern NetDevice DeviceWork[35];
extern SifClientData Search_sif;
extern char *INET_USBSRCH_LOCATION;
void bind_rpc_blocking();
s32 set_device_no(NetDevice *out, s32 vendor, s32 product, s32 unused, s32 status);

#endif
