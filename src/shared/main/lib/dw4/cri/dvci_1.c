// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/dvci.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define dvci_root_dir MPSLIB_version_str
#include "dw4/cri/cri_cvfs.h"
#include "dw4/stdlib.h"
#include "dw4/string.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/cri_srd.h"
#include "dw4/cri/dvci.h"
#include "dw4/cri/htci.h"
#include "dw4/cri/adxmsg.h"
#include "dw4/sony/libkernl.h"

extern char dvci_root_dir[264];

// src: DW4 src/cri/dvci.c dvCiGetRootDir
char *dvCiGetRootDir(void) __asm__("MPS_GetVersionStr");

char *dvCiGetRootDir(void)  {
    return dvci_root_dir;
}

extern char dvci_root_dir[264];
