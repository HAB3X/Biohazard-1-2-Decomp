// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libkernl > intr_7_f2.c */
/* Sony's kernel library (libkernl): switching a DMA channel interrupt on from an interrupt handler.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "sdk/libkernl/eekernel_4.h"
#define SYNC() __asm__ __volatile__("sync" : : : "memory")

/* Switches on the "copy finished" signal of one of the console's fast memory copiers (DMA channels). Form for signal
   handlers. In: `channel`. Out: the console's answer.
   Games: File 2 only.
   Versions: Japanese. */
// src: ICO sce/libkernl/intr.c iDisableDmac
int iEnableDmac(int channel) {
    int r = _iEnableDmac(channel);
    SYNC();
    return r;
}
