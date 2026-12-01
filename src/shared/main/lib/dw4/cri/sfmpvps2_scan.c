// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpvps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/sony/libmpeg.h"
#include "dw4/support/eekernel.h"
#include "dw4/string.h"
#include "dw4/cri/mps.h"
#include "dw4/sony/libkernl.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/mpv.h"

#define D_ENABLER ((volatile unsigned int *)0x1000F520)
#define D_ENABLEW ((volatile unsigned int *)0x1000F590)
#define D3_CHCR ((volatile unsigned int *)0x1000B000)
#define D4_CHCR ((volatile unsigned int *)0x1000B400)
#define D4_MADR ((volatile unsigned int *)0x1000B410)
#define D4_QWC  ((volatile unsigned int *)0x1000B420)
#define D4_TADR ((volatile unsigned int *)0x1000B430)
#define REG(a) (*(volatile int *)(a))
#define UNCACHED(address) (((address) & 0x0FFFFFFF) | 0x20000000)
#define PHYSICAL(address) ((address) & 0x0FFFFFFF)

extern int sfmpvp_scempeg_useflag;
extern sceMpeg sfmpvp_bkup_buf;
extern int sfmpvp_mpeg_errflg;
extern char sfmpvp_mpeg_errdata[8];

extern int DeleteSema(int sema);
void sfmpvp_ConsumePsc(SfdPly *player);

int mpegError(sceMpeg *mp, sceMpegCbDataError *cbdata, SfdPly *player);
int sfmpvps2_ExecIpu(sceMpeg *mp, sceMpegCbData *cbdata, SfdPly *player);
int mpegStopDMA(sceMpeg *mp, sceMpegCbData *cbdata, SfdPly *player);
int mpegRestartDMA(int unused0, int unused1, SfdPly *player);

extern char sfmpv_seqend_codes[16];

int viBufCreate(SfdIpuStream *stream, void *base, void *address, int sectors, SfdIpuEntry *entries, int entryCount);
int viBufReset(SfdIpuStream *stream);
void scTag2(long long *tag, long long addr, long long id, long long qwc);
void viBufBeginPut(SfdIpuStream *stream, char **first, int *firstSize, char **second, int *secondSize);
int viBufAddDMA(SfdIpuStream *stream);
void viBufEndPut(SfdIpuStream *stream, int bytes);
int viBufUnput(SfdIpuStream *stream, int count);
int viBufStopDMA(SfdIpuStream *stream);
int viBufRestartDMA(SfdIpuStream *stream);
int viBufDelete(SfdIpuStream *stream);
void viBufFlush(SfdIpuStream *stream);
int sfmpvp_PutVibuf(SfdIpuStream *stream, char *src, int pos);
void sfmpvp_SaveMpvp(SfdPly *player);
void sfmpvp_RestoreMpvp(SfdPly *player);
int copy2area(char *buf, int size, char *dst, int cap, char *src, int pos, char *data, int len);

int getFIFOindex(SfdIpuStream *stream, int position);

void sfmpvps2_setD3_CHCR(unsigned int chcr);

void setD4_CHCR(unsigned int chcr);

void scTag2(long long *tag, long long addr, long long id, long long qwc);

void viBufEndPut(SfdIpuStream *stream, int bytes);

int viBufUnput(SfdIpuStream *stream, int count);

int viBufStopDMA(SfdIpuStream *stream);

int viBufDelete(SfdIpuStream *stream);

void viBufFlush(SfdIpuStream *stream);

void SFD_SetSceMpeg(int enable);


// src: DW4 src/cri/sfmpvps2.c SFMPVP_IsSceMpegUsed
int SFMPVP_IsSceMpegUsed(void *sfd) {
    SfdPly *player = sfd;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    return mpv->ipu.enabled != 0;
}

void SFMPVP_Init(void);


// src: DW4 src/cri/sfmpvps2.c SFMPVP_GetViBufInf
void SFMPVP_GetViBufInf(SfdPly *player, int *bytes, int *position, int *start, int *end) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdIpuStream *stream = &mpv->ipu.stream;
    *bytes = stream->bytes;
    *start = stream->headSct << 11;
    *position = (((stream->headSct + stream->queuedSct) << 11) + stream->restBytes) % stream->bytes;
    *end = (stream->queuedSct << 11) + stream->restBytes;
}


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
    if (SFPLY_GetResetFlg() != 1) {
        sceMpegCreate(mpeg, (unsigned char *)work, size);
        sceMpegAddCallback(mpeg, sceMpegCbError, (sceMpegCallback)mpegError, player);
        sceMpegAddCallback(mpeg, sceMpegCbNodata, (sceMpegCallback)sfmpvps2_ExecIpu, player);
        sceMpegAddCallback(mpeg, sceMpegCbStopDMA, (sceMpegCallback)mpegStopDMA, player);
        sceMpegAddCallback(mpeg, sceMpegCbRestartDMA, (sceMpegCallback)mpegRestartDMA, player);
    } else {
        sfmpvp_RestoreMpvp(player);
    }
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


// src: DW4 src/cri/sfmpvps2.c SFD_GetSceErrMessage
char *SFD_GetSceErrMessage(void *sfd) {
    SfdPly *player = sfd;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    return mpv->ipu.error.errMessage;
}

int mpegError(sceMpeg *mp, sceMpegCbDataError *cbdata, SfdPly *player);

int sfmpvp_PutVibuf(SfdIpuStream *stream, char *src, int pos);

int sfmpvps2_ExecIpu(sceMpeg *mp, sceMpegCbData *cbdata, SfdPly *player);

int mpegStopDMA(sceMpeg *mp, sceMpegCbData *cbdata, SfdPly *player);

int mpegRestartDMA(int unused0, int unused1, SfdPly *player);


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

void sfmpvp_SaveMpvp(SfdPly *player);

void sfmpvp_RestoreMpvp(SfdPly *player);


// src: DW4 src/cri/sfmpvps2.c SFMPVP_Put
int SFMPVP_Put(void *sfd, char *src, int pos) {
    SfdPly *player = sfd;
    SfdMpv *mpv;
    if (SFMPVP_IsSceMpegUsed(player) == 0) {
        return pos;
    }
    mpv = player->trn[2].hn.mpv;
    return sfmpvp_PutVibuf(&mpv->ipu.stream, src, pos);
}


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

void sfmpvps2_StopIpu(void *sfd, int value);

int copy2area(char *buf, int size, char *dst, int cap, char *src, int pos, char *data, int len);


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


// src: DW4 src/cri/sfmpvps2.c SFMPVP_GetFrameCount
int SFMPVP_GetFrameCount(void *sfd) {
    SfdPly *player = sfd;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    return mpv->ipu.mpeg.frameCount;
}

void SFMPVP_SearchPsc(void *sfd, unsigned char *data, int size);

void sfmpvp_ConsumePsc(SfdPly *player);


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
    if (ctl->pscCount < 3) return 0;
    return 1;
}

sceMpeg *SFMPVP_GetSceMpegHn(SfdPly *player);

int SFMPVP_GetSizeSceMpegHn(void);
int viBufCreate(SfdIpuStream *stream, void *base, void *address, int sectors, SfdIpuEntry *entries, int entryCount);
int viBufReset(SfdIpuStream *stream);
void viBufBeginPut(SfdIpuStream *stream, char **first, int *firstSize, char **second, int *secondSize);
int viBufAddDMA(SfdIpuStream *stream);
int viBufRestartDMA(SfdIpuStream *stream);
