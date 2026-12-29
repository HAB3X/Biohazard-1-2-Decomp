// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0017DFF0.gcc.c */
/* CRI Sofdec buffers (SFBUF): the size of the data in a ring.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_0017DFF0.gcc.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/sj.h"

/* Says how many bytes are waiting in one of a movie decoder's ring areas (a ring is a stretch of memory used round and
   round: when writing reaches its end it carries on at its start). A ring's contents can therefore lie in two pieces;
   the answer is both together. Runs while a movie plays, when the decoder checks how much picture data is waiting
   (sfmpv_CheckViBufSiz, sfply_IsBpaOn). In: `sfd`, the decoder; `index`, which ring.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DMC3 src/lib/cri/misc/obj_0017DFF0.gcc.c func_0017E070 (the same bytes as this function, under the donor's name)
int SFBUF_RingGetDataSiz(void *sfd, int index) {
    SfdBufStat stat;

    SFBUF_RingGetRead(sfd, index, &stat);
    return stat.ck0.len + stat.ck1.len;
}
