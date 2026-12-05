/* USB keyboard set-up (for chat), on Sony's libusbkb. Started at boot; run one step per call,
   returns 0 once done (with or without a keyboard). */
#include "common.h"

typedef struct {
    s32 maxConnect;
    s32 nowConnect;
    u8 status[8];
} UsbKbInfo;

s32 sceUsbKbInit(s32 *max);                    /* sceUsbKbInit */
s32 sceUsbKbGetInfo(UsbKbInfo *info);             /* sceUsbKbGetInfo */
s32 sceUsbKbSetLEDMode(s32 no, s32 mode);
s32 sceUsbKbSetRepeat(s32 no, s32 a, s32 b);
s32 sceUsbKbSetCodeType(s32 no, s32 a);
s32 sceUsbKbSetArrangement(s32 no, s32 a);
s32 sceUsbKbSync(s32 mode, s32 *result);       /* sceUsbKbSync */
s32 sceUsbKbSetReadMode(s32 no, s32 a);

extern s8 localTaskNum;       /* step */
extern s8 D_0023BC90;       /* library started */
extern s8 D_0023BC94;       /* a keyboard is ready */
extern s16 gUsbKbReady;
extern s32 D_0023BC9C;
extern s32 D_0023BCA0;
extern s32 D_0023BCA4;
extern UsbKbInfo gUsbKbInfo;

/* Start the library: done (0) if it can't or no keyboard can connect. */
// src: MH1 0x0023D3C0
s32 usbkbdm_Init(s8 *step) {
    s32 max;

    if (D_0023BC90 == 0) {
        if (sceUsbKbInit(&max) != 0) {
            *step = 0;
            return 0;
        }
        if (max == 0) {
            *step = 0;
            return 0;
        }
        D_0023BC9C = 0;
        D_0023BC90 = 1;
        (*step)++;
        return 1;
    }
    *step = 0;
    return 0;
}

/* Is a keyboard plugged in? */
// src: MH1 0x0023D450
s32 usbkbdm_getInfo(s8 *step) {
    s32 r;

    r = sceUsbKbGetInfo(&gUsbKbInfo);
    if (r != 0) {
        *step = 0;
        return 0;
    }
    D_0023BC9C = sceUsbKbSync(0, &r);
    if (D_0023BC9C == 0) {
        if (r == 0) {
            if (gUsbKbInfo.nowConnect == 0) {
                *step = 0;
                return 0;
            }
            (*step)++;
        }
    }
    return 1;
}

/* Set the keyboard up. */
// src: MH1 0x0023D4F0
s32 usbkbdm_setting(s8 *step) {
    s32 a, b, c, d;

    if (gUsbKbInfo.status[0] == 0) {
        *step = 0;
        return 0;
    }
    a = sceUsbKbSetRepeat(0, 0, 0);
    b = sceUsbKbSetCodeType(0, 0);
    D_0023BCA4 = 1;
    c = sceUsbKbSetArrangement(0, 1);
    D_0023BCA0 = 0;
    d = sceUsbKbSetReadMode(0, 0);
    if (a == 0 && b == 0 && c == 0 && d == 0) {
        (*step)++;
    }
    return 1;
}

// src: MH1 0x0023D5D0
s32 usbkbdm_setLEDMD(s8 *step) {
    s32 r;

    r = sceUsbKbSetLEDMode(0, 2);
    if (r == 0) {
        D_0023BC9C = sceUsbKbSync(0, &r);
        if (D_0023BC9C == 0 && r == 0) {
            (*step)++;
        }
    }
    return 1;
}

/* Ready. */
/* likely: UsbKb_StepDone (medium; same code and place in the step table as MH2 usb_kbd.c) */
s32 func_001D8080(s8 *step) {
    *step = 0;
    gUsbKbReady = 1;
    D_0023BC94 = 1;
    return 0;
}

typedef s32 (*KbStep)(s8 *step);
extern KbStep jtbl_00219060[];     /* func_001D7E00, usbkbdm_Init, ... */

// src: MH1 0x0023D370
s32 usbkbdm_init(void) {
    return jtbl_00219060[localTaskNum](&localTaskNum);
}

/* likely: UsbKb_StepNext (medium; MH2 usb_kbd.c; automodellista usbkbdm_irxLoad matches the same tiny code) */
s32 func_001D7E00(s8 *step) {
    (*step)++;
    return 1;
}
