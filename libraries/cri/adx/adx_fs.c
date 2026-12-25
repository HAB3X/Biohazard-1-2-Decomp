// cc: ee-gcc2.96 -O2 -G0 -g2 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_fs.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_fs.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   Words used here: the error numbers and texts are CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/structs_2.h"
#include "cri/adx_crs.h"
#include "cri/adx_errs.h"
#include "cri/adx_fcch.h"
#include "cri/adx_fini.h"
#include "cri/adx_fs.h"
#include "cri/adx_stmc.h"
#include "cri/cri_adxf_2.h"
#include "cri/sj_3.h"
#include "capcom/memory.h"
#if defined(_WIN32)
#include "cri/string_5.h"
#endif

typedef struct {
    /* 0x000 */ struct _adxf_ptinfo* next;
    /* 0x004 */ Sint32 size;
    /* 0x008 */ Sint32 nfile;
    /* 0x00C */ Uint16 nentry;
    /* 0x00E */ Sint8 type;
    /* 0x00F */ Sint8 rev;
    /* 0x010 */ Sint8 fname[ADXF_FNAME_MAX];
    /* 0x110 */ void* curdir;
    /* 0x114 */ Sint32 ofst;
    /* 0x118 */ Uint16 top;
    Uint16 file_sizes[0];
} ADXF_PTINFO_SMALL;

extern void* adxf_ldpt_buf;

extern Sint32 adxf_ldpt_rdsct;

Sint32 ADXF_CALC_BYTE2SCT(Sint32 bytes);

void adxf_SetCmdHstry(Sint32 cmdid, Sint32 fg, intptr_t prm_0, intptr_t prm_1, intptr_t prm_2);

#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif

/* Closes the file being used to load an archive's table of contents, and forgets the loading in progress.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_fs.c adxf_CloseLdptnwHn
void adxf_CloseLdptnwHn()  {
    ADXF_Close(adxf_ldptnw_hn);
    adxf_ldptnw_hn = NULL;
    adxf_ldptnw_ptid = -1;
    adxf_flno = 0;
    adxf_ldpt_rdsct = 0;
}

const char D_0021BA08[] = "E0041303:illigal parameter 'ptid'.(ADXF_GetPtStat)";
const char D_0021BA40[] = "AFS";
const char D_0021BA48[] = "E0040701:Illigal format(not AFS).(ADXF_GetPtStat)";
const char D_0021BA80[] = "E0040702:Illigal number of file.(ADXF_GetPtStat)";
const char D_0021BAB8[] = "E2122501:AFS file has 128MB or more of inside file.(ADXF_GetPtStat)";

#define READ_BUF_INT32(i)                                                                                              \
    ((((Uint8 *)adxf_ldpt_buf)[((i) * 4) + 0] << 0) | (((Uint8 *)adxf_ldpt_buf)[((i) * 4) + 1] << 8) |                 \
     (((Uint8 *)adxf_ldpt_buf)[((i) * 4) + 2] << 16) | (((Uint8 *)adxf_ldpt_buf)[((i) * 4) + 3] << 24))

/* Carries on loading an AFS archive's table of contents, a piece at a time, without making the game wait. The game
   calls it every frame until it answers "finished". The table says how many files the archive holds and how big each
   is.
   In: `ptid`, the archive's number. Out: the loading's state: reading, finished or failed; an error for a number that
   is not the archive being loaded.
   Code note: it rebuilds the game's exact bytes only in a file that has adxf_CloseLdptnwHn above it, as here, and
   with the build setting on this file's first line; the game works the same either way.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DECOMPME 6aCmv.c ADXF_GetPtStatEx (decomp.me/scratch/6aCmv)
Sint32 ADXF_GetPtStatEx(Sint32 ptid)  {
    ADXF_PTINFO *ptinfo;
    Sint32 end;
    Sint32 nsct;
    Sint32 i;
    Uint32 nfile;
    Sint32 *top_rev1;
    Uint16 *top_rev0;
    Sint32 *fsizes_rev1;
    Uint16 *fsizes_rev0;
    Sint32 stat;

    top_rev0 = NULL;
    top_rev1 = NULL;
    fsizes_rev0 = NULL;
    fsizes_rev1 = NULL;
    /* Step 1. It must be the archive now loading, and the last read must have finished. */
    if (ptid != adxf_ldptnw_ptid) {
        ADXERR_CallErrFunc1(D_0021BA08 /* "E0041303:illigal parameter 'ptid'.(ADXF_GetPtStat)" */);
        return ADXF_ERR_PRM;
    }
    stat = ADXF_GetStat(adxf_ldptnw_hn);
    if (stat != ADXF_STAT_READEND) {
        return stat;
    }
    /* Step 2. The archive's record comes in two layouts; point at the right fields. */
    ptinfo = adxf_ptinfo[ptid];
    if (ptinfo->rev == 1) {
        top_rev1 = &ptinfo->top;
        fsizes_rev1 = ptinfo->file_sizes;
    } else {
        fsizes_rev0 = ((ADXF_PTINFO_SMALL *)ptinfo)->file_sizes;
        top_rev0 = &((ADXF_PTINFO_SMALL *)ptinfo)->top;
    }

    i = 0;
    /* Step 3. On the first piece, check the file starts with "AFS", read how many files there are (at most 65,536) and
       where the first one starts. */
    if (ptinfo->nfile == 0) {
        if (memcmp(&adxf_ldpt_buf[i], D_0021BA40 /* "AFS" */, 3) != 0) {
            ADXERR_CallErrFunc1(D_0021BA48 /* "E0040701:Illigal format(not AFS).(ADXF_GetPtStat)" */);
            adxf_CloseLdptnwHn();
            return ADXF_STAT_ERROR;
        }

        i++;
        if (READ_BUF_INT32(i) > 65536) {
            ADXERR_CallErrFunc1(D_0021BA80 /* "E0040702:Illigal number of file.(ADXF_GetPtStat)" */);
            adxf_CloseLdptnwHn();
            return ADXF_STAT_ERROR;
        }
        nfile = ptinfo->nfile = ptinfo->nentry = READ_BUF_INT32(i);
        if (ptinfo->rev == 1) {
            ptinfo->size = nfile * 4 + 0x120;
        } else {
            ptinfo->size = ((nfile * 2 + 0x11C) / 4) * 4;
        }

        i++;
        if (ptinfo->rev == 1) {
            *top_rev1 = READ_BUF_INT32(i) / 2048;
        } else {
            *top_rev0 = READ_BUF_INT32(i) / 2048;
        }

        i++;
    } else {
        i++;
    }

    end = adxf_ldpt_rdsct * 512;

    /* Step 4. Go through the piece's entries, storing each file's size in 2,048-byte blocks. The small layout cannot
       hold a file of 128 megabytes or more. */
    for (; i < end; i += 2) {
        if (ptinfo->rev == 1) {
            fsizes_rev1[adxf_flno++] = ADXF_CALC_BYTE2SCT(READ_BUF_INT32(i));
        } else {
            nsct = ADXF_CALC_BYTE2SCT(READ_BUF_INT32(i));
            if (nsct & 0xFFFF0000) {
                /* "E2122501:AFS file has 128MB or more of inside file.(ADXF_GetPtStat)" */
                ADXERR_CallErrFunc1(D_0021BAB8);
                adxf_CloseLdptnwHn();
                return ADXF_STAT_ERROR;
            }
            fsizes_rev0[adxf_flno++] = nsct;
        }
        /* All files seen: finished. */
        if (adxf_flno >= ptinfo->nfile) {
            stat = ADXF_STAT_READEND;
            adxf_CloseLdptnwHn();
            break;
        }
    }
    /* Step 5. Piece used up: ask for the next one. */
    if (i >= end) {
        if (ADXF_ReadNw(adxf_ldptnw_hn, adxf_ldpt_rdsct, adxf_ldpt_buf) < 0) {
            stat = ADXF_STAT_ERROR;
            adxf_CloseLdptnwHn();
        } else {
            stat = adxf_ldptnw_hn->stat;
        }
    }

    return stat;
}

/* Carries on loading an AFS archive's table of contents and gives its state; see ADXF_GetPtStatEx.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_fs.c ADXF_GetPtStat
Sint32 ADXF_GetPtStat(Sint32 ptid)  {
    return ADXF_GetPtStatEx(ptid);
}

#if defined(TARGET_PS2)
#else

Sint32 ADXF_GetPtStatEx(Sint32 ptid);

#endif
#if defined(TARGET_PS2)
#else
#endif

ADXF adxf_AllocAdxFs();

const char D_0021BB00[] = "E02111001:can't create stm handle (adxf_CreateAdxFs)";

/* Makes an open-file record for the sound library with a disc reader of its own. Out: the record, stopped and empty,
   or 0 when none is free or the reader could not be made (reported).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_fs.c adxf_CreateAdxFs
ADXF adxf_CreateAdxFs()  {
    ADXF adxf;
    ADXSTM stm;

    adxf = adxf_AllocAdxFs();

    if (adxf == NULL) {
        return NULL;
    }

    stm = ADXSTM_Create(NULL, 0x100);
    adxf->stm = stm;

    if (stm == NULL) {
        ADXERR_CallErrFunc1(D_0021BB00 /* "E02111001:can't create stm handle (adxf_CreateAdxFs)" */);
        return NULL;
    }

    adxf->stat = ADXF_STAT_STOP;
    adxf->rqrdsct = 0x200; /* read 0x200 (512) disc blocks at a time, at 2,048 bytes each */
    adxf->used = 1;
    adxf->rdstpos = 0;
    adxf->rqsct = 0;
    adxf->rdsct = 0;
    adxf->sjflag = 0;
    adxf->sj = NULL;
    adxf->stopnw_flg = 0;

    return adxf;
}

/* Points an open-file record at one file inside an AFS archive: works out where in the archive the file sits and ties
   the record's reader to that stretch. In: `adxf`, the record; `ptid`, the archive; `flid`, the file's number in it.
   Out: 0; a negative error for a bad number or when the archive cannot be opened.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_fs.c adxf_SetAfsFileInfo
Sint32 adxf_SetAfsFileInfo(ADX_FS* adxf, Sint32 ptid, Sint32 flid)  {
    Char8 fname[256];
    void* dir;
    Sint32 ofst;
    Sint32 fnsct;

    if (ADXF_GetFnameRangeEx(ptid, flid, fname, &dir, &ofst, &fnsct) < 0) {
        return ADXF_ERR_PRM;
    }

    adxf->ofst = ofst;
    adxf->dir = dir;
    /* Note the archive's file name (unk38), where the file starts in it (unk3C) and its size in disc blocks (unk40),
       and hand all three to the reader. */
    adxf->unk38 = ADXF_GetFnameFromPt(ptid);
    adxf->skpos = 0;
    adxf->unk40 = fnsct;
    adxf->unk3C = ofst;

    ADXSTM_BindFile(adxf->stm, adxf->unk38, adxf->dir, adxf->unk3C, adxf->unk40);

    if (ADXSTM_GetStat(adxf->stm) == 4) {
        ADXSTM_ReleaseFile(adxf->stm);
        return ADXF_ERR_FATAL;
    }

    adxf->fnsct = fnsct;
    adxf->fsize = fnsct << 11; /* blocks to bytes: times 2,048 */
    return ADXF_ERR_OK;
}

/* Opens one file inside an AFS archive. The game calls it to get at one sound by its number. In: `ptid`, the archive;
   `flid`, the file's number. Out: the open-file record, or 0 on failure. The call is noted before and after in the
   library's history for developers.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_fs.c ADXF_OpenAfs
ADXF ADXF_OpenAfs(Sint32 ptid, Sint32 flid)  {
    ADXF adxf;

    adxf_SetCmdHstry(ADXF_CMD_OPEN_AFS, 0, (intptr_t)ptid, (intptr_t)flid, -1);
    adxf = adxf_CreateAdxFs();

    if ((adxf != NULL) && (adxf_SetAfsFileInfo(adxf, ptid, flid) < 0)) {
        ADXF_Close(adxf);
        adxf = NULL;
    }

    adxf_SetCmdHstry(ADXF_CMD_OPEN_AFS, 1, (intptr_t)ptid, (intptr_t)flid, -1);
    return adxf;
}

void ADXF_Close(ADXF adxf);

#if defined(TARGET_PS2)
#else
#endif

Sint32 ADXF_ReadNw(ADXF adxf, Sint32 nsct, void* buf);

#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif

Sint32 ADXF_GetStat(ADXF adxf);

Sint32 ADXF_GetFnameRangeEx(Sint32 ptid, Sint32 flid, Char8* fname, void** dir, Sint32* ofst, Sint32* fnsct);

Char8* ADXF_GetFnameFromPt(Sint32 ptid);

#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif
