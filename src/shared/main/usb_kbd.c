/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/usb_kbd.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define UsbKb_IsConnected usbKbConnectChk

#include "mh2/common.h"
#include "mh2/model.h"
#include "mh2/kbd.h"
#include "mh2/usb_kbd.h"
#include "mh2/libc.h"

extern s16 gUsbKbReady;

extern s8 gUsbKbStep;
extern s32 (*jtbl_00403140[])(s8 *step);

s32 UsbKb_RunInitStep(void);

s32 UsbKb_StepNext(s8 *step);

s32 sceUsbKbInit(s32 *st);
s32 sceUsbKbGetInfo(void *p);
s32 sceUsbKbSync(s32 a, s32 *st);
extern s8 gUsbKbLibInit;
extern s32 gUsbKbSyncResult;
extern UsbKbInfo gUsbKbInfo;

s32 UsbKb_StepInit(s8 *step);

s32 UsbKb_StepWaitConnect(s8 *step);

s32 sceUsbKbSetRepeat(s32, s32, s32);
s32 sceUsbKbSetCodeType(s32 port, u32 mode);
s32 sceUsbKbSetArrangement(s32, u32);
s32 sceUsbKbSetReadMode(s32, u32);
extern s32 D_005819C0;
extern s32 D_005819C8;

s32 UsbKb_StepSetup(s8 *step);

s32 sceUsbKbSetLEDMode(s32 a, s32 b);

s32 UsbKb_StepSetLed(s8 *step);

s32 UsbKb_StepDone(s8 *step);

s32 sceUsbKbRead(s32 port, void *buf);
extern s32 (*gUsbKbSetupSteps[])(s8 *step);
extern u8 gKbdSettings[136];
extern UsbKbData gUsbKbData;
extern u8 D_005819A0[];
extern u8 gUsbKbReport[9];
extern u8 *D_005819B0;

u8 *UsbKb_Poll(void);


/* 0 when keyboard port is connected (gUsbKbInfo, read again), else -1. */
// src: MH2 0x002F9D00
// src: MH1 0x0023D7F0
s32 UsbKb_IsConnected(s32 port) {
    s32 status;

    if (sceUsbKbGetInfo(&gUsbKbInfo) != 0) {
        return -1;
    }
    sceUsbKbSync(0, &status);
    if (status != 0) {
        return -1;
    }
    if (gUsbKbInfo.connected[port] == 0) {
        return -1;
    }
    return 0;
}

extern s32 (*jtbl_00403140[8])(s8 *step);
extern s32 (*gUsbKbSetupSteps[4])(s8 *step);
