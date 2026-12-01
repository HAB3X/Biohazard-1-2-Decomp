// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxtsml.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/lsc.h"

void ADXT_EntryFname(AdxtObj *adxt, const char *name);

void ADXT_EntryFnameRange(AdxtObj *adxt, const char *name, int first, int last);

void ADXT_EntryAfs(AdxtObj *adxt, int afs, int fid);


extern char D_0021C018[];
// src: DW4 src/cri/adxtsml.c ADXT_StartSeamless
void ADXT_StartSeamless(AdxtObj *adxt) {
    LscObj *lsc = adxt->lsc;
    SfdSj *sji;
    if (adxt == 0) {
        ADXERR_CallErrFunc1(D_0021C018 /* "E02080850 ADXT_StartSeamless: parameter error" */);
        return;
    }
    ADXT_StopWithoutLsc(adxt);
    ADXCRS_Lock();
    adxt_start_sj(adxt, adxt->sjf);
    sji = adxt->sji;
    sji->vtbl->reset(sji);
    adxt->pmode = ADXT_PMODE_SLFILE;
    LSC_SetFlowLimit(lsc, adxt->minsct << 11);
    ADXCRS_Unlock();
    LSC_Start(lsc);
    adxt->lnkflg = 1; /* Outbreak's sets the switch itself */
}

void ADXT_SetSeamlessLp(AdxtObj *adxt, int enable);

void ADXT_StartFnameLp(AdxtObj *adxt, const char *name);

void ADXT_StartFnameRangeLp(AdxtObj *adxt, const char *name, int first, int last);

void ADXT_StartAfsLp(AdxtObj *adxt, int afs, unsigned int fid);

void ADXT_ReleaseSeamless(void);

int ADXT_GetNumFiles(AdxtObj *adxt);

void ADXT_ResetEntry(AdxtObj *adxt);
