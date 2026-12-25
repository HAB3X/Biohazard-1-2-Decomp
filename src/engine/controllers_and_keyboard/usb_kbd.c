/* BOTH GAMES | engine > controllers and keyboard > usb_kbd.c */
/* USB keyboard (for chat): is a keyboard in the port.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/usb_kbd.c.
   Games: Both games.
   Versions: Japanese. */
/* The donor's names for symbols the game's lists name otherwise. */
#define UsbKb_IsConnected usbKbConnectChk

#include "capcom/common_9.h"
#include "capcom/model_2.h"
#include "capcom/kbd.h"
#include "capcom/usb_kbd.h"
#include "capcom/libc.h"
#include "engine_controllers_and_keyboard_decls.h"

s32 sceUsbKbGetInfo(UsbKbInfo *p);

extern UsbKbInfo gUsbKbInfo;

/* UsbKb_IsConnected: USB keyboard, is connected.
   Asks whether a USB keyboard (used for typing chat online) is still plugged in. The keyboard
   reader calls it before every read. In: port, which keyboard socket (the number of the
   keyboard place, among those Sony's library knows of). Out: 0 when a keyboard is there; -1 when there
   is none or the question could not be asked. It asks Sony's keyboard library afresh each time.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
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
