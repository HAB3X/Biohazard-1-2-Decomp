// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libkernl > deci2_2_f2.c */
/* Sony's kernel library (libkernl): locking a debug link socket.
   From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/deci2.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "sdk/libkernl/libkernl_internal_2.h"

/* Takes a channel of the developer's debugging cable for one user at a time. In: `s`, the channel.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: ICO sce/libkernl/deci2.c sceDeci2ExLock
void sceDeci2ExLock(int s) {
    int args[4];
    args[0] = s;
    Deci2Call(-8, args); /* -8: the lock request */
}

/* Lets go of a channel taken with sceDeci2ExLock. In: `s`, the channel.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: ICO sce/libkernl/deci2.c sceDeci2ExUnLock
void sceDeci2ExUnLock(int s) {
    int args[4];
    args[0] = s;
    Deci2Call(-9, args); /* -9: the unlock request */
}
