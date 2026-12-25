// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_scan9.c */
/* CRI Sofdec video: decoding a picture header, a picture or whatever comes next in the input.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define MPV_GetPicInf MPV_copy_pic_attributes
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mpv.h"
#include "cri/uty.h"

int sfmpv_CheckViBufSiz(SfdPly *player);
int sfmpv_GetTermSrc(SfdPly *player);
void sfmpv_FixedForSeek(SfdPly *player);
void SFMPVF_TermDec(SfdPly *player);
int sfmpv_Concat(SfdPly *player, SfdSj *stream);
void sfmpv_DiscardSec(SfdPly *player, SfdSj *stream);
int sfmpv_IsTerm(SfdPly *player, int level, int kind);
void sfmpv_PeekChnk(SfdPly *player, SfdSjChunk *out);
int sfmpv_DecodePicAtr(SfdPly *player, SfdSjChunk *chunk, SfdSj *sj, int match);
int sfmpv_IsConcatTimeFix(SfdPly *player);
int sfmpv_IsSkip(SfdPly *player, SfdSjChunk *chunk);
int sfmpv_SkipFrm(SfdPly *player, SfdSj *sj);
int sfmpv_DecodeFrm(SfdPly *player, SfdSj *sj);
void sfmpv_GoDdelim(SfdPly *player, SfdSj *sj, int mask);

int sfmpv_SetFrmPara(SfdPly *player, M2vPicAtr *pic, SfdFrmPara *para, SfdSlot **out);
void sfmpv_CopyPicUsrInf(SfdSjChunk *dst, SfdSjChunk *src);
void Sofdec_latch_first_picture_offset(SfdPly *player);
SfdSlot *SFMPVF_AllocFrm(SfdPly *player);
void SFMPVF_EndRefFrm(SfdSlot *slot);
void SFMPVF_FreeFrm(SfdSlot *slot);
void SFMPVF_StbyFrm(SfdSlot *slot);
void SFMPVF_RefStbyFrm(SfdSlot *slot);
int sfmpv_ChkMpvErr(SfdPly *player, int status, int used, int code);
void sfmpv_AddRtotSj(SfdPly *player, int used);
void sfmpv_SetFrmTime(SfdPly *player, SfdSlot *slot);
void sfmpv_SetFrmPicUsr(SfdPly *player, SfdSlot *slot, void *source);
SfdMpv *SFMPVF_SetGopStat(SfdPly *player, int value);
void sfmpv_ReadPtsQue(SfdPly *player, M2vPicAtr *pic, SfdSjChunk *chunk, int *time, int newgop);
void sfmpv_ReformTc(SfdPly *player, M2vPicAtr *pic, long long a, int b);
void Sofdec_latch_first_timecode(SfdPly *player, M2vPicAtr *pic);
void Sofdec_publish_relative_timecode(SfdPly *player, M2vPicAtr *pic);
int sfmpv_FirstPicAtr(SfdPly *player, void *sj, M2vPicAtr *pic, SfdSjChunk *chunk);
void SFLIB_LockCs(void *guard);
void SFLIB_UnlockCs(void *guard);
int sfmpvf_IsChkFirst(SfdSlot *a, SfdSlot *b);

/* Deals with the next piece of the picture input, by the mark it begins with. In: the decoder; `size`, `code`, from
   sfmpv_GetActiveSize; `done`, set to 1 when the piece was dealt with and another can follow. Out: 0, or an error. (The
   pre-reader is the part fed with Sony's picture decoder's data, SFMPVP_IsPscEnough.)
   Runs over and over while a movie plays (sfmpv_DecodeSomePic).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_DecodeOneUnit
int sfmpv_DecodeOneUnit(SfdPly *player, int size, int code, int *done) {
    SfdPlyInf *decode = &player->plyInf;
    SfdTrnSlot *streams;
    SfdMpv *mpv;
    int bufin;
    int ret;
    SfdSj *sj;
    SfdSjChunk chunk;

    *done = 0;
    streams = &player->trn[2];
    bufin = streams->bufIn;
    mpv = streams->hn.mpv;
    decode->vidShort = 0;
    /* Step 1. The pre-reader must have enough in hand; if the input has ended, decoding is finished. */
    if (SFMPVP_IsPscEnough(player) == 0) {
        if (sfmpv_GetTermSrc(player) == 1) {
            SFMPVF_TermDec(player);
            return 0;
        }
        decode->vidShort = 1;
        return sfmpv_CheckViBufSiz(player);
    }
    if (mpv->dlmmask != (SFD_DLM_END | SFD_DLM_SEQ | SFD_DLM_GOP | SFD_DLM_PIC)) {
        code &= SFD_DLM_END | SFD_DLM_SEQ | SFD_DLM_GOP | SFD_DLM_PIC;
    }
    ret = SFBUF_RingGetSj(player, bufin, &sj);
    if (ret != 0) {
        return 0;
    }
    if (code & (SFD_DLM_END | SFD_DLM_SEQ | SFD_DLM_GOP)) {
        SFMPVF_SetGopStat(player, 1);
    }
    /* An end mark: note the totals for the jump record; in end-to-end play join the next file on; otherwise decoding
       is finished. */
    if (code == SFD_DLM_END) {
        sfmpv_FixedForSeek(player);
    }
    if (code == SFD_DLM_END && SFCON_IsEndcodeSkip(player) != 0) {
        if (sfmpv_Concat(player, sj) == 0) {
            *done = 1;
        }
    } else if (code == SFD_DLM_END && SFCON_IsVideoEndcodeSkip(player) != 0) {
        sfmpv_DiscardSec(player, sj);
        *done = 1;
    } else if (sfmpv_IsTerm(player, size, code)) {
        SFMPVF_TermDec(player);
    /* Too little data: wait. */
    } else if (size < 5) {
        decode->vidShort = 1;
    /* A sequence, group or picture header: read the picture's details. */
    } else if (code & (SFD_DLM_SEQ | SFD_DLM_GOP | SFD_DLM_PIC)) {
        sfmpv_PeekChnk(player, &chunk);
        ret = sfmpv_DecodePicAtr(player, &chunk, sj, (code & mpv->dlmmask) != 0);
        if (ret != 0) {
            return ret;
        }
        if (code & mpv->dlmmask) {
            mpv->dlmmask = SFD_DLM_END | SFD_DLM_SEQ | SFD_DLM_GOP | SFD_DLM_PIC;
        }
        *done = 1;
    /* Picture data: skip the picture or decode it. */
    } else if (code & SFD_DLM_SLICE) {
        if (sfmpv_IsConcatTimeFix(player) == 0) {
            return 0;
        }
        if (sfmpv_IsSkip(player, &chunk)) {
            ret = sfmpv_SkipFrm(player, sj);
            if (ret == 0) {
                *done = 1;
            }
        } else {
            ret = sfmpv_DecodeFrm(player, sj);
        }
    /* Anything else: step forward to the next mark. */
    } else if (code != SFD_DLM_END) {
        sfmpv_GoDdelim(player, sj, SFD_DLM_END | SFD_DLM_SEQ | SFD_DLM_GOP | SFD_DLM_PIC);
        *done = 1;
    }
    return ret;
}

/* Decodes one picture. In: the decoder; the input pipe (CRI's data holder, see libraries/README.md). Out: 0 (also when
   no memory is free yet), or an error. A picture can come in two half-images (picture structure 1 or 2; 3 is a whole
   picture): after the first half the memory waits for the second.
   Runs over and over while a movie plays, once for each picture decoded (sfmpv_DecodeOneUnit); the player sees the
   result as the movie's next picture.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_DecodeFrm
int sfmpv_DecodeFrm(SfdPly *player, SfdSj *sj) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdPlyInf *decode = &player->plyInf;
    MpvHn *handle = mpv->handle;
    M2vPicAtr *pic = &mpv->pic;
    SfdErrInf *err = &player->err;
    SfdSlot *frm;
    SfdFrmPara para;
    long long start;
    int before;
    int status;
    int used;
    int ret;

    /* Step 1. Take a free picture memory and fill in what the picture decoder needs. */
    if (sfmpv_SetFrmPara(player, pic, &para, &frm) != 0) {
        return 0;
    }
    sfmpv_CopyPicUsrInf(frm->blob, &mpv->pool.slot[0]);
    Sofdec_latch_first_picture_offset(player);
    /* Step 2. Decode, timing it and counting the bytes used and any errors mended. */
    start = UTY_GetTmr();
    before = SJRBF_GetFlowCnt(sj, 0, 1);
    status = SFMPVP_DecodeFrmSj(handle, sj, &para, player);
    used = SJRBF_GetFlowCnt(sj, 0, 1) - before;
    SFTMR_AddTsum(&player->tmr.tsum[pic->picture_coding_type], UTY_GetTmr() - start);
    err->errcnt += para.errcnt;
    err->rcvcnt += para.rcvcnt;
    /* Step 3. On an error, give the memory back. */
    ret = sfmpv_ChkMpvErr(player, status, used, 0xFF000F06);
    sfmpv_AddRtotSj(player, used);
    if (ret != 0) {
        SFMPVF_FreeFrm(frm);
        return ret;
    }
    /* Step 4. On success: stamp the time, sort out the extra data, and, unless this was only the first half-image of
       two, mark the picture as waiting to be shown and count it. */
    if (used > 0) {
        SFMPVF_SetGopStat(player, 0);
        sfmpv_SetFrmTime(player, frm);
        sfmpv_SetFrmPicUsr(player, frm, sj);
        frm->concat_cnt = mpv->nconcat;
        frm->errcnt = para.errcnt;
        frm->rcvcnt = para.rcvcnt;
        if (pic->picture_structure != 3 && mpv->pendfrm == 0) {
            mpv->pendfrm = frm;
        } else {
            mpv->pendfrm = 0;
        }
        if (mpv->pendfrm == 0) {
            if (player->cre.bufFmt == 3 && (pic->picture_coding_type == 1 || pic->picture_coding_type == 2)) {
                SFMPVF_RefStbyFrm(frm);
            } else {
                SFMPVF_StbyFrm(frm);
            }
            MPV_GetDctCnt(handle, &decode->rsv[0], &decode->rsv[1]);
            SFPLY_AddDecPic(player, 1, pic->picture_coding_type);
            mpv->nskip = 0;
        }
    } else if (mpv->pendfrm == 0) {
        SFMPVF_FreeFrm(frm);
    }
    return 0;
}

/* Gets everything ready for decoding one picture: the memory to decode into (the one waiting for its second half-image,
   or a free one) and the two earlier pictures it is built from. A new stand-alone or forward-guessed picture becomes
   the newer of those two and the oldest is let go. In memory layout 3 each reference picture's brightness and colour
   parts are worked out as in SFD_CalcYccPlane (sfmpv.c): lines rounded up to 64 bytes (the shift by 6 is times 64), a
   block row of brightness 1,024 bytes per 64 of line (shift by 10), of colour 512 (shift by 9). In other layouts the
   two prepared reference places are swapped. Out: 0; -1 when no picture memory is free yet (noted, so the round tries
   again).
   Runs as each picture is decoded while a movie plays (sfmpv_DecodeFrm).
   Name: CRI's, from Digimon World 4's decomp (also a fan's label list).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_SetFrmPara (God Hand's src/cod/00353928.c has the same body and name)
int sfmpv_SetFrmPara(SfdPly *player, M2vPicAtr *pic, SfdFrmPara *para, SfdSlot **out) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdPlyInf *decode = &player->plyInf;
    SfdPlanes *planes;
    int columns;
    int rows;
    int lumaBlocks;
    int chromaBlocks;
    int lumaSize;
    int chromaSize;

    if (mpv->pendfrm != 0) {
        *out = mpv->pendfrm;
    } else {
        *out = SFMPVF_AllocFrm(player);
        if (*out == 0) {
            decode->noFreeFrm = 1;
            return -1;
        }
    }
    (*out)->info = *pic;
    if (player->cre.bufFmt == 3) {
        if ((pic->picture_coding_type == 1 || pic->picture_coding_type == 2) && mpv->pendfrm == 0) {
            SFMPVF_EndRefFrm(mpv->first);
            mpv->first = mpv->second;
            mpv->second = *out;
        }
        columns = (pic->horizontal_size + 15) / 16;
        lumaBlocks = (columns * 16 + 63) / 64;
        rows = (pic->vertical_size + 15) / 16;
        chromaBlocks = (columns * 8 + 63) / 64;
        lumaSize = (lumaBlocks * rows) << 10;
        chromaSize = (chromaBlocks * rows) << 9;
        para->ref[0].lumaStride = lumaBlocks << 6;
        para->ref[0].chromaStride = chromaBlocks << 6;
        para->ref[0].base = mpv->first->buf;
        para->ref[0].luma = para->ref[0].base + lumaSize;
        para->ref[0].chroma = para->ref[0].luma + chromaSize;
        para->ref[1].lumaStride = lumaBlocks << 6;
        para->ref[1].chromaStride = chromaBlocks << 6;
        para->ref[1].base = mpv->second->buf;
        para->ref[1].luma = para->ref[1].base + lumaSize;
        para->ref[1].chroma = para->ref[1].luma + chromaSize;
    } else {
        if (pic->picture_coding_type == 1 || pic->picture_coding_type == 2) {
            mpv->refidx_fwd ^= 1;
            mpv->refidx_bwd ^= 1;
        }
        planes = mpv->planes;
        para->ref[0] = planes[mpv->refidx_fwd];
        para->ref[1] = planes[mpv->refidx_bwd];
    }
    para->dst = (*out)->buf;
    para->pic = &(*out)->info;
    para->errcnt = 0;
    para->rcvcnt = 0;
    decode->noFreeFrm = 0;
    return 0;
}

/* Reads one picture's header, and the extra data stored with it, from the input. In: the decoder; the data in hand; the
   input pipe; `match`, whether decoding may begin at this header. A new group of pictures is spotted by a change in the
   count of group headers read, which the time code steps use. When decoding may begin here: the picture's time code is
   checked and rebuilt if needed, the track's start is recorded, and the first-picture work is done. Out: 0, or an
   error.
   Runs as each picture's header is reached while a movie plays (sfmpv_DecodeOneUnit).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_DecodePicAtr
int sfmpv_DecodePicAtr(SfdPly *player, SfdSjChunk *chunk, SfdSj *sj, int match) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    MpvHn *handle = mpv->handle;
    M2vPicAtr *pic = &mpv->pic;
    SfdBufPool *pool = &mpv->pool;
    int time;
    int before;
    int moved;
    int status;
    int err;

    MPV_SetPicUsrBuf(handle, pool->slot[0].data, pool->size);
    before = SJRBF_GetFlowCnt(sj, 0, 1);
    status = MPV_DecodePicAtrSj(handle, sj);
    moved = SJRBF_GetFlowCnt(sj, 0, 1) - before;
    err = sfmpv_ChkMpvErr(player, status, moved, 0xFF000F04);
    sfmpv_AddRtotSj(player, moved);
    if (err != 0) {
        return err;
    }
    MPV_GetPicUsr(handle, 0, &pool->slot[0].len);
    if (MPV_GetPicInf(handle, pic) != 0) {
        return SFLIB_SetErr(player, 0xFF000F05);
    }
    /* A new group of pictures: the count of group headers read has changed. */
    if (mpv->last_ngop != pic->gsc_count) {
        mpv->last_ngop = pic->gsc_count;
        mpv->newgop = 1;
    } else {
        mpv->newgop = 0;
    }
    sfmpv_ReadPtsQue(player, pic, chunk, &time, mpv->newgop);
    if (match == 0) {
        return 0;
    }
    sfmpv_ReformTc(player, pic, time, mpv->newgop);
    Sofdec_latch_first_timecode(player, pic);
    Sofdec_publish_relative_timecode(player, pic);
    return sfmpv_FirstPicAtr(player, handle, pic, chunk);
}

/* Says whether a second decoded picture is waiting behind the next one while the movie plays (state 4), and, unless
   setting 15 (which clock leads, 0 for neither) is 0, whether that second picture's time has come too. The player uses
   it to drop a late picture. Out: 1 or 0.
   Runs every frame while a movie shows (SFD_IsNextFrmReady, through mwPlyIsNextFrmReady).
   Name: CRI's, from Monster Hunter's symbol list (Digimon World 4's decomp, from another build, calls the same bytes
   sfmpvf_GetNumReadyFrm).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpvf_GetNumReadyFrm (the same bytes as this function, under the donor's name)
int SFMPVF_IsNextFrmReady(SfdPly *player) {
    char guard[16];
    SfdMpv *mpv;
    SfdSlot *slot;
    SfdSlot *best;
    SfdSlot *second;
    int held;
    int n;
    int i;
    int ready;

    best = 0;
    second = 0;
    held = 0;
    SFLIB_LockCs(guard);
    mpv = player->trn[2].hn.mpv;
    n = mpv->slotCount;
    slot = mpv->slots;
    for (i = 0; i < n; i++, slot++) {
        if (slot->state == 2 || slot->state == 4) {
            held++;
            if (sfmpvf_IsChkFirst(best, slot) != 0) {
                second = best;
                best = slot;
            } else if (sfmpvf_IsChkFirst(second, slot) != 0) {
                second = slot;
            }
        }
    }
    ready = 0;
    if (player->stat == 4 && held >= 2) {
        if (SFSET_GetCond(player, 15) == 0) {
            ready = 1;
        } else {
            ready = SFTIM_IsGetFrmTimeTunit(player, second->ftime, second->tunit) != 0;
        }
    }
    SFLIB_UnlockCs(guard);
    return ready;
}
