// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxhst.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/cri_cvfs.h"
#include "dw4/cri/htci.h"
#include "dw4/cri/mfci.h"


// src: DW4 src/cri/adxhst.c adxps2_err_host
void adxps2_err_host(void *obj, const char *msg, int code) {
    ADXERR_CallErrFunc1(msg);
}

void ADXPS2_SetupHostFs(AdxHstFsPrm *prm);


// src: DW4 src/cri/adxhst.c ADXPS2_LoadFcacheHost
int ADXPS2_LoadFcacheHost(AdxFcachePrm *prm) __asm__("ADXPS2_LoadFileListHst");
int ADXPS2_LoadFcacheHost(AdxFcachePrm *prm) {
    int size;

    if (prm != 0) {
        size = htCiLoadFcache(prm->flist, prm->buf, prm->bufsize, prm->fnamelen);
    } else {
        size = htCiLoadFcache(0, 0, 0, 0);
    }
    return size;
}


// src: DW4 src/cri/adxhst.c ADXPS2_IsExistFcacheHost
int ADXPS2_IsExistFcacheHost(const char *fname) {
    return htCiIsExistFcache(fname);
}


// src: DW4 src/cri/adxhst.c ADXPS2_SetRdModeHost
void ADXPS2_SetRdModeHost(AdxHstFsPrm *prm) {
    if (prm != 0) {
        htCiSetOpenMode(prm->openmode);
        htCiSetRootDir(prm->rootdir);
        return;
    }
    htCiSetOpenMode(0);
    htCiSetRootDir(0);
}
