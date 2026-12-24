// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdbuf_0_sfbuf_CreateSj.c */
/* CRI Sofdec buffers (SFBUF): making a ring buffer's stream joint.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdbuf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Makes the ring pipe over one area's memory, with the last `extra` bytes as the ring's spare tail. Out: the pipe; 0
   when there is no memory or it cannot be made.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c sfbuf_CreateSj
int sfbuf_CreateSj(SfdBufInf *inf, char *data, int size, int extra) {
    int len;
    SfdSj *sj;
    len = size - extra;
    inf->data = 0;
    inf->buf = data;
    inf->size = len;
    if (len <= 0) {
        return 0;
    }
    inf->xsize = extra;
    inf->p0 = 0;
    sj = SJRBF_Create(data, len, extra);
    inf->sj = sj;
    return (int)sj;
}
