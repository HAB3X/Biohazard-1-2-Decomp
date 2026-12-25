// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00173C60.gcc.c */
/* CRI Sofdec player (MWSFD): its work area.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/sofdec/obj_00173C60.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

MwsfdWork mwsfd_libwork = {0};

/* Gives the movie player library's work record: its settings and its 8 players. The movie player's own code asks for it
   whenever it needs a library-wide setting, for example when it makes a player or checks a pause
   (mwsfcre_IsOkUsrMalloc, MWSFD_SetPauseBdr).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/sofdec/obj_00173C60.gcc.c func_00173FF8 (the same bytes as this function, under the donor's name)
MwsfdWork *MWSFLIB_GetLibWorkPtr(void) {
    return &mwsfd_libwork;
}
