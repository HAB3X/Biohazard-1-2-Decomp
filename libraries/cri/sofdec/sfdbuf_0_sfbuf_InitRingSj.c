// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdbuf_0_sfbuf_InitRingSj.c */
/* CRI Sofdec buffers (SFBUF): setting up a ring buffer.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdbuf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfd_ob.h" /* Outbreak's layout */

int sfbuf_CreateSj(SfdBufInf *inf, char *data, int size, int extra);
void sfbuf_InitBufData(SfdBufEnt *ent, int state, int flag);
void sfbuf_SetSupSj(SfdBufRing *body, void *src, SfdBufEnt *ent, int flag);

/* Sets up one ring area with its pipe. An area of size 0 gets no pipe and is marked kind 4 (waiting for the game to
   supply one, through SFBUF_SetSupplySj); otherwise a pipe is made over its memory and it is marked kind 5 (its own
   memory). Out: 0, or -1 when the pipe cannot be made. SFBUF_InitHn calls it for areas 0 to 2.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c sfbuf_InitRingSj
int sfbuf_InitRingSj(SfdBufEnt *ents, char **areas, int *sizes, int index, int extra) {
    SfdBufInf inf;
    SfdBufEnt *ent = &ents[index];
    SfdBufRing *body = &ent->u.ring;
    char **area = &areas[index];
    int *size = &sizes[index];
    int state;
    int flag;

    if (*size == 0) {
        flag = 0;
        state = 4;
    } else {
        flag = 1;
        state = 5;
        if (sfbuf_CreateSj(&inf, *area, *size, extra) == 0) {
            return -1;
        }
        sfbuf_SetSupSj(body, &inf, ent, 1);
    }
    sfbuf_InitBufData(ent, state, flag);
    return 0;
}
