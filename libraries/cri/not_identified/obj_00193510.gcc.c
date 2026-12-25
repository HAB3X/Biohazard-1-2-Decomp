// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00193510.gcc.c */
/* CRI SFX: ending its user data part (SUD).
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00193510.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

void SUD_Finish(void);

/* Shuts down SUD, the picture converter's helper for the movie's user data (SUD_Finish). Runs when the picture
   converter shuts down (SFX_Finish), when the game shuts its movie player down after a movie.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00193510.gcc.c func_00193618 (the same bytes as this function, under the donor's name)
void SFXSUD_Finish() {
    SUD_Finish();
}
