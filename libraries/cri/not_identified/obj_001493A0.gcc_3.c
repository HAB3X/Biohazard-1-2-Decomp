// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001493A0.gcc_3.c */
/* CRI Sofdec player (an empty seamless start) and MPS: the kind of a start code.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001493A0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

int MPSDEL_CheckDelim(unsigned char *p);

/* Does nothing: a step of starting the next movie file in seamless playback (one movie straight after another),
   empty in this version.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A0 (the same bytes as this function, under the donor's name)
void MWSFSEE_StartFnameSub2() {
}

/* Says which kind of start code (the 4-byte mark before each piece of movie data) `p` points at, by passing
   straight on to MPSDEL_CheckDelim. Out: the kind's number.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A8 (the same bytes as this function, under the donor's name)
int MPS_GetStartCodeKind(unsigned char *p) {
    return MPSDEL_CheckDelim(p);
}
