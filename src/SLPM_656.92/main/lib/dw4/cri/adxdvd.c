// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxdvd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define ADXPS2_GetDvdLayer func_00130FB0
#define ADXPS2_IsExistFileDvd func_00130F80
#define ADXPS2_LoadFcacheDvd ADXPS2_LoadFileListDvd
#define ADXPS2_SeekDvd func_00130FC8
#define ADXPS2_SetDvdLayer func_00130F98
#define ADXT_SetSrdRmodeSw func_00129DB0
#define adxt_srd_rmode_sw adxt_vsync_svr_flag
#define dvCiGetDvdLayer func_00139D38
#define dvCiIsExistFcache func_0013AA88
#define dvCiSetSeekPos func_0013ABA8
#include "dw4/cri/adx_ps2.h"
#include "dw4/stdio.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/cri_cvfs.h"
#include "dw4/cri/dvci.h"
#include "dw4/cri/mfci.h"

extern volatile char adxrt_build[16];
extern volatile char adxrt_build_ver[29];


void adxps2_err_dvd(void *obj, const char *msg, int code);

void ADXPS2_SetupDvdFs(AdxDvdFsPrm *prm);


int ADXPS2_LoadFcacheDvd(AdxFcachePrm *prm);


int ADXPS2_LoadFcacheDvdMem(AdxFcachePrm *prm, char *list, int listlen);


void ADXPS2_SetRdModeDvd(AdxDvdFsPrm *prm);


// src: DW4 src/cri/adxdvd.c ADXPS2_IsExistFileDvd
int ADXPS2_IsExistFileDvd(const char *fname) {
    return dvCiIsExistFcache(fname);
}


// src: DW4 src/cri/adxdvd.c ADXPS2_SetDvdLayer
void ADXPS2_SetDvdLayer(unsigned int layer) {
    dvCiSetDvdLayer(layer);
}


// src: DW4 src/cri/adxdvd.c ADXPS2_GetDvdLayer
int ADXPS2_GetDvdLayer(void) {
    return dvCiGetDvdLayer();
}


// src: DW4 src/cri/adxdvd.c ADXPS2_SeekDvd
int ADXPS2_SeekDvd(int lsn) {
    return dvCiSetSeekPos(lsn);
}

void ADXT_StartMfs(void *adxt, void *addr, unsigned int size);

void ADXT_EntryMfs(void *adxt, void *addr, unsigned int size);

void *ADXF_OpenMfs(void *addr, unsigned int size, void *dir);


// src: DW4 src/cri/adxdvd.c ADXT_SetSrdRmodeSw
void ADXT_SetSrdRmodeSw(int sw) {
    adxt_srd_rmode_sw = sw;
}

int ADXT_GetSrdRmodeSw(void);
