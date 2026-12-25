// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfmps_2_f2.c */
/* CRI Sofdec stream splitter: moving the read position.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Marks `len` bytes of the splitter's input area (the area that feeds stage 1, the splitter) as used up. Out: 0, or an
   error.
   Runs while a movie plays, after each piece of the file is sorted (sfmps_DecodeSomeUnit).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_RingAddRead
int sfmps_RingAddRead(SfdPly *hn, int len) {
    int ret = SFBUF_RingAddRead(hn, hn->trn[1].bufIn, len);
    if (ret != 0) {
        return ret;
    }
    return 0;
}
