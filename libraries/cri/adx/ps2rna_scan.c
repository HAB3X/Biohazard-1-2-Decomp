// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > ps2rna_scan.c */
/* CRI ADX renderer (PS2RNA): an empty call.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/ps2rna.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Would push out the sound waiting in a sound output; this console's output has nothing to push, so it does nothing. It
   is kept so the library's list of sound-output functions is complete. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/ps2rna.c PS2RNA_Flush
void PS2RNA_Flush(void) {
}
