// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_cvfs.h"
#include "dw4/stdio.h"
#include "dw4/string.h"

extern char percent_s_colon_percent_s[];

char *cvFsGetDefDev(void);

int isNeedDevName(const char *devname);

// src: DW4 src/cri/cvfs.c addDevName
void addDevName(char *devname, char *fname)  {
    if (devname == 0) {
        devname = cvFsGetDefDev();
    }
    if (isNeedDevName(devname) == 1) {
        strcpy(cvfs_path_work, fname);
        sprintf(fname, percent_s_colon_percent_s, devname, cvfs_path_work);
    }
}
