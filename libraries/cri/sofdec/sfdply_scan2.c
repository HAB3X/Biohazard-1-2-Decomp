// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_scan2.c */
/* CRI Sofdec handles: creating, running, stopping and resetting one.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* likely: SFTIM_InitHn (high; DW4's code) */
#define SFTIM_InitHn Sofdec_initialize_clock_callbacks_rational_records_and_prediction_state_candidate
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mcp.h"
#include "cri/mps_ob.h" /* Outbreak's layout */

extern SfdPly *sfply_handles[8];

void sfply_ExecOne(SfdPly *h);
int sfply_TrCreate(SfdPly *h);
void sfply_InitMvInf(SfdMvInf *rec);
void sfply_InitPlyInf(SfdPlyInf *inf);
void sfply_InitTmrInf(SfdTmrInf *tmr);
int sfply_ChkCrePara(SfdCrePrm *prm);
int sfply_SearchFreeHn(void);
SfdPly *sfply_InitHn(SfdCrePrm *prm, int arg);
void SFPLY_SetResetFlg(int on);
int sfply_TrStop(SfdPly *h);
int sfply_ResetHn(SfdPly *h);
void SFLIB_LockCs(int *cs);
void SFLIB_UnlockCs(int *cs);
int sfply_TrDestroy(SfdPly *h);

/* Does one round of work for one decoder. Out: 0. An invalid decoder record is an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_ExecOne
int SFD_ExecOne(void *sfd) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return SFLIB_SetErr(0, 0xFF000138);
    }
    h->pending = 1;
    sfply_ExecOne(h);
    return 0;
}

/* Makes a movie decoder with the settings given. Out: the decoder; 0 when the settings are wrong (reported) or all 8
   places are taken.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_Create
void *SFD_Create(SfdCrePrm *prm, int arg) {
    SfdPly **handles = sfply_handles;
    int slot;
    SfdPly *h;
    if (sfply_ChkCrePara(prm) != 0) {
        SFLIB_SetErr(0, 0xFF000203);
        return 0;
    }
    slot = sfply_SearchFreeHn();
    if (slot == -1) {
        return 0;
    }
    h = sfply_InitHn(prm, arg);
    handles[slot] = h;
    return h;
}

/* Builds a decoder in the working memory given: clears it, keeps the settings, clears the records, copies the
   library's starting settings, and sets up the clock, the data areas and the stages. Out: the decoder, stopped; 0
   when the areas or the stages cannot be made.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_InitHn
SfdPly *sfply_InitHn(SfdCrePrm *prm, int arg) {
    SfdPly *h;
    char *work = prm->work;

    UTY_MemsetDword(work, 0, prm->workSize >> 2);
    h = (SfdPly *)(((unsigned int)work + 31) & ~31);
    h->stat = h->reqStat = 0;
    prm->bufWork = (char *)(((unsigned int)prm->bufWork + 31) & ~31);
    h->cre = *prm;
    h->pause = 0;
    h->pending = 1;
    h->pauseCnt = 0;
    SFHDS_InitFhd(&h->hdr);
    sfply_InitMvInf(&h->mvInf);
    sfply_InitPlyInf(&h->plyInf);
    sfply_InitTmrInf(&h->tmr);
    sfd_ClearErr(&h->err);
    MEM_Copy(h->cond, sfd_lib.cond, sizeof(h->cond));
    MEM_Copy(h->cond2, sfd_lib.cond, sizeof(h->cond2));
    SFTIM_InitHn(h, &h->tim);
    if (SFBUF_InitHn(h, h->buf, prm) != 0) {
        return 0;
    }
    SFTRN_InitHn(h, h->trn, prm, arg);
    SFSEE_InitHn(&h->see);
    if (sfply_TrCreate(h) != 0) {
        return 0;
    }
    h->stat = h->reqStat = 1;
    return h;
}

/* Stops a movie and rebuilds its decoder from scratch for the next one. A decoder that is already stopped is left
   alone. Out: 0, or an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFPLY_Stop
int SFPLY_Stop(void *sfd) {
    SfdPly *h = sfd;
    int cs;
    int result;
    if (h->stat == 1) {
        return 0;
    }
    result = sfply_TrStop(h);
    if (result != 0) {
        return result;
    }
    SFLIB_LockCs(&cs);
    SFPLY_SetResetFlg(1);
    result = sfply_ResetHn(h);
    SFPLY_SetResetFlg(0);
    SFLIB_UnlockCs(&cs);
    return result;
}

/* Tells a decoder that no more movie data is coming, so it can play out what it has and end. Out: 0. An invalid
   decoder record is an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_TermSupply
int SFD_TermSupply(void *sfd) {
    SfdPly *h = sfd;
    int id;
    if (SFLIB_CheckHn(h) != 0) {
        return SFLIB_SetErr(0, 0xFF000135);
    }
    id = h->trn[0].bufOut[0];
    SFBUF_SetTermFlg(h, id, 1);
    h->pending = 1;
    return 0;
}

/* Rebuilds a decoder in place: frees its header, pipes and stages, then builds it again with the settings it was
   made with and the settings the game has changed since. With the "keep the supplied data" setting on, the data
   already written to its input is kept and marked as complete. Out: 0, or an error.
   Games: Both games.
   Versions: Japanese. */
int sfply_ResetHn(SfdPly *h) {
    SfdCrePrm prm;
    SfdBufStat inf;
    int cond[SFD_COND_NUM];
    int keepsup;
    int supadr = 0;
    int ret;

    prm = h->cre;
    keepsup = h->cond[SFD_COND_KEEPSUP];
    if (keepsup) {
        SFD_GetWritePtr(h, &inf);
        supadr = inf.tailLen;
    }
    SFHDS_FinishFhd(&h->hdr);
    SFBUF_DestroySj(h);
    ret = sfply_TrDestroy(h);
    if (ret != 0) {
        return ret;
    }
    MEM_Copy(cond, h->cond2, sizeof(cond));
    h = sfply_InitHn(&prm, 0);
    if (h == 0) {
        return SFLIB_SetErr(0, 0xFF000202);
    }
    MEM_Copy(h->cond, cond, sizeof(cond));
    MEM_Copy(h->cond2, cond, sizeof(cond));
    if (keepsup) {
        ret = SFD_GetWritePtr(h, &inf);
        if (ret != 0) {
            return ret;
        }
        ret = SFD_AddWritePtr(h, supadr, inf.tailLen);
        if (ret != 0) {
            return ret;
        }
        SFD_TermSupply(h);
    }
    return 0;
}
