// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxstm.c */
/* CRI ADX file streams (ADXSTM): taking a stream, its position, size and settings.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxstm.c.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifdef VERSION_F2   /* File 2's names for these */
#define adxstmf_nosj_cnt adxstm_sj_internal_error_cnt
#endif
#include "cri/adxstm_ob.h" /* Outbreak's layout */

extern int adxstmf_nrml_num;
extern int adxstmf_rtim_ofst;
extern int adxstmf_rtim_num;
extern int adxstm_max_retry;
extern int adxstmf_nosj_cnt;

/* Sets how many of the file readers are of the ordinary kind. There are two kinds: ordinary readers read a file a small
   piece at a time, and real-time readers (for big reads such as movies) read larger stretches in a reserved part of the
   table of readers. The name says "real-time", but the value stored is the ordinary readers' count. No code in either
   game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXT_SetupRtimeNumStm
void ADXT_SetupRtimeNumStm(int num) {
    adxstmf_nrml_num = num;
}

/* Keeps the last `num` file readers of the table of readers (the library's list of them) for the real-time kind (see
   ADXT_SetupRtimeNumStm). The name says "normal", but the values stored are the real-time readers' count and starting
   place. No code in either game calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXT_SetupNrmlNumStm
void ADXT_SetupNrmlNumStm(int num) {
    adxstmf_rtim_ofst = ADXSTM_MAX_OBJ - num;
    adxstmf_rtim_num = num;
}

/* Does nothing: CRI kept the function so code written for other consoles, where it has work to do, still builds. No
   code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_Reset
void ADXSTM_Reset(void) {
}

/* Would shut the file readers down; there is nothing to do. The sound player calls it when it shuts down (ADXT_Finish).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_Finish
void ADXSTM_Finish(void) {
}

/* Makes a file reader: the worker that reads a stretch of a disc file, a piece at a time, into a pipe (CRI's data
   queue, see the file top). Readers for small requests (under 256 blocks, 512 KB, at a time) and for large ones come
   from separate groups. In: `sj`, the pipe; `maxsct`, the most blocks (2,048 bytes each) read at a time. Out: the
   reader, or 0 when none is free. The sound player, the movie player and the ADX file reader call it when they are made
   (ADXT_Create, MWSTM_Create, adxf_CreateAdxFs).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_Create
AdxStmObj *ADXSTM_Create(SfdSj *sj, int maxsct) {
    AdxStmObj *stm;

    if (maxsct < 256) {
        stm = ADXSTMF_CreateCvfs(0, 0, 0, sj);
    } else {
        stm = ADXSTMF_CreateCvfsRt(0, 0, 0, sj);
    }
    return stm;
}

/* Counts an error in a file reader's pipe (a reader found no pipe). A counter for developers; nothing in the game reads
   it. adxstmf_stat_exec calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in adx_stmc_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c adxstm_sj_internal_error
void adxstm_sj_internal_error(void) {
    adxstmf_nosj_cnt++;
}

/* Gives a file reader's position in blocks (2,048 bytes each) from the stretch's start, in `nsct`. Out: always 1
   (done). No code in either game calls it.
   Name: from Digimon World 4's decomp.
   How the games differ: File 2 also has its own copy in func_00130A88_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_GetCurSct
int ADXSTM_GetCurSct(AdxStmObj *stm, int *nsct) {
    *nsct = ADXSTM_Tell(stm);
    return 1;
}

/* Gives the pipe a file reader puts its data into. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in adx_bsc_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_GetSj
SfdSj *ADXSTM_GetSj(AdxStmObj *stm) {
    return stm->sj;
}

/* Gives the size in bytes of the stretch of file a reader reads. The ADX file reader and the movie player ask it
   (ADXF_GetFsizeSct, MWSTM_SeekSct).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_GetFileLen
int ADXSTM_GetFileLen(AdxStmObj *stm) {
    return stm->fsize;
}

/* Gives, in `stat`, the state of a reader's open file as CRI's file system (CVFS, the part that reads files from any
   device) reports it: idle, reading, finished or failed. No code in either game calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in func_00130B18_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_GetCvdfsStat
void ADXSTM_GetCvdfsStat(AdxStmObj *stm, int *stat) {
    *stat = cvFsGetStat(stm->fd);
}

/* Would give, in `fad`, a disc address used on another console (the place of a file on that console's disc); here it is
   always 0. Out: always 1 (done). No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_GetFad
int ADXSTM_GetFad(AdxStmObj *stm, int *fad) {
    *fad = 0;
    return 1;
}

/* Gives, in `nsct`, a file's size in 2,048-byte blocks, rounded up, asked by name. Out: always 1 (done). No code in
   either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_GetFsizeSct
int ADXSTM_GetFsizeSct(const char *fname, int *nsct) {
    int nbyte = cvFsGetFileSize(fname);
    int n = nbyte / ADXSTM_SCT_LEN;

    *nsct = n;
    if (nbyte - n * ADXSTM_SCT_LEN > 0) {
        *nsct = n + 1;
    }
    return 1;
}

/* Gives, in `nbyte`, a file's size in bytes, asked by name. Out: always 1 (done). No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in func_00130BB0_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_GetFsizeByte
int ADXSTM_GetFsizeByte(const char *fname, int *nbyte) {
    *nbyte = cvFsGetFileSize(fname);
    return 1;
}

/* Sets the block of the file a reader's stretch (the part of the file it reads) starts at, and goes back to the
   stretch's start. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_SetOfst
void ADXSTM_SetOfst(AdxStmObj *stm, int ofst) {
    stm->fofst = ofst;
    ADXSTM_Seek(stm, 0);
}

/* Sets how many times a failed disc read is tried again before the reader gives up; a negative number for no limit. No
   code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXT_SetNumRetry
void ADXT_SetNumRetry(int num) {
    adxstm_max_retry = num;
}
