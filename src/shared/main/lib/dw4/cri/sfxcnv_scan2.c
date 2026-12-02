// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxcnv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define SFXLIB_Error func_0017CF08
#define sfxcnv_IsNeedUpdateTbl func_0017C448
#define sfxcnv_MakeAlp3110Tbl func_0017C610
#define sfxcnv_MakeAlp3Tbl func_0017C630
#define sfxcnv_MakeAlpLumiTbl func_0017C520
#define sfxcnv_MakeCcirTbl func_0017C540
#define sfxcnv_MakeColAdjTbl func_0017C650
#define sfxcnv_MakeYuv422ColAdjTbl func_0017C668
#define sfxcnv_MakeZTbl func_0017C500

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


// src: DW4 src/cri/sfxcnv.c sfxcnv_MakeTable
void sfxcnv_MakeTable(SfxCnvTbl *tbl, SfxFrame *frm, unsigned int compo) {
    if (sfxcnv_IsNeedUpdateTbl(tbl, compo) != 1)
        return;
    tbl->compo = compo;
    switch (compo) {
    case 11:
    case 13:
        sfxcnv_MakeZTbl(tbl, frm);
        return;
    case 2:
        sfxcnv_MakeAlpLumiTbl(tbl, frm);
        return;
    case 4:
        sfxcnv_MakeAlp3110Tbl(tbl, frm);
        return;
    case 5:
        sfxcnv_MakeAlp3Tbl(tbl, frm);
        return;
    case 21:
        sfxcnv_MakeColAdjTbl(tbl, frm);
        return;
    case 22:
        sfxcnv_MakeYuv422ColAdjTbl(tbl, frm);
        return;
    case 1:
        sfxcnv_MakeCcirTbl(tbl, frm);
        return;
    case 0:
    case 100:
    default:
        SFXLIB_Error(tbl, frm, "E201311: sfxcnv_MakeTable : compo is not support.");
        return;
    }
}

int sfxcnv_IsNeedUpdateTbl(SfxCnvTbl *tbl, unsigned int compo);

void sfxcnv_MakeZTbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeCcirTbl(SfxCnvTbl *tbl, SfxFrame *frm);

void SFXCNV_MakeCcirFromY(unsigned char *t);

void sfxcnv_MakeAlpLumiTbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeAlp3110Tbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeAlp3Tbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeColAdjTbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeYuv422ColAdjTbl(SfxCnvTbl *tbl, SfxFrame *frm);

void SFX_MakeTblZ16(SfxCnvTbl *tbl, SfxFrame *frm);

void SFX_MakeTblZ32(SfxCnvTbl *tbl, SfxFrame *frm);

int SFXINF_GetStmInf(SfxFrame *frm, char *tag);
