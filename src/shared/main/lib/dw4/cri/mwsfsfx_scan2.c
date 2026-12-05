// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#ifdef VERSION_F2   /* File 2's names for these */
#define SFX_GetTypeInterlace func_0017D388
#endif
#include "dw4/cri/sfx_ob.h" /* Outbreak's layout */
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

// src: DW4 src/cri/mwsfsfx.c MWSFSFX_GetSfxHn
void *MWSFSFX_GetSfxHn(MwsfdPly *ply)  {
    return ply->sfx;
}

// src: DW4 src/cri/mwsfsfx.c MWSFSFX_SetSfxHn
void MWSFSFX_SetSfxHn(MwsfdPly *ply, void *sfx)  {
    ply->sfx = sfx;
}

// src: DW4 src/cri/mwsfsfx.c MWSFD_SetSfxCnvTbl
void MWSFD_SetSfxCnvTbl(MwsfdPly *ply, int index, int value)  {
    SFX_SetCnvTable(ply->sfx, index, value);
}

// src: DW4 src/cri/mwsfsfx.c MWSFD_GetSfxCnvTbl
int MWSFD_GetSfxCnvTbl(MwsfdPly *ply, int index)  {
    return SFX_GetCnvTable(ply->sfx, index);
}

extern char E2011911_mwPlyFxCnvFrmZ16_inv_hn[];
extern char E2011912_mwPlyFxCnvFrmZ16_no_frm[];

// src: DW4 src/cri/mwsfsfx.c mwPlyFxCnvFrmZ16
void mwPlyFxCnvFrmZ16(MwsfdPly *ply, MwsfdFrm *frm, int arg)
{
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E2011911_mwPlyFxCnvFrmZ16_inv_hn);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(E2011912_mwPlyFxCnvFrmZ16_no_frm);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmZ16(sfx, &prm, arg);
    }
}

extern char E2011913_mwPlyFxCnvFrmZ32_inv_hn[];
extern char E2011914_mwPlyFxCnvFrmZ32_no_frm[];

// src: DW4 src/cri/mwsfsfx.c mwPlyFxCnvFrmZ32
void mwPlyFxCnvFrmZ32(MwsfdPly *ply, MwsfdFrm *frm, int arg)
{
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E2011913_mwPlyFxCnvFrmZ32_inv_hn);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(E2011914_mwPlyFxCnvFrmZ32_no_frm);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmZ32(sfx, &prm, arg);
    }
}

// src: DW4 src/cri/mwsfsfx.c MWSFSFX_SetColAdj
void MWSFSFX_SetColAdj(MwsfdPly *ply, int value)  {
    SFX_SetColAdj(ply->sfx, value);
}

// src: DW4 src/cri/mwsfsfx.c MWSFD_GetColAdj
void MWSFD_GetColAdj(MwsfdPly *ply)  {
    SFX_GetColAdj(ply->sfx);
}

// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetZclip
void mwPlyFxSetZclip(MwsfdPly *ply, float zmin, float zmax)  {
    SFX_SetZclip(ply->sfx, zmin, zmax);
}

// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetZclip
void mwPlyFxGetZclip(MwsfdPly *ply, float *zmin, float *zmax)  {
    SFX_GetZclip(ply->sfx, zmin, zmax);
}

// src: DW4 src/cri/mwsfsfx.c MWSFD_GetAinfAll
void MWSFD_GetAinfAll(MwsfdPly *ply, char **addr, int *size)  {
    MwsfdAddInf *inf = &ply->addInf;

    *addr = inf->addr;
    *size = inf->size;
}

// src: DW4 src/cri/mwsfsfx.c MWSFSFX_SetPicUsrDat
void MWSFSFX_SetPicUsrDat(MwsfdPly *ply, char *ud, int size)  {
    SFX_SetPicUsrDat(ply->sfx, ud, size);
}

// src: DW4 src/cri/mwsfsfx.c MWSFSFX_IsFrmCcs
int MWSFSFX_IsFrmCcs(MwsfdPly *ply)  {
    return SFX_GetTypeCcs(ply->sfx);
}

// src: DW4 src/cri/mwsfsfx.c MWSFD_IsFrmDivField
int MWSFD_IsFrmDivField(MwsfdPly *ply)  {
    return SFX_GetTypeDivField(ply->sfx);
}

// src: DW4 src/cri/mwsfsfx.c MWSFD_IsFrmCcs
void MWSFD_IsFrmCcs(MwsfdPly *ply)  {
    MWSFSFX_IsFrmCcs(ply);
}

// src: DW4 src/cri/mwsfsfx.c MWSFD_SetSplitField
void MWSFD_SetSplitField(MwsfdPly *ply, int value)  {
    SFX_SetSplitField(ply->sfx, value);
}

// src: DW4 src/cri/mwsfsfx.c MWSFD_GetSplitField
int MWSFD_GetSplitField(MwsfdPly *ply)  {
    return SFX_GetSplitField(ply->sfx);
}

// src: DW4 src/cri/mwsfsfx.c MWSFD_SetProgOut
void MWSFD_SetProgOut(MwsfdPly *ply, int value)  {
    SFX_SetProgOut(ply->sfx, value);
}

// src: DW4 src/cri/mwsfsfx.c MWSFD_GetProgOut
int MWSFD_GetProgOut(MwsfdPly *ply)  {
    return SFX_GetProgOut(ply->sfx);
}

void SFX_GetTypeInterlace(void *sfx);

void MWSFD_IsFrmInterlace(void *hn) {
    SFX_GetTypeInterlace(*(void **)((char *)hn + 0xA8));
}
