// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxcnv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/sfx.h"

typedef struct SfxCnvHn {
    int pad0;
    int format;
} SfxCnvHn;

extern struct SfxCnvTbl {
    char pad0[40];
    SfxZHn *zhn;
    char pad44[8];
    SfxaHn *ahn;
    char pad56[4];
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


// src: DW4 src/cri/sfxcnv.c SFXCNV_MakeCcirFromY
void SFXCNV_MakeCcirFromY(unsigned char *t) {
    int i;
    for (i = 0; i < 16; i++) {
        t[i] = 0;
    }
    for (i = 16; i < 236; i++) {
        t[i] = (unsigned int)((float)(i - 16) * 0.582f);
    }
    for (i = 236; i < 256; i++) {
        t[i] = 0x80;
    }
}

void sfxcnv_MakeAlpLumiTbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeAlp3110Tbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeAlp3Tbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeColAdjTbl(SfxCnvTbl *tbl, SfxFrame *frm);

void sfxcnv_MakeYuv422ColAdjTbl(SfxCnvTbl *tbl, SfxFrame *frm);

void SFX_MakeTblZ16(SfxCnvTbl *tbl, SfxFrame *frm);

void SFX_MakeTblZ32(SfxCnvTbl *tbl, SfxFrame *frm);

int SFXINF_GetStmInf(SfxFrame *frm, char *tag);
