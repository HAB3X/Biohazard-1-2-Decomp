// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libkernl > intr_6_f2.c */
/* Sony's kernel library (libkernl): switching a DMA channel interrupt off from an interrupt handler.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "sdk/libkernl/eekernel_4.h"
/* SYNC waits until every write so far has reached the hardware, so the change is in force before the code goes on. */
#define SYNC() __asm__ __volatile__("sync" : : : "memory")

/* Switches off the "copy finished" signal of one of the console's fast memory copiers (DMA channels). The form for use
   inside an interruption handler (code the processor runs when hardware signals it). In: `channel`. Out: the
   console's answer. Nothing in the game's C calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: ICO sce/libkernl/intr.c iDisableDmac
int iDisableDmac(int channel) {
    int r = _iDisableDmac(channel);
    /* Wait until the change is in force. */
    SYNC();
    return r;
}
