// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00173C60.gcc.c */
/* CRI Sofdec player (MWSFD): its work area.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/sofdec/obj_00173C60.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define D_0053D7D0 mwsfd_libwork
#define func_00173FF8 MWSFLIB_GetLibWorkPtr
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

MwsfdWork D_0053D7D0 = {0};

/* Gives the movie player library's work record: its settings and its 8 players.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/sofdec/obj_00173C60.gcc.c func_00173FF8
MwsfdWork *func_00173FF8(void) {
    return &D_0053D7D0;
}
