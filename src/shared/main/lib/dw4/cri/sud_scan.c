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

void SUD_SetFmtTypeToBuf(char *dst, int *flags);

extern char D_00223180[];

extern char D_00223190[];

extern char D_00223198[];

extern char D_002231A0[];

// src: DW4 src/cri/sud.c SUD_MakePicUsrDat
void SUD_MakePicUsrDat(char *out, int unused, int *flags)  {
    char number[16];
    char *field;
    strncpy(out, D_00223180 /* "<SUDPS_>" */, 8);
    sprintf(number, D_00223190 /* "<%06X>" */, 5); /* Outbreak's SUD version */
    field = out + 16;
    strcat(out, number);
    strncpy(field, D_00223198 /* "02" */, 2);
    SUD_SetFmtTypeToBuf(field, flags);
    strcat(field, D_002231A0 /* "\n" */);
}

void SUD_SetFmtTypeToBuf(char *dst, int *flags);
