// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > intr_4.c */
/* From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/intr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define _iDisableDmac func_00114130
#define _iDisableIntc func_00114110
#define _iEnableDmac func_00114120
#define _iEnableIntc func_00114100
#ifdef VERSION_F2   /* File 2's names for these */
#define func_00114100 _iEnableIntc
#define func_00114120 _iEnableDmac
#define func_00114130 _iDisableDmac
#endif
#include "sdk/libkernl/eekernel_4.h"
#include "sdk/libkernl/eeregs.h"
#include "sdk/libkernl/libkernl_internal_2.h"
#define SYNC() __asm__ __volatile__("sync" : : : "memory")

/* Switches on one kind of interruption. Form for signal handlers. In: `cause`, the kind. Out: the console's answer.
   Games: Both games; File 2 also has its own copy in intr_f2.c.
   Versions: Japanese. */
// src: ICO sce/libkernl/intr.c iEnableIntc
int iEnableIntc(int cause)  {
    int r = _iEnableIntc(cause);
    SYNC();
    return r;
}

/* Switches off one kind of interruption. Form for signal handlers. In: `cause`, the kind. Out: the console's answer.
   Games: Both games; File 2 also has its own copy in intr_f2.c.
   Versions: Japanese. */
// src: ICO sce/libkernl/intr.c iDisableIntc
int iDisableIntc(int cause)  {
    int r = _iDisableIntc(cause);
    SYNC();
    return r;
}

/* Switches on the "copy finished" signal of one of the console's fast memory copiers (DMA channels). Form for signal
   handlers. In: `channel`. Out: the console's answer.
   Games: Both games; File 2 also has its own copy in intr_7_f2.c.
   Versions: Japanese. */
// src: ICO sce/libkernl/intr.c iEnableDmac
int iEnableDmac(int channel)  {
    int r = _iEnableDmac(channel);
    SYNC();
    return r;
}

/* Switches off the "copy finished" signal of one of the console's fast memory copiers (DMA channels). Form for signal
   handlers. In: `channel`. Out: the console's answer.
   Games: Both games; File 2 also has its own copy in intr_6_f2.c.
   Versions: Japanese. */
// src: ICO sce/libkernl/intr.c iDisableDmac
int iDisableDmac(int channel)  {
    int r = _iDisableDmac(channel);
    SYNC();
    return r;
}
