// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdbuf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sj.h"
#include "dw4/string.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

typedef struct SfdBufAringInf {
    char *buf;          /* 0 */
    int size;           /* 4: up to 8 the samples are bytes, else halfwords */
    int xsize;          /* 8 */
    int len[2];         /* 12: the two areas' lengths in samples */
    char *ptr[2][2];    /* 20: [area][channel] */
    int wtot;           /* 36 */
    int rtot;           /* 40 */
} SfdBufAringInf;

extern int sfbuf_sjrbf_uuid;
extern int sfbuf_sjmem_uuid;

void sfbuf_InitSjUuid(void);
void sfbuf_MakeBufPtr(char **areas, int *sizes, char *base);
int sfbuf_InitRingSj(SfdBufEnt *ents, char **areas, int *sizes, int index, int extra);
int sfbuf_CreateSj(SfdBufInf *inf, char *data, int size, int extra);
void sfbuf_DestroySjSub(SfdPly *h, int index);
void sfbuf_InitVfrmBuf(SfdPly *h, SfdBufEnt *ents, char **areas, int *sizes, int index);
void sfbuf_InitAringBuf(SfdBufEnt *ents, char **areas, int *sizes, int index);
void sfbuf_InitUoSjBuf(SfdBufEnt *ents, char **areas, int *sizes, int index);
void sfbuf_InitBufData(SfdBufEnt *ent, int state, int flag);
void sfbuf_InitUoSj(void *body);
int sfbuf_ChkSupSj(SfdBufInf *inf);
int sfbuf_SetSupplySjSub(SfdPly *h, SfdBufInf *inf, int index);
void sfbuf_SetSupSj(SfdBufRing *body, void *src, SfdBufEnt *ent, int flag);
void sfbuf_InitConti(SfdBufDlm *cur);
int sfbuf_GetStat(SfdPly *h, int index, SfdBufStat *stat, int id);
int sfbuf_RingAddSub(SfdPly *h, int index, int len, int id);
void sfbuf_ResetConti(SfdBufRing *body);
int sfbuf_PeekChunk(SfdSj *sj, int id, SfdSjChunk *first, SfdSjChunk *second);
int sfbuf_MoveChunk(SfdSj *sj, int id, int len);
int sfbuf_IsSjRbf(SfdSj *sj);
int sfbuf_IsSjMem(SfdSj *sj);

void sfbuf_Init(void *work);

void SFBUF_Finish(void *work);


// src: DW4 src/cri/sfdbuf.c SFBUF_InitHn
int SFBUF_InitHn(void *sfd, SfdBufEnt *ents, SfdCrePrm *prm) {
    SfdPly *h = sfd;
    int *sizes = prm->bufSize;
    char *areas[8];
    int ret;
    int r0;
    int r1;
    sfbuf_MakeBufPtr(areas, sizes, prm->bufWork);
    /* Outbreak's makes the three joints, then reports any that failed */
    r0 = sfbuf_InitRingSj(ents, areas, sizes, 0, sizes[0] % prm->unit);
    r1 = sfbuf_InitRingSj(ents, areas, sizes, 1, 2048);
    ret = sfbuf_InitRingSj(ents, areas, sizes, 2, 0);
    if (r0 != 0 || r1 != 0 || ret != 0)
        return sfd_ReportError(h, 0xFF00040A);
    sfbuf_InitVfrmBuf(h, ents, areas, sizes, 3);
    sfbuf_InitAringBuf(ents, areas, sizes, 4);
    sfbuf_InitVfrmBuf(h, ents, areas, sizes, 5);
    sfbuf_InitAringBuf(ents, areas, sizes, 6);
    sfbuf_InitUoSjBuf(ents, areas, sizes, 7);
    return 0;
}

void sfbuf_MakeBufPtr(char **areas, int *sizes, char *base);

int sfbuf_InitRingSj(SfdBufEnt *ents, char **areas, int *sizes, int index, int extra);

int sfbuf_CreateSj(SfdBufInf *inf, char *data, int size, int extra);

void SFBUF_DestroySj(void *sfd);

void sfbuf_DestroySjSub(SfdPly *h, int index);

void sfbuf_InitVfrmBuf(SfdPly *h, SfdBufEnt *ents, char **areas, int *sizes, int index);

void sfbuf_InitAringBuf(SfdBufEnt *ents, char **areas, int *sizes, int index);

void SFBUF_FixAringBuf(SfdPly *h, int index, int bits, int count, int value);

void sfbuf_InitUoSjBuf(SfdBufEnt *ents, char **areas, int *sizes, int index);

void sfbuf_InitBufData(SfdBufEnt *ent, int state, int flag);

void sfbuf_InitUoSj(void *body);

int SFBUF_SetSupplySj(void *sfd, SfdBufInf *inf);

int sfbuf_ChkSupSj(SfdBufInf *inf);

int sfbuf_SetSupplySjSub(SfdPly *h, SfdBufInf *inf, int index);

void sfbuf_SetSupSj(SfdBufRing *body, void *src, SfdBufEnt *ent, int flag);

void sfbuf_InitConti(SfdBufDlm *cur);

void SFBUF_SetUoch(void *sfd, int index, int slot, void *uoch);

void SFBUF_GetUoch(void *sfd, int index, int slot, void *uoch);

void SFBUF_GetRingSj(SfdPly *h, int index, SfdSj **out);

int sfbuf_GetStat(SfdPly *h, int index, SfdBufStat *stat, int id);

int SFBUF_RingGetWrite(void *sfd, int index, SfdBufStat *stat);

int SFBUF_RingGetRead(void *sfd, int index, SfdBufStat *stat);

int SFBUF_RingAddWrite(void *sfd, int index, int len, int tail);

int SFBUF_RingAddRead(void *sfd, int index, int len);

void SFLIB_LockCs(int *cs);
void SFLIB_UnlockCs(int *cs);

int sfbuf_RingAddSub(SfdPly *h, int index, int len, int id);

void sfbuf_ResetConti(SfdBufRing *body);

int sfbuf_PeekChunk(SfdSj *sj, int id, SfdSjChunk *first, SfdSjChunk *second);

int sfbuf_MoveChunk(SfdSj *sj, int id, int len);

void SFBUF_RingGetDlm(void *sfd, int index, char **pos, char **end);

void SFBUF_RingSetDlm(void *sfd, int index, char *pos, char *end);

int SFBUF_GetRingBufSiz(void *sfd, int index);

int SFBUF_GetRTot(void *sfd, int index);

int SFBUF_GetWTot(void *sfd, int index);

int SFBUF_RingGetSj(void *sfd, int index, SfdSj **out);

void SFBUF_AddRtotSj(void *sfd, int index, int len);

int SFBUF_AringAddWrite(SfdPly *h, int index, int n);

int SFBUF_AringGetWrite(SfdPly *h, int index, SfdBufAringInf *ar);

int SFBUF_AringGetRead(SfdPly *h, int index, SfdBufAringInf *ar);

int SFBUF_AringAddRead(SfdPly *h, int index, int n);

int SFBUF_VfrmGetWrite(void);

int SFBUF_VfrmAddWrite(SfdPly *h, int index, int len);

int SFBUF_VfrmGetRead(void *sfd, int index, SfdFrameInfo **frm);

int SFBUF_VfrmAddRead(void *sfd, int index, SfdFrameInfo *frm);

int SFBUF_SetPrepFlg(void *sfd, int index, int value);

int SFBUF_GetPrepFlg(void *sfd, int index);

void SFBUF_SetTermFlg(void *sfd, int index, int value);

int SFBUF_GetTermFlg(void *sfd, int index);

int SFBUF_RingGetDataSiz(void *sfd, int index);

int SFBUF_RingGetFreeSiz(SfdPly *h, int index);

void sfbuf_GetSjPos(SfdSj *sj, int *first, int *second);

void sfbuf_InitSjUuid(void);

int sfbuf_IsSjRbf(SfdSj *sj);

int sfbuf_IsSjMem(SfdSj *sj);

long sfbuf_MergeTotal(long total, unsigned int low);
