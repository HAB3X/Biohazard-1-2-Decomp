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

/* Routes one part of a movie's data (one sound track, say), named by its stream number, into a pipe of the caller's.
   In: `ply`, the player; `id`, the stream number; `sj`, the pipe; `cb`, `cbObj`, a function to call and its value.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00176C80.gcc.c Mwsfd_forward_to_sfd
int Mwsfd_forward_to_sfd(MwsfdPly *ply, int id, void *sj, void *cb, void *cbObj) {
    return SFD_SetElementOutSj(ply->sfd, id, sj, cb, cbObj);
}

/* Starts the picture-conversion part of the movie library and routes its errors to the movie player library.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00176C80.gcc.c func_00176D48 (the same bytes as this function, under the donor's name)
void MWSFSFX_Init(void) {
    SFX_Init();
    SFX_SetErrFn(mwsfsfx_SfxErrCbFn, 0);
}

/* Passes an error from the picture-conversion part on as an error of the movie player library.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00176C80.gcc.c func_00176D70 (the same bytes as this function, under the donor's name)
void mwsfsfx_SfxErrCbFn(void *obj, char *msg) {
    MWSFSVM_Error(msg);
}

/* Shuts down the picture-conversion part of the movie library.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00176C80.gcc.c func_00176D88 (the same bytes as this function, under the donor's name)
void MWSFSFX_Finish(void) {
    SFX_Finish();
}
