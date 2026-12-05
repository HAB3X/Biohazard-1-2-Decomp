// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/deci2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "ico/libkernl_internal.h"

// src: ICO sce/libkernl/deci2.c sceDeci2ExLock
void sceDeci2ExLock(int s)  {
    int args[4];
    args[0] = s;
    Deci2Call(-8, args);
}

// src: ICO sce/libkernl/deci2.c sceDeci2ExUnLock
void sceDeci2ExUnLock(int s)  {
    int args[4];
    args[0] = s;
    Deci2Call(-9, args);
}
