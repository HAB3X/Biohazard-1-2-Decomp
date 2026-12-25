// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_ExecServer.c */
/* CRI ADXF: the server.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxf.h"
#include "cri/adxstm.h"
#include "cri/adxcrs.h"

#define ADXF_HANDLE_COUNT 16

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

extern AdxfHandle adxf_obj[ADXF_HANDLE_COUNT];

void adxf_ExecOne(AdxfHandle *adxf);

/* Does one round of work for every open file, with the library's lock held.
   The library's file round runs it (ADXT_ExecFsSvr), up to 60 times a second while files are read.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_ExecServer
void ADXF_ExecServer(void) {
    AdxfHandle *adxf;
    int i;
    ADXCRS_Lock();
    adxf = adxf_obj;
    for (i = ADXF_HANDLE_COUNT - 1; i >= 0; i--, adxf++) {
        if (adxf->used == 1) {
            adxf_ExecOne(adxf);
        }
    }
    ADXCRS_Unlock();
}
