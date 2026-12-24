// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > obj_0017D290.gcc.c */
/* CRI Sofdec buffers (SFBUF): the data that can be read from a ring.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_0017D290.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

struct SfdBufStat;

int sfbuf_RingGetSub(void *sfd, int index, struct SfdBufStat *stat, int line);

/* Says where the data waiting to be read in one of a movie decoder's ring areas lies. A ring area is memory used in a
   circle, so the data can lie in two pieces. In: `sfd`, the decoder; `index`, which ring; `stat`, the record to fill
   (SfdBufStat, cri/sj.h). Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_0017D290.gcc.c SFX_GetMaxAlpha (the same bytes as this function, under the donor's name)
int SFBUF_RingGetRead(void *sfd, int index, struct SfdBufStat *stat) {
    return sfbuf_RingGetSub(sfd, index, stat, 1); /* 1: the read side (0 is the write side, SFBUF_RingGetWrite) */
}
