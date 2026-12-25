// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libkernl > intr_f2.c */
/* Sony's kernel library (libkernl): switching an interrupt on or off from an interrupt handler.
   From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/intr.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "sdk/libkernl/eekernel_4.h"
/* SYNC waits until every write so far has reached the hardware, so the change is in force before the code goes on. */
#define SYNC() __asm__ __volatile__("sync" : : : "memory")

/* Switches on one kind of interruption. The form for use inside an interruption handler.
   In: `cause`, the kind. Out: the console's answer.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   The game's copy queue (dmaq.c: flPS2DmaInterrupt, send_entry) calls it while it runs its copies.
   Games: File 2 only.
   Versions: Japanese. */
// src: ICO sce/libkernl/intr.c iEnableIntc
int iEnableIntc(int cause) {
    int r = _iEnableIntc(cause);
    /* Wait until the change is in force. */
    SYNC();
    return r;
}

/* Switches off one kind of interruption. The form for use inside an interruption handler.
   In: `cause`, the kind. Out: the console's answer.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   The game's copy queue calls it (IntGsStoreImageHandler) when a picture has been copied back from the graphics chip.
   Games: File 2 only.
   Versions: Japanese. */
// src: ICO sce/libkernl/intr.c iDisableIntc
int iDisableIntc(int cause) {
    int r = _iDisableIntc(cause);
    /* Wait until the change is in force. */
    SYNC();
    return r;
}
