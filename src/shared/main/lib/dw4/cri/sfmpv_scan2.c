// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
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

int sfmpv_IsVbvEnough(SfdPly *player);

void sfmpv_FixedStartTtu(SfdPly *player);

void sfmpv_SetTermDst(SfdPly *player, int value);

int sfmpv_GetTermSrc(SfdPly *player);

void sfmpv_SetMpvHd(SfdPly *player, int pts, SfdSjChunk *chunk);

void sfmpv_SetMvInf(SfdMvInf *geom, int pts, M2vPicAtr *pic, int x);

int sfmpv_ChkBufSiz(SfdPly *player, SfdMvInf *geom);

void sfmpv_SetSkipTtu(SfdPly *player);

int sfmpv_IsSeekSkip(SfdPly *player);

void sfmpv_GetDtime(SfdPly *player, int unused, int *first, int *second);

void sfmpv_InitFrmObj(SfdSlot *slot, int *ids, int count);

int sfmpv_ReprocessShc(SfdPly *player, SfdMpv *mpv, int *ok);

SfdRecVideo *sfmpv_GetHd(SfdPly *player);

SfdSlot *SFMPVF_SearchFrmObj(SfdPly *player, char *body);

int SFMPVF_IsTermDec(SfdPly *player);

int SFMPVF_GetNumFrm(SfdPly *player);

SfdSlot *SFMPVF_HoldFrm(SfdPly *player, int *out);

int sfmpvf_IsChkFirst(SfdSlot *a, SfdSlot *b);

void SFMPVF_TermDec(SfdPly *player);

SfdMpv *SFMPVF_SetGopStat(SfdPly *player, int value);

void sfmpv_FixedForSeek(SfdPly *player);

// src: DW4 src/cri/sfmpv.c sfmpv_IsVbvEnough
int sfmpv_IsVbvEnough(SfdPly *player)  {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    void *handle = mpv->handle;
    SfdHdrInf *hdr = &player->hdr;
    int value;
    int idx;
    if (sfmpv_GetTermSrc(player) == 1)
        return 1;
    if (hdr->valid != 0 && hdr->video.flag0 == 0)
        return 1;
    MPV_GetBitRate(handle, &value);
    if (value == 0x3FFFF)
        return 1;
    if (SFBUF_GetWTot(player, 1) >= mpv->limit)
        return 1;
    idx = SFTRN_IsSetup(player, 1) == 0;
    if (SFBUF_GetWTot(player, idx) < SFBUF_GetRingBufSiz(player, idx))
        return 0;
    return 1;
}

// src: DW4 src/cri/sfmpv.c sfmpv_FixedStartTtu
void sfmpv_FixedStartTtu(SfdPly *player)  {
    SfdTimeRec *stamp = &player->tim.vofst;
    if (stamp->time != 0x7FFFFFFF) {
        stamp->valid = 1;
    }
}

// src: DW4 src/cri/sfmpv.c sfmpv_SetTermDst
void sfmpv_SetTermDst(SfdPly *player, int value)  {
    SFBUF_SetTermFlg(player, player->trn[2].bufOut[0], value);
}

// src: DW4 src/cri/sfmpv.c sfmpv_FixedForSeek
void sfmpv_FixedForSeek(SfdPly *player)  {
    SfdTimeRec *stamp = &player->tim.tot;
    SfdTrnSlot *streams = &player->trn[2];
    int index = streams->bufIn;
    if (streams->readTot < 0) streams->readTot = SFBUF_GetRTot(player, index) + 4;
    if (stamp->time < 0) *stamp = player->tim.best;
}

int sfmpv_GetTermSrc(SfdPly *player);

// src: DW4 src/cri/sfmpv.c sfmpv_FirstPicAtr
int sfmpv_FirstPicAtr(SfdPly *player, void *sj, M2vPicAtr *pic, SfdSjChunk *chunk)  {
    SfdMvInf *geom = &player->mvInf;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    int pts;
    int x, y, z;
    int n;
    if (geom->bitRate != 0)
        return 0;
    if (MPV_GetBitRate(sj, &pts) != 0)
        return sfd_ReportError(player, 0xFF000F16);
    MPV_GetVbvBufSiz(sj, &x, &y, &z);
    if (SFSET_GetCond(player, 60) == 0)
        mpv->limit = 0;
    else {
        n = SFBUF_GetRingBufSiz(player, 1);
        if (z == -1)
            z = x;
        mpv->limit = z < n ? z : n;
    }
    sfmpv_SetMpvHd(player, pts, chunk);
    sfmpv_SetMvInf(geom, pts, pic, x);
    return sfmpv_ChkBufSiz(player, geom);
}

void sfmpv_SetMpvHd(SfdPly *player, int pts, SfdSjChunk *chunk);

void sfmpv_SetMvInf(SfdMvInf *geom, int pts, M2vPicAtr *pic, int x);

/* The pictures must fit the frame size the decoder was set up for, and its frame buffers must hold a
 * picture: a macroblock takes 1024 bytes as ARGB8888 output (format 2), 384 as YCC 4:2:0. */
// src: DW4 src/cri/sfmpv.c sfmpv_ChkBufSiz
int sfmpv_ChkBufSiz(SfdPly *player, SfdMvInf *geom)  {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdMpvCond *cond = &mpv->cond;
    int fmt = player->cre.bufFmt;
    int count = cond->count;
    unsigned int frmsize;
    int buf;
    int i;
    int mbw, mbh;
    int bufmbw, bufmbh;

    if (cond->max_width * cond->max_height < geom->width * geom->height)
        return sfd_ReportError(player, 0xFF000F17);
    mbw = geom->width / 16;
    mbh = geom->height / 16;
    frmsize = (fmt == 2 ? mbw * mbh * 1024 : mbw * mbh * 384) + 64;
    bufmbw = cond->frm_width / 16;
    bufmbh = cond->frm_height / 16;
    if ((fmt == 2 ? bufmbw * bufmbh * 1024 : bufmbw * bufmbh * 384) + 64 < frmsize)
        return sfd_ReportError(player, 0xFF000F18);
    buf = cond->ta_adr;
    if (buf != 0) {
        for (i = 0; i < count; i++) {
            mpv->bufs.w[i] = buf + i * frmsize;
        }
    } else {
        for (i = 0; i < count; i++) {
        }
    }
    mpv->slotCount = count;
    sfmpv_InitFrmObj(mpv->slots, mpv->bufs.w, count);
    return 0;
}

// src: DW4 src/cri/sfmpv.c sfmpv_IsConcatTimeFix
int sfmpv_IsConcatTimeFix(SfdPly *player)  {
    return player->tim.tally.total >= 0;
}

// src: DW4 src/cri/sfmpv.c sfmpv_IsSeekSkip
int sfmpv_IsSeekSkip(SfdPly *player)  {
    SfdRecSub *link = &player->see.sub;
    SfdTimeRec *cur = &player->tim.cur;
    SfdTimeRec *f280 = &player->tim.vofst;
    if (link->time < 0) {
        return 0;
    }
    if (f280->valid != 0) {
        return 0;
    }
    return UTY_CmpTime(link->time, link->unit, cur->time, cur->unit) == 0;
}

// src: DW4 src/cri/sfmpv.c sfmpv_GetDtime
void sfmpv_GetDtime(SfdPly *player, int unused, int *first, int *second)  {
    int *pending = player->cond;
    *second = pending[43];
    *first = pending[42];
}

// src: DW4 src/cri/sfmpv.c sfmpv_SetSkipTtu
void sfmpv_SetSkipTtu(SfdPly *player)  {
    SfdTimeRec *current = &player->tim.cur;
    SfdTimeRec *latest = &player->tim.latest;
    if (current->time < player->tim.vofst.time) {
        *latest = *current;
    }
}

void sfmpv_InitFrmObj(SfdSlot *slot, int *ids, int count);

SfdVfrm *SFMPVF_SearchVfrmData(SfdPly *player, SfdSlot *target);

// src: DW4 src/cri/sfmpv.c sfmpv_ReprocessShc
int sfmpv_ReprocessShc(SfdPly *player, SfdMpv *mpv, int *ok)  {
    SfdRecVideo *picture;
    SfdSjChunk chunk;
    SfdUserData *user;
    int out[4];
    *ok = 0;
    picture = sfmpv_GetHd(player);
    if (picture == 0)
        return 0;
    if (picture->valid == 0)
        return 0;
    player->tim.state = picture->stamp;
    user = &picture->user;
    chunk.data = user->data;
    chunk.len = user->size;
    if (MPV_DecodePicAtr(mpv->handle, &chunk, out) != 0)
        return sfd_ReportError(player, 0xFF000F1B);
    *ok = 1;
    return 0;
}

SfdRecVideo *sfmpv_GetHd(SfdPly *player);

// src: DW4 src/cri/sfmpv.c SFMPVF_SearchFrmObj
SfdSlot *SFMPVF_SearchFrmObj(SfdPly *player, char *body)  {
    SfdVfrm *record = player->vfrm;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdSlot *slot = mpv->slots;
    int i;
    for (i = 0; i < 16; i++) {
        if ((char *)&record->inf == body) {
            return slot;
        }
        record++;
        slot++;
    }
    return 0;
}

// src: DW4 src/cri/sfmpv.c SFMPVF_SearchVfrmData
SfdVfrm *SFMPVF_SearchVfrmData(SfdPly *player, SfdSlot *target)  {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    int i = 0;
    int count = mpv->slotCount;
    SfdSlot *slot = mpv->slots;
    SfdVfrm *record;
    if (count > 0) {
        record = player->vfrm;
        do {
            /* matching construct: hand — the candidate is taken before the
               advance, so the compare sits in the copy's delay slot */
            SfdVfrm *found = record;
            record++;
            if (slot == target) {
                return found;
            }
            i++;
            slot++;
        } while (i < count);
    }
    return 0;
}

// src: DW4 src/cri/sfmpv.c SFMPVF_TermDec
void SFMPVF_TermDec(SfdPly *player)  {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    mpv->termflg = 1;
}

// src: DW4 src/cri/sfmpv.c SFMPVF_IsTermDec
int SFMPVF_IsTermDec(SfdPly *player)  {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    return mpv->termflg;
}

// src: DW4 src/cri/sfmpv.c SFMPVF_SetGopStat
SfdMpv *SFMPVF_SetGopStat(SfdPly *player, int value)  {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    mpv->gopstat = value;
    return mpv;
}

// src: DW4 src/cri/sfmpv.c SFMPVF_GetNumFrm
int SFMPVF_GetNumFrm(SfdPly *player)  {
    char guard[16];
    SfdMpv *mpv;
    SfdSlot *slot;
    int count;
    int i;
    int n;
    sfd_Lock(guard);
    mpv = player->trn[2].hn.mpv;
    count = 0;
    slot = mpv->slots;
    n = mpv->slotCount;
    for (i = 0; i < n; i++) {
        if (slot->state == 2 || slot->state == 4) {
            count++;
        }
        slot++;
    }
    if (mpv->termflg == 1 && count == 0) {
        count = -1;
    }
    sfd_Unlock(guard);
    return count;
}

// src: DW4 src/cri/sfmpv.c SFMPVF_HoldFrm
SfdSlot *SFMPVF_HoldFrm(SfdPly *player, int *out)  {
    int c;
    SfdSlot *best = 0;
    int n = 0;
    SfdMpv *mpv;
    SfdSlot *slot;
    int i, cnt;
    sfd_Lock(&c);
    mpv = player->trn[2].hn.mpv;
    cnt = mpv->slotCount;
    slot = mpv->slots;
    *out = 0;
    for (i = 0; i < cnt; i++, slot++) {
        if (slot->state == 2 || slot->state == 4) {
            if (sfmpvf_IsChkFirst(best, slot) != 0) best = slot;
            n++;
        }
    }
    if (n == 1 && mpv->termflg != 0) *out = n;
    sfd_Unlock(&c);
    return best;
}

// src: DW4 src/cri/sfmpv.c sfmpvf_IsChkFirst
int sfmpvf_IsChkFirst(SfdSlot *a, SfdSlot *b)  {
    int result;
    result = 1;
    if (a != 0) {
        result = a->ftime > b->ftime;
    }
    return result;
}
