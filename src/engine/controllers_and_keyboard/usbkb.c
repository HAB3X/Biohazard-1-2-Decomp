/* BOTH GAMES | engine > controllers and keyboard > usbkb.c */
/* A USB keyboard plugged into the console, for typing chat messages online. This file gets the keyboard ready, a
   small step each frame while the game starts, and then reads the keys pressed. It works through Sony's keyboard
   library (libusbkb).

   The set-up steps, in the order of the table jtbl_00219060 (the step number is kept in localTaskNum):
     0 UsbKb_SkipStep         nothing; go on
     1 UsbKb_StartLibrary     start Sony's library
     2 UsbKb_WaitForKeyboard  is a keyboard plugged in?
     3 UsbKb_Configure        key repeat, key numbering, key layout, read mode
     4 UsbKb_SetLeds          who works the keyboard's lights
     5 UsbKb_FinishSetup      mark the keyboard ready
   Every step takes the address of the step number, changes it (next step, or 0 when the set-up is over), and answers
   1 while the set-up is still going and 0 when it is over, with or without a keyboard.
   Games: Both games.
   Versions: Japanese. File 2 keeps its data at other addresses (the #define list below) and clears the read buffer
   before each read. */
#include "common.h"
#include "shared_decls.h"
#include "f_sk_externs.h"
#include "engine_controllers_and_keyboard_decls.h"
#include "usbkb_decls.h"

typedef struct {
    s32 maxConnect;
    s32 nowConnect;
    u8 status[8];
} UsbKbInfo;

s32 sceUsbKbGetInfo(UsbKbInfo *info);
s32 sceUsbKbSetLEDMode(s32 no, s32 mode);
s32 sceUsbKbSetCodeType(s32 no, s32 a);
s32 sceUsbKbSetReadMode(s32 no, s32 a);

#ifdef VERSION_F2   /* File 2's names for the read buffers and steps */
#define D_00219080 D_0021FCC0
#define localTaskNum D_0024AECC
#define D_003225A0 D_0032FCE0
#define D_003226C0 D_0032FE00
#define D_00322590 D_0032FCD0
#define D_00322598 D_0032FCD8
#define D_0023BC98 D_0024AED8
#define jtbl_00219060 jtbl_0021FCA0
#define UsbKb_RunSetupStep func_001DBDC0
#define UsbKb_SkipStep func_001DBDF0
#endif
extern s8 localTaskNum;       /* step */
extern UsbKbInfo gUsbKbInfo;

typedef s32 (*KbStep)(s8 *step);
extern KbStep jtbl_00219060[];  /* the start-up steps: UsbKb_SkipStep, UsbKb_StartLibrary, ... */
extern KbStep D_00219080[];     /* the same without the first two steps (read_usb_keyboard runs it) */

/* sceUsbKbRead's data */
typedef struct {
    u32 led;
    u32 mkey;
    u32 len;            /* 0x8: key codes read */
    u16 keycode[0x3E];  /* 0xC */
} UsbKbData;            /* 0x88 */

extern UsbKbData D_003225A0;
extern u8 D_003226C0[];
extern u8 D_00322590[];
extern void *D_00322598[];
extern s32 D_0023BC98;
s32 sceUsbKbRead(s32 no, void *data);

/* UsbKb_StartLibrary: set-up step 1, starts Sony's keyboard library.

   In: step, the address of the set-up's step number.
   Out: 1 and the next step when the library started. 0, with the step back at 0, when the set-up is over: the
   library was already started, would not start, or says no keyboard can ever be connected.

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0023D3C0
s32 UsbKb_StartLibrary(s8 *step) {
    s32 max;    /* how many keyboards the library can handle at once */

    if (gUsbKbLibStarted == 0) {
        /* Start the library. Anything but 0 is a failure: give up on keyboards. */
        if (sceUsbKbInit(&max) != 0) {
            *step = 0;
            return 0;
        }
        /* Room for no keyboard at all: give up. */
        if (max == 0) {
            *step = 0;
            return 0;
        }
        /* Started. Remember that, and go on to the next step. */
        gUsbKbLastResult = 0;
        gUsbKbLibStarted = 1;
        (*step)++;
        return 1;
    }
    /* Already started: nothing to do. */
    *step = 0;
    return 0;
}

/* UsbKb_WaitForKeyboard: USB keyboard, wait for keyboard.
   Set-up step 2, asks whether a keyboard is plugged in.

   The question goes to the console's second processor and the answer comes back a little later, so this step can
   take a few frames.
   In: step, the address of the set-up's step number.
   Out: 1 while waiting for the answer, or with the next step chosen when a keyboard is there. 0, with the step back
   at 0, when asking failed or no keyboard is plugged in: the set-up is over.

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0023D450
s32 UsbKb_WaitForKeyboard(s8 *step) {
    s32 r;

    /* Ask. The answer will arrive in gUsbKbInfo. */
    r = sceUsbKbGetInfo(&gUsbKbInfo);
    if (r != 0) {
        *step = 0;
        return 0;
    }
    /* Has the answer arrived (0), and was it a good one (r is 0)? */
    gUsbKbLastResult = sceUsbKbSync(0, &r);
    if (gUsbKbLastResult == 0) {
        if (r == 0) {
            /* No keyboard connected: the set-up is over. */
            if (gUsbKbInfo.nowConnect == 0) {
                *step = 0;
                return 0;
            }
            (*step)++;
        }
    }
    return 1;
}

/* UsbKb_Configure: set-up step 3, tells the first keyboard how the game wants its keys.

   In: step, the address of the set-up's step number.
   Out: 1, with the next step chosen once all four settings were taken; if one was refused, the same step runs
   again next frame. 0, with the step back at 0, when the keyboard has been unplugged: the set-up is over.

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0023D4F0
s32 UsbKb_Configure(s8 *step) {
    s32 repeatSet, codeSet, layoutSet, readSet;     /* each call's answer: 0 is "done" */

    /* status[0] is the first keyboard socket: 0 is nothing plugged in. */
    if (gUsbKbInfo.status[0] == 0) {
        *step = 0;
        return 0;
    }
    /* A held key does not repeat by itself (wait 0, gap 0): the game does its own repeating. */
    repeatSet = sceUsbKbSetRepeat(0, 0, 0);
    /* Keys come back as raw key numbers (type 0), not as letters. */
    codeSet = sceUsbKbSetCodeType(0, 0);
    /* The key layout is number 1. D_0023BCA4 and D_0023BCA0 are written only here, with the same values as the two
       calls after them, so they look like the game's own note of the layout and the read mode; nothing decompiled so
       far reads them, so they keep their address names. */
    D_0023BCA4 = 1;
    layoutSet = sceUsbKbSetArrangement(0, 1);
    D_0023BCA0 = 0;
    /* Read mode 0: the library's ordinary reading. */
    readSet = sceUsbKbSetReadMode(0, 0);
    if (repeatSet == 0 && codeSet == 0 && layoutSet == 0 && readSet == 0) {
        (*step)++;
    }
    return 1;
}

/* UsbKb_SetLeds: set-up step 4, chooses who works the keyboard's lights (Num Lock, Caps Lock, Scroll Lock).

   Mode 2 leaves the lights to Sony's library, which switches them as the lock keys are pressed.
   In: step, the address of the set-up's step number.
   Out: always 1. The next step is chosen once the keyboard has confirmed the setting; until then this step runs
   again each frame.

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0023D5D0
s32 UsbKb_SetLeds(s8 *step) {
    s32 r;

    r = sceUsbKbSetLEDMode(0, 2);
    if (r == 0) {
        /* Sent. Has the keyboard's answer arrived, and was it a good one? */
        gUsbKbLastResult = sceUsbKbSync(0, &r);
        if (gUsbKbLastResult == 0 && r == 0) {
            (*step)++;
        }
    }
    return 1;
}

/* UsbKb_FinishSetup: USB keyboard, finish setup.
   Set-up step 5, the last: marks the keyboard as ready, so read_usb_keyboard starts reading keys.
   In: step, the address of the set-up's step number; it goes back to 0. Out: 0, the set-up is over.

   Games: Both games.
   Versions: Japanese. */
s32 UsbKb_FinishSetup(s8 *step) {
    *step = 0;
    gUsbKbReady = 1;
    gUsbKbSetUp = 1;
    return 0;
}

/* read_usb_keyboard: reads the keys held on the USB keyboard this frame.

   What the player sees: the letters they type on a real keyboard appear in the chat box online.
   When the game runs it: every frame from the chat code. If a keyboard is plugged in after the game started, this
   also runs the set-up steps for it, one a frame (from step 2: the library is already started).
   In: nothing.
   Out: NULL (nothing) when there is no ready keyboard or no key is down. Otherwise the address of nine bytes: the
   modifier keys held (Shift, Ctrl and so on), the lights that are on, then up to seven key numbers.

   @bug: the nine bytes sit in an eight-byte space (D_00322590), so the seventh key number lands on the first byte
   of the value stored after it (D_00322598). The player would notice nothing: that value is written again on
   every read, before the keys.

   Games: Both games.
   Versions: Japanese. File 2 wipes its copy of the last read first, so old keys never show when nothing is read. */
u8 *read_usb_keyboard(void) {
    s32 result;
    s32 i;

    /* Sony's library never started: there is no keyboard to read. */
    if (gUsbKbLibStarted == 0) {
        return NULL;
    }
#ifdef VERSION_F2
    memset(D_003226C0, 0, sizeof(UsbKbData));
#endif
    /* Not set up yet: do one set-up step instead of reading. */
    if (gUsbKbReady == 0) {
        D_00219080[localTaskNum](&localTaskNum);
        return NULL;
    }
    /* The keyboard was unplugged (-1): nothing to read. */
    if (usbKbConnectChk(0) == -1) {
        return NULL;
    }
    /* Read the first keyboard, keep a copy of what came back, and wait for the read to finish. */
    sceUsbKbRead(0, &D_003225A0);
    memcpy(D_003226C0, &D_003225A0, sizeof(UsbKbData));
    sceUsbKbSync(0, &result);
    /* No key is down. */
    if (D_003225A0.len == 0) {
        return NULL;
    }
    /* Pack the answer: modifier keys, lights, then the first seven key numbers (copied last to first). */
    D_00322598[0] = &D_0023BC98;
    D_00322590[0] = D_003225A0.mkey;
    D_00322590[1] = D_003225A0.led;
    for (i = 6; i >= 0; i--) {
        D_00322590[2 + i] = D_003225A0.keycode[i];
    }
    return D_00322590;
}

/* UsbKb_RunSetupStep: USB keyboard, run setup step.
   Runs the keyboard set-up's current step, while the game starts.
   Out: 1 while the set-up is still going, 0 when it is over.

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0023D370
s32 UsbKb_RunSetupStep(void) {
    return jtbl_00219060[localTaskNum](&localTaskNum);
}

/* UsbKb_SkipStep: USB keyboard, skip step.
   Set-up step 0, does nothing but go on to the next step. Out: 1, the set-up is still going.

   Games: Both games.
   Versions: Japanese. */
s32 UsbKb_SkipStep(s8 *step) {
    (*step)++;
    return 1;
}
