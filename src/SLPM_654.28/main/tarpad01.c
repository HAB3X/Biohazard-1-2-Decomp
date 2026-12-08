/* File 1: the pad layer's shutdown: clears the pad work and ends the Sony pad libraries.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/fl/tarpad01.c. */
#include "mh1/g_alias.h"
#include "mh1/types.h"

void PADDeviceDestroy(void);

void ps2PADWorkClear(void);

/* Clears the pad work and shuts the pad device down. */
// src: MH1 0x00194DF0
void tarPADDestroy(void) {
    ps2PADWorkClear();
    PADDeviceDestroy();
}
