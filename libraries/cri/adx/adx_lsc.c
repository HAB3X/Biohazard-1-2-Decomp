// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_lsc.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_lsc.c. The functions below compile to the same bytes as Outbreak's. They keep the
   donor's names, which are also Outbreak's names in the game's symbol lists. The donor file's other parts are only
   declared here (named, without their code). Words used here: a loop is a stretch of a sound that plays again and
   again, as music does; the sound player (ADXT) plays one sound from its start to its end; the error numbers and texts
   are CRI's (listed in libraries/README.md). The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/structs_2.h"
#include "cri/adx_crs.h"
#include "cri/adx_errs.h"
#include "cri/adx_fs.h"
#include "cri/lsc_2.h"
#include "cri/cri_adxt_2.h"

Sint32 LSC_GetNumStm(void*);

void LSC_SetLpFlg(void*, Sint32);

void LSC_ResetEntry(void*);

extern char D_0021BF70[];

extern char D_0021BFA0[];

/* Adds a sound file by name to a sound player's queue of files to play one after another without a gap. In: `adxt`, the
   player; `fname`. A missing player, or a full queue, is reported as an error. ADXT_StartFnameLp runs it when a
   sound starts looping over named files.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_lsc.c ADXT_EntryFname
void ADXT_EntryFname(ADXT adxt, Char8* fname)  {
    void* lsc = adxt->lsc;

    if (adxt == NULL) {
        ADXERR_CallErrFunc1(D_0021BF70 /* "E02080848 ADXT_EntryFname: parameter error" */);
        return;
    }

    /* Queue the file. A negative answer is a full queue. */
    if (LSC_EntryFname(lsc, fname) < 0) {
        ADXERR_CallErrFunc2(D_0021BFA0 /* "E0010601:Can't entry file " */, fname);
    }
}

extern char D_0021BFC0[];

extern char D_0021BFF0[];

/* Adds a sound from an AFS archive to a sound player's queue of files to play one after another without a gap. In:
   `adxt`, the sound player; `patid`, the archive; `fid`, the sound's number in it. A missing player, or a number
   that cannot be found, is reported as an error. The game runs it when it starts a scene's music, a recorded scene or
   the title's demo cuts, and when a sound is picked by name in the options.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_lsc.c ADXT_EntryAfs
void ADXT_EntryAfs(ADXT adxt, Sint32 patid, Sint32 fid)  {
    Char8 error[16];
    void* dir;
    Sint32 ofst;
    Sint32 fnsct;

    void* lsc = adxt->lsc;

    if (adxt == NULL) {
        ADXERR_CallErrFunc1(D_0021BFC0 /* "E02080855 ADXT_EntryAfs: parameter error" */);
        return;
    }

    /* unkB0: a place in the sound player that receives the file's name (its use is shown only here). */
    if (ADXF_GetFnameRangeEx(patid, fid, adxt->unkB0, &dir, &ofst, &fnsct) == 0) {
        LSC_EntryFileRange(lsc, ADXF_GetFnameFromPt(patid), dir, ofst, fnsct);
        return;
    }

    ADXERR_ItoA2(patid, fid, error, 16);
    ADXERR_CallErrFunc2(D_0021BFF0 /* "E0071301 ADXT_EntryAfs: can't entry " */, error);
}

void ADXT_StartSeamless(ADXT adxt);

extern char D_0021C048[];

/* Sets whether a sound player's queue of files starts again from the first when it reaches the end. In: `adxt`;
   `flg`, 1 to loop.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_lsc.c ADXT_SetSeamlessLp
void ADXT_SetSeamlessLp(ADXT adxt, Sint32 flg)  {
    if (adxt == NULL) {
        ADXERR_CallErrFunc1(D_0021C048 /* "E02080851 ADXT_SetSeamlessLp: parameter error" */);
        return;
    }

    LSC_SetLpFlg(adxt->lsc, flg);
}

extern char D_0021C078[];

/* Plays one sound file in an endless, gapless loop: the usual way background music is played. In: `adxt`, the sound
   player; `fname`, the file. A missing player or name is reported as an error.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_lsc.c ADXT_StartFnameLp
void ADXT_StartFnameLp(ADX_TALK* adxt, Char8* fname)  {
    void* lsc;

    if (adxt == NULL || fname == NULL) {
        ADXERR_CallErrFunc1(D_0021C078 /* "E02080852 ADXT_StartFnameLp: parameter error" */);
        return;
    }

    /* Empty the queue, add the file, switch looping on, and start gapless play. */
    lsc = adxt->lsc;
    LSC_Stop(lsc);
    ADXT_EntryFname(adxt, fname);
    LSC_SetLpFlg(lsc, 1);
    ADXT_StartSeamless(adxt);
}

/* Does nothing in this version.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_lsc.c ADXT_ReleaseSeamless
void ADXT_ReleaseSeamless(ADXT adxt)  {
    // Do nothing
}

extern char D_0021C0A8[];

/* Gives how many files are waiting in a sound player's gapless queue; -1 with an error report when no player is given.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_lsc.c ADXT_GetNumFiles
Sint32 ADXT_GetNumFiles(ADXT adxt)  {
    if (adxt == NULL) {
        ADXERR_CallErrFunc1(D_0021C0A8 /* "E02080854 ADXT_GetNumFiles: parameter error" */);
        return -1;
    }

    return LSC_GetNumStm(adxt->lsc);
}

extern char D_0021C0D8[];

/* Empties a sound player's gapless queue. Only done while the sound player is stopped.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_lsc.c ADXT_ResetEntry
void ADXT_ResetEntry(ADXT adxt)  {
    if (adxt == NULL) {
        ADXERR_CallErrFunc1(D_0021C0D8 /* "E02080849 ADXT_ResetEntry: parameter error" */);
        return;
    }

    if (adxt->stat != ADXT_STAT_STOP) {
        return;
    }

    LSC_ResetEntry(adxt->lsc);
}
