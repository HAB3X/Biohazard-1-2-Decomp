// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxstm_scan2.c */
/* CRI ADX file streams (ADXSTM): letting a file go, the state, stopping and the read settings.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxstm.c.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* likely: these names (high; DW4's handle members and the order of its functions) */
#define ADXSTM_IsOpenedFile get_CRI_file_stream_owned_open_file_flag
#define ADXSTM_GetPause get_CRI_file_stream_pause_request_byte_candidate
#define ADXSTM_SetRdSct set_CRI_file_stream_length_from_sector_count
#include "cri/adxstm_ob.h" /* Outbreak's layout */
#include "cri/svm.h"
#include "cri/cri_adxt.h"
#include "cri/adxcrs.h"

/* Stops a file reader and asks for its file to be closed, without waiting; an open still waiting to happen is called
   off too. It holds the library lock (SVM_Lock: no other thread changes the reader meanwhile) while it sets the asks.
   The sound player, the movie player and the file queue call it when they change or drop a file (adxt_start_stm,
   ADXT_Stop, lsc_StatWait, MWSTM_SetFileRange).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_ReleaseFileNw
void ADXSTM_ReleaseFileNw(AdxStmObj *stm) {
    signed char opened;

    ADXSTM_StopNw(stm);
    SVM_Lock();
    opened = stm->opened;
    if (opened == 1) {
        stm->close_req = opened;
    }
    stm->open_req = 0;
    SVM_Unlock();
}

/* Stops a file reader and waits until its file is closed, running the file system's round (ADXT_ExecFsSvr) meanwhile.
   The ADX file reader and the movie player call it when they close a file (ADXF_Close, MWSTM_Stop).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_ReleaseFile
void ADXSTM_ReleaseFile(AdxStmObj *stm) {
    ADXSTM_Stop(stm);
    ADXSTM_ReleaseFileNw(stm);
    while (stm->opened != 0) {
        ADXT_ExecFsSvr();
    }
}

/* Gives a file reader's state: stopped, reading, finished or failed. The sound player, the file queue and the ADX file
   reader ask it each round.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_GetStat
int ADXSTM_GetStat(AdxStmObj *stm) {
    return stm->stat;
}

/* Gives the next block (2,048 bytes each, counted from the stretch's start) a file reader will read; 0 when it has no
   open file, the same answer as for a reader at its first block. The ADX file reader, the file queue and the movie
   player ask it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_Tell
int ADXSTM_Tell(AdxStmObj *stm) {
    if (stm->fd == 0) {
        return 0;
    }
    return stm->curpos;
}

/* Sets a file reader going: clears its counts (bytes read so far, tries after a failed read), marks it as reading, or
   as finished straight away when its stretch is empty, and asks the reader's round to begin (start_req). ADXSTM_Start
   and ADXSTM_Start2 call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c adxstm_start_sub
void adxstm_start_sub(AdxStmObj *stm) {
    stm->rdbyte = 0;
    stm->rtrycnt = 0;
    if (stm->fsize == 0) {
        stm->stat = ADXSTM_STAT_READEND;
    } else {
        stm->stat = ADXSTM_STAT_READ;
    }
    stm->rdflg = 0;
    stm->rdck.data = 0;
    stm->rdck.len = 0;
    stm->start_req = 1;
}

/* Asks a file reader to stop, without waiting. A reader with a disc read under way stops when that read ends; any other
   stops at once. The sound player, the ADX file reader, the file queue and the movie player call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_StopNw
void ADXSTM_StopNw(AdxStmObj *stm) {
    SVM_Lock();
    if (stm->stat == ADXSTM_STAT_READ && stm->rdflg == 1) {
        stm->stop_req = 1;
        if (stm->start_req == 1) {
            stm->start_req = 0;
        }
    } else {
        stm->stat = ADXSTM_STAT_STOP;
    }
    SVM_Unlock();
}

/* Stores the function a file reader calls when it reaches its "end" block (the block set by ADXSTM_SetEos), and `obj`,
   a value handed back with each call. The sound player sets it to adxt_eos_entry for a looping sound.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_EntryEosFunc
void ADXSTM_EntryEosFunc(AdxStmObj *stm, void (*func)(void *obj), void *obj) {
    stm->eosfunc = func;
    stm->eosobj = obj;
}

/* Gives a file reader's two limits in bytes: a fill level (a read starts only while the pipe holds less than this), and
   the most one read takes. Out: always 1 (done). The movie player asks it (MWSTM_GetFlowLimit).
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_GetBufSize
int ADXSTM_GetBufSize(AdxStmObj *stm, int *min, int *max) {
    *min = stm->minrdsz;
    *max = stm->maxrdsz;
    return 1;
}

/* Sets a file reader's two limits in bytes: a fill level (a read starts only while the pipe holds less than this), and
   the most one read takes. Out: always 1 (done). The sound player, the file queue and the movie player set it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_SetBufSize
int ADXSTM_SetBufSize(AdxStmObj *stm, int min, int max) {
    stm->minrdsz = min;
    stm->maxrdsz = max;
    return 1;
}

/* Sets the most blocks (2,048 bytes each) a file reader asks the disc for at a time. Out: always 1 (done). The ADX file reader and the movie player set it (adxf_read_sj32,
   MWSTM_SetRdSct).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_SetReqRdSize
int ADXSTM_SetReqRdSize(AdxStmObj *stm, int nsct) {
    stm->reqrdsct = nsct;
    return 1;
}

/* Pauses a file reader's reading (`sw` 1) or lets it carry on (0). The ADX file reader calls it (adxf_read_sj32).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_SetPause
void ADXSTM_SetPause(AdxStmObj *stm, int sw) {
    stm->pause = sw;
}

/* Sets the pipe a file reader reads into, and takes the pipe's whole size (its free room plus its waiting data) as both
   of the reader's limits. It holds the pipes' lock (ADXCRS_Lock: no other thread changes the pipe meanwhile) while it
   counts. The ADX file reader calls it (adxf_read_sj32).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_SetSj
void ADXSTM_SetSj(AdxStmObj *stm, SfdSj *sj) {
    int n;

    stm->sj = sj;
    ADXCRS_Lock();
    n = sj->vtbl->getNumData(sj, SJ_LIN_FREE);
    stm->buflen = n + sj->vtbl->getNumData(sj, SJ_LIN_DATA);
    ADXCRS_Unlock();
    stm->minrdsz = stm->maxrdsz = stm->buflen;
}

/* Says whether a file reader's file is open (1 when it is). No code in either game calls it.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
int ADXSTM_IsOpenedFile(AdxStmObj *stm) {
    return stm->opened;
}

/* Says whether a file reader's reading is paused (1 when it is). No code in either game calls it.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
int ADXSTM_GetPause(AdxStmObj *stm) {
    return stm->pause;
}

/* Sets the length of the stretch of file a reader reads, given in blocks and kept in bytes (`<< 11` is times 2,048). No
   code in either game calls it.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
void ADXSTM_SetRdSct(AdxStmObj *stm, int nsct) {
    stm->fsize = nsct << 11;
}
