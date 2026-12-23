/* BOTH GAMES | include > online_library_address_decls.h */
#ifndef ONLINE_LIBRARY_ADDRESS_DECLS_H
#define ONLINE_LIBRARY_ADDRESS_DECLS_H

#include "common.h"
#include "capcom/net_state.h"

extern NetDevice *CurDevice;
extern NetDevice DeviceWork[NET_DEV_COUNT];
extern u16 SrvPort;
extern s32 UsbDeviceNum, TotalDeviceNum;
extern u8 LoadedDeviceType, MyDialType, PppRecognize;
extern u8 SrvType, NdgNegoMode;
extern s32 SrvIPAddress, MyDns1, MyDns2, MyIPAddr, MyNetmask, MyGateway, D_0023BC14;
extern u8 SrvDomain[], MyDialNumber[], MyDialOutline[], MyDomain[], MyUserName[], MyPassword[];
#ifdef VERSION_F2
extern s32 MySnapHandle, MySnapPerformance;
extern u8 MySnapRegWeb[];
#endif

#endif
