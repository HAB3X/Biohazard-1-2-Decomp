// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/intr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "ico/eekernel.h"
#include "ico/eeregs.h"
#include "ico/libkernl_internal.h"

/* intr.o's own file static setup (initsys.o holds the global of the same
   name); InitAlarm calls it. */
// src: ICO sce/libkernl/intr.c setup
void setup(int num, int addr)  {
    __asm__ __volatile__("addiu $3, $0, 116\n\tsyscall 0" : : : "$3", "memory");
}
