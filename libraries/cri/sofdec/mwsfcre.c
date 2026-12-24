// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfcre.c */
/* CRI Sofdec player, creation: how much work memory a player needs, checking its parameters, and the user's memory
   functions.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"
#include "cri/sfmpv.h"

int mwsfcre_CalcWorkCtrl(MwsfdCreInf *cprm, int *size_a, int *size_b);

#define MWSFD_ADDINF_BUF_SIZE 0x20000

extern char E206011_MwsfdCrePrm_illigal_buffmt[];
extern char E1122613_mwPlyCalcWorkCprmSfd_cprm_is_NULL[];
extern char E20010703E_MWSFCRE_DestroySfd[];
extern char E0203261_MWSFCRE_ResetSfdHn_SFD_Stop_failed[];
extern char E0203262_MWSFCRE_ResetSfdHn_SFD_SetErrFn_failed[];
extern char E3012100_M1V_Decode_is_not_support_yet[];
extern char E3012101_Buffer_format_is_invalid[];

/* Works out how much memory a new movie player needs for its input area, its sound area and the picture decoder's
   three work areas, from the movie's highest data rate and the number of pictures to hold. Sound-only and
   picture-less kinds of player need fewer of them.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_CalcWorkStmBuf
void mwsfcre_CalcWorkStmBuf(MwsfdCreInf *cprm, int *inBuf, int *f1, int *xBuf, int *mpv0, int *mpv1,
                              int *mpv2) {
    int nfrm = cprm->nfrm;
    int maxBps;

    if (nfrm <= 0) {
        nfrm = 1;
    }
    maxBps = cprm->maxBps;
    if (cprm->type == 2) {
        *inBuf = maxBps / 16384 * nfrm * 2048;
        *f1 = 0;
        *xBuf = 0;
        *mpv0 = 0;
        *mpv1 = 0;
        *mpv2 = 0;
    } else if (cprm->type == 3) {
        *inBuf = maxBps / 16384 * nfrm * 2048;
        *f1 = 0;
        *xBuf = maxBps / 16384 * 1024 + 2048;
        *mpv0 = 0;
        *mpv1 = 0;
        *mpv2 = 0;
    } else {
        *inBuf = maxBps / 16384 * nfrm * 2048;
        *f1 = 0;
        *xBuf = maxBps / 16384 * 1024 + 2048;
        *mpv0 = 24012;
        *mpv1 = 24332;
        *mpv2 = 33216;
    }
}

/* Works out the picture size a new movie player must allow for, and the size of the colour part of each picture:
   half the width, rounded up to a multiple of 32, and half the height.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_CalcFrmRes
void mwsfcre_CalcFrmRes(MwsfdCreInf *cprm, int *width, int *height, int *halfWidth, int *halfHeight) {
    int w = cprm->maxWidth;
    int h = cprm->maxHeight;

    *halfWidth = (w / 2 + 31) / 32 * 32;
    *halfHeight = h / 2;
    *width = w;
    *height = h;
}

void mwsfcre_CalcWorkFrmBuf(MwsfdCreInf *cprm, int *frmSize, int *picBufSize);

/* Turns the player's number for a picture memory layout into the decoder's. An unknown number is reported as an
   error and treated as layout 3.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_ConvBufFmtFromMwsfd
int mwsfcre_ConvBufFmtFromMwsfd(int format) {
    int result;

    if (format == 1) {
        result = 1;
    } else if (format == 0) {
        result = 2;
    } else if (format == 2) {
        result = 2;
    } else if (format == 3) {
        result = 3;
    } else {
        MWSFSVM_Error(E206011_MwsfdCrePrm_illigal_buffmt);
        result = 3;
    }
    return result;
}

/* Gives the 256 spare bytes added to a movie player's memory needs, to allow for areas having to start on round
   addresses.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_GetAlignMargin
int mwsfcre_GetAlignMargin(void) {
    return 256;
}

/* Works out how much work memory a movie player's main parts need: the input area, the sound area, the picture
   decoder's work areas and the picture memories, plus fixed amounts and a margin. In: `cprm`, the settings the
   player will be made with.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwPlyCalcWorkSfd
int mwPlyCalcWorkSfd(MwsfdCreInf *cprm) {
    int inBuf, f1, xBuf, mpv0, mpv1, mpv2;
    int frmSize, picBufSize;
    int fixedA, fixedB;
    int fixed, margin;
    int input, frames, size;

    mwsfcre_CalcWorkStmBuf(cprm, &inBuf, &f1, &xBuf, &mpv0, &mpv1, &mpv2);
    mwsfcre_CalcWorkFrmBuf(cprm, &frmSize, &picBufSize);
    fixed = mwsfcre_CalcWorkCtrl(cprm, &fixedA, &fixedB);
    margin = mwsfcre_GetAlignMargin();
    /* match: the input and frame sums come first; as one sum the additions are in another order. */
    input = inBuf + mpv1;
    frames = frmSize + 0x40;
    frames += picBufSize + mpv2;
    size = f1 + xBuf + mpv0;
    size += 0x40;
    size += fixed;
    size += input;
    size += frames;
    size += margin;
    return size + 0x800;
}

/* Works out how much work memory a movie player's picture converter needs, plus an area for extra tagged information
   when that is in use.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwPlyCalcWorkCompo
int mwPlyCalcWorkCompo(MwsfdCreInf *cprm) {
    int size = MWSFSFX_CalcHnWorkSiz(cprm->maxWidth, cprm->maxHeight);

    if (MWSFTAG_IsUseAinfSj(cprm) == 1) {
        size += MWSFD_ADDINF_BUF_SIZE;
    }
    return size;
}

/* Works out all the work memory a movie player with the given settings needs. The game calls it to know how much to
   set aside before making a player. Out: the bytes; 0 with an error report when no settings are given.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwPlyCalcWorkCprmSfd
int mwPlyCalcWorkCprmSfd(MwsfdCreInf *cprm) {
    int size;

    if (cprm == 0) {
        MWSFSVM_Error(E1122613_mwPlyCalcWorkCprmSfd_cprm_is_NULL);
        return 0;
    }
    size = mwPlyCalcWorkSfd(cprm);
    return size + mwPlyCalcWorkCompo(cprm);
}

void mwsfcre_AttachPicUsrBuf(MwsfdPly *ply);

/* Frees a movie decoder record; a failure is reported as an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c MWSFCRE_DestroySfd
void MWSFCRE_DestroySfd(void *sfd) {
    if (SFD_Destroy(sfd) != 0) {
        MWSFLIB_SetErrCode(-0x132);
        MWSFSVM_Error(E20010703E_MWSFCRE_DestroySfd);
    }
}

/* Puts a player's movie decoder back to its starting state for the next movie: stops it, registers the player's
   error function with it again, and hands it the extra-data area again. Out: 0, or -1 after an error report.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c MWSFCRE_ResetSfdHn
int MWSFCRE_ResetSfdHn(MwsfdPly *ply) {
    void *sfd = ply->sfd;

    if (SFD_Stop(sfd) != 0) {
        MWSFSVM_Error(E0203261_MWSFCRE_ResetSfdHn_SFD_Stop_failed);
        return -1;
    }
    if (SFD_SetErrFn(sfd, MWSFLIB_SfdErrFunc, ply) != 0) {
        MWSFLIB_SetErrCode(-303);
        MWSFSVM_Error(E0203262_MWSFCRE_ResetSfdHn_SFD_SetErrFn_failed);
        return -1;
    }
    mwsfcre_AttachPicUsrBuf(ply);
    return 0;
}

/* Checks that a new player has somewhere to get memory: either the settings supply a work area, or the game has
   registered both a "give memory" and a "take memory back" function. Out: 0 when it has; -1 when not.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_IsOkUsrMalloc
int mwsfcre_IsOkUsrMalloc(MwsfdCreInf *cprm) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();
    int result = 0;

    if (cprm->work == 0) {
        result = (work->mallocFn != 0) ? 0 : -1;
        if (work->freeFn == 0) {
            result = -1;
        }
    }
    return result;
}

/* Checks a new player's settings. Two things are refused, each with an error report: a bare picture-only stream (not
   supported) and an unknown picture memory layout. Out: 1 when the settings are fine, 0 when not.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_IsOkCprm
int mwsfcre_IsOkCprm(MwsfdCreInf *cprm) {
    int ok = 1;

    if (cprm->type == 2) {
        MWSFSVM_Error(E3012100_M1V_Decode_is_not_support_yet);
        ok = 0;
    }
    if ((unsigned int)cprm->bufFmt >= 3U) {
        MWSFSVM_Error(E3012101_Buffer_format_is_invalid);
        ok = 0;
    }
    return ok;
}

/* Says what kind of movie file a header describes: 1 for a full movie with sound, 3 for one without sound, 2 for a
   bare picture stream, 0 for anything else.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_DecideFtypeByHdrInf
int mwsfcre_DecideFtypeByHdrInf(SfdAnaInf *inf) {
    int kind = 0;

    if (inf->system == 0) {
        if (inf->video != 0) {
            if (inf->audio == 0) {
                kind = 2;
            }
        }
    } else {
        kind = (inf->audio == 0) ? 3 : 1;
    }
    return kind;
}

/* Registers the game's own "give memory" and "take memory back" functions for movie players made without a work
   area, with a value handed to both.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwPlySetMallocFn
void mwPlySetMallocFn(void *(*mallocFn)(void *obj, int size), void (*freeFn)(void *obj, void *ptr),
                         void *obj) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    work->mallocFn = mallocFn;
    work->freeFn = freeFn;
    work->mallocObj = obj;
}

/* Takes memory through the game's registered function.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_UsrMalloc
void *mwsfcre_UsrMalloc(int size) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    return work->mallocFn(work->mallocObj, size);
}

/* Would give a block back to a player's own work area; nothing to do, since that area is handed back whole.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_OrgFree
void mwsfcre_OrgFree(MwsfdPly *ply, void *ptr) {
}

/* Gives memory back through the game's registered function.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_UsrFree
void mwsfcre_UsrFree(void *ptr) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    work->freeFn(work->mallocObj, ptr);
}
