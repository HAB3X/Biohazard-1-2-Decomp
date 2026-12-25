// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfxcnv_scan.c */
/* CRI SFX: making the alpha tables of a conversion.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxcnv.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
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

/* Builds the see-through-by-brightness table for a conversion.
   Name: CRI's, from Monster Hunter's symbol list. sfxcnv_MakeTable calls it when a movie needs this table, before its
   pictures are copied.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxcnv.c sfxcnv_MakeAlpLumiTbl
void sfxcnv_MakeAlpLumiTbl(SfxCnvTbl *tbl, SfxFrame *frm) {
    SFXA_MakeAlpLumiTbl(tbl->ahn, frm->fno, tbl->table);
}

/* Builds the three-level see-through table for a conversion.
   Name: CRI's, from Monster Hunter's symbol list. sfxcnv_MakeTable calls it when a movie needs this table, before its
   pictures are copied.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxcnv.c sfxcnv_MakeAlp3Tbl
void sfxcnv_MakeAlp3Tbl(SfxCnvTbl *tbl, SfxFrame *frm) {
    SFXA_MakeAlp3Tbl(tbl->ahn, frm->fno, tbl->table);
}
