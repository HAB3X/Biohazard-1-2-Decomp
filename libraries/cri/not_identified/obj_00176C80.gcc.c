// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00176C80.gcc.c */
/* CRI Sofdec player (MWSFD): an output stream for one element, and starting and ending SFX.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00176C80.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/sfx_ob.h" /* Outbreak's layout */

int SFD_SetElementOutSj(void *sfd, int id, void *sj, void *cb, void *cbObj);
void mwsfsfx_SfxErrCbFn(void *obj, char *msg);

/* Routes one part of a movie's data (one sound track, say), named by its stream number, into a pipe of the caller's
   (a pipe is CRI's queue that one part fills and another empties). In: `ply`, the player; `id`, the stream number;
   `sj`, the pipe; `cb`, `cbObj`, a function to call and the value passed to it. Out: SFD_SetElementOutSj's answer.
   Name: from Monster Hunter's symbol list, by place (the same run of three functions, the same sizes).
   No caller found in Outbreak.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00176C80.gcc.c MWSFD_SetElementOutSjd
int MWSFD_SetElementOutSjd(MwsfdPly *ply, int id, void *sj, void *cb, void *cbObj) {
    return SFD_SetElementOutSj(ply->sfd, id, sj, cb, cbObj);
}

/* Starts the picture-conversion part of the movie library (SFX) and routes its errors to the movie player library.
   Name: from Monster Hunter's symbol list.
   mwPlyInitSfdFx calls it once, when the movie library starts.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00176C80.gcc.c func_00176D48 (the same bytes as this function, under the donor's name)
void MWSFSFX_Init(void) {
    SFX_Init();
    SFX_SetErrFn(mwsfsfx_SfxErrCbFn, 0);
}

/* Passes an error message from the picture-conversion part (SFX) on as an error of the movie player library.
   Name: from Monster Hunter's symbol list.
   SFX calls it (MWSFSFX_Init hands it over) whenever it hits an error.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00176C80.gcc.c func_00176D70 (the same bytes as this function, under the donor's name)
void mwsfsfx_SfxErrCbFn(void *obj, char *msg) {
    MWSFSVM_Error(msg);
}

/* Shuts down the picture-conversion part of the movie library (SFX).
   Name: from Monster Hunter's symbol list.
   mwPlyFinishSfdFx calls it when the movie library shuts down.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00176C80.gcc.c func_00176D88 (the same bytes as this function, under the donor's name)
void MWSFSFX_Finish(void) {
    SFX_Finish();
}
