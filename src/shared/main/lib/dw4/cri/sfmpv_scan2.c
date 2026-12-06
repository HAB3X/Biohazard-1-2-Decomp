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

void sfmpv_RingAddRead(SfdPly *player, int n);

/* Skips the video input up to the next delimiter in `mask`, or to three bytes short of its end. */
// src: DW4 src/cri/sfmpv.c sfmpv_GoDdelim
void sfmpv_GoDdelim(SfdPly *player, SfdSj *sj, int mask)
{
    SfdBufStat area;
    SfdDelim code;
    char *p;
    int n;

    if (SFBUF_RingGetRead(player, player->trn[2].bufIn, &area) != 0)
        return;
    if (area.ck0.len == 0)
        return;
    p = sfmpv_SearchDelim(&area, mask, &code);
    if (p == 0) {
        n = area.ck0.len + area.ck1.len - 3;
        if (n < 0)
            n = 0;
    } else if (p >= area.ck0.data && p < area.ck0.data + area.ck0.len)
        n = p - area.ck0.data;
    else if (p >= area.ck1.data && p < area.ck1.data + area.ck1.len)
        n = p - area.ck1.data + area.ck0.len;
    else
        n = 0;
    sfmpv_RingAddRead(player, n);
}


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

void sfmpv_InitPicUsr(SfdBufPool *pool);

/* Gives the decoder count buffers of size bytes at base for the pictures' user data (none turns it off): two
   for the pictures being decoded, the rest for the frame pool. */
// src: DW4 src/cri/sfmpv.c SFD_SetPicUsrBuf
int SFD_SetPicUsrBuf(void *sfd, char *base, int count, int size) {
    SfdPly *player = sfd;
    SfdMpv *mpv;
    SfdBufPool *pool;
    int i;

    if (SFLIB_CheckHn(player) != 0) {
        return sfd_ReportError(0, 0xFF000185);
    }
    mpv = player->trn[2].hn.mpv;
    pool = &mpv->pool;
    if (base == 0 || count == 0 || size == 0) {
        sfmpv_InitPicUsr(pool);
        return 0;
    }
    if (count < player->cre.nfrm + 4) {
        return sfd_ReportError(player, 0xFF000F1D);
    }
    pool->base = base;
    pool->slot[0].data = base;
    base += size;
    pool->count = count;
    count -= 2;
    pool->slot[1].data = base;
    base += size;
    pool->size = size;
    pool->slot[0].len = 0;
    pool->slot[1].len = 0;
    for (i = 0; i < ((count < 17) ? count : 16); i++) {
        pool->slot[i + 2].data = base;
        pool->slot[i + 2].len = 0;
        base += size;
    }
    return 0;
}

char *sfmpv_SearchDelim(SfdBufStat *ring, int mask, SfdDelim *code);
char *sfmpv_BsearchDelim(SfdBufStat *ring, int mask, SfdDelim *code);
int sfmpv_NeedSafeDlmRefresh(SfdBufStat *ring, SfdDelim code, char *dlm);
int sfmpv_CalcDistance(SfdBufStat *ring, char *addr);
int sfmpv_CheckViBufSiz(SfdPly *player);
int sfmpv_IsPtypeSkip(SfdPly *player, unsigned int kind);
int sfmpv_IsEmptyBpic(SfdPly *player, unsigned int type, SfdSjChunk *chunk);
int sfmpv_IsDefect(SfdPly *player, int kind);
int sfmpv_IsLate(SfdPly *player, unsigned int type);
void sfmpv_UpdateDefect(SfdPly *player, M2vPicAtr *pic, int kind);
int sfmpv_ChkMpvErr(SfdPly *player, unsigned int status, int n, int code);
void sfmpv_AddRtotSj(SfdPly *player, int amount);

/* How many bytes of the video input the next decoding step may take, and in *code the start code they begin with
   (0 when they only lead up to one). */
// src: DW4 src/cri/sfmpv.c sfmpv_GetActiveSize
int sfmpv_GetActiveSize(SfdPly *player, int *size, int *code) {
    SfdBufStat inf;
    int bufin = player->trn[2].bufIn;
    char *p;
    SfdDelim dcode;
    char *dlm;
    char *dlmend;
    char *end;
    SfdDelim found;
    int ret;
    int n;

    *size = 0;
    *code = 0;
    ret = SFBUF_RingGetRead(player, bufin, &inf);
    if (ret != 0) {
        return ret;
    }
    if (inf.ck0.len == 0) {
        return 0;
    }
    p = sfmpv_SearchDelim(&inf, SFD_DLM_END | SFD_DLM_SEQ | SFD_DLM_GOP | SFD_DLM_PIC | SFD_DLM_SLICE, &dcode);
    if (p != inf.ck0.data) {
        if (p != 0) {
            *size = sfmpv_CalcDistance(&inf, p);
        } else {
            n = inf.ck0.len + inf.ck1.len - 3;
            *size = (n < 0) ? 0 : n;
        }
        return 0;
    }
    *size = 4;
    *code = dcode;
    if (dcode & SFD_DLM_END) {
        return 0;
    }
    SFBUF_RingGetDlm(player, bufin, &dlm, &dlmend);
    if (sfmpv_NeedSafeDlmRefresh(&inf, dcode, dlm)) {
        dlm = 0;
        if (inf.ck1.len == 0) {
            end = inf.ck0.data + inf.ck0.len;
        } else {
            end = inf.ck1.data + inf.ck1.len;
        }
        if (dlmend != end) {
            dlmend = end;
            p = sfmpv_BsearchDelim(&inf, SFD_DLM_END | SFD_DLM_SEQ | SFD_DLM_GOP | SFD_DLM_PIC, &found);
            dlm = p;
            SFBUF_RingSetDlm(player, bufin, p, dlmend);
        }
    }
    if (dlm == 0) {
        return sfmpv_CheckViBufSiz(player);
    }
    found = MPV_CheckDelim((unsigned char *)dlm);
    switch ((unsigned int)found) {
    case SFD_DLM_GOP:
        if (dcode & SFD_DLM_SEQ) {
            p = sfmpv_SearchDelim(&inf, SFD_DLM_GOP, &dcode);
            if (p == 0 || p == dlm) {
                return sfmpv_CheckViBufSiz(player);
            }
        }
        break;
    case SFD_DLM_PIC:
        if (dcode & (SFD_DLM_SEQ | SFD_DLM_GOP)) {
            p = sfmpv_SearchDelim(&inf, SFD_DLM_PIC, &dcode);
            if (p == 0 || p == dlm) {
                return sfmpv_CheckViBufSiz(player);
            }
        }
        break;
    case SFD_DLM_SEQ:
    case SFD_DLM_END:
    default:
        break;
    }
    *size = sfmpv_CalcDistance(&inf, dlm);
    return 0;
}

/* Whether the delimiter the ring remembers is no longer a safe next start code (1) or still is (0). */
// src: DW4 src/cri/sfmpv.c sfmpv_NeedSafeDlmRefresh
int sfmpv_NeedSafeDlmRefresh(SfdBufStat *ring, SfdDelim code, char *dlm)  {
    char tmp[4];
    int n;
    char *p;

    if (dlm == 0) {
        return 1;
    }
    if (dlm == ring->ck0.data) /* Outbreak's has no near-start test */
        return 1;
    if (dlm >= ring->ck0.data && dlm < ring->ck0.data + ring->ck0.len) {
        n = dlm + 4 - (ring->ck0.data + ring->ck0.len);
        if (n > 0) {
            if (n > ring->ck1.len) {
                return 1;
            }
            memcpy(tmp, dlm, 4 - n);
            memcpy(tmp + 4 - n, ring->ck1.data, n);
        } else {
            memcpy(tmp, dlm, 4);
        }
    } else if (dlm >= ring->ck1.data && dlm < ring->ck1.data + ring->ck1.len) {
        n = dlm + 4 - (ring->ck1.data + ring->ck1.len);
        if (n > 0) {
            return 1;
        }
        memcpy(tmp, dlm, 4);
    } else {
        return 1;
    }
    switch ((unsigned int)MPV_CheckDelim((unsigned char *)tmp)) {
    case SFD_DLM_SEQ:
    case SFD_DLM_END:
        break;
    case SFD_DLM_GOP:
        if ((code & SFD_DLM_SEQ) == 0) {
            break;
        }
        p = sfmpv_SearchDelim(ring, SFD_DLM_GOP, &code);
        if (p == 0 || p == dlm) {
            return 1;
        }
        break;
    case SFD_DLM_PIC:
        if ((code & (SFD_DLM_SEQ | SFD_DLM_GOP)) == 0) {
            break;
        }
        p = sfmpv_SearchDelim(ring, SFD_DLM_PIC, &code);
        if (p == 0 || p == dlm) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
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

/* Whether the next picture, of the type just read, is to be skipped: on request, while seeking, when its type or
   an empty B picture is not wanted, when it depends on a damaged picture or when decoding has fallen behind. */
// src: DW4 src/cri/sfmpv.c sfmpv_IsSkip
int sfmpv_IsSkip(SfdPly *player, SfdSjChunk *chunk) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    M2vPicAtr *pic = &mpv->pic;
    int skip;
    int busy;
    unsigned int type;

    if (SFSET_GetCond(player, 47) == 1) {
        return 1;
    }
    if (SFSET_GetCond(player, 39) == 1) {
        return 0;
    }
    if (mpv->tmpref_adj != 0) {
        return 0;
    }
    type = pic->picture_coding_type;
    busy = sfmpv_IsSeekSkip(player);
    skip = 1;
    if (busy == 0 && sfmpv_IsPtypeSkip(player, type) == 0 && sfmpv_IsEmptyBpic(player, type, chunk) == 0
        && sfmpv_IsDefect(player, type) == 0) {
        skip = sfmpv_IsLate(player, type) != 0;
    }
    sfmpv_UpdateDefect(player, pic, skip);
    return skip;
}

/* Moves the decoder's damage state on after a picture: a clean I or P picture ends it, and a new group of
   pictures with a broken link starts it again. */
// src: DW4 src/cri/sfmpv.c sfmpv_UpdateDefect
void sfmpv_UpdateDefect(SfdPly *player, M2vPicAtr *pic, int kind) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    void *handle = mpv->handle;
    int mode = mpv->picstat;
    int a, b;
    if (mpv->newgop != 0) {
        MPV_GetLinkFlg(handle, &a, &b);
        if (a == 0 && b == 1) {
            mode = 2;
        }
        if (a == 1) {
            mode = 5;
        }
    }
    if (kind == 1) {
        if (pic->picture_coding_type == 1 || pic->picture_coding_type == 2) {
            mode = 2;
        }
    } else if (mode == 2)
        mode = 3;
    else if (mode == 3)
        mode = 5;
    mpv->picstat = mode;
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

/* Skips one picture of the stream, counting it by its type. */
// src: DW4 src/cri/sfmpv.c sfmpv_SkipFrm
int sfmpv_SkipFrm(SfdPly *player, SfdSj *sj) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    void *handle = mpv->handle;
    M2vPicAtr *pic = &mpv->pic;
    int before;
    int status;
    int used;
    int ret;

    sfmpv_SetSkipTtu(player);
    before = SJRBF_GetFlowCnt(sj, 0, 1);
    status = MPV_SkipFrmSj(handle, sj);
    used = SJRBF_GetFlowCnt(sj, 0, 1) - before;
    ret = sfmpv_ChkMpvErr(player, status, used, 0xFF000F07);
    sfmpv_AddRtotSj(player, used);
    if (ret != 0) {
        return ret;
    }
    SFPLY_AddSkipPic(player, 1, pic->picture_coding_type);
    return 0;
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
