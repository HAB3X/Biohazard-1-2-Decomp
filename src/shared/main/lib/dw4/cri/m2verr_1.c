// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2verr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define m2verrinf mpverrinf
#include "dw4/cri/m2v.h"

void M2VERR_InitErrInf(M2vErrInf *inf) __asm__("MPVERR_InitErrInf");
void M2VERR_InitErrInf(M2vErrInf *inf);
int m2verr_SetCodeSub(M2vErrInf *inf, int code);

extern M2vErrInf m2verrinf;


// src: DW4 src/cri/m2verr.c M2VERR_Init
void M2VERR_Init(void) __asm__("MPVERR_Init");
void M2VERR_Init(void) {
    M2VERR_InitErrInf(&m2verrinf);
}


// src: DW4 src/cri/m2verr.c M2VERR_InitErrInf
void M2VERR_InitErrInf(M2vErrInf *inf) {
    inf->func = 0;
    inf->obj = 0;
    inf->code = 0;
    inf->reserved[0] = 0;
    inf->reserved[1] = 0;
}

void M2V_SetErrFunc(M2vObj *hn, int (*func)(void *obj), void *obj);

void M2V_GetErrInf(M2vObj *hn, M2vErrInf *inf);

int M2VERR_SetCode(M2vObj *hn, int code);

int m2verr_SetCodeSub(M2vErrInf *inf, int code);
