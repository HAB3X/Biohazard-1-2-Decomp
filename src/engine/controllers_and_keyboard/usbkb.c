/* BOTH GAMES | engine > controllers and keyboard > usbkb.c */
/* A USB keyboard plugged into the console, for typing chat messages online. This file gets the keyboard ready, a
   small step each frame while the game starts, and then reads the keys pressed. It works through libusbkb, Sony's
   ready-made code for USB keyboards ("the library" below).

   The set-up steps at start-up, in the order of the step list jtbl_00219060 (a list of the step functions; the
   current step's number is kept in localTaskNum):
     0 UsbKb_SkipStep         nothing; go on
     1 UsbKb_StartLibrary     start Sony's library
     2 UsbKb_WaitForKeyboard  is a keyboard plugged in?
     3 UsbKb_Configure        key repeat, key numbering, key layout, read mode
     4 UsbKb_SetLeds          who works the keyboard's lights
     5 UsbKb_FinishSetup      mark the keyboard ready
   A keyboard plugged in later runs a second list, D_00219080, from read_usb_keyboard: 0 UsbKb_WaitForKeyboard,
   1 UsbKb_SetLeds, 2 UsbKb_Configure, 3 UsbKb_FinishSetup (the lights before the settings, the other way round).
   File 1 keeps that list in libraries/cri/sofdec/cri_sdk_tables_f1.c, followed by the library's name stamp.
   Every step is given the step number, changes it (the next step, or 0 when the set-up is over), and answers 1 while
   the set-up is still going and 0 when it is over, with or without a keyboard.
   Games: Both games.
   Versions: Japanese. File 2 keeps its data at other addresses (the #define list below) and clears its copy of the
   last read before each read. */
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
extern KbStep D_00219080[];     /* the steps for a keyboard plugged in later (read_usb_keyboard runs them) */

/* What one read of the keyboard gives back (sceUsbKbRead). */
typedef struct {
    u32 led;            /* the lights that are on */
    u32 mkey;           /* the modifier keys held (Shift, Ctrl and so on) */
    u32 len;            /* 0x8: how many key numbers came back; 0 when no key is down */
    u16 keycode[0x3E];  /* 0xC: the key numbers */
} UsbKbData;            /* 0x88 */

extern UsbKbData gUsbKbRead;     /* where the library writes each read */
extern u8 gUsbKbLastRead[];      /* a copy of the last read; the web browser looks at its first key for Escape */
extern u8 gUsbKbKeys[];          /* the nine-byte answer read_usb_keyboard gives (8 bytes of room: see its @bug) */
extern void *D_00322598[];       /* the word after gUsbKbKeys; each read writes D_0023BC98's place into it */
extern s32 D_0023BC98;
s32 sceUsbKbRead(s32 no, void *data);

/* UsbKb_StartLibrary: set-up step 1, starts Sony's keyboard library. The set-up runs while the game starts, one step a
   frame (UsbKb_RunSetupStep calls the step from its list), so a USB keyboard plugged in can be read later; the player
   sees nothing while it runs.

   In: step, the set-up's step number, which this step changes.
   Out: 1 and the next step when the library started. 0, with the step back at 0, when the set-up is over: the
   library was already started, would not start, or has room for no keyboard at all.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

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

   The set-up runs one step a frame while the game starts (UsbKb_RunSetupStep), and again from read_usb_keyboard for a
   keyboard plugged in later. The question goes to the console's second processor (the IOP, a separate chip that runs
   the USB, disc and controller hardware) and the answer comes back a little later, so this step can take a few frames:
   it stays on the same step until the answer is in.
   In: step, the set-up's step number, which this step changes.
   Out: 1 while waiting for the answer, or with the next step chosen when a keyboard is there. 0, with the step back
   at 0, when asking failed or no keyboard is plugged in: the set-up is over.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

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
    /* Has the answer arrived, and was it a good one? If not, the step stays as it is and asks again next frame. */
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

   In: step, the set-up's step number, which this step changes.
   Out: 1, with the next step chosen once all four settings were taken; if one was refused, the same step runs
   again next frame. 0, with the step back at 0, when the keyboard has been unplugged: the set-up is over.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0023D4F0
s32 UsbKb_Configure(s8 *step) {
    s32 repeatSet, codeSet, layoutSet, readSet;     /* each call's answer: 0 is "done" */

    /* The first keyboard socket (the first USB keyboard the library knows of): 0 is nothing plugged in. */
    if (gUsbKbInfo.status[0] == 0) {
        *step = 0;
        return 0;
    }
    /* A held key does not repeat by itself (wait 0, gap 0): the game does its own repeating. */
    repeatSet = sceUsbKbSetRepeat(0, 0, 0);
    /* Keys come back as the keyboard's own key numbers, not as letters: the game turns them into letters itself. */
    codeSet = sceUsbKbSetCodeType(0, 0);
    /* The key layout is number 1. The game keeps its own note of the layout and the read mode (nothing decompiled so
       far reads the notes back). */
    gUsbKbLayout = 1;
    layoutSet = sceUsbKbSetArrangement(0, 1);
    gUsbKbReadMode = 0;
    /* Read mode 0: the library's ordinary reading. */
    readSet = sceUsbKbSetReadMode(0, 0);
    if (repeatSet == 0 && codeSet == 0 && layoutSet == 0 && readSet == 0) {
        (*step)++;
    }
    return 1;
}

/* UsbKb_SetLeds: set-up step 4, chooses who works the keyboard's lights (Num Lock, Caps Lock, Scroll Lock).

   The game uses only mode 2: the library switches the lights itself as the lock keys are pressed.
   In: step, the set-up's step number, which this step changes.
   Out: always 1. The next step is chosen once the keyboard has confirmed the setting; until then this step runs
   again each frame.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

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

/* UsbKb_FinishSetup: set-up step 5, the last: marks the keyboard as ready, so read_usb_keyboard starts reading keys
   (UsbKb: USB keyboard).
   In: step, the set-up's step number; it goes back to 0. Out: 0, the set-up is over.
   Both marks go up: gUsbKbReady stops read_usb_keyboard from running set-up steps, gUsbKbSetUp tells the rest of
   the game a keyboard is ready.
   Name: worked out from what it does.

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
   runs the second set-up list for it instead (see the file's top), one step a frame.
   In: nothing.
   Out: nothing (NULL) when there is no ready keyboard or no key is down. Otherwise where to find nine bytes
   (gUsbKbKeys): the modifier keys held (Shift, Ctrl and so on), the lights that are on, then up to seven key
   numbers.
   Name: worked out from what it does.

   @bug: the nine bytes sit in a space of eight, so the seventh key number lands on the first byte of the word
   stored after it (D_00322598). The player notices nothing: this function writes that word again on every read,
   before the keys, and nothing else is known to use it.

   Games: Both games.
   Versions: Japanese. File 2 wipes its copy of the last read first, so a key from an old read never shows when
   this read finds nothing. */
u8 *read_usb_keyboard(void) {
    s32 result;
    s32 i;

    /* Sony's library never started: there is no keyboard to read. */
    if (gUsbKbLibStarted == 0) {
        return NULL;
    }
#if defined(VERSION_F2) && !defined(VERSION_F2_PAL)
    memset(gUsbKbLastRead, 0, sizeof(UsbKbData));
#endif
    /* Not set up yet (a keyboard plugged in late): do one step of the second set-up list instead of reading. */
    if (gUsbKbReady == 0) {
        D_00219080[localTaskNum](&localTaskNum); /* D_00219080: the second list of set-up steps (see the file's top) */
        return NULL;
    }
    /* The keyboard was unplugged (-1): nothing to read. */
    if (usbKbConnectChk(0) == -1) {
        return NULL;
    }
    /* Read the first keyboard, keep a copy of what came back (the web browser uses it), and wait for the read to
       finish. */
    sceUsbKbRead(0, &gUsbKbRead);
    memcpy(gUsbKbLastRead, &gUsbKbRead, sizeof(UsbKbData));
    sceUsbKbSync(0, &result);
#ifdef VERSION_F2_PAL
    memcpy(gUsbKbLastRead, gUsbKbLastRead, sizeof(UsbKbData));
#endif
    /* No key is down. */
    if (gUsbKbRead.len == 0) {
        return NULL;
    }
    /* Write the word after the answer first (the seventh key then lands on its first byte: the @bug above). Then
       pack the answer: modifier keys, lights, then the first seven key numbers (copied last to first). */
    D_00322598[0] = &D_0023BC98; /* the place of a word in the game's data (D_0023BC98, use not known yet) */
    gUsbKbKeys[0] = gUsbKbRead.mkey;
    gUsbKbKeys[1] = gUsbKbRead.led;
#ifdef VERSION_F2_PAL
    for (i = 0; i <= 6; i++) {
#else
    for (i = 6; i >= 0; i--) {
#endif
        gUsbKbKeys[2 + i] = gUsbKbRead.keycode[i];
    }
    return gUsbKbKeys;
}

/* UsbKb_RunSetupStep: runs the current step of the keyboard set-up, once a frame while the game starts (UsbKb: USB
   keyboard).
   Out: 1 while the set-up is still going, 0 when it is over.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0023D370
s32 UsbKb_RunSetupStep(void) {
    /* jtbl_00219060: the list of set-up step functions, in step order (see the file's top). */
    return jtbl_00219060[localTaskNum](&localTaskNum);
}

/* UsbKb_SkipStep: set-up step 0, does nothing but go on to the next step (UsbKb: USB keyboard). Step 0 is also where a
   finished set-up's number goes back to: if the set-up is run again, this step leads into step 1, which finds the
   library started and ends it.
   Out: 1, the set-up is still going.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 UsbKb_SkipStep(s8 *step) {
    (*step)++;
    return 1;
}

#ifndef VERSION_F2
/* The set-up steps at start-up, in order.
   Games: File 1 only.
   Versions: Japanese. */
KbStep jtbl_00219060[6] = {
    UsbKb_SkipStep, UsbKb_StartLibrary, UsbKb_WaitForKeyboard, UsbKb_SetLeds, UsbKb_Configure, UsbKb_FinishSetup,
};
#endif
