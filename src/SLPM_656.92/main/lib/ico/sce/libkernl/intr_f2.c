// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/intr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "ico/eekernel.h"
#include "ico/eeregs.h"
#include "ico/libkernl_internal.h"
#define SYNC() __asm__ __volatile__("sync" : : : "memory")

// src: ICO sce/libkernl/intr.c iEnableIntc
int iEnableIntc(int cause)  {
    int r = _iEnableIntc(cause);
    SYNC();
    return r;
}

// src: ICO sce/libkernl/intr.c iDisableIntc
int iDisableIntc(int cause)  {
    int r = _iDisableIntc(cause);
    SYNC();
    return r;
}
