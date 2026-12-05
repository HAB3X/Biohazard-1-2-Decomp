// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE
/* From Resident Evil 4's GameCube decomp (adonis-singh/re4, used at the owner's word, PERMISSIONS.md round 4): its CRI C, recompiled for the PS2: src/lib/adx_rnaa.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define ADXERR_CallErrFunc1 scePrintf
#define ADXRNA_GetStat func_0013EDC8
#include "re4cri/cri_xpt.h"

typedef struct AXRNA_OBJ *AXRNA;

extern void ADXERR_CallErrFunc1(Char8 *msg);

/* dead-stripped by the linker; its message stays in .rodata */
extern char D_002261B8[];

// src: RE4CRI src/lib/adx_rnaa.c ADXRNA_GetStat
Sint32 ADXRNA_GetStat(AXRNA rna)  {
	ADXERR_CallErrFunc1(D_002261B8 /* "ADXRNA_GetStat: not implemented\n" */);
	return 0;
}
