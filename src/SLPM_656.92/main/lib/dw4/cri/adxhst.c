// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxhst.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define ADXPS2_IsExistFcacheHost func_00131138
#define ADXPS2_LoadFcacheHost ADXPS2_LoadFileListHst
#define htCiIsExistFcache func_0013C680
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/cri_cvfs.h"
#include "dw4/cri/htci.h"
#include "dw4/cri/mfci.h"


void adxps2_err_host(void *obj, const char *msg, int code);

void ADXPS2_SetupHostFs(AdxHstFsPrm *prm);


int ADXPS2_LoadFcacheHost(AdxFcachePrm *prm);


// src: DW4 src/cri/adxhst.c ADXPS2_IsExistFcacheHost
int ADXPS2_IsExistFcacheHost(const char *fname) {
    return htCiIsExistFcache(fname);
}


void ADXPS2_SetRdModeHost(AdxHstFsPrm *prm);
