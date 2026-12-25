// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001493A0.gcc_3.c */
/* CRI Sofdec player (an empty seamless start) and MPS: the kind of a start code.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001493A0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

int MPSDEL_CheckDelim(unsigned char *p);

/* Does nothing: a step of starting the next movie file in seamless playback (one movie straight after another), empty
   in this version. Runs when a movie file is started (mwSfdStartFnameSub).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A0 (the same bytes as this function, under the donor's name)
void MWSFSEE_StartFnameSub2() {
}

/* Says which kind of marker (the 4 bytes 0, 0, 1 and a kind byte that start each header of movie data) `p` points at,
   by passing straight on to MPSDEL_CheckDelim. Runs while a movie plays, when the movie decoder looks for the next
   header (sfmps_ChkSupply, sfmps_SkipNext) and when it looks a movie file over first. Out: the kind's code (see
   MPSDEL_CheckDelim).
   Name: worked out from what it does (Monster Hunter's symbol table has MPS_CheckDelim at the matching place, but its
   code was not compared with ours).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A8 (the same bytes as this function, under the donor's name)
int MPS_GetStartCodeKind(unsigned char *p) {
    return MPSDEL_CheckDelim(p);
}
