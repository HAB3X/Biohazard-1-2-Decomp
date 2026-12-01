// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfply.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sj.h"
#include "dw4/stdio.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/lsc.h"

typedef struct MwsfdNameObj MwsfdNameObj;
typedef struct MwsfdNameObjVtbl {
    char pad0[24];
    void (*open)(MwsfdNameObj *obj, char *name); /* 24 */
} MwsfdNameObjVtbl;
extern struct MwsfdNameObj {
    MwsfdNameObjVtbl *vtbl;
};

void *memset(void *dst, int c, unsigned int n);
int strlen(const char *s);
char *strcpy(char *dst, const char *src);
char *strncpy(char *dst, const char *src, int n);

void mw_sfd_start_ex(MwsfdPly *ply);
void mwsfd_InitForStart(MwsfdPly *ply);
int mwPlySfdStandby(MwsfdPly *ply);
void mwSfdStartFnameSub(MwsfdPly *ply, char *fname, int ofst, int nsct);
void mwply_SetFnameAll(MwsfdPly *ply, char *fname);
void mwply_SetFnameRange(MwsfdPly *ply, char *fname, int ofst, int nsct);
void mwply_SetAfsRange(MwsfdPly *ply, int dir, int ofst);


extern char D_00220C70[];
// src: DW4 src/cri/mwsfply.c mwPlySfdStandby
int mwPlySfdStandby(MwsfdPly *ply) {
    int err = SFD_Standby(ply->sfd);

    if (err != 0) {
        MWSFLIB_SetErrCode(-311);
        MWSFSVM_Error(D_00220C70 /* "E20010703F mwPlySfdStandby: " */);
        err = -311;
    }
    return err;
}


extern char D_00220C90[];
// src: DW4 src/cri/mwsfply.c mwPlySfdStart
int mwPlySfdStart(MwsfdPly *ply) {
    int err = SFD_Start(ply->sfd);

    if (err != 0) {
        MWSFLIB_SetErrCode(-307);
        MWSFSVM_Error(D_00220C90 /* "E20010703G mwPlySfdStart: " */);
        err = -307;
    }
    return err;
}


/* the player's SFD input buffer: the first chunk's address and length and the tail's length */
// src: DW4 src/cri/mwsfply.c mwPlySfdGetWritePtr
void mwPlySfdGetWritePtr(MwsfdPly *ply, char **data, int *len, int *tailLen) {
    SfdBufStat stat;

    SFD_GetWritePtr(ply->sfd, &stat);
    *data = stat.ck0.data;
    *len = stat.ck0.len;
    *tailLen = stat.tailLen;
}


// src: DW4 src/cri/mwsfply.c mwPlySfdAddWritePtr
void mwPlySfdAddWritePtr(MwsfdPly *ply, int len1, int len2) {
    void *sfd = ply->sfd;

    if (len1 >= 0) {
        SFD_AddWritePtr(sfd, len1, len2);
    }
}


extern char D_00220CB0[];
// src: DW4 src/cri/mwsfply.c mwPlyIsPause
int mwPlyIsPause(MwsfdPly *ply) {
    int stat = SFD_GetPaStat(ply->sfd);
    int result;

    if (stat == 0) {
        result = 0;
    } else if (stat == 1) {
        result = 1;
    } else {
        MWSFSVM_Error(D_00220CB0 /* "E10821A : Invalid value of SFD_GetPaStat : %d" */, stat);
        result = 0;
    }
    return result;
}


// src: DW4 src/cri/mwsfply.c mwPlyTermSupply
void mwPlyTermSupply(MwsfdPly *ply) {
    SFD_TermSupply(ply->sfd);
}

void mw_sfd_start_ex(MwsfdPly *ply);

void mwsfd_InitForStart(MwsfdPly *ply);


extern char D_00220D40[];
extern char D_00220D70[];
// src: DW4 src/cri/mwsfply.c mwPlyStartFname
void mwPlyStartFname(MwsfdPly *ply, char *fname) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220D40 /* "E1122601: mwPlyStartFname: handle is invalid." */);
        return;
    }
    if (fname == 0) {
        MWSFSVM_Error(D_00220D70 /* "E10915C: mwPlyStartFname: fname is NULL." */);
        return;
    }
    mwSfdStartFnameSub(ply, fname, 0, -1);
}

void mwSfdStartFnameSub(MwsfdPly *ply, char *fname, int ofst, int nsct);

void mwSfdStartMem(MwsfdPly *ply, char *buf, int size);

void mwSfdStartSj(MwsfdPly *ply, SfdSj *sj);

void mwSfdStopDec(MwsfdPly *ply);

void mwSfdStop(MwsfdPly *ply);

void mwSfdPause(MwsfdPly *ply, int sw);

void mwPlyStartAfs(MwsfdPly *ply, int dir, int ofst);

void MWSFPLY_SetFlowLimit(MwsfdPly *ply);

void mwPlyChkSupply(MwsfdPly *ply);

void MWSFPLY_RecordFname(MwsfdPly *ply, const char *fname);

void mwply_SetFnameAll(MwsfdPly *ply, char *fname);

void mwply_SetFnameRange(MwsfdPly *ply, char *fname, int ofst, int nsct);

void mwply_SetAfsRange(MwsfdPly *ply, int dir, int ofst);

void mwply_OpenSctRange(MwsfdNameObj *obj, int first, unsigned int size);

void mwPlyStartFnameRange(MwsfdPly *ply, char *fname, int ofst, int nsct);
