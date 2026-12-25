// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxstm_scan.c */
/* CRI ADX file streams (ADXSTM): giving a stream its file, starting, stopping and the server.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxstm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define adxstmf_svr_busy adxstmf_execsvr_flg
#include "cri/adxstm_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"
#include "cri/svm.h"
#include "cri/cri_adxt.h"
#include "cri/adxcrs.h"

extern volatile int adxstmf_svr_busy;
AdxStmObj adxstmf_obj[ADXSTM_MAX_OBJ] = {0};

void adxstm_start_sub(AdxStmObj *stm);
void ADXSTMF_ExecHndl(AdxStmObj *stm);

/* Starts the file readers: clears all their records (each reader's notes on its file and read), so all are free. Out:
   always 1 (done). The sound player's start-up calls it (ADXT_Init).
   Name: from Street Fighter III 3rd Strike's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_Init
int ADXSTM_Init(void) {
    memset(adxstmf_obj, 0, sizeof(adxstmf_obj));
    return 1;
}

/* Stops a file reader, lets its file go, and frees the record. The sound player, the movie player and the ADX file
   reader call it when they free a player or close a file (ADXT_Destroy, MWSTM_Destroy, ADXF_Close).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_Destroy
void ADXSTM_Destroy(AdxStmObj *stm) {
    if (stm != 0) {
        ADXSTM_Stop(stm);
        ADXSTM_ReleaseFile(stm);
        stm->used = 0;
        memset(stm, 0, sizeof(AdxStmObj));
    }
}

/* Points a file reader at a stretch of a file (`ofst`, `nsct`: where it starts and how long it is, in blocks of 2,048
   bytes), and waits until the file has been opened, running the file system's round (ADXT_ExecFsSvr) meanwhile. The ADX
   file reader calls it when it opens a file (adxf_SetFileInfoEx, adxf_SetAfsFileInfo).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_BindFile
void ADXSTM_BindFile(AdxStmObj *stm, const char *fname, void *dir, int ofst, int nsct) {
    ADXSTM_BindFileNw(stm, fname, dir, ofst, nsct);
    do {
        ADXT_ExecFsSvr();
    } while (stm->open_req != 0);
}

/* Starts a file reader reading from its position to the end of its stretch, with no limit on the blocks
   (ADXSTM_NO_MAXSCT). It holds the pipes' lock (ADXCRS_Lock: no other thread changes the reader meanwhile) while it
   sets the reader going. Out: always 1 (done). The sound player, the file queue and the movie player call it when a
   sound or movie starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_Start
int ADXSTM_Start(AdxStmObj *stm) {
    ADXCRS_Lock();
    adxstm_start_sub(stm);
    stm->maxsct = ADXSTM_NO_MAXSCT;
    ADXCRS_Unlock();
    return 1;
}

/* Starts a file reader reading at most `maxsct` blocks (2,048 bytes each), holding the pipes' lock as ADXSTM_Start
   does. Out: always 1 (done). The ADX file reader calls it (adxf_read_sj32).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_Start2
int ADXSTM_Start2(AdxStmObj *stm, int maxsct) {
    ADXCRS_Lock();
    adxstm_start_sub(stm);
    stm->maxsct = maxsct;
    ADXCRS_Unlock();
    return 1;
}

/* Stops a file reader and waits until it has stopped and holds no half-finished read, running the file system's round
   (ADXT_ExecFsSvr) meanwhile. The sound player, the ADX file reader and the movie player call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_Stop
void ADXSTM_Stop(AdxStmObj *stm) {
    ADXSTM_StopNw(stm);
    do {
        ADXT_ExecFsSvr();
    } while (stm->stat != ADXSTM_STAT_STOP || stm->rdck.data != 0);
}

/* Does one round of work for every file reader in use (each reader's next step of opening, reading or closing), unless
   a round is already running: SVM_TestAndSet takes the busy mark only if it is free. The file system's round runs it
   (ADXT_ExecFsSvr).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_ExecServer
void ADXSTM_ExecServer(void) {
    int i;

    if (SVM_TestAndSet((int *)&adxstmf_svr_busy) != 0) {
        for (i = 0; i < ADXSTM_MAX_OBJ; i++) {
            if (adxstmf_obj[i].used == 1) {
                ADXSTMF_ExecHndl(&adxstmf_obj[i]);
            }
        }
        adxstmf_svr_busy = 0;
    }
}

/* Opens a reader's file now, if it has a name but is not open yet, by running the reader's own round (ADXSTMF_ExecHndl,
   each time the busy mark can be taken with SVM_TestAndSet) until the open is done. The ADX file reader calls it to ask
   a file's size (ADXF_GetFsizeSct).
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_OpenCvfs
void ADXSTM_OpenCvfs(AdxStmObj *stm) {
    if (stm->fname != 0 && stm->fd == 0) {
        stm->open_req = 1;
        do {
            if (SVM_TestAndSet((int *)&adxstmf_svr_busy) == 1) {
                ADXSTMF_ExecHndl(stm);
                adxstmf_svr_busy = 0;
            }
        } while (stm->open_req != 0);
    }
}
