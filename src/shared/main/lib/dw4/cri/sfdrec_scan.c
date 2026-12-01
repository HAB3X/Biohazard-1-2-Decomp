// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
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

void SFD_StartHeadAnaly(SfdPly *h);

int SFD_IsHeadAnalyEnd(SfdPly *hn, int *running);

void sfsee_IsHeadAnalyEnd(SfdRec *record, int *running);

void SFSEE_FixAvPlay(void *sfd, int id3512, int id3516);

void SFSEE_ExecServer(void *sfd);

void sfsee_ExecHeadAnaly(SfdPly *hn);

int sfsee_IsAudioAnalyzing(SfdPly *hn, SfdRecAudio *rate, int *status);

int sfsee_IsVideoAnalyzing(SfdPly *hn, SfdRecVideo *rate, int *status);

int sfsee_IsMpsStream(SfdPly *hn);

int SFD_IsSeekAble(SfdPly *hn, int *ready);

void sfsee_IsSeekAble(SfdRec *record, int *ready);

int SFD_CnvTimeToPos(SfdPly *hn, int scale, int divisor, int *out);

void sfsee_CnvTimeToPos(SfdRec *record, int scale, int divisor, int *out);

void sfsee_SearchTimeToPos(int delegate, int scale, int divisor, int *out);

int SFD_CnvPosToTime(SfdPly *hn, int value, int *out, int *pending);

void sfsee_CnvPosToTime(SfdRec *record, int value, int *out, int *out_scale);

void sfsee_SearchPosToTime(int delegate, int value, int *out, int *out_scale);

void SFD_Seek(SfdPly *hn, SfdRecSub *settings);

int SFD_SetFileSize(void *sfd, int value);

int SFD_SetTotTime(void *sfd, int divisor, int scale);

int SFD_SetByteRate(void *sfd, int value);

void SFD_SetSeekPos(void *sfd, int offset);


// src: DW4 src/cri/sfdrec.c sfsee_ExecFinAnaly
void sfsee_ExecFinAnaly(SfdPly *hn) {
    SfdTimeRec *rec = &hn->tim.tot;
    SfdRecSub *settings = &hn->see.sub;
    SfdRec *s = hn->see.rec;
    int changed, base, t;
    if (SFCON_IsEndcodeSkip(hn) == 0) {
    changed = 0;
    if (s->default_value <= 0) {
        base = 0;
        if (settings->time != -3) base = s->seekpos;
        if (base >= 0) {
            t = sfsee_GetInSjReadTot((char *)hn);
            if (t != -1) {
                changed = 1;
                s->default_value = base + t;
            }
        }
    }
    if (s->default_divisor <= 0 && rec->time > 0) {
        s->default_divisor = rec->time;
        changed = 1;
        s->default_scale = rec->unit;
    }
    if (changed) sfsee_UpdateEByteRate(hn);
    }
}

int sfsee_GetInSjReadTot(char *ctx);

int sfsee_UpdateEByteRate(SfdPly *hn);
