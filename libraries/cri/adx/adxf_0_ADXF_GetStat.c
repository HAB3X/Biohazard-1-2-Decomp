// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_GetStat.c */
/* CRI ADXF: the state of a file.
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
extern char D_0021BE90[];

/* Gives an open file's state: stopped, reading, read finished or failed; -3 with an error report when no file is
   given.
   The game asks it again and again while it waits for a file to load (read_whole_file, read_partition_file,
   select_room_archive).
   Name: from the game's own text ("'adxf' is NULL.(ADXF_GetStat)").
   How the games differ: File 2 also has its own copy in adxf_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_GetStat
int ADXF_GetStat(AdxfHandle *adxf) {
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_0021BE90 /* "E9040832:'adxf' is NULL.(ADXF_GetStat)" */);
        return -3;
    }
    return adxf->stat;
}
