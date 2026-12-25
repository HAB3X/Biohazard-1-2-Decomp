// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfdusr_f2.c */
/* CRI Sofdec audio output: its ended flag.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdusr.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
/* File 2's symbol list still names SFTRN_SetTermFlg by its address; this line lets the code use CRI's name. */
#define SFTRN_SetTermFlg func_00177920
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Marks the sound-output stage (stage 7) as finished once its input area has had its last data.
   Runs over and over while a movie plays (sfaoap_OutputServer); once it is marked, the movie can end.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c sfaoap_ChkTermFlg
void sfaoap_ChkTermFlg(SfdPly *h) {
    if (SFTRN_GetTermFlg(h, 7) != 1 && SFBUF_GetTermFlg(h, h->trn[7].bufIn) == 1) {
        SFTRN_SetTermFlg(h, 7, 1);
    }
}
