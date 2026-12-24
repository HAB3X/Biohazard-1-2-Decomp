// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > m2vget.c */
/* CRI M2V movie decoder: values from a stream's headers.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vget.c.
   Words used here: a header is the short description in front of each part of a movie (the whole movie, a group of
   pictures, one picture); error numbers starting 0xFF are CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/m2v_ob.h" /* Outbreak's layout */

/* Gives the movie's data rate, from the headers read so far. A record that is not a valid reader is an error
   (0xFF03020D).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vget.c M2V_GetBitRate (the same bytes as this function, under the donor's name)
void m2v_GetBitRate(M2vObj *hn, int *bit_rate) {
    Mpeg2Ext *h = &hn->ext;

    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF03020D);
        return;
    }
    *bit_rate = h->bit_rate;
}

/* Gives the size of the waiting area the movie asks its player to have (the header counts in units of 2,048 bytes) and
   the starting delay. The third value is always -1. A record that is not a valid reader is an error (0xFF03020F).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vget.c M2V_GetVbvBufSiz (the same bytes as this function, under the donor's name)
void m2v_GetVbvBufSiz(M2vObj *hn, int *vbv_size, int *vbv_delay, int *reserved) {
    Mpeg2Ext *h = &hn->ext;

    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF03020F);
        return;
    }
    *vbv_size = h->vbv_buffer_size << 11;
    *vbv_delay = h->vbv_delay;
    *reserved = -1;
}

/* Gives two marks of the current group of pictures: "stands alone" and "cut off from the group before by an edit". A
   record that is not a valid reader is an error (0xFF03020E).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vget.c M2V_GetLinkFlg (the same bytes as this function, under the donor's name)
void m2v_GetLinkFlg(M2vObj *hn, int *closed_gop, int *broken_link) {
    Mpeg2Ext *h = &hn->ext;

    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF03020E);
        return;
    }
    *closed_gop = h->closed_gop;
    *broken_link = h->broken_link;
}

/* Copies out the details of the current movie picture (84 bytes). A record that is not a valid reader is an error
   (0xFF03020C).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vget.c M2V_GetPicAtr (the same bytes as this function, under the donor's name)
void copy_M2V_pic_attributes_checked(M2vObj *hn, M2vPicAtr *picatr) {
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF03020C);
        return;
    }
    *picatr = hn->picatr;
}
