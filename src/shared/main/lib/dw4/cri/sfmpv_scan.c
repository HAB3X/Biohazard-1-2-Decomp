// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define sfmpv_Inf2Vfrm sfmpv_GetVfrmDataFromFrmInf
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mpv.h"
#include "dw4/string.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/stddef.h"
#include "dw4/cri/sfd.h"

void sfmpv_SetFrmInf(SfdPly *player, SfdSlot *slot, SfdFrameInfo **out);

void sfmpv_ChkPrepFlg(SfdPly *player);

int sfmpv_IsPrepEnd(SfdPly *player);

int sfmpv_IsPrepFrmEnough(SfdPly *player);

void sfmpv_FixedStartTtu(SfdPly *player);

void sfmpv_ChkTermFlg(SfdPly *player);

void sfmpv_SetTermDst(SfdPly *player, int value);

int sfmpv_ConcatSub(SfdPly *player);

int sfmpv_CalcVideoTotTime(SfdPly *player);

int sfmpv_CalcAudioTotTime(SfdPly *player);

int sfmpv_IsDefect(SfdPly *player, int kind);

int sfmpv_IsPtypeSkip(SfdPly *player, unsigned int kind);

int sfmpv_IsLate(SfdPly *player, unsigned int type);

void sfmpv_GetDtime(SfdPly *player, int unused, int *first, int *second);

int sfmpv_AddReadSub(SfdPly *player, char *body);

SfdVfrm *sfmpv_Inf2Vfrm(SfdPly *player, char *body);

SfdSlot *SFMPVF_SearchFrmObj(SfdPly *player, char *body);

int SFMPVF_IsTermDec(SfdPly *player);

int SFMPVF_GetNumFrm(SfdPly *player);

void SFMPVF_EndDrawFrm(SfdSlot *slot);

SfdSlot *SFMPVF_HoldFrm(SfdPly *player, int *out);

int sfmpv_CheckViBufSiz(SfdPly *player);

void sfmpv_PeekChnk(SfdPly *player, SfdSjChunk *out);

// src: DW4 src/cri/sfmpv.c SFD_SetMpvCond
void SFD_SetMpvCond(void *sfd, int mode, int value)  {
    SfdPly *player = sfd;
    void *h = 0;
    if (player != 0) {
        SfdMpv *mpv;
        if (SFLIB_CheckHn(player) != 0) {
            sfd_ReportError(0, 0xff000181);
            return;
        }
        mpv = player->trn[2].hn.mpv;
        h = mpv->handle;
    }
    if (MPV_SetCond(h, mode, mode != 5 ? value : 0) != 0) {
        sfd_ReportError(player, 0xff000f12);
        return;
    }
}

// src: DW4 src/cri/sfmpv.c SFD_SetVideoUsrSj
int SFD_SetVideoUsrSj(SfdPly *player, int index, SfdSj *sj, M2vUsrDatFn fn, void *obj)  {
    SfdMpv *mpv;
    if (SFLIB_CheckHn(player) != 0) {
        return sfd_ReportError(0, 0xFF000184);
    }
    mpv = player->trn[2].hn.mpv;
    MPV_SetUsrSj(mpv->handle, index, sj, fn, obj);
    return 0;
}

// src: DW4 src/cri/sfmpv.c sfmpv_ChkPrepFlg
void sfmpv_ChkPrepFlg(SfdPly *player)  {
    SfdTrnSlot *streams = &player->trn[2];
    int target = streams->bufOut[0];
    int source = streams->bufIn;
    if (SFBUF_GetPrepFlg(player, target) != 1 && SFBUF_GetPrepFlg(player, source) == 1 && sfmpv_IsPrepEnd(player) != 0) {
        SFBUF_SetPrepFlg(player, target, 1);
        sfmpv_FixedStartTtu(player);
    }
}

int sfmpv_IsPrepEnd(SfdPly *player);

// src: DW4 src/cri/sfmpv.c sfmpv_IsPrepFrmEnough
int sfmpv_IsPrepFrmEnough(SfdPly *player)  {
    int limit = player->cond[23];
    int size = player->cre.nfrm;
    if (limit == -1) {
        limit = size;
    }
    if (size < limit) {
        limit = size;
    }
    if (SFMPVF_GetNumFrm(player) < limit) {
        return 0;
    }
    return 1;
}

void sfmpv_FixedStartTtu(SfdPly *player);

// src: DW4 src/cri/sfmpv.c sfmpv_ChkTermFlg
void sfmpv_ChkTermFlg(SfdPly *player)  {
    SfdPlyInf *decode = &player->plyInf;
    int status = SFMPVF_GetNumFrm(player);
    if (status == -1 || (SFMPVF_IsTermDec(player) != 0 && status == 1 && decode->frmOut != 0)) {
        sfmpv_SetTermDst(player, 1);
        if (decode->numTotalDec == 0) {
            SFSET_SetCond(player, 5, 0);
        }
    }
}

void sfmpv_SetTermDst(SfdPly *player, int value);

// src: DW4 src/cri/sfmpv.c sfmpv_CheckViBufSiz
int sfmpv_CheckViBufSiz(SfdPly *player)  {
    int index = player->trn[2].bufIn;
    int total = SFBUF_GetRingBufSiz(player, index);
    if (total - SFBUF_RingGetDataSiz(player, index) < player->cre.unit) {
        return sfd_ReportError(player, 0xFF000F1C);
    }
    return 0;
}

// src: DW4 src/cri/sfmpv.c sfmpv_PeekChnk
void sfmpv_PeekChnk(SfdPly *player, SfdSjChunk *out)  {
    SfdBufStat info;
    if (SFBUF_RingGetRead(player, player->trn[2].bufIn, &info) != 0) {
        out->data = 0;
        out->len = 0;
    } else {
        out->data = info.ck0.data;
        out->len = info.ck0.len;
    }
}

// src: DW4 src/cri/sfmpv.c sfmpv_ConcatSub
int sfmpv_ConcatSub(SfdPly *player)  {
    SfdTim *timer = &player->tim;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    int count;
    if (SFSET_GetCond(player, 6) == 0) {
        count = sfmpv_CalcVideoTotTime(player);
    } else {
        count = sfmpv_CalcAudioTotTime(player);
        if (count < 0) {
            return -1;
        }
    }
    if (count > 0) {
        SFCON_UpdateConcatTime(player, count);
        mpv->nconcat++;
        if (SFMPVP_IsSceMpegUsed(player) != 0) {
            timer->concat_frmcnt = SFMPVP_GetFrameCount(player) + 1;
        }
    }
    SFTIM_InitTtu(&timer->state, 0x7FFFFFFF);
    SFTIM_InitTtu(&timer->best, -1);
    mpv->dlmmask = 192;
    return 0;
}

int sfmpv_CalcVideoTotTime(SfdPly *player);

int sfmpv_CalcAudioTotTime(SfdPly *player);

// src: DW4 src/cri/sfmpv.c sfmpv_IsDefect
int sfmpv_IsDefect(SfdPly *player, int kind)  {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    unsigned int mode = mpv->picstat;
    int result = 0;
    switch (mode) {
    case 4: /* matching construct: manual — explicit empty case shapes the compare tree */
        break;
    case 2:
        if ((unsigned int)(kind - 2) < 2) {
            result = 1;
        }
        break;
    case 3:
        result = kind == mode;
        break;
    }
    return result;
}

// src: DW4 src/cri/sfmpv.c sfmpv_IsPtypeSkip
int sfmpv_IsPtypeSkip(SfdPly *player, unsigned int kind)  {
    int *pending = player->cond;
    int value;
    switch (kind) {
    case 1:
        value = pending[2];
        break;
    case 2:
        value = pending[3];
        break;
    case 3:
        value = pending[4];
        break;
    default:
        return 1;
    }
    return value == 0;
}

/* Whether the picture would be shown late: the timer's skip hook decides when one is set, otherwise
 * its display time against the current time, within the allowed number of skips. */
// src: DW4 src/cri/sfmpv.c sfmpv_IsLate
int sfmpv_IsLate(SfdPly *player, unsigned int type)  {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdTim *timer = &player->tim;
    SfdTimeRec *cur = &timer->cur;
    SfdTimeRec *ofs = &timer->vofst;
    int time;
    int unit;
    int now;
    int nowUnit;
    int dnum;
    int dden;

    if (ofs->valid == 0) {
        time = 0;
    } else {
        time = cur->time - ofs->time + timer->tally.total;
    }
    unit = cur->unit;
    if (timer->isSkipFn != 0) {
        return timer->isSkipFn(player, type, time, unit);
    }
    if (type == 1) {
        SFTIM_UpdateItime(timer, time);
    }
    if (type == 1 || type == 2) {
        time = SFTIM_GetNextItime(timer, time);
    }
    if (SFTIM_GetSpeed(player) <= 1000 && mpv->nskip >= player->cond[38]) {
        return 0;
    }
    SFTIM_GetTime(player, &now, &nowUnit);
    if (now < 0) {
        return 0;
    }
    sfmpv_GetDtime(player, type, &dnum, &dden);
    time = time - unit * dnum / dden;
    if (UTY_CmpTime(now, nowUnit, time, unit) != 0) {
        return 0;
    }
    mpv->nskip++;
    return 1;
}

void sfmpv_GetDtime(SfdPly *player, int unused, int *first, int *second);

// src: DW4 src/cri/sfmpv.c SFMPV_GetRead
int SFMPV_GetRead(SfdPly *player, SfdFrameInfo **out)  {
    int buf[4];
    SfdTim *timer = &player->tim;
    SfdSlot *slot;
    if (SFMPVF_GetNumFrm(player) == -1) {
        *out = 0;
        return 0;
    }
    slot = SFMPVF_HoldFrm(player, buf);
    if (slot == 0) {
        *out = 0;
        return 0;
    }
    sfmpv_SetFrmInf(player, slot, out);
    timer->base = (*out)->time;
    timer->base_frames = (*out)->unit;
    return 0;
}

void sfmpv_SetFrmInf(SfdPly *player, SfdSlot *slot, SfdFrameInfo **out);

// src: DW4 src/cri/sfmpv.c sfmpv_AddReadSub
int sfmpv_AddReadSub(SfdPly *player, char *body)  {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdVfrm *record = sfmpv_Inf2Vfrm(player, body);
    SfdSlot *found;
    SfdSlot *current;
    if (record->used != 1) {
        return sfd_ReportError(player, 0xFF000F0E);
    }
    found = SFMPVF_SearchFrmObj(player, body);
    current = mpv->current;
    if (current != found) {
        return sfd_ReportError(player, 0xFF000F0F);
    }
    record->used = 0;
    SFMPVF_EndDrawFrm(current);
    return 0;
}

SfdVfrm *sfmpv_Inf2Vfrm(SfdPly *player, char *body);

// src: DW4 src/cri/sfmpv.c SFD_LockFrm
void SFD_LockFrm(SfdPly *player, char *body)  {
    SfdSlot *slot;
    if (SFLIB_CheckHn(player) != 0) {
        sfd_ReportError(0, 0xFF000188);
        return;
    }
    slot = SFMPVF_SearchFrmObj(player, body);
    if (slot == 0) {
        sfd_ReportError(player, 0xFF000F30);
    } else {
        slot->refs++;
    }
    player->plyInf.lockCnt++;
}

// src: DW4 src/cri/sfmpv.c SFD_UnlockFrm
void SFD_UnlockFrm(SfdPly *player, char *body)  {
    SfdSlot *slot;
    int count;
    if (SFLIB_CheckHn(player) != 0) {
        sfd_ReportError(0, 0xFF000189);
    } else {
        slot = SFMPVF_SearchFrmObj(player, body);
        if (slot == 0) {
            sfd_ReportError(player, 0xFF000F31);
        } else {
            count = slot->refs - 1;
            slot->refs = count < 0 ? 0 : count;
        }
        player->plyInf.lockCnt--;
    }
}

SfdSlot *SFMPVF_SearchFrmObj(SfdPly *player, char *body);

int SFMPVF_IsTermDec(SfdPly *player);

int SFMPVF_GetNumFrm(SfdPly *player);

void SFMPVF_EndDrawFrm(SfdSlot *slot);

SfdSlot *SFMPVF_HoldFrm(SfdPly *player, int *out);

SfdVfrm *sfmpv_GetVfrmDataFromFrmInf(SfdPly *player, char *body) {
    return (SfdVfrm *)(body - 4);
}

int SFSET_GetCond(void *hn, int cond);

int sfmpv_IsEmptyBpic(char *player, int type, int *ck) {
    if (type != 3) {
        return 0;
    }
    if (SFSET_GetCond(player, 7) != 0) {
        return 0;
    }
    {
        int *w = (int *)(player + 0x90C);
        int *cnt = (int *)(player + 0x94C);

        int empty = MPV_IsEmptyBpic((unsigned char *)ck[0], ck[1], w[2] * w[3]);

        if (empty != 0) {
            cnt[4]++;
        }
        return empty;
    }
}
