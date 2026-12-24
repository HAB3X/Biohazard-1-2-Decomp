// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > unidentified > func_002BB358_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BB358.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
typedef struct {
    int pad[10];
    unsigned short pad2;
    unsigned short num;
    unsigned short den;
    unsigned short pad3;
    int rest[(0x184 - 0x30) / 4];
} Rec2BB358;

extern Rec2BB358 D_00216018[];
extern int func_001873D0(int, int);

/* Says whether a memory card block lies in a part of the card marked as faulty. In: `i`, the card slot; `x`, the
   block. Out: func_001873D0's answer for the erase-block that holds it.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_00187418.c func_00187418
int func_00187418(int i, int x) {
    Rec2BB358* r = &D_00216018[i];
    return func_001873D0(i, x * r->num / r->den);
}
