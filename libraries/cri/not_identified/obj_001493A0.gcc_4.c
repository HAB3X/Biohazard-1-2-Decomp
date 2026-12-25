// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001493A0.gcc_4.c */
/* CRI Sofdec player: the supply check of seamless playback.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001493A0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Does nothing: the check that seamless playback (one movie straight after another) has its next file ready, empty in
   this version. Runs while a movie plays, each round of the movie player's work (mwSfdExecDecSvrHndl).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A0 (the same bytes as this function, under the donor's name)
void MWSFSEE_ChkSupply() {
}
