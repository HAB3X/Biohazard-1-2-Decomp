/* USB keyboard (for chat): is a keyboard in the port.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/usb_kbd.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define UsbKb_IsConnected usbKbConnectChk

#include "mh2/common.h"
#include "mh2/model.h"
#include "mh2/kbd.h"
#include "mh2/usb_kbd.h"
#include "mh2/libc.h"

s32 sceUsbKbGetInfo(void *p);

s32 sceUsbKbSync(s32 a, s32 *st);

extern UsbKbInfo gUsbKbInfo;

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
