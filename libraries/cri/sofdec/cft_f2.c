// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > cft_f2.c */
/* CRI CFT picture conversion: the largest alpha value.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cft.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define cft_max_alpha cftlibwork

extern int cft_max_alpha;

/* Gives the place in memory where the largest see-through value is kept. The name speaks of a version text, but the
   code returns that place. CFT_GetMaxAlpha uses it.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/cft.c CFT_GetVersionStr
int *CFT_GetVersionStr(void) {
    return &cft_max_alpha;
}

/* Gives the largest see-through value the colour converter writes (128 is fully solid). The see-through table
   builders and SFX_GetMaxAlpha ask it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/cft.c CFT_GetMaxAlpha
int CFT_GetMaxAlpha(void) {
    return *CFT_GetVersionStr();
}
