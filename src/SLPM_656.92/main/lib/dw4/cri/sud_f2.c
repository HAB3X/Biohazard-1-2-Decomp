// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sud.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/stdio.h"
#include "dw4/stdlib.h"
#include "dw4/string.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sud.h"
#include "dw4/cri/cricfg.h"

extern int sud_init_cnt;

extern char *volatile sud_version_ptr;

char *sud_GetVersionStr(void);

// src: DW4 src/cri/sud.c SUD_Init
void SUD_Init(void)  {
    if (sud_init_cnt <= 0) {
        sud_version_ptr = sud_GetVersionStr();
        sud_init_cnt++;
    }
}

char *sud_GetVersionStr(void);
