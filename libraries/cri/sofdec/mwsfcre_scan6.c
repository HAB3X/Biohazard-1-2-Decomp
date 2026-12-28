// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfcre_scan6.c */
/* CRI Sofdec player, creation: making its Sofdec handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define E2053002_not_enough_work D_00220418
#define E20010703C_mwPlyCreateSofdec_create_error D_00220438
#define E20010703D_mwPlyCreateSofdec_set_errcb D_00220468
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

typedef struct MwsfdFrmBufs {
    void *frm;  /* the reference frames: width * height * 9 / 2 + 10304 bytes */
    void *dec;  /* the decoder's fixed work */
} MwsfdFrmBufs;

extern int sjb;
extern int sib;
extern int vib;
extern int aib;
extern int adxibuf;
extern int adxwk;
extern int rfb;
extern int tab;
extern unsigned int mwsfd_sisjadr;
extern SfdMpvCond mwsfd_mpvpara;
extern SfdAdxCfg mwsfd_adxtpara;
extern SfdCrePrm mwsfd_sfdmps_crepara;
extern SfdCrePrm mwsfd_sfdmpv_crepara;
extern SfdCrePrm mwsfd_vonlysfd_crepara;
int mwsfd_packsize = 2048;   /* the size of one unit read from a movie file */
const char E2053002_not_enough_work[] = "E2053002: not enough work";
const char E20010703C_mwPlyCreateSofdec_create_error[] = "E20010703C mwPlyCreateSofdec: create error";
const char E20010703D_mwPlyCreateSofdec_set_errcb[] = "E20010703D mwPlyCreateSofdec: set errcb";
void mwsfcre_CalcWorkStmBuf(MwsfdCreInf *cprm, int *inBuf, int *f1, int *xBuf, int *mpv0, int *mpv1, int *mpv2);
void mwsfcre_CalcWorkFrmBuf(MwsfdCreInf *cprm, int *frmSize, int *picBufSize);
int mwsfcre_CalcWorkCtrl(MwsfdCreInf *cprm, int *size_a, int *size_b);
int mwsfcre_GetAlignMargin(void);
int mwsfcre_MallocRfb(MwsfdPly *ply, MwsfdCreInf *cprm, MwsfdFrmBufs *bufs);
int mwsfcre_MallocTab(MwsfdPly *ply, MwsfdCreInf *cprm, void **frm);
void mwsfcre_CalcFrmRes(MwsfdCreInf *cprm, int *width, int *height, int *halfWidth, int *halfHeight);
void mwsfcre_AllFree(MwsfdPly *ply);
void mwsfcre_SetupInnerPicUsrBuf(MwsfdPly *ply, void *buf, int bufsize, int offset);
void *MWSFD_Malloc(MwsfdPly *ply, int size);
int mwsfcre_ConvBufFmtFromMwsfd(int format);

/* Makes the movie decoder for a new player: takes all the memory it needs, fills in its settings, and creates it.
   In: `ply`, the player; `cprm`, the settings. Out: the decoder, or 0 after an error report. A failed creation stores
   error code -305 (the decoder could not be made); a failed error-function setting stores -303. mwPlyCreateSofdec
   calls it when the game makes a movie player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_CreateSfd
void *mwsfcre_CreateSfd(MwsfdPly *ply, MwsfdCreInf *cprm) {
    void *cwk1;
    void *picusr_p;
    int mode = cprm->type;
    void *adxibuf_p;
    void *adxwk_p;
    int nfrm = cprm->nfrmPoolWk;
    int width = cprm->maxWidth;
    int height = cprm->maxHeight;
    SfdCrePrm crepara;
    MwsfdFrmBufs rfbbuf;
    void *frmtbl[16];
    int hnwksiz;
    int buf700siz;
    int rfbWidth;
    int rfbHeight;
    int cwidth;
    int cheight;
    void *cwk2;
    int rfbret;
    int frmret;
    void *hnwork_p;
    void *buf700_p;
    int fnamesiz;
    void *fname_p;
    int fmt;
    void *sfd;

    /* Step 1. Work out the size of every area. */
    mwsfcre_CalcWorkStmBuf(cprm, &sjb, &sib, &vib, &aib, &adxibuf, &adxwk);
    mwsfcre_CalcWorkFrmBuf(cprm, &rfb, &tab);
    mwsfcre_CalcWorkCtrl(cprm, &hnwksiz, &buf700siz);
    fnamesiz = mwsfcre_GetAlignMargin();
    /* match: the sum is grouped as Digimon World 4's copy groups it; only so do the bytes match. */
    /* Step 2. Take the areas: data areas, the ring's memory (each with 64 bytes of room to line it up), reference
       pictures, waiting pictures, the sound player's two areas, the 2,048-byte extra-data area, the decoder's working
       room, the 1,792-byte area mwsfcre_CalcWorkCtrl sizes (buf700; its use is not shown here), and room for a file
       name. If any is missing, give all back. */
    cwk1 = MWSFD_Malloc(ply, sib + (vib + aib + 64));
    cwk2 = MWSFD_Malloc(ply, sjb + 64);
    rfbret = mwsfcre_MallocRfb(ply, cprm, &rfbbuf);
    frmret = mwsfcre_MallocTab(ply, cprm, frmtbl);
    adxibuf_p = MWSFD_Malloc(ply, adxibuf);
    adxwk_p = MWSFD_Malloc(ply, adxwk);
    picusr_p = MWSFD_Malloc(ply, 2048);
    hnwork_p = MWSFD_Malloc(ply, hnwksiz);
    buf700_p = MWSFD_Malloc(ply, buf700siz);
    fname_p = MWSFD_Malloc(ply, fnamesiz);
    if (cwk1 == 0 || cwk2 == 0 || rfbret != 0 || frmret != 0 || adxibuf_p == 0 || adxwk_p == 0 || picusr_p == 0 ||
        hnwork_p == 0 || fname_p == 0 || buf700_p == 0) {
        MWSFSVM_Error(E2053002_not_enough_work);
        mwsfcre_AllFree(ply);
        return 0;
    }
    /* Step 3. Fill in the picture decoder's sizes and the sound player's areas. "+ 63 & ~63" rounds the ring's start
       up to the next multiple of 64 bytes. */
    mwsfd_sisjadr = ((unsigned int)cwk2 + 63) & ~63;
    mwsfcre_CalcFrmRes(cprm, &rfbWidth, &rfbHeight, &cwidth, &cheight);
    mwsfd_mpvpara.rfb_width = cwidth;
    mwsfd_mpvpara.rfb_height = cheight;
    mwsfd_mpvpara.max_width = rfbWidth;
    mwsfd_mpvpara.max_height = rfbHeight;
    mwsfd_mpvpara.rfb_adr = 0;
    mwsfd_mpvpara.frm_width = rfbWidth;
    mwsfd_mpvpara.frm_height = rfbHeight;
    mwsfd_mpvpara.count = nfrm;
    mwsfd_mpvpara.ta_adr = 0;
    mwsfd_adxtpara.buf = (char *)adxibuf_p;
    mwsfd_adxtpara.work = (char *)adxwk_p;
    /* Step 4. Start from the ready-made settings for this kind of movie: 1, with sound; 2, a bare picture stream;
       3, pictures without sound. The ring takes all of its memory but a 2,048-byte spare tail. */
    switch (mode) {
    case 1:
        crepara = mwsfd_sfdmps_crepara;
        ply->inputBuf = (char *)mwsfd_sisjadr;
        ply->inputBufSize = sjb - 2048;
        ply->inputXSize = 2048;
        break;
    case 2:
        crepara = mwsfd_sfdmpv_crepara;
        ply->inputBuf = (char *)mwsfd_sisjadr;
        ply->inputBufSize = sjb - 2048;
        ply->inputXSize = 2048;
        break;
    case 3:
        crepara = mwsfd_vonlysfd_crepara;
        ply->inputBuf = (char *)mwsfd_sisjadr;
        ply->inputBufSize = sjb - 2048;
        ply->inputXSize = 2048;
        break;
    default:
        break;
    }
    /* Step 5. Add the sizes and addresses worked out above. */
    crepara.unit = mwsfd_packsize;
    if (sib != 0) {
        sib = sib - sib % mwsfd_packsize;
    }
    fmt = mwsfcre_ConvBufFmtFromMwsfd(cprm->bufFmt);
    crepara.bufWork = (char *)cwk1;
    crepara.bufSize[0] = sib;
    crepara.bufSize[1] = vib;
    crepara.bufSize[2] = aib;
    crepara.nfrm = nfrm;
    crepara.width = width;
    crepara.height = height;
    crepara.bufFmt = (SfdBufFmt)fmt;
    crepara.work = (char *)hnwork_p;
    crepara.workSize = hnwksiz;
    /* Step 6. Create the decoder and register the player's error function with it. */
    SFD_SetMpvParaTbl(&mwsfd_mpvpara, (int *)&rfbbuf, (int *)frmtbl);
    if (mode == 1) {
        SFD_SetAdxtPara(&mwsfd_adxtpara);
    }
    SFD_SetSceMpeg(1);
    sfd = SFD_Create(&crepara, 0);
    if (sfd == 0) {
        MWSFLIB_SetErrCode(-305);
        MWSFSVM_Error(E20010703C_mwPlyCreateSofdec_create_error);
        return 0;
    }
    if (SFD_SetErrFn(sfd, MWSFLIB_SfdErrFunc, ply) != 0) {
        MWSFLIB_SetErrCode(-303);
        MWSFSVM_Error(E20010703D_mwPlyCreateSofdec_set_errcb);
        return 0;
    }
    /* Step 7. Note the file-name room and set up the player's own extra-data area. */
    ply->fname = fname_p;
    ply->fnameMax = fnamesiz;
    mwsfcre_SetupInnerPicUsrBuf(ply, picusr_p, 2048, 64);
    return sfd;
}
