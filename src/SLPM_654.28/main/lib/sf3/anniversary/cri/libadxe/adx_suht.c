// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_suht.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "sf3/common.h"

#include "sf3/private/libadxe/structs.h"

#include "sf3/private/libadxe/adx_errs.h"
#include "sf3/private/libadxe/cri_cvfs.h"
#include "sf3/private/libadxe/htci.h"
#include "sf3/private/libadxe/htci_sub.h"

#include "sf3/adx_ps2.h"
#include "sf3/cri_xpt.h"

void adxps2_err_host(void* obj, int ecode);


extern char D_0021CAC8[];
// src: SF3 src/anniversary/cri/libadxe/adx_suht.c ADXPS2_SetupHostFs
void ADXPS2_SetupHostFs(ADXPS2_SPRM_HOST* sprmh) __asm__("ADXPS2_SetupHstFs");
void ADXPS2_SetupHostFs(ADXPS2_SPRM_HOST* sprmh) {
    cvFsEntryErrFunc(adxps2_err_host, 0);

    cvFsAddDev(D_0021CAC8 /* "HST" */, &htCiGetInterface, 0);
    cvFsSetDefDev(D_0021CAC8 /* "HST" */);

    if (sprmh != NULL) {
        htCiSetOpenMode(sprmh->rdmode);
        htCiSetRootDir(sprmh->rtdir);

        if (*(int*)&sprmh->pad[0] == 0) {
            htCiSetFileSystem64(0);
        } else {
            htCiSetFileSystem64(1);
        }

        if (*(int*)&sprmh->pad[4] == 0) {
            htCiSetLockHost(0);
        } else {
            htCiSetLockHost(1);
        }
    } else {
        htCiSetOpenMode(0);
        htCiSetRootDir(NULL);
        htCiSetFileSystem64(0);
        htCiSetLockHost(0);
    }
}

int ADXPS2_LoadFcacheHost(ADXPS2_FCPRM* prm);


