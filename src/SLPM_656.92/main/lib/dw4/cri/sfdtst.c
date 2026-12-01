// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdtst.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define SFDEB_InitTst func_001780E8
#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"

extern int sfadxt_stat;

extern int sftst_debout_siz;
extern char *sftst_debout_buf;
extern char *sftst_debout_write;
extern char *sftst_debout_round;
extern SfdTst *sftst_last;

void sftst_ResetHist(SfdTst *tst);
int sftst_UpdateMovAve(SfdTst *tst, int value);
void sftst_ModifyHist(SfdTst *tst, int delta);
void sftst_DebWrite(SfdTst *tst);
int sftst_CalcMovAve(SfdTst *tst);
void sftst_DebInit(void);


void SFTST_Create(SfdTst *p);


void sftst_ResetHist(SfdTst *tst);


// src: DW4 src/cri/sfdtst.c SFTST_SetTstFlg
void SFTST_SetTstFlg(SfdTst *tst, int value) {
    tst->tstflg = value;
}


/* Returns the first copied value so it holds v0 and the second takes v1. */
long SFTST_SetTolerance(SfdTst *tst, SfdRatio *ratio);


void SFTST_SetExcessErr(SfdTst *tst, SfdRatio *ratio);


void SFTST_SetAdjStart(SfdTst *tst, SfdRatio *ratio);


long SFTST_SetAdjPoff(SfdTst *tst, SfdRatio *ratio);


void SFTST_SetMovaveRange(SfdTst *tst, int count);


void SFTST_Pause(SfdTst *tst, unsigned int pastat);


void SFTST_SetAdjFlg(SfdTst *tst, int paused);

void SFTST_GoNextFrame(SfdTst *tst, SfdRatio *ratio);

void SFTST_Calc(SfdTst *tst, SfdRatio *mt, SfdRatio *hlp, SfdRatio *out);


int sftst_UpdateMovAve(SfdTst *tst, int value);


void sftst_ModifyHist(SfdTst *tst, int delta);


int sftst_CalcMovAve(SfdTst *tst);


// src: DW4 src/cri/sfdtst.c SFDEB_InitTst
void SFDEB_InitTst(char *buf, int size) {
    sftst_debout_buf = buf;
    sftst_debout_siz = size;
}

void sftst_DebInit(void);

void sftst_DebWrite(SfdTst *tst);
