// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002BB8C8_f2.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/func_002BB8C8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define _sceMcCoreDeleteSocket func_001886F0
typedef struct { int used; int sock; int pad[7]; } Sock;  /* Outbreak's socket entry is 0x24 bytes (the donor's 0x1C) */
extern Sock D_0027D048[];
extern int func_001886C0(int);
extern int sceDbcDeleteSocket(int);

/* Closes one of the memory card library's two connections and frees its record. In: `i`, which record. Out: 1 when
   closed, 0 when the record was not in use.
   sceMc2DeleteSocket calls it when the game closes its card connections.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BB8C8.c _sceMcCoreDeleteSocket (with Outbreak's socket entry size)
int _sceMcCoreDeleteSocket(int i) {
    if (func_001886C0(i) == 0) return 0;
    sceDbcDeleteSocket(D_0027D048[i].sock);
    D_0027D048[i].used = 0;
    return 1;
}
