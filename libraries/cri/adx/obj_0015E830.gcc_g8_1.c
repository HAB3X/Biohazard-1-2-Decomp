// cc: ee-gcc2.96 -O2 -G8
/* BOTH GAMES | libraries > cri > adx > obj_0015E830.gcc_g8_1.c */
/* CRI PS2RNA: the PCM type and the playing time.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/sj/obj_0015E830.gcc_g8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern char D_0021F4F0[];      /* "PS2RNA_SetPcmType: not implemented\n" */

int scePrintf(const char *fmt, ...);

/* A stand-in for a function this console's sound output does not have (it would set the kind of plain, unpacked sound):
   it only prints "PS2RNA_SetPcmType: not implemented" on the debug console, for developers. No code in either game
   calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/sj/obj_0015E830.gcc_g8.c MWSFLIB_SetErrCode (the same bytes as this function, under the donor's name)
void PS2RNA_SetPcmType() {
    scePrintf(D_0021F4F0);
}

/* Would give a sound output's playing time. On this console it always answers 0 at 48,000 values a second; the sound
   player keeps its own time from the sound values it has played (ADXT_GetTime). ADXRNA_GetTime calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/sj/obj_0015E830.gcc_g8.c PS2RNA_GetTime
void PS2RNA_GetTime(void *rna, int *ncount, int *tscale) {
    *ncount = 0;
    *tscale = 48000;
}
