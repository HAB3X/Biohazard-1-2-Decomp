/* BOTH GAMES | include > usbkb_decls.h */
#ifndef USBKB_DECLS_H
#define USBKB_DECLS_H

#include "common.h"

s32 sceUsbKbSetArrangement(s32 no, s32 a);
extern s8 gUsbKbLibStarted; /* library started */
extern s8 gUsbKbSetUp; /* a keyboard is ready */
extern s32 gUsbKbLastResult;
extern s32 D_0023BCA0;
extern s32 D_0023BCA4;
s32 usbKbConnectChk(s32 port);

#endif
