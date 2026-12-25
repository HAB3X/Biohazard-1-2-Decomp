// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_suht.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_suht.c. The functions below compile to the same bytes as Outbreak's. They keep the
   donor's names, which are also Outbreak's names in the game's symbol lists. The donor file's other parts are only
   declared here (named, without their code). The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/structs_2.h"
#include "cri/adx_errs.h"
#include "cri/cri_cvfs_2.h"
#include "cri/htci_2.h"
#include "cri/htci_sub.h"
#include "cri/adx_ps2_2.h"
#include "cri/cri_xpt_2.h"

void adxps2_err_host(void* obj, int ecode);

extern char D_0021CAC8[];

// src: SF3 src/anniversary/cri/libadxe/adx_suht.c ADXPS2_SetupHostFs
void ADXPS2_SetupHostFs(ADXPS2_SPRM_HOST* sprmh) __asm__("ADXPS2_SetupHstFs");

/* Sets the sound library up to read files from the developer's computer: adds that device to the file layer, makes it
   the usual device, and applies the caller's settings (or the defaults). In: `sprmh`, the settings, or nothing. Two
   of them are on-off values kept in the record's spare bytes (sprmh->pad[0] and pad[4]): the developer computer's
   64-bit file mode (htCiSetFileSystem64) and its lock while reading (htCiSetLockHost). The game's file set-up runs
   it when it is given a developer's computer to read from (set_up_file_systems), and again when it switches between
   the disc and the hard disk (reset_host_file_system).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in adx_suht_f2.c.
   Versions: Japanese. */
void ADXPS2_SetupHostFs(ADXPS2_SPRM_HOST* sprmh)  {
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
