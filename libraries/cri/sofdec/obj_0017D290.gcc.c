// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > obj_0017D290.gcc.c */
/* CRI Sofdec buffers (SFBUF): the data that can be read from a ring.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_0017D290.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

struct SfdBufStat;

int sfbuf_RingGetSub(void *sfd, int index, struct SfdBufStat *stat, int line);

/* Says where the data waiting to be read lies in one of a movie decoder's ring areas (memory used as a loop: when the
   writer reaches the end it starts again at the front, so the waiting data can lie in two pieces). In: `sfd`, the
   decoder; `index`, which ring; `stat`, the record it fills with the two pieces' places and lengths in bytes. Out:
   always 0. The decoder's sound, splitter and picture parts call it on each round while a movie plays, to see what they
   can take.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_0017D290.gcc.c SFX_GetMaxAlpha (the same bytes as this function, under the donor's name)
int SFBUF_RingGetRead(void *sfd, int index, struct SfdBufStat *stat) {
    return sfbuf_RingGetSub(sfd, index, stat, 1); /* 1: the read side (0 is the write side, SFBUF_RingGetWrite) */
}
