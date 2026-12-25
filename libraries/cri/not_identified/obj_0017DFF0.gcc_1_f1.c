// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_0017DFF0.gcc_1_f1.c */
/* CRI Sofdec buffers (SFBUF): the free space of a ring.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_0017DFF0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

typedef struct {
    int data;
    int size;
} Piece;

void SFBUF_RingGetWrite(int sfd, int bufno, Piece *pieces);

/* Says how many bytes are free for writing in one of a movie decoder's ring areas. A ring area is memory used in a
   circle: writing wraps round from the end to the start, so the free space can lie in two pieces, and the answer is
   both together. Nothing in the game calls it. In: `sfd`, the decoder; `bufno`, which ring. Out: the free bytes.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_0017DFF0.gcc.c func_0017E070 (the same bytes as this function, under the donor's name)
int SFBUF_RingGetFreeSiz(int sfd, int bufno) {
    /* SFBUF_RingGetWrite fills a 32-byte record (SfdBufStat in cri/sj.h): the two pieces, each a start and a size,
       then details of the spare area past the ring's end, which this function does not need. */
    Piece pieces[4];

    /* Ask where the free space lies, then add the two pieces' sizes. */
    SFBUF_RingGetWrite(sfd, bufno, pieces);
    return pieces[0].size + pieces[1].size;
}
