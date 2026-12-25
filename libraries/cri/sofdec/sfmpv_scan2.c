// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_scan2.c */
/* CRI Sofdec video: how much input to decode next, what to skip, seeking, and the handle's decoded frames.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mpv.h"
#include "cri/uty.h"
#include "cri/string_2.h"

int sfmpv_GetTermSrc(SfdPly *player);
void sfmpv_SetMpvHd(SfdPly *player, int pts, SfdSjChunk *chunk);
void sfmpv_SetMvInf(SfdMvInf *geom, int pts, M2vPicAtr *pic, int x);
int sfmpv_ChkBufSiz(SfdPly *player, SfdMvInf *geom);
void sfmpv_SetSkipTtu(SfdPly *player);
int sfmpv_IsSeekSkip(SfdPly *player);
void sfmpv_InitFrmObj(SfdSlot *slot, int *ids, int count);
void sfmpv_RingAddRead(SfdPly *player, int n);
SfdRecVideo *sfmpv_GetHd(SfdPly *player);
int sfmpvf_IsChkFirst(SfdSlot *a, SfdSlot *b);
void sfmpv_InitPicUsr(SfdBufPool *pool);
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

/* Steps the picture input forward to the next mark of the wanted kinds, or, when none is in sight, to three bytes
   short of the end of what has arrived (a mark could be cut off there).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_GoDdelim
void sfmpv_GoDdelim(SfdPly *player, SfdSj *sj, int mask)
{
    SfdBufStat area;
    SfdDelim code;
    char *p;
    int n;

    if (SFBUF_RingGetRead(player, player->trn[2].bufIn, &area) != 0) {
        return;
    }
    if (area.ck0.len == 0) {
        return;
    }
    p = sfmpv_SearchDelim(&area, mask, &code);
    if (p == 0) {
        n = area.ck0.len + area.ck1.len - 3;
        if (n < 0) {
            n = 0;
        }
    } else if (p >= area.ck0.data && p < area.ck0.data + area.ck0.len) {
        n = p - area.ck0.data;
    } else if (p >= area.ck1.data && p < area.ck1.data + area.ck1.len) {
        n = p - area.ck1.data + area.ck0.len;
    } else {
        n = 0;
    }
    sfmpv_RingAddRead(player, n);
}

/* Says whether enough picture data has arrived to start decoding without stalling: as much as the movie says its
   holding area needs, or a full input area. It also answers yes when the input has had its last data, when the
   header says the rate is not fixed, or when the file gives no rate.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_IsVbvEnough
int sfmpv_IsVbvEnough(SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    void *handle = mpv->handle;
    SfdHdrInf *hdr = &player->hdr;
    int value;
    int idx;
    if (sfmpv_GetTermSrc(player) == 1) {
        return 1;
    }
    if (hdr->valid != 0 && hdr->video.flag0 == 0) {
        return 1;
    }
    MPV_GetBitRate(handle, &value);
    if (value == 0x3FFFF) {
        return 1;
    }
    if (SFBUF_GetWTot(player, 1) >= mpv->limit) {
        return 1;
    }
    idx = SFTRN_IsSetup(player, 1) == 0;
    if (SFBUF_GetWTot(player, idx) < SFBUF_GetRingBufSiz(player, idx)) {
        return 0;
    }
    return 1;
}

/* Fixes the time of the movie's first picture as the clock's starting point, once such a time is known.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_FixedStartTtu
void sfmpv_FixedStartTtu(SfdPly *player) {
    SfdTimeRec *stamp = &player->tim.vofst;
    if (stamp->time != 0x7FFFFFFF) {
        stamp->valid = 1;
    }
}

/* Sets the "finished" mark of the picture stage's output.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_SetTermDst
void sfmpv_SetTermDst(SfdPly *player, int value) {
    SFBUF_SetTermFlg(player, player->trn[2].bufOut[0], value);
}

/* Gives a decoder memory for the extra data stored with pictures: `count` units of `size` bytes. Two units are
   working room and the rest go one to each picture memory. Giving none switches the feature off. Out: 0; an error
   for an invalid decoder record or too few units for the pictures.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFD_SetPicUsrBuf
int SFD_SetPicUsrBuf(void *sfd, char *base, int count, int size) {
    SfdPly *player = sfd;
    SfdMpv *mpv;
    SfdBufPool *pool;
    int i;

    if (SFLIB_CheckHn(player) != 0) {
        return SFLIB_SetErr(0, 0xFF000185);
    }
    mpv = player->trn[2].hn.mpv;
    pool = &mpv->pool;
    if (base == 0 || count == 0 || size == 0) {
        sfmpv_InitPicUsr(pool);
        return 0;
    }
    if (count < player->cre.nfrm + 4) {
        return SFLIB_SetErr(player, 0xFF000F1D);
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

/* Works out how much of the picture input the next decoding step may safely take, and which mark it begins with. A
   piece is safe only when the whole of it has arrived, which is known when the mark that follows it is in sight. In:
   the decoder; `size`, set to the bytes; `code`, set to the mark (0 for bytes to step over). Out: 0, or an error.
   Games: Both games.
   Versions: Japanese. */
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
    /* Step 1. Look at the waiting data. If it does not start at a mark, the bytes up to the next mark (or all but
       the last three) are to be stepped over. */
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
    /* Step 2. It starts at a mark. An end mark is 4 bytes and needs no more. */
    *size = 4;
    *code = dcode;
    if (dcode & SFD_DLM_END) {
        return 0;
    }
    /* Step 3. Find the last mark in the data, remembered from before when it is still good, searched for again when
       not. Without one, the piece is not complete yet. */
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
    /* Step 4. The piece runs up to that last mark, but a sequence or group header is only complete when a later mark
       of the next level has arrived too. */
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

/* Says whether the last-mark position remembered for a ring area can no longer be trusted and must be searched for
   again. Out: 1 when it must (none remembered, it is at the very front, it is outside the data, it is cut off at the
   end, or it is not the right kind for what the data begins with); 0 when it still holds.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_NeedSafeDlmRefresh
int sfmpv_NeedSafeDlmRefresh(SfdBufStat *ring, SfdDelim code, char *dlm) {
    char tmp[4];
    int n;
    char *p;

    if (dlm == 0) {
        return 1;
    }
    if (dlm == ring->ck0.data) {
        return 1;
    }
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

/* At the end of the pictures, records for the jump record how much input was read and the time of the last picture,
   unless they are already known.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_FixedForSeek
void sfmpv_FixedForSeek(SfdPly *player) {
    SfdTimeRec *stamp = &player->tim.tot;
    SfdTrnSlot *streams = &player->trn[2];
    int index = streams->bufIn;
    if (streams->readTot < 0) {
        streams->readTot = SFBUF_GetRTot(player, index) + 4;
    }
    if (stamp->time < 0) {
        *stamp = player->tim.best;
    }
}

/* Does the one-time work at a movie's first picture: reads the data rate and the size of holding area the movie asks
   for, sets how much input counts as "enough to start", copies the header into the jump record, fills in the movie's
   details, and checks the pictures fit. Out: 0, or an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_FirstPicAtr
int sfmpv_FirstPicAtr(SfdPly *player, void *sj, M2vPicAtr *pic, SfdSjChunk *chunk) {
    SfdMvInf *geom = &player->mvInf;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    int bitRate;
    int vbvSize;
    int y;
    int size;
    int n;

    if (geom->bitRate != 0) {
        return 0;
    }
    if (MPV_GetBitRate(sj, &bitRate) != 0) {
        return SFLIB_SetErr(player, 0xFF000F16);
    }
    MPV_GetVbvBufSiz(sj, &vbvSize, &y, &size);
    if (SFSET_GetCond(player, 60) == 0) {
        mpv->limit = 0;
    } else {
        n = SFBUF_GetRingBufSiz(player, 1);
        if (size == -1) {
            size = vbvSize;
        }
        mpv->limit = size < n ? size : n;
    }
    sfmpv_SetMpvHd(player, bitRate, chunk);
    sfmpv_SetMvInf(geom, bitRate, pic, vbvSize);
    return sfmpv_ChkBufSiz(player, geom);
}

/* Checks that a movie's pictures fit the size the decoder was made for and the memory given for waiting pictures
   (each 16-by-16 block takes 1,024 or 384 bytes, by layout), then sets up the picture memories. Out: 0, or an error
   when the movie is too big.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_ChkBufSiz
int sfmpv_ChkBufSiz(SfdPly *player, SfdMvInf *geom) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdMpvCond *cond = &mpv->cond;
    int fmt = player->cre.bufFmt;
    int count = cond->count;
    unsigned int frmsize;
    int buf;
    int i;
    int mbw, mbh;
    int bufmbw, bufmbh;

    if (cond->max_width * cond->max_height < geom->width * geom->height) {
        return SFLIB_SetErr(player, 0xFF000F17);
    }
    mbw = geom->width / 16;
    mbh = geom->height / 16;
    frmsize = (fmt == 2 ? mbw * mbh * 1024 : mbw * mbh * 384) + 64;
    bufmbw = cond->frm_width / 16;
    bufmbh = cond->frm_height / 16;
    if ((fmt == 2 ? bufmbw * bufmbh * 1024 : bufmbw * bufmbh * 384) + 64 < frmsize) {
        return SFLIB_SetErr(player, 0xFF000F18);
    }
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

/* Says whether the running time of the files joined so far is known.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_IsConcatTimeFix
int sfmpv_IsConcatTimeFix(SfdPly *player) {
    return player->tim.tally.total >= 0;
}

/* Decides whether the next picture is to be skipped, not decoded. It is skipped when only the header is being read,
   during a jump before the wanted time, when its type is switched off, when it is an empty in-between picture, when
   it depends on a lost picture, or when it would be late. "Never skip" and a half-finished picture override all
   that. Out: 1 to skip.
   Games: Both games.
   Versions: Japanese. */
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
    if (mpv->pendfrm != 0) {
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

/* Updates the record of whether the pictures being decoded can be trusted, after each picture. A skipped stand-alone
   or forward-guessed picture spoils the ones that depend on it; a new group of pictures that stands alone clears the
   damage.
   Games: Both games.
   Versions: Japanese. */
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
    } else if (mode == 2) {
        mode = 3;
    } else if (mode == 3) {
        mode = 5;
    }
    mpv->picstat = mode;
}

/* Says whether a picture comes before the time a jump asked for, while no picture has been shown yet; such pictures
   are skipped.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_IsSeekSkip
int sfmpv_IsSeekSkip(SfdPly *player) {
    SfdRecSub *link = &player->see.sub;
    SfdTimeRec *cur = &player->tim.cur;
    SfdTimeRec *start = &player->tim.vofst;
    if (link->time < 0) {
        return 0;
    }
    if (start->valid != 0) {
        return 0;
    }
    return UTY_CmpTime(link->time, link->unit, cur->time, cur->unit) == 0;
}

/* Gives the two settings that together say how long before its showing time a picture must be decoded (their
   quotient, in seconds).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_GetDtime
void sfmpv_GetDtime(SfdPly *player, int unused, int *first, int *second) {
    int *cond = player->cond;
    *second = cond[43];
    *first = cond[42];
}

/* Skips one picture in the input without decoding it, and counts it by its type. Out: 0, or an error.
   Games: Both games.
   Versions: Japanese. */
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

/* Remembers the time of a skipped picture that comes before the first picture shown.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_SetSkipTtu
void sfmpv_SetSkipTtu(SfdPly *player) {
    SfdTimeRec *current = &player->tim.cur;
    SfdTimeRec *latest = &player->tim.latest;
    if (current->time < player->tim.vofst.time) {
        *latest = *current;
    }
}

/* After a jump, reads again the picture-track header kept in the jump record, so the decoder knows the picture size
   and rate before any data arrives. `ok` says whether there was one. Out: 0, or an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_ReprocessShc
int sfmpv_ReprocessShc(SfdPly *player, SfdMpv *mpv, int *ok) {
    SfdRecVideo *picture;
    SfdSjChunk chunk;
    SfdUserData *user;
    int out[4];
    *ok = 0;
    picture = sfmpv_GetHd(player);
    if (picture == 0) {
        return 0;
    }
    if (picture->valid == 0) {
        return 0;
    }
    player->tim.state = picture->stamp;
    user = &picture->user;
    chunk.data = user->data;
    chunk.len = user->size;
    if (MPV_DecodePicAtr(mpv->handle, &chunk, out) != 0) {
        return SFLIB_SetErr(player, 0xFF000F1B);
    }
    *ok = 1;
    return 0;
}

/* Finds the decoded-picture record that belongs to a details block handed to the game. Out: the record, or 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPVF_SearchFrmObj
SfdSlot *SFMPVF_SearchFrmObj(SfdPly *player, char *body) {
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

/* Finds the hand-out record that belongs to a decoded picture. Out: the record, or 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPVF_SearchVfrmData
SfdVfrm *SFMPVF_SearchVfrmData(SfdPly *player, SfdSlot *target) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    int count = mpv->slotCount;
    SfdSlot *slot = mpv->slots;
    int i;

    for (i = 0; i < count; i++, slot++) {
        if (slot == target) {
            return &player->vfrm[i];
        }
    }
    return 0;
}

/* Marks picture decoding as finished.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPVF_TermDec
void SFMPVF_TermDec(SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    mpv->termflg = 1;
}

/* Says whether picture decoding has finished.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPVF_IsTermDec
int SFMPVF_IsTermDec(SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    return mpv->termflg;
}

/* Sets the picture stage's note of where it is within a group of pictures.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPVF_SetGopStat
SfdMpv *SFMPVF_SetGopStat(SfdPly *player, int value) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    mpv->gopstat = value;
    return mpv;
}

/* Gives how many decoded pictures are waiting to be shown; -1 when none are and decoding has finished.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPVF_GetNumFrm
int SFMPVF_GetNumFrm(SfdPly *player) {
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

/* Picks the waiting picture with the earliest time: the next one to show. `out` is set to 1 when it is the movie's
   last. Out: the picture, or 0 when none is waiting.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPVF_HoldFrm
SfdSlot *SFMPVF_HoldFrm(SfdPly *player, int *out) {
    int guard;
    SfdSlot *best = 0;
    int n = 0;
    SfdMpv *mpv;
    SfdSlot *slot;
    int i, cnt;
    sfd_Lock(&guard);
    mpv = player->trn[2].hn.mpv;
    cnt = mpv->slotCount;
    slot = mpv->slots;
    *out = 0;
    for (i = 0; i < cnt; i++, slot++) {
        if (slot->state == 2 || slot->state == 4) {
            if (sfmpvf_IsChkFirst(best, slot) != 0) {
                best = slot;
            }
            n++;
        }
    }
    if (n == 1 && mpv->termflg != 0) {
        *out = n;
    }
    sfd_Unlock(&guard);
    return best;
}

/* Says whether picture `b` should be shown before picture `a`; yes too when there is no `a`.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpvf_IsChkFirst
int sfmpvf_IsChkFirst(SfdSlot *a, SfdSlot *b) {
    int result;
    result = 1;
    if (a != 0) {
        result = a->ftime > b->ftime;
    }
    return result;
}
