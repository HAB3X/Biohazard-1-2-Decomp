// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxdvd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define adxt_srd_rmode_sw adxt_vsync_svr_flag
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


// src: DW4 src/cri/adxdvd.c adxps2_err_dvd
void adxps2_err_dvd(void *obj, const char *msg, int code) {
    ADXERR_CallErrFunc1(msg);
}

void ADXPS2_SetupDvdFs(AdxDvdFsPrm *prm);


// src: DW4 src/cri/adxdvd.c ADXPS2_LoadFcacheDvd
int ADXPS2_LoadFcacheDvd(AdxFcachePrm *prm) __asm__("ADXPS2_LoadFileListDvd");
int ADXPS2_LoadFcacheDvd(AdxFcachePrm *prm) {
    int size = 0;

    if (prm != 0) {
        size = dvCiLoadFcache(prm->flist, prm->buf, prm->bufsize, prm->fnamelen);
    } else {
        dvCiLoadFcache(0, 0, 0, 0);
    }
    return size;
}


// src: DW4 src/cri/adxdvd.c ADXPS2_LoadFcacheDvdMem
int ADXPS2_LoadFcacheDvdMem(AdxFcachePrm *prm, char *list, int listlen) {
    int size = 0;

    if (prm != 0) {
        size = dvCiSetFcache(list, listlen, prm->buf, prm->bufsize, prm->fnamelen);
    } else {
        dvCiLoadFcache(0, 0, 0, 0);
    }
    return size;
}


// src: DW4 src/cri/adxdvd.c ADXPS2_SetRdModeDvd
void ADXPS2_SetRdModeDvd(AdxDvdFsPrm *prm) {
    if (prm != 0) {
        dvCiSetRdMode(prm->trycount, prm->spindlctrl, prm->datapattern, prm->rdmode);
        dvCiSetRootDir(prm->rootdir);
        return;
    }
    dvCiSetRdMode(0, 0, 0, 0);
    dvCiSetRootDir(0);
}


// src: DW4 src/cri/adxdvd.c ADXPS2_IsExistFileDvd
int ADXPS2_IsExistFileDvd(const char *fname) __asm__("ADXPS2_IsExistFcacheDvd");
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
void ADXT_SetSrdRmodeSw(int sw) __asm__("ADXT_ConfigVsyncSvr");
void ADXT_SetSrdRmodeSw(int sw) {
    adxt_srd_rmode_sw = sw;
}

int ADXT_GetSrdRmodeSw(void);
