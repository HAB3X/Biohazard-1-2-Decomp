// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_adxf_ExecOne.c */
/* CRI ADXF: the server step of one file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxf.h"
#include "cri/adxstm.h"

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

void adxf_CloseSjStm(AdxfHandle *adxf);

/* Does one round of work for an open file: takes over the state of its disc reader, counts the blocks read so far,
   and tidies up when the read has ended or failed. A "stop without waiting" request is finished off here once the
   reader has stopped.
   ADXF_ExecServer runs it for each open file in every file round.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c adxf_ExecOne
void adxf_ExecOne(AdxfHandle *adxf) {
    int req;
    int st;
    int n;

    if (adxf->stat == 2) {
        adxf->stat = ADXSTM_GetStat(adxf->stm);
        n = ADXSTM_Tell(adxf->stm) - adxf->ofst;
        adxf->rdsct = n;
        if (adxf->stat == 3 || adxf->stat == 4) {
            adxf->ofst += n;
            adxf_CloseSjStm(adxf);
        }
    }
    req = adxf->stopnw;
    if (req == 1) {
        st = ADXSTM_GetStat(adxf->stm);
        if (st == req) {
            adxf->rdsct = ADXSTM_Tell(adxf->stm) - adxf->ofst;
            adxf_CloseSjStm(adxf);
            adxf->stat = st;
            adxf->stopnw = 0;
        }
    }
}
