// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > 00347008.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00347008.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define D_004588D8 D_00221550
#define D_00458900 D_00221578
#include "cri/mwsfd.h"
#include "cri/globals_2.h"

int mwsfsfx_CnvPictureStructure(MwsfdHn *hn);
int mwsfsfx_CnvSfxChromaFormat(MwsfdHn *hn);
int mwsfsfx_CnvSfxChromaPos(unsigned int flag);


/* Fills in the picture converter's details for one movie picture from what the decoder reported: frame or field
   layout, colour layout, three size values, and two marks.
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/00347008.c mwsfsfx_SetFrmDetail
void mwsfsfx_SetFrmDetail(MwsfdHn *hn, MwsfsfxFrm *sfx) {
    MwsfsfxFrmInf *out = &sfx->frm;
    MwsfdFrmInf *frm;

    out->fmtA = mwsfsfx_CnvPictureStructure(hn);
    out->fmtB = mwsfsfx_CnvSfxChromaFormat(hn);
    frm = &hn->frm;
    out->w08 = frm->w08;
    out->w0C = frm->w0C;
    out->w10 = frm->w10;
    out->flagA = mwsfsfx_CnvSfxChromaPos(frm->flagA);
    out->flagB = mwsfsfx_CnvSfxChromaPos(frm->flagB);
}


/* Turns the decoder's picture layout number (1 top field, 2 bottom field, 3 whole frame) into the converter's. An
   unknown number is reported as an error and treated as a whole frame.
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/00347008.c func_00347080 (the same bytes as this function, under the donor's name)
int mwsfsfx_CnvPictureStructure(MwsfdHn *hn) {
    int ret = 3;

    switch (hn->frm.fmtA) {
    case 1:
        ret = 1;
        break;
    case 2:
        ret = 2;
        break;
    case 3:
        ret = 3;
        break;
    default:
        MWSFSVM_Error(D_004588D8);
        break;
    }
    return ret;
}


/* Turns the decoder's colour layout number (1, 2 or 3: how finely colour is stored next to brightness) into the
   converter's. An unknown number is reported as an error and treated as 1.
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/00347008.c func_003470F0 (the same bytes as this function, under the donor's name)
int mwsfsfx_CnvSfxChromaFormat(MwsfdHn *hn) {
    int ret = 1;

    switch (hn->frm.fmtB) {
    case 2:
        ret = 2;
        break;
    case 3:
        ret = 3;
        break;
    case 1:
        break;
    default:
        MWSFSVM_Error(D_00458900);
        break;
    }
    return ret;
}

__attribute__((section(".text.mwsfsfx_CnvSfxChromaPos")))
int mwsfsfx_CnvSfxChromaPos(unsigned int flag);
