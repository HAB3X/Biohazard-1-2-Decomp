// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0017DFF0.gcc.c */
/* CRI Sofdec buffers (SFBUF): the size of the data in a ring.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_0017DFF0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* The code below calls SFBUF_RingGetRead (reads a ring area's state) by a leftover name from the donor,
   SFX_GetMaxAlpha, a picture-conversion name; the next line swaps the real name in. */
#define SFX_GetMaxAlpha SFBUF_RingGetRead
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/sj.h"

/* Says how many bytes are waiting in one of a movie decoder's ring areas (a ring is a stretch of memory used round and
   round: when writing reaches its end it carries on at its start). A ring's contents can therefore lie in two pieces;
   the answer is both together. The ring's state is read through SFBUF_RingGetRead (the code calls it by the leftover
   name SFX_GetMaxAlpha; the #define line at the top swaps the real name in). Runs while a movie plays, when the decoder
   checks how much picture data is waiting (sfmpv_CheckViBufSiz, sfply_IsBpaOn). In: `sfd`, the decoder; `index`, which
   ring.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_0017DFF0.gcc.c func_0017E070 (the same bytes as this function, under the donor's name)
int SFBUF_RingGetDataSiz(void *sfd, int index) {
    SfdBufStat stat;

    SFX_GetMaxAlpha(sfd, index, &stat);
    return stat.ck0.len + stat.ck1.len;
}
