// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdlib.c */
/* CRI Sofdec library: its data, ending it and the error records.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define sfbuf_Init SFBUF_Init
#define sfd_FinishOther sflib_FinishCs
#include "cri/adx_ps2.h"
#include "cri/mcp.h"
#include "cri/mps_ob.h" /* Outbreak's layout */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

extern char cri_sfd_version[];
extern int SFPLY_cond_dfl[100];
SfdPly *sfd_cur_hn = 0;
SfdLibInf sfd_lib = {0};

void sflib_InitResetPara(SfdLibInf *lib);
void sfd_InitErr(SfdErrInf *err);
void sfd_FinishSj(void);
void sfd_FinishModules(void);
void sfd_FinishOther(void);

/* Gives the movie decoder library's version text (CRI's build label, shown only to developers). No code in either game
   calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c SFD_GetVersionStr
char *SFD_GetVersionStr(void) {
    return cri_sfd_version;
}

/* Sets up the movie decoder library's shared record, in order: clears it, copies in the 100 starting settings new
   decoders get, keeps the game's start-up values, marks no error, starts the movie clock (`vrate`, the TV's pictures a
   second), clears the data areas and the round counts, empties all 8 decoder places, and starts the stages. Out: 0, or
   the stages' error. SFD_Init calls it when the movie library starts.
   Code note: it gives back a long (a wider whole number) only because the header has SFD_Init pass it on as one, and
   that is what rebuilds the original byte for byte; the game behaves the same.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c sflib_InitLibWork
long sflib_InitLibWork(SfdInitPrm *prm) {
    SfdLibInf *lib = &sfd_lib;
    int i;

    UTY_MemsetDword(lib, 0, sizeof(SfdLibInf) / 4);
    MEM_Copy((char *)lib->cond, (char *)SFPLY_cond_dfl, sizeof(lib->cond));
    lib->prm = *prm;
    lib->sysStat = 0;
    sfd_InitErr(&lib->err);
    SFTIM_Init(&lib->tim, prm->vrate);
    sfbuf_Init(&lib->buf);
    sflib_InitResetPara(lib);
    for (i = 7; i >= 0; i--) {
        lib->hn[i] = 0;
    }
    return SFTRN_Init(&sfd_lib.trn, prm->modules);
}

/* Clears the library's round counts: how many rounds have run and the busy mark. sflib_InitLibWork calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c sflib_InitResetPara
void sflib_InitResetPara(SfdLibInf *lib) {
    SfdSvrCnt *svr = &lib->svr;

    svr->cnt = 0;
    svr->busy = 0;
}

/* Shuts the movie decoder library down: frees every decoder still in use (all 8 places), then the movie clock, the data
   areas, the stages, the lock, the header part and the pipes. Out: 0, or an error from the stages or from the last
   decoder freed. mwPlySfdFinish calls it when the movie library shuts down.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in sfdlib_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c SFD_Finish
int SFD_Finish(void) {
    int i;
    SfdPly **hn = sfd_lib.hn;
    int ret = 0;
    int err;

    for (i = 7; i >= 0; i--) {
        if (*hn != 0) {
            ret = SFD_Destroy(*hn);
        }
        hn++;
    }
    SFTIM_Finish(&sfd_lib.tim);
    SFBUF_Finish(&sfd_lib.buf);
    err = SFTRN_Finish(&sfd_lib.trn);
    sfd_FinishOther();
    sfd_FinishModules();
    sfd_FinishSj();
    if (err != 0) {
        return err;
    }
    return ret;
}

/* Sets up an error record with nothing in it. sflib_InitLibWork calls it for the library's own record.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c sfd_InitErr
void sfd_InitErr(SfdErrInf *err) {
    sfd_ClearErr(err);
}

/* Clears an error record: no error function, no value for it, no code, both counts at 0. sfd_InitErr calls it, and
   sfply_InitHn for each new decoder.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c sfd_ClearErr
void sfd_ClearErr(SfdErrInf *err) {
    err->func = 0;
    err->obj = 0;
    err->code = 0;
    err->errcnt = 0;
    err->rcvcnt = 0;
}

/* Notes an error in an error record. Only the first code is kept (until the record is cleared), but the record's error
   function, when one is set, is called for every error. SFLIB_SetErr calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c sflib_SetErrSub
void sflib_SetErrSub(SfdErrInf *err, int code) {
    if (err->code == 0) {
        err->code = code;
    }
    if (code != 0 && err->func != 0) {
        err->func(err->obj, code);
    }
}

/* Stores the function an error record reports to, and `obj`, a value handed to it with each error. SFD_SetErrFn calls
   it.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c sfd_SetErrFn
void sfd_SetErrFn(SfdErrInf *err, SfdErrFn func, void *obj) {
    err->func = func;
    err->obj = obj;
}

/* Checks that a decoder record is real and in use (its state is not 0). The record is also remembered as the last one
   checked, so an error found later can be put on it. Out: 0 when it is, -1 when not. Almost every SFD_ function asks it
   first.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c SFLIB_CheckHn
int SFLIB_CheckHn(void *sfd) {
    SfdPly *hn = sfd;
    sfd_cur_hn = hn;
    if (hn == 0) {
        return -1;
    }
    return hn->stat != 0 ? 0 : -1;
}

/* Starts CRI's ring pipes (SJRBF: loops of memory one part writes into while another reads out). SFD_Init calls it when
   the movie library starts.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c sfd_InitSj
void sfd_InitSj(void) {
    SJRBF_Init();
}

/* Shuts CRI's ring pipes down. SFD_Finish calls it when the movie library shuts down.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c sfd_FinishSj
void sfd_FinishSj(void) {
    SJRBF_Finish();
}

/* Waits for the next screen refresh (one sixtieth of a second): wakes the spare-time job (the low-priority thread that
   does the movie decoding), then puts the main job to sleep until the refresh wakes it. mwsfsvr_ExecForceSvrBdr and
   mwPlySwitchToIdle call it. Digimon World 4's decomp has the same bytes under the name sfd_InitModules, but this game
   has a separate sfd_InitModules (in sfdlib_1.c), and this one's two calls show what it does.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c sfd_InitModules (the same bytes as this function, under the donor's name)
void ADXM_WaitVsync(void) {
    ADXPS2_ResumeIdleThrd();
    ADXPS2_SleepMainThrd();
}

/* Shuts the decoder's header part down (SFHDS_Finish). SFD_Finish calls it when the movie library shuts down.
   Name: from Digimon World 4's decomp.
   How the games differ: File 2 also has its own copy in sfdlib_2_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c sfd_FinishModules
void sfd_FinishModules(void) {
    SFHDS_Finish();
}
