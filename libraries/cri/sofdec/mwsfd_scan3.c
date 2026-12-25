// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfd_scan3.c */
/* CRI Sofdec player library: starting it, and the Sofdec library's error function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfd.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/stdio_2.h"
#include "cri/string_2.h"
#include "cri/cri_adxt.h"

/* Clears the movie library's shared record and stores the starting settings: the caller's, or the defaults (59.94
   TV pictures a second, a new movie picture every TV picture, shown one TV picture later). It also switches off the
   library's "decoding job running" mark and its lock word. Extra-data reading and the "pause border" setting start
   switched on (1). mwPlyInitSfdFx calls it once, when the movie library starts up at the start of the game.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfd.c mwsflib_InitLibWork
void mwsflib_InitLibWork(MwsfdInitPrm *iprm) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();
    MwsfdInitPrm *prm;

    memset(work, 0, sizeof(MwsfdWork));
    MWSFSVR_SetMwsfdSvrFlg(0);
    work->execLock = 0;
    prm = &work->prm;
    if (iprm != 0) {
        prm->vhz = iprm->vhz;
        prm->dispCycle = iprm->dispCycle;
        prm->dispLatency = iprm->dispLatency;
        prm->decSvr = iprm->decSvr;
    } else {
        prm->vhz = 59.94f;
        prm->dispCycle = 1;
        prm->dispLatency = 1;
        prm->decSvr = 0;
    }
    work->picUsrEnable = 1;
    work->waitSvrOnStart = 1;
}

extern char D_00220AE8[]; /* "E1122611 mwPlyInitSfdFx: iprm is NULL." */
extern char D_00220B10[]; /* "E2005 mwPlyInitSfdFx: can't init GSC" */
extern char D_00220B38[]; /* "ERR20010421A : mwPlyInitSfdFx" */
extern char *volatile D_0024AA38; /* match: volatile keeps its store before the MWSFSVM_Init call */
extern char mwsfd_ver_str[];
extern int mwsfd_init_cnt;
extern volatile int mwg_vcnt; /* the vertical-sync count: volatile, as the sync handler bumps it */
void mwsflib_SetSvrFunc(MwsfdInitPrm *iprm);
void mwsflib_SetDefCond(MwsfdInitPrm *prm);
void mwsflib_LscErrFunc(void *obj, const char *msg);
int mwPlySfdInit(int arg);

/* Starts the movie library. init_movie_player calls it once at start-up, before any movie. The first call starts
   everything underneath (the sound library, the pipes, the file reader, the decoder, the file queues, the picture
   converter) and gives the library's regular jobs to CRI's job system; later calls are only counted. In: `iprm`, the
   settings (TV pictures a second and display rhythm); none is an error ("iprm is NULL"). A file reader that will not
   start stores error code -101 and is reported.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfd.c mwPlyInitSfdFx
void mwPlyInitSfdFx(MwsfdInitPrm *iprm) {
    if (iprm == 0) {
        MWSFSVM_Error(D_00220AE8);
        return;
    }
    /* Note where the library's version text is, start the job system, and take 2 off the display delay given (the
       game gives 1, so it becomes 0; the code does not show why). */
    D_0024AA38 = mwsfd_ver_str;
    MWSFSVM_Init();
    iprm->dispLatency -= 2;
    if (iprm->dispLatency < 0) {
        iprm->dispLatency = 0;
    }
    if (mwsfd_init_cnt == 0) {
        ADXT_Init();
        SJRBF_Init();
        SJMEM_Init();
        SJUNI_Init();
        if (MWSTM_InitStatic() != 0) {
            MWSFLIB_SetErrCode(-101);
            MWSFSVM_Error(D_00220B10);
        }
        /* The shared record, the count of TV pictures, the decoder library (given the TV's rate in thousandths: 59.94
           becomes 59,940), its defaults, the file queues and the picture converter; then the regular jobs. */
        mwsflib_InitLibWork(iprm);
        mwg_vcnt = 0;
        if (mwPlySfdInit((int)(iprm->vhz * 1000.0f + 0.5)) != 0) {
            MWSFSVM_Error(D_00220B38);
        }
        mwsfd_init_flag = 1;
        mwsflib_SetDefCond(iprm);
        LSC_Init();
        LSC_EntryErrFunc(mwsflib_LscErrFunc, 0);
        MWSFSFX_Init();
        mwsflib_SetSvrFunc(iprm);
    }
    mwsfd_init_cnt++;
}

extern int mwsfd_err_mwsfdhn;
extern int mwsfd_err_sfdhn;
extern int mwg_sfd_errcnt;
extern int mwg_sfd_errcode[];
extern char mwg_sfd_errstr[];
extern char D_00220B98[]; /* "DATA ERROR(%08X)" */
extern char D_00220BB0[]; /* "DEC ERROR(%08X): " */
extern char D_00220BC8[]; /* "SFD ERROR(%08X): width, height of cprm is short." */
extern char D_00220C00[]; /* "SFD ERROR(%08X): Picture data size is large. Please increase MAXBPS of ..." */
extern char D_00220C60[]; /* "SFD ERROR(%08X)" */
char *SFD_GetSceErrMessage(void *sfd);

/* Receives every error the movie decoder reports. It notes which player it was for, stores the code in a list of 16
   places, builds a readable message for that code, and hands the message to the library's error path. The count
   stops at 15: the first 15 codes stay, and every later code overwrites the 16th place. It is given to each decoder
   when the movie library starts and when a movie player is made; the decoder calls it on every error.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfd.c MWSFLIB_SfdErrFunc
void MWSFLIB_SfdErrFunc(void *obj, int code) {
    MwsfdPly *ply;
    void *sfd;
    char *msg = 0;

    if (obj != 0) {
        ply = obj;
        sfd = mwPlyGetSfdHn(ply);
        mwsfd_err_mwsfdhn = (int)ply;
        mwsfd_err_sfdhn = (int)sfd;
    } else {
        ply = 0;
        sfd = 0;
        mwsfd_err_mwsfdhn = (int)ply;
        mwsfd_err_sfdhn = (int)sfd;
    }
    /* Store the code (0 is no error), then count it, up to 15. */
    if (code != 0) {
        mwg_sfd_errcode[mwg_sfd_errcnt] = code;
        if (mwg_sfd_errcnt < 15) {
            mwg_sfd_errcnt++;
        }
    }
    /* Build the message for the code: -2 and -3 are bad movie data ("DATA ERROR"); 0xFF000F40 is a decoder fault,
       with the console's own fault text added (up to 105 letters); 0xFF000F17 and 0xFF000F18 are a picture size set
       too small; 0xFF000F1C is a picture too big for the data rate set; any other code gets "SFD ERROR" and the code. */
    switch ((unsigned int)code) {
    case -3:
    case -2:
        sprintf(mwg_sfd_errstr, D_00220B98, code);
        break;
    case 0xff000f40:
        sprintf(mwg_sfd_errstr, D_00220BB0, 0xff000f40);
        if (sfd != 0) {
            msg = SFD_GetSceErrMessage(sfd);
        }
        if (msg != 0) {
            strncat(mwg_sfd_errstr, msg, 105);
        }
        break;
    case 0xff000f17:
    case 0xff000f18:
        sprintf(mwg_sfd_errstr, D_00220BC8, code);
        break;
    case 0xff000f1c:
        sprintf(mwg_sfd_errstr, D_00220C00, 0xff000f1c);
        break;
    default:
        sprintf(mwg_sfd_errstr, D_00220C60, code);
        break;
    }
    MWSFSVM_Error(mwg_sfd_errstr);
}
