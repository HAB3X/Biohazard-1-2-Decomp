// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfxcnv_f2.c */
/* CRI Sofdec effects: the colour adjustment table.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxcnv.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

struct SfxCnvTbl {
    char pad0[40];
    SfxZHn *zhn;
    char pad44[4];
    SfxaHn *ahn;
    char pad52[4];
    unsigned int compo;
    void *table;
};

/* Builds the colour correction table for the half-width-colour layout.
   Name: CRI's, from Monster Hunter's symbol list. sfxcnv_MakeTable calls it when a movie needs this table, before its
   pictures are copied.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfxcnv.c sfxcnv_MakeYuv422ColAdjTbl
void sfxcnv_MakeYuv422ColAdjTbl(SfxCnvTbl *tbl, SfxFrame *frm) {
    CFT_MakeYcc422ColAdjTbl(tbl->table);
}
