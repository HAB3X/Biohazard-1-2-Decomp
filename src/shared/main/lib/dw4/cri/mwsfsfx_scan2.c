// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#ifdef VERSION_F2   /* File 2's names for these */
#define SFX_GetTypeInterlace func_0017D388
#endif
#ifdef VERSION_F2   /* File 2's names for these */
#define D_002215C0 f2_D_002281C0
#define D_002215F8 D_002281F8
#define D_00221630 D_00228230
#define D_00221668 D_00228268
#define D_00221708 D_00228308
#define D_00221740 f2_D_00228340
#define D_00221778 D_00228378
#define D_002217B0 D_002283B0
#define D_00221C48 D_00228848
#define D_00221C80 f2_D_00228880
#define D_00221CB8 D_002288B8
#define D_00221CF0 D_002288F0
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

extern char D_002215C0[], D_002215F8[];
void SFX_CnvFrmARGB8888(SfxHn *hn, SfxFrame *frm, void *buf);

/* Converts the frame from mwPlyGetCurFrm to the output format. */
// src: RE4 CubeEvil4 src/lib/mwsfx_ARGB8888PLN.c mwPlyFxCnvFrmARGB8888
void mwPlyFxCnvFrmARGB8888(MwsfdPly *ply, MwsfdFrm *frm, void *buf) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002215C0);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(D_002215F8);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmARGB8888(sfx, &prm, buf);
    }
}

extern char D_00221630[], D_00221668[];
void SFX_CnvFrmYUV422(SfxHn *hn, SfxFrame *frm, void *buf);

/* Converts the frame from mwPlyGetCurFrm to the output format (the shape of mwPlyFxCnvFrmZ16). */
void mwPlyFxCnvFrmYUV422(MwsfdPly *ply, MwsfdFrm *frm, void *buf) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221630);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(D_00221668);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmYUV422(sfx, &prm, buf);
    }
}

extern char D_00221698[], D_002216D0[];
void SFX_CnvFrmY84C44(SfxHn *hn, SfxFrame *frm, void *ybuf, void *cbuf);

/* Converts the frame from mwPlyGetCurFrm to the output format. */
// src: RE4 CubeEvil4 src/lib/mwsfx_Y84C44.c mwPlyFxCnvFrmY84C44
void mwPlyFxCnvFrmY84C44(MwsfdPly *ply, MwsfdFrm *frm, void *ybuf, void *cbuf) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221698);
        return;
    }
    if (frm->bufadr == 0) {
        MWSFSVM_Error(D_002216D0);
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
    SFX_CnvFrmY84C44(sfx, &prm, ybuf, cbuf);
}

extern char D_00221708[], D_00221740[];
void SFX_CnvFrmARGB8888Mb(SfxHn *hn, SfxFrame *frm, void *buf);

/* Converts the frame from mwPlyGetCurFrm to the output format (the shape of mwPlyFxCnvFrmZ16). */
void mwPlyFxCnvFrmMbARGB8888(MwsfdPly *ply, MwsfdFrm *frm, void *buf) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221708);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(D_00221740);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmARGB8888Mb(sfx, &prm, buf);
    }
}

extern char D_00221778[], D_002217B0[];
void SFX_CnvFrmRGB888(SfxHn *hn, SfxFrame *frm, void *buf);

/* Converts the frame from mwPlyGetCurFrm to the output format (the shape of mwPlyFxCnvFrmZ16). */
void mwPlyFxCnvFrmRGB888(MwsfdPly *ply, MwsfdFrm *frm, void *buf) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221778);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(D_002217B0);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmRGB888(sfx, &prm, buf);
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

extern char D_00221C48[], D_00221C80[], D_00221CB8[], D_00221CF0[];
void SFX_CnvFrmClipARGB8888(SfxHn *sfx, SfxFrame *prm, void *out, int x, int y, int w, int h);
void SFX_CnvFrmClipYUV422(SfxHn *sfx, SfxFrame *prm, void *out, int x, int y, int w, int h);

/* Converts the part of a frame (left x, top y, w by h) to ARGB8888. */
void MWSFD_CnvFrmClipARGB8888(MwsfdPly *ply, MwsfdFrm *frm, void *out, int x, int y, int w, int h) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221C48);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(D_00221C80);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmClipARGB8888(sfx, &prm, out, x, y, w, h);
    }
}

/* The same to YUV422. */
void MWSFD_CnvFrmClipYUV422(MwsfdPly *ply, MwsfdFrm *frm, void *out, int x, int y, int w, int h) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221CB8);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(D_00221CF0);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmClipYUV422(sfx, &prm, out, x, y, w, h);
    }
}
