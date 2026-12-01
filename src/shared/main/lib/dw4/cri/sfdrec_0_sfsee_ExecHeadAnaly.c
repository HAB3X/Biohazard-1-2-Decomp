// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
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


// src: DW4 src/cri/sfdrec.c sfsee_ExecHeadAnaly
void sfsee_ExecHeadAnaly(SfdPly *hn) {
    SfdRec *record = hn->see.rec;
    SfdHdrInf *hdr = &record->hdrInf;
    SfdRecSys *sys = &record->sys;
    SfdRecVideo *video = &record->video;
    SfdRecAudio *audio = &record->audio;
    int audioStatus;
    int videoStatus;
    int time;
    int unit;

    if (record->state != 0) {
        return;
    }
    if (sfsee_IsAudioAnalyzing(hn, audio, &audioStatus) != 0) {
        return;
    }
    if (sfsee_IsVideoAnalyzing(hn, video, &videoStatus) != 0) {
        return;
    }
    if (sfsee_IsMpsStream(hn) != 0) {
        sys->valid = 1;
        if (hdr->valid == 0) {
            time = sys->time;
        } else if (hdr->muxRate > 0) {
            int count = hdr->muxRate;
            int rate = record->fsize;
            int base = hdr->mux.totalTime;
            if (rate > 0 && base > 0) {
                time = UTY_MulDiv(rate, 1000, base);
            } else {
                time = count;
            }
        } else if (SFHDS_GetMuxVerNum(hn) < 108) {
            time = (sys->time << 11) / 2018;
        } else {
            time = sys->time;
        }
        unit = sys->unit;
    } else if (videoStatus != 0) {
        time = video->time;
        unit = video->unit;
    } else if (audioStatus != 0) {
        time = audio->time;
        unit = audio->unit;
    } else {
        return;
    }
    record->time = time;
    record->unit = unit;
    record->state = 1;
    sfsee_UpdateEByteRate(hn);
}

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

void sfsee_ExecFinAnaly(SfdPly *hn);

int sfsee_GetInSjReadTot(char *ctx);

int sfsee_UpdateEByteRate(SfdPly *hn);
