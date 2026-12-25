// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_Seek.c */
/* CRI ADXF: moving the read position.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxf.h"
#include "cri/adxstm.h"
#include "cri/adxerrs.h"

struct AdxfHandle {
    signed char used;
    signed char stat;
    signed char sjflag;
    signed char stopnw;
    AdxStmObj *stm;
    SfdSj *sj;
    int fsize_sct;
    int fsize_byte;
    int ofst;
    int rqsct_ofst;
    int rqsct;
    int rdsct;
    void *buf;
    int bsize;
    int rqrdsct;
    int skpsct;
    void *dir;
    const char *fname;
    int stm_ofst;
    int stm_nsct;
};

/* Error messages: each D_ number is the place in the program's data where one message sits (no name given
   yet); the message itself is quoted where it is used. */
extern char D_0021BD88[];
extern char D_0021BDB0[];

void adxf_SetCmdHstry(int id, int kind, int prm0, int prm1, int prm2);

/* Moves an open file's read position, counted in blocks. A read still going on is stopped first. In: `adxf`; `ofst`;
   `whence`, what the offset counts from: 0 the start, 1 the present position, 2 the end. Out: the new position, kept
   within the file; -3 with an error report for a missing file or a bad `whence`.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_Seek
int ADXF_Seek(AdxfHandle *adxf, int ofst, int whence) {
    adxf_SetCmdHstry(6, 0, (int)adxf, ofst, whence);
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_0021BD88 /* "E9040825:'adxf' is NULL.(ADXF_Seek)" */);
        return -3;
    }
    if (adxf->stat == 2) {
        ADXF_Stop(adxf);
    }
    if (whence == 0) {
        adxf->ofst = ofst;
    } else if (whence == 1) {
        adxf->ofst = adxf->ofst + ofst;
    } else if (whence == 2) {
        adxf->ofst = adxf->fsize_sct + ofst;
    } else {
        ADXERR_CallErrFunc1(D_0021BDB0 /* "E9040826:'type' is illigal.(ADXF_Seek)" */);
        return -3;
    }
    if (adxf->ofst < 0) {
        adxf->ofst = 0;
    } else if (adxf->fsize_sct < adxf->ofst) {
        adxf->ofst = adxf->fsize_sct;
    }
    adxf_SetCmdHstry(6, 1, (int)adxf, ofst, whence);
    return adxf->ofst;
}
