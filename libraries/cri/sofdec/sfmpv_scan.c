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

/* Sets one numbered setting of a movie decoder's picture decoder (CRI's MPV library numbers them; 5 is the brightness
   adjustment); with no decoder given, of all picture decoders made later. Setting 5 is always forced off here. An
   invalid decoder record is reported as CRI's error 0xFF000181, and a setting the picture decoder refuses as
   0xFF000F12.
   Called by the movie library as a movie player is set up (MWSFCRE_SetCondSfd) and by its picture options
   (mwPlySetIpicOnly and others), and while a movie plays (sfmpv_SetCondY16).
   Name: CRI's, from Monster Hunter's symbol list.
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

/* Sends one kind of the extra data stored in the picture track to a pipe (CRI's data holder, see libraries/README.md),
   and has a function called when some has gone in. Out: 0, or CRI's error 0xFF000184 for an invalid decoder record.
   Nothing in either game calls it; it came with CRI's library.
   Name: CRI's, from Monster Hunter's symbol list.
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
   Runs over and over while a movie gets ready (sfmpv_ExecServerSub).
   Name: CRI's, from Monster Hunter's symbol list.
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

/* Says whether enough pictures are decoded for the movie to start: the number setting 23 asks for (-1: all the picture
   memories), or all the picture memories if that is fewer. Out: 1 or 0.
   Runs while a movie gets ready (sfmpv_IsPrepEnd).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_IsPrepFrmEnough
int sfmpv_IsPrepFrmEnough(SfdPly *player) {
    int need = player->cond[23];    /* setting 23: pictures to decode before starting; -1 for all */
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

/* Marks the picture stage's output as finished. That happens when no picture is left (the count is -1), or when
   decoding has ended, one picture is left and a picture has already gone out. A movie in which not one picture was
   decoded is also set to have no pictures (setting 5 off).
   Runs over and over while a movie plays (sfmpv_ExecServerSub).
   Name: CRI's, from Monster Hunter's symbol list.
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

/* Reports CRI's error 0xFF000F1C when the picture input is so full that not even one more pack (block of the movie
   file) fits, which would leave the decoder stuck. Out: 0, or that error.
   Runs while a movie plays (sfmpv_GetActiveSize, sfmpv_DecodeOneUnit).
   Name: CRI's, from Monster Hunter's symbol list.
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
   Runs over and over while a movie plays (sfmpv_DecodeOneUnit).
   Name: CRI's, from Monster Hunter's symbol list.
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
   file's sound if the movie has sound (setting 6), otherwise from its pictures. The join is counted and, with Sony's
   picture decoder in use, its picture count plus 1 is noted for the next file. The picture clock's starting marks are
   then cleared (0x7FFFFFFF and -1 stand for "not set") and the marks looked for first go back to kind 192 (sequence
   start or end). Out: 0, or -1 when the sound's length is not known yet.
   Runs while a movie plays, at the join between two files played end to end (sfmpv_Concat).
   Name: CRI's, from Digimon World 4's decomp.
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

/* Says whether a picture of the given type (1 stand-alone, 2 forward-guessed: built from an earlier picture, 3
   in-between: built from pictures on both sides) would be built on a picture that was skipped or lost, and so cannot be
   decoded properly. It goes by the trust state (see sfmpv_UpdateDefect): in state 2 (a stand-alone or forward-guessed
   picture was lost) types 2 and 3 are spoiled; in state 3 type 3 is; in any other state none is. Out: 1 when spoiled.
   Code note: the empty case 4 sets the order of the compares the game's code makes.
   Runs as each picture is decoded while a movie plays (sfmpv_IsSkip and others).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_IsDefect
int sfmpv_IsDefect(SfdPly *player, int kind) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    unsigned int mode = mpv->picstat;
    int result = 0;
    switch (mode) {
    case 4: /* see the code note above */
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

/* Says whether pictures of the given type are not to be decoded at all, by three settings that allow each type: setting
   2 for stand-alone pictures (type 1), 3 for forward-guessed (type 2), 4 for in-between (type 3). A setting of 0 skips
   that type; any other type is always skipped. Out: 1 to skip.
   Runs as each picture is decoded while a movie plays (sfmpv_IsSkip and others).
   Name: CRI's, from Monster Hunter's symbol list.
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
   Runs as each picture is decoded while a movie plays (sfmpv_IsSkip); a skip makes the movie drop a picture to keep up
   with its sound.
   Name: CRI's, from Monster Hunter's symbol list.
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
    /* Step 4. At normal speed or slower (speed 1,000 is normal, in thousandths), never skip more than setting 38's
       number of pictures in a row. */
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

/* Hands out the next picture to show, or none, and makes that picture's time the clock's present reference (step 11,
   "GetRead", of stage 2's table). Out: 0.
   Runs every frame (30 a second) while a movie shows, as the picture output takes the next picture.
   Name: CRI's, from Monster Hunter's symbol list.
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

/* Takes back the picture that was handed out. A picture not marked as handed out is CRI's error 0xFF000F0E; any picture
   but the one handed out is 0xFF000F0F. Out: 0, or the error.
   Runs every frame while a movie shows, as the game lets go of the picture it showed (SFMPV_AddRead).
   Name: CRI's, from Monster Hunter's symbol list.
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

/* Holds a decoded picture so the decoder does not use its memory again, for a game that wants to keep showing it. Holds
   are counted for the decoder even when the picture is not found. An invalid decoder record is reported as CRI's error
   0xFF000188, and a picture that is not one of the decoder's as 0xFF000F30.
   Nothing in either game calls it; it came with CRI's library.
   Name: CRI's, from Monster Hunter's symbol list.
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

/* Lets go of a picture held by SFD_LockFrm. An invalid decoder record is reported as CRI's error 0xFF000189, and a
   picture that is not one of the decoder's as 0xFF000F31.
   Nothing in either game calls it; it came with CRI's library.
   Name: CRI's, from Monster Hunter's symbol list.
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
   Runs every frame while a movie shows (sfmpv_AddReadSub).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
SfdVfrm *sfmpv_GetVfrmDataFromFrmInf(SfdPly *player, char *body) {
    return (SfdVfrm *)(body - 4);
}

/* Says whether an in-between picture (type 3) changes nothing on screen and can be skipped, unless setting 7 forbids
   skipping these. Each one found is counted. Out: 1 when empty.
   Runs as each picture is decoded while a movie plays (sfmpv_IsSkip).
   Name: CRI's, from Monster Hunter's symbol list.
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
   Runs every frame while a movie shows (SFMPV_GetRead); the game draws the picture from these details.
   Name: CRI's, from Monster Hunter's symbol list.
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
