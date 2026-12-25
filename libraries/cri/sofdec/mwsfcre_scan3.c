// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfcre_scan3.c */
/* CRI Sofdec player, creation: how much memory its frames need.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mwply_ob.h" /* Outbreak's layout of the player handle */

int mwsfcre_ConvBufFmtFromMwsfd(int format);
void mwsfcre_CalcFrmRes(MwsfdCreInf *cprm, int *width, int *height, int *halfWidth, int *halfHeight);

/* Works out two memory sizes for a new player, in bytes: the picture decoder's reference pictures with its fixed
   working room, and the pictures that wait to be shown (their size depends on the layout: 1,024 or 384 bytes for each
   16-by-16 block, plus 64 bytes each). (Reference pictures are the decoded pictures the decoder keeps, because later
   pictures are stored as changes from them.) mwPlyCalcWorkSfd and mwsfcre_CreateSfd call it when the game makes a
   movie player.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
    /* Reference pictures: 4.5 bytes a point ("* 9 / 2"; three pictures at 1.5 bytes a point, brightness plus two
       quarter-size colour parts), plus 551,184 bytes: 10,304 more for them and the decoder's 540,880 (0x840D0) of
       fixed work, as mwsfcre_MallocRfb takes them. */
    *frmSize = width * height * 9 / 2 + 551184;
    mbWidth = width / 16;
    mbHeight = height / 16;
    /* Waiting pictures: 1,024 bytes a block in 4-byte colour (layout 2), else 384; and 64 bytes more each (CRI's
       spare; the code here does not show its use). */
    if (fmt == 2) {
        size = nfrm * (mbWidth * mbHeight * 1024 + 64);
    } else {
        size = nfrm * (mbWidth * mbHeight * 384 + 64);
    }
    *picBufSize = size;
}
