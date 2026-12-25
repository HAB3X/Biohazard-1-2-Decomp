// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0018BA60.gcc.c */
/* CRI Sofdec decoder (SFD): setting the stream joint that supplies the data.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_0018BA60.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfd_ob.h" /* Outbreak's layout */

/* Tells a movie decoder where its movie data comes from: the pipe (a queue of data) the file reader fills, given in
   `inf` (SFBUF_SetSupplySj does the work). Runs when the game makes its movie player (MWSFCRE_SetSupplySj). A record
   that is not a decoder in use gives error 0xFF000139 (CRI's number for that, from this function).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_0018BA60.gcc.c func_0018BC38 (the same bytes as this function, under the donor's name)
int SFD_SetSupplySj(void *sfd, SfdBufInf *inf) {
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(0, 0xff000139);
    }
    return SFBUF_SetSupplySj(sfd, inf);
}
