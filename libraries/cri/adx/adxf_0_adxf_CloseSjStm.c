// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_adxf_CloseSjStm.c */
/* CRI ADXF: freeing the stream joint of a read.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define adxf_dcache_sw adxf_ocbi_fg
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

extern int adxf_dcache_sw;

/* Frees the temporary pipe a memory read made. A pipe the caller supplied is left alone.
   ADXF_Stop and adxf_ExecOne call it when a read ends.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c adxf_CloseSjStm
void adxf_CloseSjStm(AdxfHandle *adxf) {
    SfdSj *sj;
    if (adxf->sj != 0 && adxf->sjflag == 0) {
        if (adxf_dcache_sw == 1) {
            ADXF_Ocbi(adxf->buf, adxf->bsize);
        }
        sj = adxf->sj;
        adxf->sj = 0;
        sj->vtbl->destroy(sj);
    }
}
