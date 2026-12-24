// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00149650.gcc.c */
/* CRI ADXRNA (the ADX renderer): the stream header information; SFA: start-up.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00149650.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define D_00525B38 sfa_init_cnt
#define func_00149678 ADXRNA_SetStmHdInfo
#define func_00149698 SFA_Init
#define func_0015E6C0 PS2RNA_SetStmHdInfo

extern int D_00525B38;         /* how often SFA was started */

int func_0015E6C0(void *rna, char *info);

/* Does nothing.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00149650.gcc.c func_0012C628
void func_0012C628() {
}

/* Hands a sound's header details to the sound output. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00149650.gcc.c func_00149678
int func_00149678(void *rna, char *info) {
    func_0015E6C0(rna, info);
    return 0;
}

/* Counts one more user of a part of the movie library and returns the count.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00149650.gcc.c func_00149698
int func_00149698() {
    return ++D_00525B38;
}
