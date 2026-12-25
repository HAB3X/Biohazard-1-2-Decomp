// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_adxf_ChkPrmGfr.c */
/* CRI ADXF: checking an archive and a file number.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxf.h"
#include "cri/adxerrs.h"

struct AdxfPtInfo {
    AdxfPtInfo *next;
    int size;
    int nfile;
    unsigned short nentry;
    signed char type;

    signed char rev;
    char fname[256];
    void *curdir;
    int base;
    unsigned int top;
};

extern AdxfPtInfo *adxf_ptinfo[256];
/* Error messages: each D_ number is the place in the program's data where one message sits (no name given
   yet); the message itself is quoted where it is used. */
extern char D_0021BEB8[];
extern char D_0021BEE0[];

/* Checks an archive number and a file number before a look-up: the archive must be loaded (numbers 0 to 255) and the
   file within it. Out: 0, or -3 after an error report.
   ADXF_GetFnameRangeEx checks with it first.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c adxf_ChkPrmGfr
int adxf_ChkPrmGfr(unsigned int ptid, int flid) {
    AdxfPtInfo *ptinfo;

    if (ptid >= 256) {
        ADXERR_CallErrFunc1(D_0021BEB8 /* "E9040828:'ptid' is range outside." */);
        return -3;
    }
    ptinfo = adxf_ptinfo[ptid];
    if (ptinfo == 0) {
        ADXERR_CallErrFunc1(D_0021BEB8 /* "E9040828:'ptid' is range outside." */);
        return -3;
    }
    if (flid < 0 || flid >= ptinfo->nfile) {
        ADXERR_CallErrFunc1(D_0021BEE0 /* "E9040828:'flid' is range outside." */);
        return -3;
    }
    return 0;
}
