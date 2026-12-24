// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00176C80.gcc.c */
/* CRI Sofdec player (MWSFD): an output stream for one element, and starting and ending SFX.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00176C80.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_00176D48 MWSFSFX_Init
#define func_00176D70 mwsfsfx_SfxErrCbFn
#define func_00176D88 MWSFSFX_Finish
#define func_001798E8 MWSFSVM_Error
#define func_00180560 SFD_SetElementOutSj
#define func_00192D50 SFX_Init
#define func_00192E20 SFX_Finish
#define func_00192E78 SFX_SetErrFn
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/sfx_ob.h" /* Outbreak's layout */

int func_00180560(void *sfd, int id, void *sj, void *cb, void *cbObj);
void func_00176D70(void *obj, char *msg);

/* Routes one part of a movie's data (one sound track, say), named by its stream number, into a pipe of the caller's.
   In: `ply`, the player; `id`, the stream number; `sj`, the pipe; `cb`, `cbObj`, a function to call and its value.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00176C80.gcc.c Mwsfd_forward_to_sfd
int Mwsfd_forward_to_sfd(MwsfdPly *ply, int id, void *sj, void *cb, void *cbObj) {
    return func_00180560(ply->sfd, id, sj, cb, cbObj);
}

/* Starts the picture-conversion part of the movie library and routes its errors to the movie player library.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00176C80.gcc.c func_00176D48
void func_00176D48(void) {
    func_00192D50();
    func_00192E78(func_00176D70, 0);
}

/* Passes an error from the picture-conversion part on as an error of the movie player library.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00176C80.gcc.c func_00176D70
void func_00176D70(void *obj, char *msg) {
    func_001798E8(msg);
}

/* Shuts down the picture-conversion part of the movie library.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00176C80.gcc.c func_00176D88
void func_00176D88(void) {
    func_00192E20();
}
