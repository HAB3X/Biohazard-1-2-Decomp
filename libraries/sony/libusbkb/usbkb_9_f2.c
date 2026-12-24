// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libusbkb > usbkb_9_f2.c */
/* main: Sony and C runtime library code (usbkb).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define SetResult_SetLEDMode func_001DD170
#define SetResult_SetLEDStatus func_001DD150

extern unsigned char SDATA[]; /* the request sent to the keyboard driver */
extern unsigned char RDATA[]; /* its answer */

/* Checks the driver's answer to a "set the lights" request. Out: 0 when the driver echoed the request back unchanged,
   -1 when not.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_5.c SetResult_SetLEDStatus
int SetResult_SetLEDStatus(void) {
    return RDATA[1] == SDATA[1] ? 0 : -1;
}

/* Checks the driver's answer to a "who works the lights" request. Out: 0 when the driver echoed the request back
   unchanged, -1 when not.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_5.c SetResult_SetLEDMode
int SetResult_SetLEDMode(void) {
    return RDATA[1] == SDATA[1] ? 0 : -1;
}
