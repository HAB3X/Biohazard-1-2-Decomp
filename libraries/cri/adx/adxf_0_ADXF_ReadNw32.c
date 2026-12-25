// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_ReadNw32.c */
/* CRI ADXF: reading into a buffer.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define adxf_dcache_sw adxf_ocbi_fg
#include "cri/cri_adxf.h"
#include "cri/adxstm.h"
#include "cri/adxcrs.h"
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

extern int adxf_dcache_sw;
/* Error messages: each D_ number is the place in the program's data where one message sits (no name given
   yet); the message is written out here and quoted again where it is used. */
const char D_0021BBF0[] = "E9040816:'adxf' is NULL.(ADXF_ReadNw32)";
const char D_0021BC18[] = "E9040817:'nsct' is negative.(ADXF_ReadNw32)";
const char D_0021BC48[] = "E9040818:'buf' is NULL.(ADXF_ReadNw32)";
const char D_0021BC70[] = "E9040821:'sj' must be NULL.(ADXF_ReadNw32)";

void adxf_SetCmdHstry(int id, int kind, int prm0, int prm1, int prm2);
int adxf_read_sj32(AdxfHandle *adxf, int nsct, SfdSj *sj);

/* Starts reading blocks of an open file into memory and returns at once. A temporary ring pipe is made over the
   memory for the disc reader to fill. In: `adxf`, the file; `nsct`, how many blocks; `buf`. Out: how many blocks
   will come; 0 while another read is going on; a negative error.
   ADXF_ReadNw passes its work on to it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_ReadNw32
int ADXF_ReadNw32(AdxfHandle *adxf, int nsct, void *buf) {
    SfdSj *sj;
    int size;
    int ret;
    adxf_SetCmdHstry(4, 0, (int)adxf, nsct, (int)buf);
    /* Step 1. Check the file, the count and the memory; refuse while a read is going on or a pipe is still attached. */
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_0021BBF0 /* "E9040816:'adxf' is NULL.(ADXF_ReadNw32)" */);
        return -3;
    }
    if (nsct < 0) {
        ADXERR_CallErrFunc1(D_0021BC18 /* "E9040817:'nsct' is negative.(ADXF_ReadNw32)" */);
        return -3;
    }
    if (buf == 0) {
        ADXERR_CallErrFunc1(D_0021BC48 /* "E9040818:'buf' is NULL.(ADXF_ReadNw32)" */);
        return -3;
    }
    if (adxf->stat == 2) {
        return 0;
    }
    if (adxf->sj != 0) {
        ADXERR_CallErrFunc1(D_0021BC70 /* "E9040821:'sj' must be NULL.(ADXF_ReadNw32)" */);
        return -1;
    }
    /* Step 2. Make the pipe over the memory and note it in the file's record. */
    size = nsct << 11; /* the blocks times 2,048, the bytes in a disc block */
    sj = SJRBF_Create(buf, size, 0);
    if (sj == 0) {
        return -2;
    }
    ADXCRS_Lock();
    adxf->buf = buf;
    adxf->sj = sj;
    adxf->bsize = size;
    if (adxf_dcache_sw == 1) {
        ADXF_Ocbi(buf, size);
    }
    ADXCRS_Unlock();
    /* Step 3. Start the read. If it does not start, take the pipe away again. */
    ret = adxf_read_sj32(adxf, nsct, adxf->sj);
    if (ret <= 0) {
        ADXCRS_Lock();
        if (adxf->sj != 0) {
            adxf->sj->vtbl->destroy(adxf->sj);
            adxf->sj = 0;
        }
        ADXCRS_Unlock();
    }
    adxf->sjflag = 0;
    adxf_SetCmdHstry(4, 1, (int)adxf, nsct, (int)buf);
    return ret;
}
