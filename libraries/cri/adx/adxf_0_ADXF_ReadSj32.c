// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_ReadSj32.c */
/* CRI ADXF: reading into a stream joint.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA).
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
   yet); the message is written out here and quoted again where it is used. */
const char D_0021BB70[] = "E9040811:'adxf' is NULL.(ADXF_ReadSj32)";
const char D_0021BB98[] = "E9040812:'nsct'is negative.(ADXF_ReadSj32)";
const char D_0021BBC8[] = "E9040813:'sj'is NULL.(ADXF_ReadSj32)";

int adxf_read_sj32(AdxfHandle *adxf, int nsct, SfdSj *sj);

/* Starts reading blocks of an open file into a pipe the caller supplies. In: `adxf`; `nsct`, how many blocks; `sj`,
   the pipe. Out: how many blocks will come; 0 while another read is going on; -3 for a missing value or a negative
   block count.
   ADXF_ReadSj passes its work on to it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_ReadSj32
int ADXF_ReadSj32(AdxfHandle *adxf, int nsct, SfdSj *sj) {
    int count;
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_0021BB70 /* "E9040811:'adxf' is NULL.(ADXF_ReadSj32)" */);
        return -3;
    }
    if (nsct < 0) {
        ADXERR_CallErrFunc1(D_0021BB98 /* "E9040812:'nsct'is negative.(ADXF_ReadSj32)" */);
        return -3;
    }
    if (sj == 0) {
        ADXERR_CallErrFunc1(D_0021BBC8 /* "E9040813:'sj'is NULL.(ADXF_ReadSj32)" */);
        return -3;
    }
    if (adxf->stat == 2) {
        return 0;
    }
    count = adxf_read_sj32(adxf, nsct, sj);
    adxf->sjflag = 1;
    return count;
}
