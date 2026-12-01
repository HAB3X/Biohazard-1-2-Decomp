// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdhdr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define SFMPS_GetConcatCnt func_0016B8A8
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sfh.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/sfd.h"

typedef int (*SfhGetFn)(SfhHn *sfh, int *value);
typedef int (*SfhGetStmFn)(SfhHn *sfh, unsigned char id, int *value);

extern enum {
    MPS_STMID_PRV2 = 0x1BF
};

extern SfhHn sfhdr_sfh_work[SFH_MAX_HN];

int sfhds_IsPrvate2PketStart(unsigned char *p);
int sfhdr_SetHdr(SfdPly *hn, unsigned char *data, int size);
int sfhds_ReadLong(unsigned char *p);
void sfhds_SetHdrSeek(SfdPly *hn);
void sfhds_CopyFhd(SfdHdrInf *dst, SfdHdrInf *src);
SfdHdrInf *sfhds_GetHd(SfdPly *hn);
void sfhds_DoProcessHdr(SfhHn *sfh, SfdHdrInf *hdr);
void sfhds_AnlyHead(SfhHn *sfh, SfdHdrInf *hdr);
void sfhds_AnlySys(SfhHn *sfh, SfdHdrMux *mux);
int sfhds_AnlyUsedStmid(SfhHn *sfh, int first, int last);
void sfhds_AnlyAudio(SfhHn *sfh, int id, SfdHdrAudio *audio);
void sfhds_AnlyVideo(SfhHn *sfh, int id, SfdHdrVideo *video);
int sfhds_CallN(SfhHn *sfh, SfhGetFn get);
int sfhds_CallS(SfhHn *sfh, int id, SfhGetStmFn get);
void sfhds_SetMvInf(SfdPly *hn);

void SFHDS_Init(void);

void SFHDS_Finish(void);

void SFHDS_InitFhd(SfdHdrInf *hdr);

void SFHDS_FinishFhd(SfdHdrInf *hdr);

int SFHDS_SetHdr(SfdPly *hn, int type, unsigned char *p, int size, int *set);

int sfhds_IsPrvate2PketStart(unsigned char *p);

int sfhds_ReadLong(unsigned char *p);

int SFHDS_IsSfdHeader(unsigned char *p, int size);

int sfhdr_SetHdr(SfdPly *hn, unsigned char *data, int size);

void sfhds_SetHdrSeek(SfdPly *hn);

void sfhds_CopyFhd(SfdHdrInf *dst, SfdHdrInf *src);

void SFHDS_ReprocessHdr(SfdPly *hn);


/* The header copy in the work record, until the stream has delivered its first picture. */
// src: DW4 src/cri/sfdhdr.c sfhds_GetHd
SfdHdrInf *sfhds_GetHd(SfdPly *hn) {
    if (hn->see.rec == 0) {
        return 0;
    }
    if (SFMPS_GetConcatCnt(hn) > 0) {
        return 0;
    }
    return &hn->see.rec->hdrInf;
}

void SFHDS_ProcessHdr(SfdHdrInf *hdr);

void sfhds_DoProcessHdr(SfhHn *sfh, SfdHdrInf *hdr);

void sfhds_AnlyHead(SfhHn *sfh, SfdHdrInf *hdr);

void sfhds_AnlySys(SfhHn *sfh, SfdHdrMux *mux);

int sfhds_AnlyUsedStmid(SfhHn *sfh, int first, int last);

void sfhds_AnlyAudio(SfhHn *sfh, int id, SfdHdrAudio *audio);

void sfhds_AnlyVideo(SfhHn *sfh, int id, SfdHdrVideo *video);

int sfhds_CallN(SfhHn *sfh, SfhGetFn get);

int sfhds_CallS(SfhHn *sfh, int id, SfhGetStmFn get);

void sfhds_SetMvInf(SfdPly *hn);

int SFHDS_GetPketLenField(void);

int SFHDS_GetMuxVerNum(void *sfd);

int SFHDS_GetColType(void *sfd);
