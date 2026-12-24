// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfcre_scan3.c */
/* CRI Sofdec player, creation: how much memory its frames need.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mwply_ob.h" /* Outbreak's layout of the player handle */

int mwsfcre_ConvBufFmtFromMwsfd(int format);
void mwsfcre_CalcFrmRes(MwsfdCreInf *cprm, int *width, int *height, int *halfWidth, int *halfHeight);

/* Works out two memory sizes for a new player: the picture decoder's reference pictures with its fixed working room,
   and the pictures that wait to be shown (their size depends on the layout: 1,024 or 384 bytes for each 16-by-16
   block).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_CalcWorkFrmBuf
void mwsfcre_CalcWorkFrmBuf(MwsfdCreInf *cprm, int *frmSize, int *picBufSize) {
    int width;
    int height;
    int halfWidth;
    int halfHeight;
    int nfrm;
    int fmt;
    int mbWidth;
    int mbHeight;
    int size;

    nfrm = cprm->nfrmPoolWk;
    mwsfcre_CalcFrmRes(cprm, &width, &height, &halfWidth, &halfHeight);
    fmt = mwsfcre_ConvBufFmtFromMwsfd(cprm->bufFmt);
    *frmSize = width * height * 9 / 2 + 551184;
    mbWidth = width / 16;
    mbHeight = height / 16;
    if (fmt == 2) {
        size = nfrm * (mbWidth * mbHeight * 1024 + 64);
    } else {
        size = nfrm * (mbWidth * mbHeight * 384 + 64);
    }
    *picBufSize = size;
}
