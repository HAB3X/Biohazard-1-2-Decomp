// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00193510.gcc.c */
/* CRI SFX: ending its user data part (SUD).
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00193510.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_001623D0 SUD_Finish
#define func_00193618 SFXSUD_Finish

void func_001623D0(void);

/* Shuts down the movie library's user-data part.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00193510.gcc.c func_00193618
void func_00193618() {
    func_001623D0();
}
