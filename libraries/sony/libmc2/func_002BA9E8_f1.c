// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BA9E8_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BA9E8.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

typedef struct { int a; int b; int s; int c; char d[0x2000]; } R;
extern R D_00269580[];

/* Marks both cards' "waiting to be written" stores as empty. Runs when the library starts. Out: 1.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BA9E8.c _sceMcpInit
int _sceMcpInit(void) {
    int i;
    for (i = 0; i < 2; i++) {
        D_00269580[i].a = -1;
        D_00269580[i].c = 0;
    }
    return 1;
}
