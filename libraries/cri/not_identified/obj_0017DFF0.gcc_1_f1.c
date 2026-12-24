// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_0017DFF0.gcc_1_f1.c */
/* CRI Sofdec buffers (SFBUF): the free space of a ring.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_0017DFF0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define SFX_GetMaxAlpha SFBUF_RingGetWrite

typedef struct {
    int data;
    int size;
} Piece;

void SFX_GetMaxAlpha(int sfd, int bufno, Piece *pieces);

/* Says how many bytes are waiting in one of a movie decoder's ring areas. A ring's contents can lie in two pieces; the
   answer is both together. In: `sfd`, the decoder; `index`, which ring.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_0017DFF0.gcc.c func_0017E070 (the same bytes as this function, under the donor's name)
int SFBUF_RingGetFreeSiz(int sfd, int bufno) {
    Piece pieces[4];

    SFX_GetMaxAlpha(sfd, bufno, pieces);
    return pieces[0].size + pieces[1].size;
}
