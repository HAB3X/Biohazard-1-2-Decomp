// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_adxf_ChkPrmPt.c */
/* CRI ADXF: checking the arguments of a load.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxf.h"
#include "cri/adxerrs.h"

extern char D_0021B8E8[];
extern char D_0021B920[];

/* Checks an archive number (0 to 255) and that memory for its table was given. Out: 0, or -3 after an error report.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c adxf_ChkPrmPt
int adxf_ChkPrmPt(unsigned int ptid, AdxfPtInfo *ptinfo) {
    if (ptid >= 256) {
        ADXERR_CallErrFunc1(D_0021B8E8 /* "E9040801:partition ID is range outside.(adxf_ChkPrmPt)" */);
        return -3;
    }
    if (ptinfo == 0) {
        ADXERR_CallErrFunc1(D_0021B920 /* "E9040802:'ptinfo' is NULL.(adxf_ChkPrmPt)" */);
        return -3;
    }
    return 0;
}
