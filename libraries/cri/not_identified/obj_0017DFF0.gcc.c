// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0017DFF0.gcc.c */
/* CRI Sofdec buffers (SFBUF): the size of the data in a ring.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_0017DFF0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define SFX_GetMaxAlpha SFBUF_RingGetRead
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/sj.h"

/* Says how many bytes are waiting in one of a movie decoder's ring areas. A ring's contents can lie in two pieces; the
   answer is both together. In: `sfd`, the decoder; `index`, which ring.
   Games: Both games; File 1 also has its own copy in obj_0017DFF0.gcc_1_f1.c.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_0017DFF0.gcc.c func_0017E070 (the same bytes as this function, under the donor's name)
int SFBUF_RingGetDataSiz(void *sfd, int index) {
    SfdBufStat stat;

    SFX_GetMaxAlpha(sfd, index, &stat);
    return stat.ck0.len + stat.ck1.len;
}
