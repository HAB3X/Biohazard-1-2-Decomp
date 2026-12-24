// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfxcnv_scan2.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxcnv.c.
   The functions below compile to the same bytes as Outbreak's.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/sfx_ob.h" /* Outbreak's layout */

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
void sfxcnv_MakeZ16Tbl(void *sfx, void *frm);
void sfxcnv_MakeZ32Tbl(void *sfx, void *frm);
void sfxcnv_MakeAlpLumiTbl(SfxCnvTbl *tbl, SfxFrame *frm);
void sfxcnv_MakeAlp3Tbl(SfxCnvTbl *tbl, SfxFrame *frm);
void sfxcnv_MakeColAdjTbl(SfxCnvTbl *tbl, SfxFrame *frm);
void sfxcnv_MakeYuv422ColAdjTbl(SfxCnvTbl *tbl, SfxFrame *frm);
void sfxcnv_MakeAlpFull(SfxCnvTbl *tbl, SfxFrame *frm);
int sfxcnv_IsNeedUpdateTbl(SfxCnvTbl *tbl, unsigned int compo);

/* Builds the table a conversion needs, if it has to be built again, by the kind of conversion: 16-bit or 32-bit
   depth, see-through by brightness, three-level see-through, colour correction (two layouts), or fully solid. Other
   kinds are reported as not supported.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxcnv.c sfxcnv_MakeTable
void sfxcnv_MakeTable(SfxCnvTbl *tbl, SfxFrame *frm, unsigned int compo) {
    if (sfxcnv_IsNeedUpdateTbl(tbl, compo) != 1)
        return;
    tbl->compo = compo;
    switch (compo) {
    case 11:
        sfxcnv_MakeZ16Tbl(tbl, frm);
        return;
    case 13:
        sfxcnv_MakeZ32Tbl(tbl, frm);
        return;
    case 2:
        sfxcnv_MakeAlpLumiTbl(tbl, frm);
        return;
    case 3:
        sfxcnv_MakeAlp3Tbl(tbl, frm);
        return;
    case 21:
        sfxcnv_MakeColAdjTbl(tbl, frm);
        return;
    case 22:
        sfxcnv_MakeYuv422ColAdjTbl(tbl, frm);
        return;
    case 1:
        sfxcnv_MakeAlpFull(tbl, frm);
        return;
    case 0:
    case 4:
    case 5:
    case 100:
    default:
        SFXLIB_Error(tbl, frm, "E201311: sfxcnv_MakeTable : compo is not support.");
        return;
    }
}

/* Says whether a conversion's table has to be built again: always for a new kind of table, never for the game's own
   table or for kinds that do not change, and for see-through by brightness only when its settings have changed.
   Games: Both games.
   Versions: Japanese. */
int sfxcnv_IsNeedUpdateTbl(SfxCnvTbl *tbl, unsigned int compo) {
    int need = 1;

    if (tbl->compo == 100) {
        return 0;
    }
    if (tbl->compo == compo) {
        switch (compo) {
        case 0:
        case 11:
        case 12:
        case 13:
            break;
        case 1:
            need = 0;
            break;
        case 2:
            if (SFXA_IsNeedUpdateLumiTbl(tbl->ahn) != 1) {
                need = 0;
            }
            break;
        case 3:
        case 21:
        case 22:
            need = 0;
            break;
        case 100:
            break;
        }
    }
    return need;
}

void SFXZ_MakeCnvZ16Tbl(int a, int b, int c);
void SFXZ_MakeCnvZ32Tbl(int a, int b, int c);

/* Builds the 16-bit depth table for the picture being converted.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_MakeZ16Tbl(void *sfx, void *frm) {
    SFXZ_MakeCnvZ16Tbl(*(int *)((char *)sfx + 0x24), *(int *)((char *)frm + 0x4C), *(int *)((char *)sfx + 0x3C));
}

/* Builds the 32-bit depth table for the picture being converted.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_MakeZ32Tbl(void *sfx, void *frm) {
    SFXZ_MakeCnvZ32Tbl(*(int *)((char *)sfx + 0x24), *(int *)((char *)frm + 0x4C), *(int *)((char *)sfx + 0x3C));
}

extern char D_00222B20[]; /* the invalid-component-mode message */

/* Says whether only half the picture's height is real picture, because the other half carries a mask or depth (modes
   0x21 and 0x101). An unknown mode is reported as an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxcnv.c sfxcnv_IsCnvUpHalf
int sfxcnv_IsCnvUpHalf(SfxHn *hn) {
    switch (hn->compo) {
    case 4097:
        return 0;
    case 33:
    case 257:
        return 1;
    case 17:
    case 49:
    case 65:
    case 241:
        break;
    default:
        SFXLIB_Error(0, 0, D_00222B20);
        break;
    }
    return 0;
}
