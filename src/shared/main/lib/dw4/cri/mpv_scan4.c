// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/mpv_ob.h" /* Outbreak's layout */
#include "dw4/cri/mpv.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/support/softfloat.h"

extern int mpv_default_cond[MPV_COND_MAX];

extern MpvLib mpv_lib;

void mpvlib_AllocLc(void *p, int size);

void mpvlib_InitWork(int nhn, char *work);

/* matching construct: 72-variant sweep — store order and declarations */
// src: DW4 src/cri/mpv.c mpvlib_InitWork
void mpvlib_InitWork(int nhn, char *work)  {
    char *base;
    char *tables;
    char *pool;

    base = (char *)(((int)work + 63) & ~63);
    UTY_MemsetDword(base, 0, (nhn << 8) + 0x800);
    tables = base + nhn * 992; /* Outbreak's: 992-byte handles, the pool further on */
    pool = tables + 0x1520;
    mpvlib_AllocLc(pool, MPV_POOL_SIZE);
    UTY_MemcpyDword(&mpv_lib, mpv_default_cond, MPV_COND_MAX);
    mpv_lib.tables = tables;
    mpv_lib.pool = (MpvPool *)pool;
    mpv_lib.nhn = nhn;
    mpv_lib.hn = (MpvHn *)base;
}

void mpvlib_AllocLc(void *p, int size);

void mpv_ResetPicInf(int *inf) {
    inf[0] = 0;
    inf[1] = 0;
    inf[2] = 0;
    inf[3] = 0;
    inf[4] = 0;
    inf[5] = 0;
    inf[6] = 0;
    inf[7] = 0;
    inf[8] = 0;
    inf[9] = 0;
    inf[10] = 0;
    inf[11] = 0;
    inf[12] = 0;
    inf[13] = 0;
    inf[14] = 3;
    inf[15] = 1;
    inf[16] = -1;
    inf[17] = -1;
    inf[18] = -1;
    inf[19] = 1;
    inf[20] = 1;
}
