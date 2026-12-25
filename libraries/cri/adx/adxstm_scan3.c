// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxstm_scan3.c */
/* CRI ADX file streams (ADXSTM): taking a handle on an open file, and the server step of a stream.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxstm.c.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA); the error numbers and texts are CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */
#include "cri/svm.h"
#include "cri/adxcrs.h"
#include "cri/adxerrs.h"

extern int adxstmf_nrml_ofst;
extern int adxstmf_nrml_num;
extern int adxstmf_rtim_ofst;
extern int adxstmf_rtim_num;
extern AdxStmObj adxstmf_obj[ADXSTM_MAX_OBJ];
extern char D_0021CA90[]; /* "E02110501 adxstmf_stat_exec: can't open " */

void adxstmf_stat_exec(AdxStmObj *stm);
void adxstm_sj_internal_error(void);
extern int adxstm_max_retry;

/* Fills in a file reader's record: its pipe, its file and stretch, the default request size (512 blocks of 2,048 bytes,
   1 MB, at a time), stopped, at the start. The "end" block is the stretch's size in blocks, rounded up. The pipe's
   whole size (its free room plus its waiting data) becomes both of the reader's limits. It holds the pipes' lock
   (ADXCRS_Lock: no other thread changes the record meanwhile). ADXSTMF_CreateCvfs and ADXSTMF_CreateCvfsRt call it.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTMF_SetupHandleMember
void ADXSTMF_SetupHandleMember(AdxStmObj *stm, CvFsHandle *fd, int fofst, int fsize, SfdSj *sj) {
    int nsct;
    int n;

    ADXCRS_Lock();
    stm->sj = sj;
    stm->fd = fd;
    stm->fofst = fofst;
    stm->fsize = fsize;
    stm->reqrdsct = 0x200;
    stm->maxsct = ADXSTM_NO_MAXSCT;
    stm->stat = ADXSTM_STAT_STOP;
    stm->rdflg = 0;
    stm->curpos = 0;
    nsct = fsize / ADXSTM_SCT_LEN;
    stm->eos = nsct;
    if (fsize - nsct * ADXSTM_SCT_LEN > 0) {
        stm->eos = nsct + 1;
    }
    if (stm->sj != 0) {
        /* The pipe's whole size: its free room (lane SJ_LIN_FREE) plus its waiting data (SJ_LIN_DATA). */
        n = sj->vtbl->getNumData(sj, SJ_LIN_FREE);
        n += sj->vtbl->getNumData(sj, SJ_LIN_DATA);
        stm->buflen = n;
        stm->maxrdsz = n;
        stm->minrdsz = n;
    }
    stm->used = 1;
    stm->pause = 0;
    ADXCRS_Unlock();
}

/* Takes a free file reader of the ordinary kind and sets it up. The table of readers has two parts: ordinary readers
   for reads under 256 blocks at a time, and real-time readers kept apart for reads of 256 blocks or more. In: `fd`, an
   open file, or 0; `fofst`, `fsize`, the stretch (where it starts in the file and its length in bytes); `sj`, the pipe.
   Out: the reader, or 0 when none is free. ADXSTM_Create calls it for small reads.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games; File 2 also has its own copy in adxstm_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTMF_CreateCvfs
AdxStmObj *ADXSTMF_CreateCvfs(CvFsHandle *fd, int fofst, int fsize, SfdSj *sj) {
    AdxStmObj *stm;
    int i;

    stm = 0;
    for (i = 0; i < adxstmf_nrml_num; i++) {
        stm = &adxstmf_obj[adxstmf_nrml_ofst + i];
        if (stm->used == 0) {
            break;
        }
    }
    if (i == adxstmf_nrml_num) {
        return 0;
    }
    ADXSTMF_SetupHandleMember(stm, fd, fofst, fsize, sj);
    return stm;
}

/* Takes a free file reader of the real-time kind (see ADXSTMF_CreateCvfs) and sets it up. In: as ADXSTMF_CreateCvfs.
   Out: the reader, or 0 when none is free. ADXSTM_Create calls it for reads of 256 blocks or more.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTMF_CreateCvfsRt
AdxStmObj *ADXSTMF_CreateCvfsRt(CvFsHandle *fd, int fofst, int fsize, SfdSj *sj) {
    AdxStmObj *stm = 0;
    int i;

    for (i = 0; i < adxstmf_rtim_num; i++) {
        stm = &adxstmf_obj[adxstmf_rtim_ofst + i];
        if (stm->used == 0) {
            break;
        }
    }
    if (i == adxstmf_rtim_num) {
        return 0;
    }
    ADXSTMF_SetupHandleMember(stm, fd, fofst, fsize, sj);
    return stm;
}

/* Does a file reader's reading: one step of getting the next piece of the file from the disc into the pipe. In: `stm`,
   the reader. ADXSTMF_ExecHndl runs it while the reader is reading and its file is open.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c adxstmf_stat_exec
void adxstmf_stat_exec(AdxStmObj *stm) {
    SfdSj *sj;
    int fsstat;
    int nbyte;
    int nsct;
    int fsctsz;
    SfdSjChunk ckrd;
    SfdSjChunk ck;

    sj = stm->sj;
    /* Step 1. Ask CRI's file system (cvFsGetStat) how the read under way is doing: 1 finished, 3 failed. */
    fsstat = cvFsGetStat(stm->fd);
    SVM_Lock();
    if (stm->rdflg == 1) {
        /* The read has finished: hand the blocks that came to the pipe as data and the rest of the room back; move
           the position on; call the "end" function at the end block; mark the reader finished at the end of the
           stretch or of the amount asked for. */
        if (fsstat == 1) {
            stm->rdflg = 0;
            SVM_Unlock();
            nbyte = stm->rdsct << 11; /* blocks to bytes: times 2,048 */
            SJ_SplitChunk(&stm->rdck, nbyte, &ckrd, &ck);
            sj->vtbl->putChunk(sj, SJ_LIN_DATA, &ckrd);
            sj->vtbl->ungetChunk(sj, SJ_LIN_FREE, &ck);
            stm->curpos += stm->rdsct;
            stm->rdbyte += nbyte;
            stm->rdck.data = 0;
            stm->rdck.len = 0;
            fsctsz = stm->fsize / ADXSTM_SCT_LEN + (stm->fsize % ADXSTM_SCT_LEN > 0);
            if (stm->curpos == stm->eos && stm->eosfunc != 0) {
                stm->eosfunc(stm->eosobj);
            }
            if (stm->curpos >= fsctsz
                || ((unsigned int)stm->rdbyte / ADXSTM_SCT_LEN >= (unsigned int)stm->maxsct
                    && (unsigned int)stm->maxsct < ADXSTM_NO_MAXSCT)) {
                stm->stat = ADXSTM_STAT_READEND;
            }
            stm->rtrycnt = 0;
            return;
        }
        /* The read failed: hand the room back and count a retry (step 4). */
        if (fsstat == 3) {
            stm->rdflg = 0;
            SVM_Unlock();
            sj->vtbl->ungetChunk(sj, SJ_LIN_FREE, &stm->rdck);
            stm->rdck.data = 0;
            stm->rdck.len = 0;
            goto retry;
        }
        /* Still reading: come back later. */
        SVM_Unlock();
        return;
    }
    /* Step 2. No read in flight. Do not start one while paused or asked to stop, when the stretch is empty, or while
       the pipe is still fuller than the limit allows. */
    stm->rdflg = 1;
    stm->rdck.data = 0;
    stm->rdck.len = 0;
    SVM_Unlock();
    if (stm->pause == 1 || stm->stop_req == 1) {
        stm->rdflg = 0;
        return;
    }
    if (stm->fsize == 0) {
        stm->rdsct = 0;
        stm->stat = ADXSTM_STAT_READEND;
        stm->rdflg = 0;
        return;
    }
    if (sj == 0 || sj->vtbl == 0) {
        stm->rdflg = 0;
        adxstm_sj_internal_error();
        return;
    }
    if (stm->buflen - sj->vtbl->getNumData(sj, SJ_LIN_FREE) >= stm->minrdsz) {
        stm->rdflg = 0;
        return;
    }
    /* Step 3. Take free room from the pipe and ask the disc for as many blocks as fit: no more than the room, the
       stretch's end, or the request size. */
    sj->vtbl->getChunk(sj, SJ_LIN_FREE, stm->maxrdsz, &ck);
    nsct = ck.len / ADXSTM_SCT_LEN;
    nsct = (nsct < stm->eos - stm->curpos) ? nsct : stm->eos - stm->curpos;
    nsct = (nsct < stm->fsize / ADXSTM_SCT_LEN - stm->curpos) ? nsct : stm->fsize / ADXSTM_SCT_LEN - stm->curpos;
    nsct = (nsct < stm->reqrdsct) ? nsct : stm->reqrdsct;
    cvFsSeek(stm->fd, stm->fofst + stm->curpos, 0);
    stm->rdsct = cvFsReqRd(stm->fd, nsct, ck.data);
    stm->rdck.data = ck.data;
    stm->rdck.len = ck.len;
    if (stm->rdsct > 0) {
        return;
    }
    sj->vtbl->ungetChunk(sj, SJ_LIN_FREE, &stm->rdck);
    stm->rdck.data = 0;
    stm->rdck.len = 0;
    stm->rdflg = 0;
    if (cvFsGetStat(stm->fd) != 3) {
        return;
    }
/* Step 4. A failed read: count it, and give up with an error after the set number of retries. */
retry:
    if (adxstm_max_retry >= 0) {
        if (stm->rtrycnt >= adxstm_max_retry) {
            stm->stat = ADXSTM_STAT_ERROR;
        } else {
            stm->rtrycnt++;
        }
    }
}

/* Does one round of work for a file reader. Requests made by other threads (stop, close, open, start) are carried out
   here, between disc reads, so they never cut a read in half. A stop is only marked when no start was asked for at the
   same time (the start wins). In: `stm`, the reader. The file readers' server runs it for every reader in use
   (ADXSTM_ExecServer); ADXSTM_OpenCvfs runs it to open a file at once.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTMF_ExecHndl
void ADXSTMF_ExecHndl(AdxStmObj *stm) {
    CvFsHandle *fd;
    int nsct;
    int nbyte;

    /* Only when no disc read is in flight: */
    if (stm->rdflg == 0) {
        /* A stop request: mark the reader stopped. */
        if (stm->stop_req == 1) {
            stm->stop_req = 0;
            if (stm->start_req == 0) {
                stm->stat = ADXSTM_STAT_STOP;
            }
        }
        /* A close request: close the file. */
        if (stm->close_req == 1) {
            fd = stm->fd;
            if (fd != 0) {
                stm->fd = 0;
                cvFsClose(fd);
            }
            stm->close_req = 0;
            stm->opened = 0;
        }
        SVM_Lock();
        /* An open request: open the file by name, find its size by moving to its end, and cut the stretch down to
           fit the file. A file that cannot be opened is an error. */
        if (stm->open_req == 1) {
            stm->opened = 1;
            SVM_Unlock();
            if (stm->fd == 0) {
                stm->fd = cvFsOpen(stm->fname, stm->dir, 0);
                if (stm->fd == 0) {
                    ADXERR_CallErrFunc2(D_0021CA90, stm->fname);
                    stm->stat = ADXSTM_STAT_ERROR;
                    stm->opened = 0;
                    stm->open_req = 0;
                    return;
                }
                /* The file's size: move to its end (2: counted from the end), read the place in blocks, move back
                   to the start (0). */
                cvFsSeek(stm->fd, 0, 2);
                nsct = cvFsTell(stm->fd);
                nbyte = nsct << 11;
                cvFsSeek(stm->fd, 0, 0);
                if (stm->fsize == ADXSTM_FSIZE_UNKNOWN) {
                    stm->fsize = nbyte;
                } else {
                    if (nsct < stm->fofst) {
                        stm->fofst = nsct;
                    }
                    if (nsct < stm->fsize / ADXSTM_SCT_LEN + stm->fofst) {
                        stm->fsize = (nsct - stm->fofst) << 11;
                    }
                }
                ADXSTM_Seek(stm, 0);
                stm->open_req = 0;
            }
        } else {
            SVM_Unlock();
        }
        if (stm->start_req == 1) {
            stm->start_req = 0;
        }
    }
    /* While reading with an open file, do the reading step. */
    if (stm->stat == ADXSTM_STAT_READ && stm->opened == 1) {
        adxstmf_stat_exec(stm);
    }
}
