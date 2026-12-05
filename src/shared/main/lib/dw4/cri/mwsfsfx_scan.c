// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/mwply.h"
#include "dw4/cri/sfx.h"
#include "dw4/string.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sj.h"

void mwsfd_GetCriTags(MwsfdPly *ply) __asm__("mwsftag_GetAinfFromSj");

void mwsfd_GetCriTags(MwsfdPly *ply);

void mwsftag_GetSFXinfFromAinf(MwsfdPly *ply);

int MWSFTAG_ClearUsrSj(MwsfdPly *ply);

int mwsftag_IsPlayM1V(MwsfdPly *ply);

int MWSFTAG_IsUseAinfSj(MwsfdCreInf *cre);

extern char D_00221B00[];

// src: DW4 src/cri/mwsfsfx.c MWSFTAG_CreateAinfSj
SfdSj *MWSFTAG_CreateAinfSj(MwsfdPly *ply)  {
    SfdSj *sj;

    if (MWSFTAG_IsUseAinfSj(&ply->cre) == 0) {
        return 0;
    }
    sj = SJRBF_Create(ply->addInfBase, ply->addInfSize, 0);
    if (sj == 0) {
        MWSFSVM_Error(D_00221B00 /* "E201211 mwPlyCreate: can't create AddInfSJ" */);
        mwSfdDestroy(ply);
        return 0;
    }
    return sj;
}

// src: DW4 src/cri/mwsfsfx.c MWSFTAG_DestroyAinfSj
void MWSFTAG_DestroyAinfSj(MwsfdPly *ply)  {
    SfdSj *sj = ply->addInfSj;

    if (sj != 0) {
        sj->vtbl->destroy(sj);
    }
}

// src: DW4 src/cri/mwsfsfx.c MWSFTAG_SetAinfSj
int MWSFTAG_SetAinfSj(MwsfdPly *ply)  {
    SfdSj *sj;

    if (mwsftag_IsPlayM1V(ply) == 1) {
        return 0;
    }
    sj = ply->addInfSj;
    if (sj == 0) {
        return 0;
    }
    if (SFD_SetUsrSj(ply->sfd, 2, sj, 0) != 0) {
        return -1;
    }
    return 0;
}

// src: DW4 src/cri/mwsfsfx.c MWSFTAG_ResetAinfSj
void MWSFTAG_ResetAinfSj(MwsfdPly *ply)  {
    SfdSj *sj = ply->addInfSj;

    if (sj != 0) {
        sj->vtbl->reset(sj);
    }
}

// src: DW4 src/cri/mwsfsfx.c MWSFTAG_SetTagInf
void MWSFTAG_SetTagInf(MwsfdPly *ply)  {
    MwsfdAddInf *inf = &ply->addInf;

    if (ply->addInfSj != 0 && inf->valid != 1) {
        mwsfd_GetCriTags(ply);
        mwsftag_GetSFXinfFromAinf(ply);
    }
}

// src: DW4 src/cri/mwsfsfx.c mwsfsfx_UpdateAddInf
void mwsfsfx_UpdateAddInf(MwsfdPly *ply) __asm__("MWSFTAG_UpdateTagInf");

void mwsfsfx_UpdateAddInf(MwsfdPly *ply)  {
    if (ply->addInfSj == 0) {
        return;
    }
    mwsfd_GetCriTags(ply);
    mwsftag_GetSFXinfFromAinf(ply);
}

extern char D_00221B30[];

extern char D_00221B38[];

// src: DW4 src/cri/mwsfsfx.c mwsfd_GetCriTags
void mwsfd_GetCriTags(MwsfdPly *ply)  {
    SfdSjChunk in;
    SfdSjChunk out;
    SfdSjChunk chunk;
    MwsfdAddInf *inf = &ply->addInf;
    SfdSj *sj = ply->addInfSj;
    MwsfdUsrBuf *ub;
    int size;

    size = sj->vtbl->getNumData(sj, 1);
    if (size == 0) {
        inf->addr = 0;
        inf->size = 0;
        inf->valid = 1;
        return;
    }
    in.data = ply->addInfBase;
    in.len = size;
    if (SJ_SearchTag(&in, D_00221B30 /* "CRITAGS" */, D_00221B38 /* "CRITAGE" */, &out) == 0) {
        inf->addr = 0;
        inf->size = 0;
        inf->valid = 1;
        return;
    }
    ub = &ply->usrBuf;
    if (ub->buf != 0) {
        memcpy(ub->buf, out.data, out.len);
        inf->addr = ub->buf;
        inf->size = out.len;
        inf->valid = 1;
        sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, &chunk);
        sj->vtbl->putChunk(sj, 0, &chunk);
        sj->vtbl->reset(sj);
        return;
    }
    inf->addr = out.data;
    inf->size = out.len;
    inf->valid = 1;
    MWSFTAG_ClearUsrSj(ply);
}

extern char D_00221B40[];

// src: DW4 src/cri/mwsfsfx.c mwPlyAttachAddInfBuf
void mwPlyAttachAddInfBuf(MwsfdPly *ply, char *buf, int size)  {
    MwsfdUsrBuf *ub = &ply->usrBuf;

    if (size < 0x20000) {
        MWSFSVM_Error(D_00221B40 /* "W2121001 : mwPlyAttachAddInfBuf(): bufsize is short." */);
    }
    ub->buf = buf;
    ub->size = size;
}

extern char D_00221B78[];

extern char D_00221B80[];

// src: DW4 src/cri/mwsfsfx.c mwsftag_GetSFXinfFromAinf
void mwsftag_GetSFXinfFromAinf(MwsfdPly *ply)  {
    SfdSjChunk in;
    SfdSjChunk out;
    MwsfdAddInf *inf = &ply->addInf;
    void *sfx = ply->sfx;

    if (inf->addr == 0) {
        SFX_SetTagInf(sfx, 0, 0);
        return;
    }
    in.data = inf->addr;
    in.len = inf->size;
    if (SJ_SearchTag(&in, D_00221B78 /* "SFXINFS" */, D_00221B80 /* "SFXINFE" */, &out) == 0) {
        SFX_SetTagInf(sfx, 0, 0);
        return;
    }
    SFX_SetTagInf(sfx, out.data, out.len);
}

// src: DW4 src/cri/mwsfsfx.c MWSFTAG_ClearUsrSj
int MWSFTAG_ClearUsrSj(MwsfdPly *ply)  {
    if (mwsftag_IsPlayM1V(ply) == 1) {
        return 0;
    }
    if (ply->addInfSj == 0) {
        return 0;
    }
    if (SFD_SetUsrSj(ply->sfd, 2, 0, 0) != 0) {
        return -1;
    }
    return 0;
}

// src: DW4 src/cri/mwsfsfx.c MWSFD_GetAinfFx
void MWSFD_GetAinfFx(MwsfdPly *ply, char **data, int *size)  {
    SfdSjChunk zinf;

    SFX_GetTagInf(ply->sfx, &zinf.data, &zinf.len);
    *data = zinf.data;
    *size = zinf.len;
}

void MWSFTAG_InitTagInf(void *hn) {
    int *inf = (int *)((char *)hn + 0x100);

    inf[0] = 0;
    inf[1] = 0;
    inf[2] = 0;
    *(int *)((char *)hn + 0xFC) = -1;
}
