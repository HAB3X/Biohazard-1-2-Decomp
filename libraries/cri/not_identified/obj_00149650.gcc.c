// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00149650.gcc.c */
/* CRI ADXRNA (the ADX renderer): the stream header information; SFA: start-up.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00149650.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern int sfa_init_cnt;         /* how often SFA was started */

int PS2RNA_SetStmHdInfo(void *rna, char *info);

/* An empty function of CRI's ADX sound library, kept so the code that calls it still links. What it stood for is
   not known yet: the donor's name for it is only its address.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00149650.gcc.c func_0012C628
void func_0012C628() {
}

/* Hands a sound's header details to the sound output. Out: 0.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00149650.gcc.c func_00149678 (the same bytes as this function, under the donor's name)
int ADXRNA_SetStmHdInfo(void *rna, char *info) {
    PS2RNA_SetStmHdInfo(rna, info);
    return 0;
}

/* Counts one more user of a part of the movie library and returns the count.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00149650.gcc.c func_00149698 (the same bytes as this function, under the donor's name)
int SFA_Init() {
    return ++sfa_init_cnt;
}
