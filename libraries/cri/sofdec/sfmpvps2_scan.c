// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpvps2_scan.c */
/* CRI Sofdec video on the PlayStation 2 (SFMPVP): decoding pictures with Sony's MPEG library, if that is switched on.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpvps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mpv_ob.h" /* Outbreak's layout */
#include "sdk/libmpeg.h"

extern int sfmpvp_scempeg_useflag;
void sfmpvp_ConsumePsc(SfdPly *player);
int mpegError(sceMpeg *mp, sceMpegCbDataError *cbdata, SfdPly *player);
int sfmpvps2_ExecIpu(sceMpeg *mp, sceMpegCbData *cbdata, SfdPly *player);
int mpegStopDMA(sceMpeg *mp, sceMpegCbData *cbdata, SfdPly *player);
int mpegRestartDMA(int unused0, int unused1, SfdPly *player);
int viBufCreate(SfdIpuStream *stream, void *base, void *address, int sectors, SfdIpuEntry *entries, int entryCount);
int viBufAddDMA(SfdIpuStream *stream);
int viBufUnput(SfdIpuStream *stream, int count);
int viBufStopDMA(SfdIpuStream *stream);
int viBufRestartDMA(SfdIpuStream *stream);
int viBufDelete(SfdIpuStream *stream);
int sfmpvp_PutVibuf(SfdIpuStream *stream, char *src, int pos);
void sfmpvp_SaveMpvp(SfdPly *player);
void sfmpvp_RestoreMpvp(SfdPly *player);

extern char D_00222598[];
void viBufFlush(SfdIpuStream *stream);

/* Says whether a decoder uses Sony's movie library and the movie chip.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_IsSceMpegUsed
int SFMPVP_IsSceMpegUsed(void *sfd) {
    SfdPly *player = sfd;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    return mpv->ipu.enabled != 0;
}

/* Gives the state of the movie chip's input ring in bytes: its size, where writing is, where reading is, and how
   much it holds.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_GetViBufInf
void SFMPVP_GetViBufInf(SfdPly *player, int *bytes, int *position, int *start, int *end) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdIpuStream *stream = &mpv->ipu.stream;
    *bytes = stream->bytes;
    *start = stream->headSct << 11;
    *position = (((stream->headSct + stream->queuedSct) << 11) + stream->restBytes) % stream->bytes;
    *end = (stream->queuedSct << 11) + stream->restBytes;
}

/* Sets up Sony's movie decoder and the movie chip's input ring for a decoder, in the memory that CRI's decoder would
   use for reference pictures. A decoder that is only being rebuilt takes its saved Sony decoder state back. Does
   nothing when Sony's library is not in use.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_Create
void SFMPVP_Create(void *sfd) {
    SfdPly *player = sfd;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdMpvCond *cond = &mpv->cond;
    SfdIpuCtl *ctl = &mpv->ipu;
    sceMpeg *mpeg = &ctl->mpeg;
    sceMpegCbDataError *error = &ctl->error;
    int size;
    int work;
    int vibuf;
    int ring;
    int tags;
    int vibufArea;

    if (sfmpvp_scempeg_useflag == 0) {
        ctl->enabled = 0;
        return;
    }
    /* Step 1. Lay out the memory: Sony's working room, then the ring (524,288 bytes), its copy orders and its
       time-stamp list, each on a 64-byte boundary. */
    size = cond->max_width * cond->max_height * 9 / 2 + 10240;
    if (mpv->work.w[0] == 0) {
        mpv->work.w[0] = ((int)cond->rfb_adr + 63) & ~63;
        vibufArea = (mpv->work.w[0] + size + 63) & ~63;
        mpv->work.w[1] = vibufArea;
    } else {
        mpv->work.w[0] = (mpv->work.w[0] + 63) & ~63;
        vibufArea = (mpv->work.w[1] + 63) & ~63;
        mpv->work.w[1] = vibufArea;
    }
    vibuf = mpv->work.w[1];
    work = mpv->work.w[0];
    ring = (vibuf + 0x80000 + 63) & ~63;
    tags = (ring + 0x1010 + 63) & ~63;
    /* Step 2. Make Sony's decoder and register four functions with it: errors, out of data, stop feeding, carry on
       feeding. */
    if (SFPLY_GetResetFlg() != 1) {
        sceMpegCreate(mpeg, (unsigned char *)work, size);
        sceMpegAddCallback(mpeg, sceMpegCbError, (sceMpegCallback)mpegError, player);
        sceMpegAddCallback(mpeg, sceMpegCbNodata, (sceMpegCallback)sfmpvps2_ExecIpu, player);
        sceMpegAddCallback(mpeg, sceMpegCbStopDMA, (sceMpegCallback)mpegStopDMA, player);
        sceMpegAddCallback(mpeg, sceMpegCbRestartDMA, (sceMpegCallback)mpegRestartDMA, player);
    } else {
        sfmpvp_RestoreMpvp(player);
    }
    /* Step 3. Make the ring, stopped, and clear the stage's counts. */
    viBufCreate(&ctl->stream, (void *)vibuf, (void *)ring, 256, (SfdIpuEntry *)tags, 512);
    viBufAddDMA(&ctl->stream);
    viBufStopDMA(&ctl->stream);
    ctl->enabled = 1;
    ctl->tail0 = 0;
    ctl->tail1 = 0;
    ctl->tail2 = 0;
    error->type = (sceMpegCbType)-1;
    error->errMessage = 0;
    ctl->pscNext = 0;
    ctl->pscFound = 0;
    ctl->pscCount = 0;
    ctl->endRequest = 0;
    ctl->endSent = 0;
    ctl->stopped = 0;
    ctl->value = 0;
}

/* Gives the text of the last error Sony's movie decoder reported.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c SFD_GetSceErrMessage
char *SFD_GetSceErrMessage(void *sfd) {
    SfdPly *player = sfd;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    return mpv->ipu.error.errMessage;
}

/* Frees the movie chip's input ring and Sony's decoder. A decoder that is only being rebuilt keeps Sony's decoder:
   it is reset and its state saved.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_Destroy
void SFMPVP_Destroy(void *sfd) {
    SfdPly *player = sfd;
    SfdMpv *mpv;
    if (SFMPVP_IsSceMpegUsed(player)) {
        mpv = player->trn[2].hn.mpv;
        viBufDelete(&mpv->ipu.stream);
        if (SFPLY_GetResetFlg() != 1) {
            sceMpegDelete(&mpv->ipu.mpeg);
        } else {
            sceMpegReset(&mpv->ipu.mpeg);
            sfmpvp_SaveMpvp(player);
        }
    }
}

/* Writes picture data into the movie chip's input ring. Out: the bytes taken. Without Sony's decoder nothing is
   written and the whole length is answered.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_Put
int SFMPVP_Put(void *sfd, char *src, int len) {
    SfdPly *player = sfd;
    SfdMpv *mpv;
    if (SFMPVP_IsSceMpegUsed(player) == 0) {
        return len;
    }
    mpv = player->trn[2].hn.mpv;
    return sfmpvp_PutVibuf(&mpv->ipu.stream, src, len);
}

/* Takes `count` bytes back off the movie chip's input ring.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_Unput
int SFMPVP_Unput(void *sfd, int count) {
    SfdPly *player = sfd;
    SfdMpv *mpv;
    if (SFMPVP_IsSceMpegUsed(player) == 0) {
        return count;
    }
    mpv = player->trn[2].hn.mpv;
    return viBufUnput(&mpv->ipu.stream, count);
}

/* Decodes one picture. With CRI's decoder it does so directly. With Sony's: the picture's data is stepped over in
   the pipe (the movie chip gets its own copy through the ring), feeding is restarted, Sony's decoder is asked for
   one picture in the wanted layout, and feeding is stopped again. Out: the decoder's answer; -3 when the chip had to
   be given a closing mark because the data ran out.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_DecodeFrmSj
int SFMPVP_DecodeFrmSj(MpvHn *hn, SfdSj *sj, SfdFrmPara *para, SfdPly *player) {
    SfdMpv *mpv;
    SfdIpuStream *stream;
    SfdIpuCtl *ipu;
    SfdMpvCond *cond;
    int result;
    int mbs;
    int mode;

    if (SFMPVP_IsSceMpegUsed(player) == 0) {
        return MPV_DecPicSj(hn, sj, para);
    }
    mpv = player->trn[2].hn.mpv;
    result = MPV_SkipFrmSj(hn, sj);
    stream = &mpv->ipu.stream;
    ipu = &mpv->ipu;
    cond = &mpv->cond;
    viBufRestartDMA(stream);
    viBufAddDMA(stream);
    mode = player->cre.bufFmt;
    ipu->endRequest = 1;
    mbs = (cond->max_width / 16) * (cond->max_height / 16);
    if (mode == 2) {
        sceMpegGetPicture(&mpv->ipu.mpeg, (unsigned int)para->dst, mbs);
    } else {
        sceMpegGetPictureRAW8(&mpv->ipu.mpeg, (unsigned int)para->dst, mbs);
    }
    ipu->endRequest = 0;
    viBufStopDMA(&ipu->stream);
    sfmpvp_ConsumePsc(player);
    return ipu->endSent ? -3 : result;
}

/* Gives how many pictures Sony's decoder has decoded.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_GetFrameCount
int SFMPVP_GetFrameCount(void *sfd) {
    SfdPly *player = sfd;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    return mpv->ipu.mpeg.frameCount;
}

/* Says whether the movie chip's ring holds enough to decode a picture safely: three pictures' starts, or any amount
   once the track's end has arrived. Always yes without Sony's decoder.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_IsPscEnough
int SFMPVP_IsPscEnough(void *sfd) {
    SfdPly *player = sfd;
    SfdMpv *mpv;
    SfdIpuCtl *ctl;
    if (SFMPVP_IsSceMpegUsed(player) == 0) {
        return 1;
    }
    mpv = player->trn[2].hn.mpv;
    ctl = &mpv->ipu;
    if (ctl->value == 1) {
        return 1;
    }
    if (ctl->pscCount < 3) {
        return 0;
    }
    return 1;
}

/* Counts one picture fewer in the movie chip's ring.
   Games: Both games.
   Versions: Japanese. */
void sfmpvp_ConsumePsc(SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdIpuCtl *ipu = &mpv->ipu;

    ipu->pscCount--;
}

/* At the end of the input: lets the rest of the movie chip's ring go out, and notes whether an end mark closed the
   data.
   Games: Both games.
   Versions: Japanese. */
void SFMPVP_Flush(SfdPly *player, int endcode) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdIpuCtl *ipu = &mpv->ipu;

    viBufFlush(&ipu->stream);
    ipu->stopped = 1;
    ipu->value = endcode;
}

/* Runs when Sony's decoder has run out of data. It queues whatever more has been written. If the end was asked for
   and nothing is left, it writes a closing mark into the ring so the chip can finish the picture. Out: 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpvps2.c sfmpvps2_ExecIpu
int sfmpvps2_ExecIpu(sceMpeg *mp, sceMpegCbData *cbdata, SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdIpuCtl *ctl = &mpv->ipu;
    SfdIpuStream *stream = &mpv->ipu.stream;

    viBufAddDMA(stream);
    if (ctl->endRequest != 0 && stream->queuedSct == 0) {
        ctl->endSent = 1;
        sfmpvp_PutVibuf(stream, D_00222598, 16);
        stream->restBytes = stream->bytes;
        viBufAddDMA(stream);
    }
    return 1;
}
