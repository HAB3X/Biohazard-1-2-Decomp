/* FILE 1 ONLY | include > job_ask_three_choices_f1.h */
#ifndef JOB_ASK_THREE_CHOICES_F1_H
#define JOB_ASK_THREE_CHOICES_F1_H

/* What The Hive's question with three answers uses. */

#include "common.h"
#include "object.h"
#include "scene.h"
#include "thing.h"
#include "effect.h"
#include "vu0.h"
#include "game.h"
#include "engine_sound_decls.h"
#include "batch_gameplay_step.h"
#include "npc_script_f1.h"
#include "world_state.h"
#include "game_not_sorted_yet_f1_decls.h"
#include "game_not_sorted_yet_decls.h"

/* The choice menu's work block: step (0x04), cursor (0x0C), the three confirmation flags (0x60, 0x6C, 0x70),
   the camera asked for (0x64) and message base (0x68). */
typedef struct {
    u8 pad0[4];
    s8 step;            /* 0x04 */
    u8 pad5[7];
    s16 cursor;         /* 0x0C */
    u8 padE[0x60 - 0xE];
    u32 flagA;          /* 0x60 */
    s32 camera;         /* 0x64 */
    s32 msg;            /* 0x68 */
    u32 flagB;          /* 0x6C */
    u32 flagC;          /* 0x70 */
} ThreeChoicesWork;

extern s32 D_0048C020[];
extern u8 D_0048C019[];
extern u8 gGamePlayerNo[];
extern u8 gRoomCamerasCurrent[];
extern s16 gForcedCameraTime[];

void Actor_QueueReaction();
void Job_Clear();
void Camera_ForceRoomCamera(u8 n, u16 v);
s32 Player_IsBusyOrFlagged();   /* match: this caller hands it a place, which it does not use */

void Job_AskThreeChoicesThenReply(ThreeChoicesWork *w);

#endif
