// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

void sfsee_InitSeekInf(SfdRec *rec);
void sfsee_InitHeadInf(SfdRec *rec);

void sfsee_IsHeadAnalyEnd(SfdRec *record, int *running);
void sfsee_ExecHeadAnaly(SfdPly *hn);
int sfsee_IsAudioAnalyzing(SfdPly *hn, SfdRecAudio *rate, int *status);
int sfsee_IsVideoAnalyzing(SfdPly *hn, SfdRecVideo *rate, int *status);
int sfsee_IsMpsStream(SfdPly *hn);
void sfsee_IsSeekAble(SfdRec *record, int *ready);
void sfsee_CnvTimeToPos(SfdRec *record, int scale, int divisor, int *out);
void sfsee_SearchTimeToPos(int delegate, int scale, int divisor, int *out);
void sfsee_CnvPosToTime(SfdRec *record, int value, int *out, int *out_scale);
void sfsee_SearchPosToTime(int delegate, int value, int *out, int *out_scale);
void sfsee_ExecFinAnaly(SfdPly *hn);
int sfsee_GetInSjReadTot(char *ctx);
int sfsee_UpdateEByteRate(SfdPly *hn);

void SFSEE_InitHn(SfdRecSlot *slot);

void SFD_InitSeek(SfdRec *recs, int count);

void sfsee_InitSeekInf(SfdRec *rec);

void sfsee_InitHeadInf(SfdRec *rec);

int SFD_EntrySeek(void *sfd, SfdRec *rec);

int SFD_SetSeekPosTbl(SfdPly *h, int value);


// src: DW4 src/cri/sfdrec.c SFD_StartHeadAnaly
void SFD_StartHeadAnaly(SfdPly *h) {
    if (SFLIB_CheckHn(h) != 0) {
        sfd_ReportError(0, 0xFF000153);
        return;
    }
    SFSET_SetCond(h, 47, 1);
    SFPL2_Standby(h);
}

int SFD_IsHeadAnalyEnd(SfdPly *hn, int *running);


// src: DW4 src/cri/sfdrec.c sfsee_IsHeadAnalyEnd
void sfsee_IsHeadAnalyEnd(SfdRec *record, int *running) {
    int state = record->state;
    *running = (state ^ 1) == 0 ? state : 0;
}

void SFSEE_FixAvPlay(void *sfd, int id3512, int id3516);

void SFSEE_ExecServer(void *sfd);

void sfsee_ExecHeadAnaly(SfdPly *hn);


// src: DW4 src/cri/sfdrec.c sfsee_IsAudioAnalyzing
int sfsee_IsAudioAnalyzing(SfdPly *hn, SfdRecAudio *rate, int *status) {
    int result;
    if (SFTRN_IsSetup(hn, 3) != 0) {
        result = SFSET_GetCond(hn, 6);
        if (result == 1) {
            *status = result;
            return rate->valid == 0;
        }
    }
    *status = 0;
    return 0;
}


// src: DW4 src/cri/sfdrec.c sfsee_IsVideoAnalyzing
int sfsee_IsVideoAnalyzing(SfdPly *hn, SfdRecVideo *rate, int *status) {
    int result;
    if (SFTRN_IsSetup(hn, 2) != 0) {
        result = SFSET_GetCond(hn, 5);
        if (result == 1) {
            *status = result;
            return rate->valid == 0;
        }
    }
    *status = 0;
    return 0;
}


// src: DW4 src/cri/sfdrec.c sfsee_IsMpsStream
int sfsee_IsMpsStream(SfdPly *hn) {
    return SFTRN_IsSetup(hn, 1) != 0;
}

int SFD_IsSeekAble(SfdPly *hn, int *ready);

void sfsee_IsSeekAble(SfdRec *record, int *ready);

int SFD_CnvTimeToPos(SfdPly *hn, int scale, int divisor, int *out);

void sfsee_CnvTimeToPos(SfdRec *record, int scale, int divisor, int *out);


// src: DW4 src/cri/sfdrec.c sfsee_SearchTimeToPos
void sfsee_SearchTimeToPos(int delegate, int scale, int divisor, int *out) {
    *out = 0;
}

int SFD_CnvPosToTime(SfdPly *hn, int value, int *out, int *pending);

void sfsee_CnvPosToTime(SfdRec *record, int value, int *out, int *out_scale);


// src: DW4 src/cri/sfdrec.c sfsee_SearchPosToTime
void sfsee_SearchPosToTime(int delegate, int value, int *out, int *out_scale) {
    *out = 0;
    *out_scale = 0x3E8;
}

void SFD_Seek(SfdPly *hn, SfdRecSub *settings);

int SFD_SetFileSize(void *sfd, int value);

int SFD_SetTotTime(void *sfd, int divisor, int scale);

int SFD_SetByteRate(void *sfd, int value);

void SFD_SetSeekPos(void *sfd, int offset);

void sfsee_ExecFinAnaly(SfdPly *hn);

int sfsee_GetInSjReadTot(char *ctx);

int sfsee_UpdateEByteRate(SfdPly *hn);
