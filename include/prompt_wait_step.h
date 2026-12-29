/* BOTH GAMES | include > prompt_wait_step.h */
#ifndef PROMPT_WAIT_STEP_H
#define PROMPT_WAIT_STEP_H

/* Message and confirmation jobs. */

#include "common.h"
#include "job.h"

typedef struct {
    u8 pad0[0xB];
    s8 timer;
} PromptWaitTimer;

typedef struct {
    u8 used;
    u8 unk1[0x197];
} PromptNotifSlot;

typedef struct SideJob SideJob;

extern s32 gCtrl[];
extern s32 D_0048C020[];
extern u8 gRoomCamerasCurrent[];
extern s16 gForcedCameraTime[];
extern PromptNotifSlot gRoomCameraUse[];

void Camera_ForceRoomCamera(u8 n, u16 v);
void Prompt_StartChoice(SideJob *j, s8 side);
void Prompt_ShowMessageAndConfirm(s32 msg, u16 color);
void Prompt_ShowMessage();
s8 Prompt_StepChoice(SideJob *j, s8 yes, s8 no);
s32 Job_LeaveIfPlayerBusy(u8 *j, u8 v, s32 mode);
void TimedText_ShowMode0(s32 msg, s32 duration);
void Job_Clear(Job *j);
void Job_StepPromptWait(Job *j);

#endif
