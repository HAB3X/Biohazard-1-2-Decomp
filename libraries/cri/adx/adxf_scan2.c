// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_scan2.c */
/* CRI ADXF: the size of a file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */
#include "cri/cri_adxf.h"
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
extern char D_0021BE00[];

/* Gives an open file's size in whole 2,048-byte blocks. When the size is not known yet, the file is opened first to
   find it. Out: the size; -3 without a file (reported); -5 when the file cannot be opened or the size is not
   believable.
   The game asks it each file's size before it reads the file (read_whole_file, read_partition_file, select_room_archive
   and others).
   Name: from the game's own text ("'adxf' is NULL.(ADXF_GetFsizeSct)").
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_GetFsizeSct
int ADXF_GetFsizeSct(AdxfHandle *adxf) {
    int sct;

    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_0021BE00 /* "E9040828:'adxf' is NULL.(ADXF_GetFsizeSct)" */);
        return -3;
    }
    if (adxf->fsize_sct > 0xFFFFE) {
        ADXSTM_OpenCvfs(adxf->stm);
        if (ADXSTM_GetStat(adxf->stm) == 4) {
            return -5;
        }
    }
    sct = ADXSTM_GetFileLen(adxf->stm) / 2048;
    adxf->fsize_sct = sct;
    if (sct > 0xFFFFE) {
        return -5;
    }
    return sct;
}

/* Gives an open file's size in bytes, as whole blocks times 2,048.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_GetFsizeByte
int ADXF_GetFsizeByte(AdxfHandle *adxf) {
    /* @bug: an error code (-3 or -5) comes back multiplied by 2048. */
    return ADXF_GetFsizeSct(adxf) << 11;
}
