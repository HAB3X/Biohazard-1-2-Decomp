// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sftim.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/support/softfloat.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

typedef void (*SfdTcFn)(int rate, SfdTimeCode *tc, int *time, int *unit);

extern SfdTcFn sftim_tc2time[][2];
extern long sftim_as_pts;
extern int sftim_a_sample;
extern int sftim_v_time;
extern int sftim_v_sample;

void SFTIM_InitTcode(SfdTimeCode *tc);
void sftim_HnVbIn(SfdPly *hn);
void sftim_CntupHnVbIn(SfdPly *hn);
int sftim_IsTimeIncre(SfdPly *hn);
int sftim_IsVbinStIncre(SfdPly *hn, SfdTim *tim);
void sftim_ResetVtimeTmr(SfdPly *hn, SfdTim *tim);
void sftim_GetVtimeTmr(SfdPly *hn, SfdTim *tim, int *pos, int *rate);
int sftim_IsAudioStagnant(SfdPly *hn);
int sfdtim_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit);
int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit);
int sftim_GetTimeNone(void *sfd, int *time, int *unit);
int sftim_GetTimeVsync(void *sfd, int *time, int *unit);
int sftim_GetTimeExtClock(void *sfd, int *time, int *unit);
int sftim_GetTimeUfrm(void *sfd, int *time, int *unit);
int sftim_UpdateTimeHn(SfdPly *hn);
void sftim_UpdateTime(SfdPly *hn);
void sftim_Tc2TimeN(unsigned int rate, SfdTimeCode *tc, int *ticks, int *out_rate);
void sftim_AddHnVbIn(SfdPly *hn, int pos, int rate);
void sftim_AddExtClock(SfdPly *hn, int pos, int rate);
void SFTIM_IsExecTime(SfdPly *hn, int time, int unit, int *decision, int delay);
void sftim_IsTakeOffExecTime(SfdPly *hn, int time, int unit, int *decision);
void sftim_IsGrExecTime(SfdPly *hn, int *decision, float t, float ref);

#define EMPTY_MACRO() do { } while (0)
void SFTIM_Init(SfdTimLib *lib, int vrate);

void SFTIM_Finish(SfdTimLib *lib);

void SFTIM_InitHn(void *sfd, SfdTim *tim);

void SFTIM_InitTtu(SfdTimeRec *rec, int time);

void SFTIM_InitTcode(SfdTimeCode *tc);

void SFTIM_UpdateItime(SfdTim *tim, int now);

int SFTIM_GetNextItime(SfdTim *tim, int now);

void SFTIM_VbIn(void);

void sftim_HnVbIn(SfdPly *hn);

void sftim_CntupHnVbIn(SfdPly *hn);

int sftim_IsTimeIncre(SfdPly *hn);

int sftim_IsVbinStIncre(SfdPly *hn, SfdTim *tim);

void sftim_ResetVtimeTmr(SfdPly *hn, SfdTim *tim);

void sftim_GetVtimeTmr(SfdPly *hn, SfdTim *tim, int *pos, int *rate);

int SFTIM_IsStagnant(void *sfd);

int sftim_IsAudioStagnant(SfdPly *hn);

int SFTIM_GetAudioStartSample(void *timp, int scale);

int SFTIM_GetVideoStartSample(SfdTim *tim, int scale, int *valid);

void SFTIM_SetStartTime(SfdTim *tim, int a, int b);

int SFD_GetTime(void *sfd, int *time, int *unit);

int SFTIM_GetTimeSub(void *sfd, int *time, int *unit);

int SFD_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit);

int sfdtim_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit);

int SFTIM_GetTime(void *sfd, int *time, int *unit);

int SFD_GetNowTime(SfdPly *hn, int *time, int *unit);

int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit);

int sftim_GetTimeNone(void *sfd, int *time, int *unit);

int sftim_GetTimeVsync(void *sfd, int *time, int *unit);

int sftim_GetTimeUfrm(void *sfd, int *time, int *unit);

int sftim_GetTimeExtClock(void *sfd, int *time, int *unit);

int SFTIM_ChkRegularTime(void *sfd, int *time, int *unit);

int SFD_OutUsrFrmSync(SfdPly *hn);

int SFD_SetUsrIsSkipFn(void *sfd, SfdIsSkipFn fn);

int SFD_CmpTime(int num0, int den0, int num1, int den1);

int SFD_SetUsrTimeFn(void *sfd, SfdTimeFn fn);

int SFD_SetExtClockFn(void *sfd, int (*get)(int ctx, int *time, int *unit), int wrap, int ctx);

int SFD_UpdateTime(void *sfd);

int sftim_UpdateTimeHn(SfdPly *hn);

void sftim_UpdateTime(SfdPly *hn);

void SFTIM_SetTimeFn(void *sfd, SfdTimeFn fn, int index);

void SFTIM_Tc2Time(SfdTimeCode *tc, int *time, int *unit);

void sftim_Tc2TimeN(unsigned int rate, SfdTimeCode *tc, int *ticks, int *out_rate);

void sftim_Tc2Time23N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);

void sftim_Tc2Time29N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);

void sftim_Tc2Time59N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);

void sftim_Tc2Time23D(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);

void sftim_Tc2Time29D(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);

void sftim_Tc2Time59D(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);

void SFTIM_Pause(void *sfd, unsigned int kind);


// src: DW4 src/cri/sftim.c sftim_AddHnVbIn
void sftim_AddHnVbIn(SfdPly *hn, int pos, int rate) {
    SfdTim *tim = &hn->tim;
    int delta;
    delta = UTY_MulDiv(sfd_lib.tim.vrate, pos, rate);
    *(volatile int *)&tim->stream_pos += delta; /* Outbreak's takes no lock */
    *(volatile int *)&tim->count += delta;
}


// src: DW4 src/cri/sftim.c sftim_AddExtClock
void sftim_AddExtClock(SfdPly *hn, int pos, int rate) {
    SfdTim *tim = &hn->tim;
    int delta;
    delta = UTY_MulDiv(tim->rate, pos, rate);
    tim->decoded_pos += delta; /* Outbreak's takes no lock */
}

void SFTIM_GetTimeOneFrmVideo(void *sfd, int *scale, int *rate);

int SFD_GetFps(void *sfd, int *rate);

int SFD_GetPlayFps(SfdPly *hn, int *out);

int SFTIM_IsGetFrmTime(void *sfd, SfdFrameInfo *frm);

int SFTIM_IsGetFrmTimeTunit(void *sfd, int time, int unit);

int SFD_OutDispSync(SfdPly *hn, int a, int b);

int SFD_IsDrawTime(SfdPly *hn, int time, int unit, int *verdict);

void SFTIM_IsExecTime(SfdPly *hn, int time, int unit, int *decision, int delay);

void sftim_IsTakeOffExecTime(SfdPly *hn, int time, int unit, int *decision);

void sftim_IsGrExecTime(SfdPly *hn, int *decision, float t, float ref);

int SFTIM_IsVideoTerm(void *sfd);

void SFTIM_SetSpeed(void *sfd, int value);

int SFTIM_GetSpeed(void *sfd);

void SFTMR_InitTsum(SfdTsum *tsum);

void SFTMR_AddTsum(SfdTsum *tsum, long time);
