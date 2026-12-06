// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define MPV_GetPicInf MPV_copy_public_video_metadata_84_bytes_candidate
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

/* Decodes one unit of the video stream, as the demuxer's delimiter code says: an end code (ends or joins the
   file), a sequence, GOP or picture header, or a slice. *done is 1 when the unit was used up. The same code as
   DW4's sfmpv_DecodeOneUnit, which also takes a flag for the end-of-supply case. */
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
    } else if (size < 5) {
        decode->vidShort = 1;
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
    } else if (code != SFD_DLM_END) {
        sfmpv_GoDdelim(player, sj, SFD_DLM_END | SFD_DLM_SEQ | SFD_DLM_GOP | SFD_DLM_PIC);
        *done = 1;
    }
    return ret;
}

int Sofdec_reserve_or_reuse_picture_record_and_prepare_reference_request_candidate(SfdPly *player, M2vPicAtr *pic, SfdFrmPara *para, SfdSlot **frm);
void sfmpv_CopyPicUsr(SfdSjChunk *dst, SfdSjChunk *src);
void Sofdec_latch_first_published_picture_baseline_with_B_reference_policy_candidate(SfdPly *player);
void SFMPVF_FreeFrm(SfdSlot *slot);
void SFMPVF_StbyFrm(SfdSlot *slot);
void SFMPVF_RefStbyFrm(SfdSlot *slot);
int sfmpv_ChkMpvErr(SfdPly *player, int status, int used, int code);
void sfmpv_AddRtotSj(SfdPly *player, int used);
void Sofdec_publish_picture_timestamp_and_track_latest_movie_position_candidate(SfdPly *player, SfdSlot *slot);
void Sofdec_preserve_reference_userdata_and_select_B_picture_userdata_candidate(SfdPly *player, SfdSlot *slot, void *source);
SfdMpv *SFMPVF_SetGopStat(SfdPly *player, int value);

/* Decodes one picture of the video stream into a free frame slot, keeps the timing and error counts, and hands the
   frame to the output queue; a first field is held back in pendfrm until its second arrives. The same code as DW4's
   sfmpv_DecodeFrm, which also adds the errors the references carried. */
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

    if (Sofdec_reserve_or_reuse_picture_record_and_prepare_reference_request_candidate(player, pic, &para, &frm) != 0) {
        return 0;
    }
    sfmpv_CopyPicUsr(frm->blob, &mpv->pool.slot[0]);
    Sofdec_latch_first_published_picture_baseline_with_B_reference_policy_candidate(player);
    start = UTY_GetTmr();
    before = SJRBF_GetFlowCnt(sj, 0, 1);
    status = SFMPVP_DecodeFrmSj(handle, sj, &para, player);
    used = SJRBF_GetFlowCnt(sj, 0, 1) - before;
    SFTMR_AddTsum(&player->tmr.tsum[pic->picture_coding_type], UTY_GetTmr() - start);
    err->errcnt += para.errcnt;
    err->rcvcnt += para.rcvcnt;
    ret = sfmpv_ChkMpvErr(player, status, used, 0xFF000F06);
    sfmpv_AddRtotSj(player, used);
    if (ret != 0) {
        SFMPVF_FreeFrm(frm);
        return ret;
    }
    if (used > 0) {
        SFMPVF_SetGopStat(player, 0);
        Sofdec_publish_picture_timestamp_and_track_latest_movie_position_candidate(player, frm);
        Sofdec_preserve_reference_userdata_and_select_B_picture_userdata_candidate(player, frm, sj);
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

void sfmpv_ReadPtsQue(SfdPly *player, M2vPicAtr *pic, SfdSjChunk *chunk, int *time, int newgop);
void sfmpv_ReformTc(SfdPly *player, M2vPicAtr *pic, long long a, int b);
void Sofdec_latch_first_video_timecode_baseline_with_zero_reference_candidate(SfdPly *player, M2vPicAtr *pic);
void Sofdec_publish_relative_video_timecode_and_non_decreasing_latest_record_candidate(SfdPly *player, M2vPicAtr *pic);
int sfmpv_FirstPicAtr(SfdPly *player, void *sj, M2vPicAtr *pic, SfdSjChunk *chunk);

/* Reads one picture header (and its user data) from the stream; when the header is one the decoder wants (match),
   sets up the time codes and the picture's first-picture state. The same code as DW4's sfmpv_DecodePicAtr, which
   also checks the sequence size and passes the sequence header on. */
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
        return sfd_ReportError(player, 0xFF000F05);
    }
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
    Sofdec_latch_first_video_timecode_baseline_with_zero_reference_candidate(player, pic);
    Sofdec_publish_relative_video_timecode_and_non_decreasing_latest_record_candidate(player, pic);
    return sfmpv_FirstPicAtr(player, handle, pic, chunk);
}

void SFLIB_LockCs(void *guard);
void SFLIB_UnlockCs(void *guard);
int sfmpvf_IsChkFirst(SfdSlot *a, SfdSlot *b);

/* Whether a second decoded picture is waiting to be shown (and, with a synchronised clock, due). Outbreak's puts
   DW4's sfmpvf_SearchStbyFrm and sfmpvf_GetNumReadyFrm into one function. */
// src: DW4 src/cri/sfmpv.c sfmpvf_GetNumReadyFrm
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
