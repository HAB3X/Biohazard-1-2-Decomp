// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00145A80.gcc_9.c */
/* CRI Sofdec player (MWSFD): the colour conversion switch.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Sets the movie player's colour conversion setting (CCIR: the TV standard for the range of brightness and colour
   values) through the picture converter (SFX_SetCcirFx). What each value of the setting does is not known yet. Nothing
   in the game calls it. In: `value`, the setting.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38 (the same bytes as this function, under the donor's name)
void MWSFD_SetCcirFx(int value) {
    SFX_SetCcirFx(value);
}
