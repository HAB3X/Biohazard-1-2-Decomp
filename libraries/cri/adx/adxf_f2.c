// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxf_f2.c */
/* CRI ADXF: loading AFS archive lists and reading files by sector.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define ADXF_GetFileSize func_00129CC8
#define ADXF_LoadPartitionFmgLongNw func_001283D0
#define ADXF_LoadPartitionFromAfsNw func_001283A8
#define ADXF_LoadPartitionNw begin_filename_AFS_load_using_shared_aligned_scratch_mode_zero
#define ADXF_ReadSj func_001292B8
#define ADXF_SetOcbiSw func_00129C48
#define adxf_dcache_sw adxf_ocbi_fg
#define adxf_ldptnw_work D_001F3840
#include "cri/cri_adxf.h"
#include "cri/adxstm.h"
#include "cri/adxerrs.h"
#define ADXF_LDPTNW_TMPBUF ((void *)((int)&adxf_ldptnw_work[144] & ~0x3F))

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

extern int adxf_dcache_sw;
extern char adxf_ldptnw_work[8528];
extern char D_002229D8[];
extern char D_00222A60[];
extern char D_00222A90[];

/* The line below gives this function the name the game's symbol list has for it (ADXF_LoadPtFromAfsNw), so the two
   names are one function. */
int ADXF_LoadPartitionFromAfsFmgLongNw(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo)
    __asm__("ADXF_LoadPtFromAfsNw");

/* Loads an AFS archive's table of contents and waits for it, with no folder record given.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartition
int ADXF_LoadPartition(int ptid, const char *fname, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPartitionEx(ptid, fname, 0, ptinfo);
}

/* Starts loading an AFS archive's table of contents and returns at once; ADXF_GetPtStat says when it is in. The
   library's shared work memory holds the pieces as they arrive.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartitionNw
int ADXF_LoadPartitionNw(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPtNwEx(ptid, fname, dir, ptinfo, ADXF_LDPTNW_TMPBUF, 0x800);
}

/* Starts loading the table of contents of an archive that is itself a file inside another archive, without waiting.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartitionFromAfsNw
int ADXF_LoadPartitionFromAfsNw(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPtFromAfsNwEx(ptid, afsid, flid, ptinfo, ADXF_LDPTNW_TMPBUF, 0x800);
}

/* Starts loading an AFS archive's table of contents in the layout with 32-bit lengths, without waiting, using the
   library's shared work memory.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartitionFmgLongNw
int ADXF_LoadPartitionFmgLongNw(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPtFmgLongNwEx(ptid, fname, dir, ptinfo, ADXF_LDPTNW_TMPBUF, 0x800);
}

/* Starts loading the table of contents of an archive that is itself a file inside another archive, in the layout
   with 32-bit lengths, without waiting.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartitionFromAfsFmgLongNw
int ADXF_LoadPartitionFromAfsFmgLongNw(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPtFromAfsFmgLongNwEx(ptid, afsid, flid, ptinfo, ADXF_LDPTNW_TMPBUF, 0x800);
}

/* Starts reading blocks of an open file into a pipe the caller supplies; see ADXF_ReadSj32.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_ReadSj
int ADXF_ReadSj(AdxfHandle *adxf, int nsct, SfdSj *sj) {
    return ADXF_ReadSj32(adxf, nsct, sj);
}

/* Gives an open file's read position in blocks; -3 with an error report when no file is given.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_Tell
int ADXF_Tell(AdxfHandle *adxf) {
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_002229D8 /* "E9040827:'adxf' is NULL.(ADXF_Tell)" */);
        return -3;
    }
    return adxf->ofst;
}

/* Gives how many blocks an open file has read so far; -3 with an error report when no file is given.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_GetNumReadSct
int ADXF_GetNumReadSct(AdxfHandle *adxf) {
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_00222A60 /* "E9040831:'adxf' is NULL.(ADXF_GetNumReadSct)" */);
        return -3;
    }
    return adxf->rdsct;
}

/* Gives an open file's state: stopped, reading, read finished or failed; -3 with an error report when no file is
   given.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_GetStat
int ADXF_GetStat(AdxfHandle *adxf) {
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_00222A90 /* "E9040832:'adxf' is NULL.(ADXF_GetStat)" */);
        return -3;
    }
    return adxf->stat;
}

/* Sets whether the library throws away the processor's fast copy of memory around disc reads.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_SetOcbiSw
void ADXF_SetOcbiSw(int sw) {
    adxf_dcache_sw = sw;
}

/* Gives a file's size in bytes, as the file layer reports it.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_GetFileSize
int ADXF_GetFileSize(const char *fname) {
    return cvFsGetFileSize(fname);
}
