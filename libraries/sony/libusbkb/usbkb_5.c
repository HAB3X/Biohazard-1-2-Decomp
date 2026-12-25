// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > usbkb_5.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/usbkb/usbkb_5.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. The record and the request numbers are in
   include/sdk/libusbkb.h.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libusbkb.h"

extern void WaitSema(int);

extern void SignalSema(int);

extern int SetResult(void);

/* Collects the answer to the request last sent to the keyboard driver. The game's keyboard set-up and reading call it
   after each request. In: `mode`, 0 to wait for the answer, 1 to check without waiting; `out`, where to put the
   request's result (SetResult copies the answer and gives it). Out: 0 when the answer was collected, 1 when it is not
   in yet, -1 when the library is not started, -11 for a bad mode. Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_5.c sceUsbKbSync
int sceUsbKbSync(int mode, int *out)  {
    if (semaid_rpc == -1) return -1;
    switch (mode) {
    /* Waiting form: the lock is free once the answer has arrived; take it, copy the answer, free it again. */
    case 0:
        WaitSema(semaid_rpc);
        *out = SetResult();
        SignalSema(semaid_rpc);
        return 0;
    /* Checking form: 0 from sceSifCheckStatRpc says the request is no longer out. */
    case 1:
        if (sceSifCheckStatRpc(&cdUsbKeybd.rpcd) == 0) {
            *out = SetResult();
            return 0;
        }
        return 1;
    }
    return -11;
}

void iSignalSema(int);

/* Runs when the keyboard driver has answered (the library hands it to sceSifCallRpc). Frees the library's lock, so the
   answer can be collected and the next request sent. Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_5.c rpccall_end
void rpccall_end(void)  {
    iSignalSema(semaid_rpc);
}

typedef int (*UsbKbAnswerStep)(void);

/* The answer-copying steps, one per request number (1 GetInfo, 2 Read, 3 GetLocation, 4 SetLEDStatus, 5 SetLEDMode);
   entry 0 is not used. Name: from Syphon Filter's decomp (Monster Hunter's list has RESULT_FUNC at the same place). */
extern void * const dat_0048AB00[6];

/* Finishes the request that was last sent: runs the step that copies that kind of answer to where the game asked for
   it, then marks the library as having no request out. sceUsbKbSync calls it. Out: the step's result; 0 when there
   was no request. Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_5.c SetResult
int SetResult(void)  {
    int r = 0;
    int m = USBKB.cmd;
    /* Requests 1 to 5 have a step; request 6 (sceUsbKbClearRbuf) has none. */
    if (m >= USBKB_REQ_GET_INFO && m <= USBKB_REQ_SET_LED_MODE) r = ((UsbKbAnswerStep *)dat_0048AB00)[m]();
    /* No request out, and no place for an answer. */
    USBKB.cmd = 0;
    USBKB.result = 0;
    return r;
}

/* Runs each time the TV finishes a picture (60 times a second; sceUsbKbInit sets it up). Moves on the key-repeat timer
   of every keyboard that has a key held and repeat switched on. Out: 0. Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_5.c vblank_e_handler
int vblank_e_handler(void) {
    int i;

    for (i = 0; i < USBKB.max; i++) {
        UsbKbRepeat *repeat = &USBKB.dev[i].repeat;

        /* Count one TV picture when a delay and an interval are set and a key is waiting (1) or repeating (2). */
        if (repeat->delay > 0 && repeat->interval > 0 && repeat->state != 0 && repeat->state >= 0 && repeat->state < 3) {
            repeat->timer++;
        }
    }
    /* match: end of an interrupt handler. In plain words: this runs as an interruption (a short job the hardware
       starts at each new picture), so it lets every memory write finish ("sync") and lets interruptions in again
       ("ei") before it returns. */
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
    return 0;
}
