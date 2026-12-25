// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdbuf_0_SFBUF_InitHn.c */
/* CRI Sofdec buffers (SFBUF): setting up a handle's eight buffers.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdbuf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfbuf_MakeBufPtr(char **areas, int *sizes, char *base);
int sfbuf_InitRingSj(SfdBufEnt *ents, char **areas, int *sizes, int index, int extra);
void sfbuf_InitVfrmBuf(SfdPly *h, SfdBufEnt *ents, char **areas, int *sizes, int index);
void sfbuf_InitAringBuf(SfdBufEnt *ents, char **areas, int *sizes, int index);
void sfbuf_InitUoSjBuf(SfdBufEnt *ents, char **areas, int *sizes, int index);

/* Sets up a new movie decoder's 8 data areas, cut from one block of memory: 0, a ring with a pipe for the file as read;
   1, a ring for the picture track; 2, a ring for the sound track; 3 and 5, picture areas; 4 and 6, sound areas; 7, the
   extra outputs. Each ring keeps some spare room past its end, so a piece that runs over the end can still be read in
   one go: ring 0 keeps the bit of its size left over after whole read units (`unit` bytes), ring 1 keeps 2,048 bytes,
   ring 2 none. Out: 0; error 0xFF00040A (part 0x00, the movie decoder) when a ring's pipe cannot be made. sfply_InitHn
   calls it when a movie player is made.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_InitHn
int SFBUF_InitHn(void *sfd, SfdBufEnt *ents, SfdCrePrm *prm) {
    SfdPly *h = sfd;
    int *sizes = prm->bufSize;
    char *areas[8];
    int ret;
    int r0;
    int r1;
    sfbuf_MakeBufPtr(areas, sizes, prm->bufWork);
    r0 = sfbuf_InitRingSj(ents, areas, sizes, 0, sizes[0] % prm->unit);
    r1 = sfbuf_InitRingSj(ents, areas, sizes, 1, 2048);
    ret = sfbuf_InitRingSj(ents, areas, sizes, 2, 0);
    if (r0 != 0 || r1 != 0 || ret != 0) {
        return SFLIB_SetErr(h, 0xFF00040A);
    }
    sfbuf_InitVfrmBuf(h, ents, areas, sizes, 3);
    sfbuf_InitAringBuf(ents, areas, sizes, 4);
    sfbuf_InitVfrmBuf(h, ents, areas, sizes, 5);
    sfbuf_InitAringBuf(ents, areas, sizes, 6);
    sfbuf_InitUoSjBuf(ents, areas, sizes, 7);
    return 0;
}
