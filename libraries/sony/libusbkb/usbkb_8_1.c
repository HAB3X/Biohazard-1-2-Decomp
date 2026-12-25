// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > usbkb_8_1.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's
   permission): src/lib/usbkb/usbkb_8.c. The functions below compile to the same bytes as Outbreak's, under the game's
   names for them. Everything else of the file is a declaration here, and its data stays in the game's data. The record
   and the request numbers are in include/sdk/libusbkb.h. The words these comments use are explained in
   libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libusbkb.h"

/* sceUsbKbRead's failure message, "sceUsbKbRead: sceSifCallRpc -> %d\n" (libusbkb.c): this function prints it too. */
extern char D_00238E18[];

extern void rpccall_end(void* p);

extern void WaitSema(int s);

extern int scePrintf(char* fmt, ...);

/* Throws away the keys waiting to be read from one keyboard, in the driver and in the library. The lobby's typing
   screen does this when it opens, so old key presses do not appear in it. In: `port`, which keyboard. Out: 0 when
   sent, -1 not started, -11 no such keyboard, -2 sending failed. Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_8.c sceUsbKbClearRbuf
int sceUsbKbClearRbuf(unsigned int port)  {
    UsbKbDev* e;
    int r;
    if (semaid_rpc == -1) return -1;
    if (port >= USBKB.max) return -11;
    SDATA[0] = port;
    /* Take the library's lock and send request 6 without waiting: byte 0 is the keyboard, 16 bytes out, no answer
       back. The lock is freed when the driver answers. */
    WaitSema(semaid_rpc);
    r = sceSifCallRpc(&cdUsbKeybd, USBKB_REQ_CLEAR_RBUF, SIF_RPCM_NOWAIT, SDATA, USBKB_SDATA_SIZE, RDATA, 0,
                      rpccall_end, 0);
    if (r != 0) {
        scePrintf(D_00238E18, r);
        return -2;
    }
    /* Empty that keyboard's own key repeat: nothing repeating, timer 0, no repeating key, an empty queue. */
    e = &USBKB.dev[port];
    e->repeat.state = 0;
    e->repeat.timer = 0;
    e->repeat.last = 0;
    e->repeat.queueIn = 0;
    e->repeat.queueOut = 0;
    e->repeat.queued = 0;
    return 0;
}
