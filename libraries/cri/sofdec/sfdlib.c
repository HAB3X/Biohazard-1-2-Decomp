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

/* Gives the movie decoder library's version text.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c SFD_GetVersionStr
char *SFD_GetVersionStr(void) {
    return cri_sfd_version;
}

/* Sets up the movie decoder library's shared record: the starting settings, the caller's start-up values, no error,
   the clock, the data areas, no decoders, and the stages. Out: 0, or the stages' error.
   match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. long, as the header has SFD_Init, which passes it on; returning SFTRN_Init's int as int makes the
   last call a jump.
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

/* Clears the library's round counts.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c sflib_InitResetPara
void sflib_InitResetPara(SfdLibInf *lib) {
    SfdSvrCnt *svr = &lib->svr;

    svr->cnt = 0;
    svr->busy = 0;
}

/* Shuts the movie decoder library down: frees every decoder still in use, then the clock, the data areas, the stages
   and the rest. Out: 0, or an error from the stages or from the last decoder freed.
   Games: Both games; File 2 also has its own copy in sfdlib_f2.c.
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

/* Sets up an error record with nothing in it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c sfd_InitErr
void sfd_InitErr(SfdErrInf *err) {
    sfd_ClearErr(err);
}

/* Clears an error record: no function, no code, counts at 0.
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

/* Notes an error in an error record. Only the first code is kept, but the record's registered function is called for
   every error.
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

/* Stores the function an error record reports to, and a value handed to it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c sfd_SetErrFn
void sfd_SetErrFn(SfdErrInf *err, SfdErrFn func, void *obj) {
    err->func = func;
    err->obj = obj;
}

/* Checks that a decoder record is real and in use. Out: 0 when it is, -1 when not. The record is remembered as the
   last one checked.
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

/* Starts the ring pipes the decoder uses.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c sfd_InitSj
void sfd_InitSj(void) {
    SJRBF_Init();
}

/* Shuts the ring pipes down.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c sfd_FinishSj
void sfd_FinishSj(void) {
    SJRBF_Finish();
}

/* Waits for the next screen refresh, letting the idle job (which does the decoding) run meanwhile.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c sfd_InitModules (the same bytes as this function, under the donor's name)
void ADXM_WaitVsync(void) {
    ADXPS2_ResumeIdleThrd();
    ADXPS2_SleepMainThrd();
}

/* Shuts the decoder's header part down.
   Games: Both games; File 2 also has its own copy in sfdlib_2_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c sfd_FinishModules
void sfd_FinishModules(void) {
    SFHDS_Finish();
}
