// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_scan.c */
/* CRI Sofdec video: decoder conditions, the ready and ended flags, joining streams, which pictures to skip, and
   handing frames out.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mpv_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

void sfmpv_SetFrmInf(SfdPly *player, SfdSlot *slot, SfdFrameInfo **out);
int sfmpv_IsPrepEnd(SfdPly *player);
void sfmpv_FixedStartTtu(SfdPly *player);
void sfmpv_SetTermDst(SfdPly *player, int value);
int sfmpv_CalcVideoTotTime(SfdPly *player);
int sfmpv_CalcAudioTotTime(SfdPly *player);
void sfmpv_GetDtime(SfdPly *player, int unused, int *first, int *second);
SfdVfrm *sfmpv_GetVfrmDataFromFrmInf(SfdPly *player, char *body);
SfdSlot *SFMPVF_SearchFrmObj(SfdPly *player, char *body);
int SFMPVF_IsTermDec(SfdPly *player);
int SFMPVF_GetNumFrm(SfdPly *player);
void SFMPVF_EndDrawFrm(SfdSlot *slot);
SfdSlot *SFMPVF_HoldFrm(SfdPly *player, int *out);

/* Sets one numbered setting of a decoder's picture decoder; with no decoder given, of all picture decoders made
   later. Setting 5 (brightness adjustment) is always forced off here. An invalid decoder record is reported as an
   error, as is a setting the picture decoder refuses.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFD_SetMpvCond
void SFD_SetMpvCond(void *sfd, int mode, int value) {
    SfdPly *player = sfd;
    void *h = 0;
    if (player != 0) {
        SfdMpv *mpv;
        if (SFLIB_CheckHn(player) != 0) {
            SFLIB_SetErr(0, 0xff000181);
            return;
        }
        mpv = player->trn[2].hn.mpv;
        h = mpv->handle;
    }
    if (MPV_SetCond(h, mode, mode != 5 ? value : 0) != 0) {
        SFLIB_SetErr(player, 0xff000f12);
        return;
    }
}

/* Sends one kind of the extra data stored in the picture track to a pipe, and has a function called when some has
   gone in. Out: 0, or an error for an invalid decoder record.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFD_SetVideoUsrSj
int SFD_SetVideoUsrSj(SfdPly *player, int index, SfdSj *sj, M2vUsrDatFn fn, void *obj) {
    SfdMpv *mpv;
    if (SFLIB_CheckHn(player) != 0) {
        return SFLIB_SetErr(0, 0xFF000184);
    }
    mpv = player->trn[2].hn.mpv;
    MPV_SetUsrSj(mpv->handle, index, sj, fn, obj);
    return 0;
}

/* Marks the picture stage's output as ready once its input is ready and enough has been decoded, and fixes the movie
   clock's starting point then.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_ChkPrepFlg
void sfmpv_ChkPrepFlg(SfdPly *player) {
    SfdTrnSlot *streams = &player->trn[2];
    int target = streams->bufOut[0];
    int source = streams->bufIn;
    if (SFBUF_GetPrepFlg(player, target) != 1 && SFBUF_GetPrepFlg(player, source) == 1
        && sfmpv_IsPrepEnd(player) != 0) {
        SFBUF_SetPrepFlg(player, target, 1);
        sfmpv_FixedStartTtu(player);
    }
}

/* Says whether enough pictures are decoded for the movie to start: the number one of the settings asks for, or all
   the picture memories if that is fewer.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_IsPrepFrmEnough
int sfmpv_IsPrepFrmEnough(SfdPly *player) {
    int need = player->cond[23];
    int nfrm = player->cre.nfrm;

    if (need == -1) {
        need = nfrm;
    }
    if (nfrm < need) {
        need = nfrm;
    }
    if (SFMPVF_GetNumFrm(player) < need) {
        return 0;
    }
    return 1;
}

/* Marks the picture stage's output as finished once the last picture has been handed out. A movie in which not one
   picture was decoded is also set to have no pictures.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_ChkTermFlg
void sfmpv_ChkTermFlg(SfdPly *player) {
    SfdPlyInf *decode = &player->plyInf;
    int status = SFMPVF_GetNumFrm(player);
    if (status == -1 || (SFMPVF_IsTermDec(player) != 0 && status == 1 && decode->frmOut != 0)) {
        sfmpv_SetTermDst(player, 1);
        if (decode->numTotalDec == 0) {
            SFSET_SetCond(player, 5, 0);
        }
    }
}

/* Reports an error when the picture input is so full that not even one more pack fits, which would leave the decoder
   stuck.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_CheckViBufSiz
int sfmpv_CheckViBufSiz(SfdPly *player) {
    int index = player->trn[2].bufIn;
    int total = SFBUF_GetRingBufSiz(player, index);
    if (total - SFBUF_RingGetDataSiz(player, index) < player->cre.unit) {
        return SFLIB_SetErr(player, 0xFF000F1C);
    }
    return 0;
}

/* Gives the first piece of the picture input's waiting data, without taking it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_PeekChnk
void sfmpv_PeekChnk(SfdPly *player, SfdSjChunk *out) {
    SfdBufStat info;
    if (SFBUF_RingGetRead(player, player->trn[2].bufIn, &info) != 0) {
        out->data = 0;
        out->len = 0;
    } else {
        out->data = info.ck0.data;
        out->len = info.ck0.len;
    }
}

/* Adds the length of the file that has just ended to the running time of end-to-end play. The length comes from the
   file's sound if the movie has sound, otherwise from its pictures. The picture clock's starting marks are then
   cleared for the next file. Out: 0, or -1 when the sound's length is not known yet.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_ConcatSub
int sfmpv_ConcatSub(SfdPly *player) {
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

/* Says whether a picture of the given type (1 stand-alone, 2 forward-guessed, 3 in-between) would be built on a
   picture that was skipped or lost, and so cannot be decoded properly.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_IsDefect
int sfmpv_IsDefect(SfdPly *player, int kind) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    unsigned int mode = mpv->picstat;
    int result = 0;
    switch (mode) {
    case 4: /* match: the empty case decides the order of the compares. */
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

/* Says whether pictures of the given type are not to be decoded at all, by three settings that allow each type.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_IsPtypeSkip
int sfmpv_IsPtypeSkip(SfdPly *player, unsigned int kind) {
    int *cond = player->cond;
    int value;

    switch (kind) {
    case 1:
        value = cond[2];
        break;
    case 2:
        value = cond[3];
        break;
    case 3:
        value = cond[4];
        break;
    default:
        return 1;
    }
    return value == 0;
}

/* Decides whether a picture would reach the screen too late and should be skipped to catch up. In: the decoder; the
   picture's type. Out: 1 to skip it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_IsLate
int sfmpv_IsLate(SfdPly *player, unsigned int type) {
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

    /* Step 1. Work out the picture's showing time. */
    if (ofs->valid == 0) {
        time = 0;
    } else {
        time = cur->time - ofs->time + timer->tally.total;
    }
    unit = cur->unit;
    /* Step 2. A game-supplied function, if set, decides. */
    if (timer->isSkipFn != 0) {
        return timer->isSkipFn(player, type, time, unit);
    }
    /* Step 3. Stand-alone and forward-guessed pictures are judged by the time of the next stand-alone picture, since
       later pictures depend on them. */
    if (type == 1) {
        SFTIM_UpdateItime(timer, time);
    }
    if (type == 1 || type == 2) {
        time = SFTIM_GetNextItime(timer, time);
    }
    /* Step 4. At normal speed, never skip more than the set number in a row. */
    if (SFTIM_GetSpeed(player) <= 1000 && mpv->nskip >= player->cond[38]) {
        return 0;
    }
    /* Step 5. Compare the clock with the showing time less the time decoding takes; if the clock is already past it,
       count a skip and answer 1. */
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

/* Hands out the next picture to show, or none, and makes that picture's time the clock's present reference. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPV_GetRead
int SFMPV_GetRead(SfdPly *player, SfdFrameInfo **out) {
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

/* Takes back the picture that was handed out. Giving back any picture but that one is an error. Out: 0, or the
   error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_AddReadSub
int sfmpv_AddReadSub(SfdPly *player, char *body) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdVfrm *record = sfmpv_GetVfrmDataFromFrmInf(player, body);
    SfdSlot *found;
    SfdSlot *current;
    if (record->used != 1) {
        return SFLIB_SetErr(player, 0xFF000F0E);
    }
    found = SFMPVF_SearchFrmObj(player, body);
    current = mpv->current;
    if (current != found) {
        return SFLIB_SetErr(player, 0xFF000F0F);
    }
    record->used = 0;
    SFMPVF_EndDrawFrm(current);
    return 0;
}

/* Holds a decoded picture so the decoder does not use its memory again, for a game that wants to keep showing it.
   Holds are counted. An invalid decoder record is reported as an error, as is a picture that is not one of the
   decoder's.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFD_LockFrm
void SFD_LockFrm(SfdPly *player, char *body) {
    SfdSlot *slot;
    if (SFLIB_CheckHn(player) != 0) {
        SFLIB_SetErr(0, 0xFF000188);
        return;
    }
    slot = SFMPVF_SearchFrmObj(player, body);
    if (slot == 0) {
        SFLIB_SetErr(player, 0xFF000F30);
    } else {
        slot->refs++;
    }
    player->plyInf.lockCnt++;
}

/* Lets go of a picture held by SFD_LockFrm. An invalid decoder record is reported as an error, as is a picture that
   is not one of the decoder's.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFD_UnlockFrm
void SFD_UnlockFrm(SfdPly *player, char *body) {
    SfdSlot *slot;
    int count;
    if (SFLIB_CheckHn(player) != 0) {
        SFLIB_SetErr(0, 0xFF000189);
    } else {
        slot = SFMPVF_SearchFrmObj(player, body);
        if (slot == 0) {
            SFLIB_SetErr(player, 0xFF000F31);
        } else {
            count = slot->refs - 1;
            slot->refs = count < 0 ? 0 : count;
        }
        player->plyInf.lockCnt--;
    }
}

/* Gives the picture record that a picture's details block sits inside (the block starts 4 bytes into the record).
   Games: Both games.
   Versions: Japanese. */
SfdVfrm *sfmpv_GetVfrmDataFromFrmInf(SfdPly *player, char *body) {
    return (SfdVfrm *)(body - 4);
}

/* Says whether an in-between picture changes nothing on screen and can be skipped, unless a setting forbids skipping
   these. Each one found is counted.
   Games: Both games.
   Versions: Japanese. */
int sfmpv_IsEmptyBpic(SfdPly *player, int type, SfdSjChunk *chunk) {
    SfdMvInf *inf;
    SfdPlyInf *plyInf;
    int empty;

    if (type != 3) {
        return 0;
    }
    if (SFSET_GetCond(player, 7) != 0) {
        return 0;
    }
    inf = &player->mvInf;
    plyInf = &player->plyInf;
    empty = MPV_IsEmptyBpic((unsigned char *)chunk->data, chunk->len, inf->mbWidth * inf->mbHeight);
    if (empty != 0) {
        plyInf->numSkipEmptyB++;
    }
    return empty;
}

/* Fills in the details block handed to the game for a decoded picture (size, type, time, memory, error counts, extra
   data, layout) and marks the picture as handed out.
   Games: Both games.
   Versions: Japanese. */
void sfmpv_SetFrmInf(SfdPly *player, SfdSlot *slot, SfdFrameInfo **out) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    M2vPicAtr *pic = &slot->info;
    SfdVfrm *record;

    record = SFMPVF_SearchVfrmData(player, slot);
    *out = &record->inf;
    record->used = 1;
    mpv->current = slot;
    (*out)->width = pic->horizontal_size;
    (*out)->height = pic->vertical_size;
    (*out)->x_mb = pic->mb_width;
    (*out)->y_mb = pic->mb_height;
    (*out)->picType = pic->picture_coding_type;
    (*out)->time = slot->ftime;
    (*out)->unit = slot->tunit;
    (*out)->bufFmt = player->cre.bufFmt;
    (*out)->buf = slot->buf;
    (*out)->errcnt = slot->errcnt;
    (*out)->rcvcnt = slot->rcvcnt;
    (*out)->concat_cnt = slot->concat_cnt;
    (*out)->time_per_file = slot->time_per_file;
    (*out)->cat_time = slot->cat_time;
    (*out)->picUsr = slot->blob;
    (*out)->picture_structure = pic->picture_structure;
    (*out)->chroma_format = pic->chroma_format;
    (*out)->progressive_frame = pic->progressive_frame;
    (*out)->top_field_first = pic->top_field_first;
    (*out)->repeat_first_field = pic->repeat_first_field;
    (*out)->rsv[0] = pic->rsv[0];
    (*out)->rsv[1] = pic->rsv[1];
}
