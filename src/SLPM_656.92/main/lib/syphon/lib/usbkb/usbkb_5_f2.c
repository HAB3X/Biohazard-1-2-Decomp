// cc: ee-gcc2.9-991111 -O2 -G0
/* main: Sony and C runtime library code (usbkb). */
#define D_004F5881 D_0032FFC1
#define D_004F58C1 D_00330001
#define SetResult_SetLEDMode func_001DD170
#define SetResult_SetLEDStatus func_001DD150

#include "syphon/types.h"

int SetResult_SetLEDStatus();

int SetResult_SetLEDMode();

extern char D_004F5881[];
extern char D_004F58C1[];

// src: SYPHON src/lib/usbkb/usbkb_5.c SetResult_SetLEDStatus
int SetResult_SetLEDStatus(void) {
    int a0, v0, v1;

    v1 = *(unsigned char*)(char*)D_004F58C1;
    a0 = *(unsigned char*)(char*)D_004F5881;
    v0 = 0 + -1;
    v1 = v1 ^ a0;
    if (v1 == 0) v0 = 0;
    goto ret;
ret:
    return v0;
}

// src: SYPHON src/lib/usbkb/usbkb_5.c SetResult_SetLEDMode
int SetResult_SetLEDMode(void) {
    int a0, v0, v1;

    v1 = *(unsigned char*)(char*)D_004F58C1;
    a0 = *(unsigned char*)(char*)D_004F5881;
    v0 = 0 + -1;
    v1 = v1 ^ a0;
    if (v1 == 0) v0 = 0;
    goto ret;
ret:
    return v0;
}
