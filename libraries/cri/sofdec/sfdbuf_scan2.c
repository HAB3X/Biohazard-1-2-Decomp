// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdbuf_scan2.c */
/* CRI Sofdec buffers (SFBUF): frame buffers, and the prepared and ended marks.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdbuf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfbuf_InitBufData(SfdBufEnt *ent, int state, int flag);

/* Clears one of the decoder's two picture areas (area kind 1) and the decoder's table of 16 picture records (each a
   store for one decoded picture). The area's memory is noted now; its size and the place of the picture table are kept
   in fields named for a ring's details (sj and xsize), since a picture area has no pipe. An area of size 0 is marked
   not in use. SFBUF_InitHn calls it for areas 3 and 5.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c sfbuf_InitVfrmBuf
void sfbuf_InitVfrmBuf(SfdPly *h, SfdBufEnt *ents, char **areas, int *sizes, int index) {
    char **area = &areas[index];
    int *size = &sizes[index];
    SfdBufInf *inf = &ents[index].u.vfrm;
    int i;
    sfbuf_InitBufData(&ents[index], 1, *size != 0);
    inf->data = *area;
    inf->sj = (SfdSj *)*size;
    inf->buf = 0;
    inf->size = 0;
    inf->xsize = (int)h->vfrm;
    for (i = 15; i >= 0; i--) {
        h->vfrm[i].used = 0;
    }
}

/* Gives the size in bytes of a ring area's memory. sfmpv_CheckViBufSiz, sfmpv_FirstPicAtr and sfmpv_IsVbvEnough ask it
   when the picture decoder checks it has room enough.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_GetRingBufSiz
int SFBUF_GetRingBufSiz(void *sfd, int index) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    return ent->u.ring.sup.size;
}

/* Gives how many bytes have been read from a ring area in all. sfply_FixAvPlay, sfmps_ChkSupply and sfmpv_FixedForSeek
   ask it while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_GetRTot
int SFBUF_GetRTot(void *sfd, int index) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    return ent->u.ring.rtot;
}

/* Marks whether an area is ready (enough in it for the movie to start): `value` 1 ready, 0 not. The stages' ready
   checks (sfadxt_ChkPrepFlg, sfsup_ExecServer, sfmps_SetPrepDst, sfmpv_ChkPrepFlg) set it while a movie gets ready.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_SetPrepFlg
int SFBUF_SetPrepFlg(void *sfd, int index, int value) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    ent->prepFlg = value;
}

/* Marks whether an area has had its last data (the movie's end has reached it): `value` 1 yes, 0 no. The stages set it
   as the end passes down the chain, and SFD_TermSupply when the game says no more data is coming.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_SetTermFlg
void SFBUF_SetTermFlg(void *sfd, int index, int value) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    ent->termFlg = value;
}

/* Says whether an area is marked as having had its last data: 1 when it is. The stages' end checks (sfadxt_GetTermDst,
   sfvom_ChkTermFlg, SFPLY_IsTerm and others) ask it while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_GetTermFlg
int SFBUF_GetTermFlg(void *sfd, int index) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    return ent->termFlg;
}
