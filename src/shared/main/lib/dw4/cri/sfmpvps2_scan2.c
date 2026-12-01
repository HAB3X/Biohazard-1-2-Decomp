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

int SFMPVP_IsSceMpegUsed(void *sfd);

void SFMPVP_Init(void);

void SFMPVP_GetViBufInf(SfdPly *player, int *bytes, int *position, int *start, int *end);

void SFMPVP_Create(void *sfd);

char *SFD_GetSceErrMessage(void *sfd);


// src: DW4 src/cri/sfmpvps2.c mpegError
int mpegError(sceMpeg *mp, sceMpegCbDataError *cbdata, SfdPly *player) {
    SfdMpv *mpv;
    sfmpvp_mpeg_errflg = 1;
    __builtin_memcpy(sfmpvp_mpeg_errdata, cbdata, 8);
    mpv = player->trn[2].hn.mpv;
    __builtin_memcpy(&mpv->ipu.error, cbdata, 8);
    sfd_ReportError(player, 0xFF000F40);
    return 1;
}

int sfmpvp_PutVibuf(SfdIpuStream *stream, char *src, int pos);

int sfmpvps2_ExecIpu(sceMpeg *mp, sceMpegCbData *cbdata, SfdPly *player);


// src: DW4 src/cri/sfmpvps2.c mpegStopDMA
int mpegStopDMA(sceMpeg *mp, sceMpegCbData *cbdata, SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    viBufStopDMA(&mpv->ipu.stream);
    return 1;
}


// src: DW4 src/cri/sfmpvps2.c mpegRestartDMA
int mpegRestartDMA(int unused0, int unused1, SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    viBufRestartDMA(&mpv->ipu.stream);
    return 1;
}

void SFMPVP_Destroy(void *sfd);


// src: DW4 src/cri/sfmpvps2.c sfmpvp_SaveMpvp
void sfmpvp_SaveMpvp(SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    UTY_MemcpyByte(&sfmpvp_bkup_buf, &mpv->ipu.mpeg, 0x48);
}


// src: DW4 src/cri/sfmpvps2.c sfmpvp_RestoreMpvp
void sfmpvp_RestoreMpvp(SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    UTY_MemcpyByte(&mpv->ipu.mpeg, &sfmpvp_bkup_buf, 0x48);
}

int SFMPVP_Put(void *sfd, char *src, int pos);

int SFMPVP_Unput(void *sfd, int count);

void sfmpvps2_StopIpu(void *sfd, int value);

int copy2area(char *buf, int size, char *dst, int cap, char *src, int pos, char *data, int len);

int SFMPVP_DecodeFrmSj(MpvHn *hn, SfdSj *sj, SfdFrmPara *para, SfdPly *player);

int SFMPVP_GetFrameCount(void *sfd);

void SFMPVP_SearchPsc(void *sfd, unsigned char *data, int size);

void sfmpvp_ConsumePsc(SfdPly *player);

int SFMPVP_IsPscEnough(void *sfd);

sceMpeg *SFMPVP_GetSceMpegHn(SfdPly *player);

int SFMPVP_GetSizeSceMpegHn(void);
int viBufCreate(SfdIpuStream *stream, void *base, void *address, int sectors, SfdIpuEntry *entries, int entryCount);
int viBufReset(SfdIpuStream *stream);
void viBufBeginPut(SfdIpuStream *stream, char **first, int *firstSize, char **second, int *secondSize);
int viBufAddDMA(SfdIpuStream *stream);
int viBufRestartDMA(SfdIpuStream *stream);
