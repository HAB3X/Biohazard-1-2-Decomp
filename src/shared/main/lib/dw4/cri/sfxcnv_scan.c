// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxcnv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfx_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfx.h"

typedef struct SfxCnvHn {
    int pad0;
    int format;
} SfxCnvHn;

extern struct SfxCnvTbl {
    char pad0[40];
    SfxZHn *zhn;
    char pad44[4];        
    SfxaHn *ahn;          
    char pad52[4];
    unsigned int compo;
    void *table;
};

void sfxcnv_MakeTable(SfxCnvTbl *tbl, SfxFrame *frm, unsigned int compo);

void sfxcnv_MakeZTbl(SfxCnvTbl *tbl, SfxFrame *frm);
void SFXCNV_MakeCcirFromY(unsigned char *t);
void sfxcnv_MakeCcirTbl(SfxCnvTbl *tbl, SfxFrame *frm);
void sfxcnv_MakeAlpLumiTbl(SfxCnvTbl *tbl, SfxFrame *frm);
void sfxcnv_MakeAlp3110Tbl(SfxCnvTbl *tbl, SfxFrame *frm);
void sfxcnv_MakeAlp3Tbl(SfxCnvTbl *tbl, SfxFrame *frm);
void sfxcnv_MakeColAdjTbl(SfxCnvTbl *tbl, SfxFrame *frm);
void sfxcnv_MakeYuv422ColAdjTbl(SfxCnvTbl *tbl, SfxFrame *frm);
int sfxcnv_IsNeedUpdateTbl(SfxCnvTbl *tbl, unsigned int compo);

int sfxcnv_IsCnvUpHalf(SfxCnvHn *hn);

int SFX_DecideTableAlph3(void *hn, int compo);

void SFX_MakeTable(SfxCnvTbl *tbl, SfxFrame *frm, unsigned int compo);

void sfxcnv_MakeTable(SfxCnvTbl *tbl, SfxFrame *frm, unsigned int compo);

int sfxcnv_IsNeedUpdateTbl(SfxCnvTbl *tbl, unsigned int compo);

void sfxcnv_MakeZTbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeCcirTbl(SfxCnvTbl *tbl, SfxFrame *frm);

void SFXCNV_MakeCcirFromY(unsigned char *t);


// src: DW4 src/cri/sfxcnv.c sfxcnv_MakeAlpLumiTbl
void sfxcnv_MakeAlpLumiTbl(SfxCnvTbl *tbl, SfxFrame *frm) {
    SFXA_MakeAlpLumiTbl(tbl->ahn, frm->fno, tbl->table);
}

void sfxcnv_MakeAlp3110Tbl(SfxCnvTbl *tbl, SfxFrame *frm);


// src: DW4 src/cri/sfxcnv.c sfxcnv_MakeAlp3Tbl
void sfxcnv_MakeAlp3Tbl(SfxCnvTbl *tbl, SfxFrame *frm) {
    SFXA_MakeAlp3Tbl(tbl->ahn, frm->fno, tbl->table);
}

void sfxcnv_MakeColAdjTbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeYuv422ColAdjTbl(SfxCnvTbl *tbl, SfxFrame *frm);

void SFX_MakeTblZ16(SfxCnvTbl *tbl, SfxFrame *frm);

void SFX_MakeTblZ32(SfxCnvTbl *tbl, SfxFrame *frm);

int SFXINF_GetStmInf(SfxFrame *frm, char *tag);
