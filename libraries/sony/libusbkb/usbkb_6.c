// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > usbkb_6.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/usbkb/usbkb_6.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. The record, the request and answer areas (SDATA, RDATA) are in
   include/sdk/libusbkb.h.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libusbkb.h"

/* Copies the driver's answer to "which keyboards are plugged in" (request 1) to where the game asked for it: how many
   can be, how many are, and a state byte for each. SetResult runs it. Out: 0. Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_6.c SetResult_GetInfo
int SetResult_GetInfo(void)  {
    int i;
    UsbKbInfo* p = USBKB_result;
    unsigned char* s = RDATA;
    /* The answer's bytes 0 and 1 are the two counts; the state bytes follow from byte 2. */
    p->max_connect = s[0];
    p->now_connect = s[1];
    for (i = 0; i < p->max_connect; i++) {
        p->status[i] = s[i + 2];
    }
    return 0;
}

/* Checks the driver's answer to a "switch the lights" request (request 4). SetResult runs it. Out: 0 when the driver
   echoed the request's byte 1 (the lights) back unchanged, -1 when not. Name: from Monster Hunter's symbol table.
   Games: Both games; File 2 also has its own copy in usbkb_9_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_6.c SetResult_SetLEDStatus
int SetResult_SetLEDStatus(void)  {
    /* match: only this spelling rebuilds the original. It is written step by step as the processor runs it: a0, v0
       and v1 are named after the processor's slots, and the goto (a jump) leads straight to the end. File 2's copy
       in usbkb_9_f2.c says the same in one line: RDATA[1] == SDATA[1] ? 0 : -1. */
    int a0, v0, v1;

    /* Read byte 1 of the answer and of the request. */
    v1 = *(unsigned char*)(char*)RDATA_byte1;
    a0 = *(unsigned char*)(char*)SDATA_byte1;
    /* The answer is -1 (not echoed) unless the two bytes are the same: x ^ y (exclusive or) is 0 only when x = y. */
    v0 = 0 + -1;
    v1 = v1 ^ a0;
    if (v1 == 0) v0 = 0;
    goto ret;
ret:
    return v0;
}

/* Checks the driver's answer to a "who works the lights" request (request 5). SetResult runs it. Out: 0 when the
   driver echoed the request's byte 1 (the mode) back unchanged, -1 when not. Name: from Monster Hunter's symbol table.
   Games: Both games; File 2 also has its own copy in usbkb_9_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_6.c SetResult_SetLEDMode
int SetResult_SetLEDMode(void)  {
    /* match: only this spelling rebuilds the original (see SetResult_SetLEDStatus above). */
    int a0, v0, v1;

    /* Read byte 1 of the answer and of the request. */
    v1 = *(unsigned char*)(char*)RDATA_byte1;
    a0 = *(unsigned char*)(char*)SDATA_byte1;
    /* The answer is -1 (not echoed) unless the two bytes are the same. */
    v0 = 0 + -1;
    v1 = v1 ^ a0;
    if (v1 == 0) v0 = 0;
    goto ret;
ret:
    return v0;
}

/* Empties one keyboard's queue of keys waiting to be reported again, and sets its repeat timer back to 0. The key
   reading (SetResult_Read) calls it before it queues a new repeat and on each new report. In: `i`, which keyboard.
   Out: 0. Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_6.c clear_repbuf
int clear_repbuf(int i)  {
    UsbKbRepeat* q = &USBKB_dev[i].repeat;
    q->queued = 0;
    q->queueIn = 0;
    q->queueOut = 0;
    q->timer = 0;
    return 0;
}
