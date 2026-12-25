// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_scan.c */
/* CRI ADXF: giving a handle its file.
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
extern char D_0021BB38[];

/* Points an open-file record at a disc file by name and finds the file's size. Out: 0; -1 without a name (reported)
   or when the file cannot be opened.
   ADXF_Open calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c adxf_SetFileInfoEx
int adxf_SetFileInfoEx(AdxfHandle *adxf, const char *fname, void *dir) {
    int size;
    if (fname == 0) {
        ADXERR_CallErrFunc1(D_0021BB38 /* "E9081901:illigal parameter fname=null.(ADXF_Open)" */);
        return -1;
    }
    adxf->dir = dir;
    adxf->fname = fname;
    adxf->ofst = 0;
    ADXSTM_BindFile(adxf->stm, fname, dir, 0, 0xfffff);
    if (ADXSTM_GetStat(adxf->stm) == 4) {
        ADXSTM_ReleaseFile(adxf->stm);
        return -1;
    }
    adxf->fsize_byte = ADXSTM_GetFileLen(adxf->stm);
    size = adxf->fsize_byte / 2048;
    adxf->stm_ofst = 0;
    adxf->fsize_sct = size;
    adxf->stm_nsct = size;
    return 0;
}
