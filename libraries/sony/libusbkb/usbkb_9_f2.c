// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libusbkb > usbkb_9_f2.c */
/* main: Sony's USB keyboard library (libusbkb): File 2's own copies of two answer checks (usbkb_6.c has both games'
   copies). The request and answer areas are in include/sdk/libusbkb.h.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "sdk/libusbkb.h"

/* Checks the driver's answer to a "switch the lights" request (request 4). SetResult runs it. Out: 0 when the driver
   echoed the request's byte 1 (the lights) back unchanged, -1 when not. Name: from Monster Hunter's symbol table.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_5.c SetResult_SetLEDStatus
int SetResult_SetLEDStatus(void) {
    return RDATA[1] == SDATA[1] ? 0 : -1;
}

/* Checks the driver's answer to a "who works the lights" request (request 5). SetResult runs it. Out: 0 when the
   driver echoed the request's byte 1 (the mode) back unchanged, -1 when not. Name: from Monster Hunter's symbol table.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_5.c SetResult_SetLEDMode
int SetResult_SetLEDMode(void) {
    return RDATA[1] == SDATA[1] ? 0 : -1;
}
