/* FILE 2 ONLY | include > char_step_open_door_f2.h */
#ifndef CHAR_STEP_OPEN_DOOR_F2_H
#define CHAR_STEP_OPEN_DOOR_F2_H

#include "object.h"
#include "char_step_helpers_f2.h"
#include "row_views_f2.h"
#include "options.h"

/* The motion of a door and when the door moves. */
typedef struct {
    s16 open;           /* 0x00 */
    u8 unk2[2];
    f32 at[3];          /* 0x04 */
} DoorMotionTimes;

extern DoorMotionTimes D_006E78F0[];

s32 Player_SetHealthClass();
void Mtx_SetAngles();
s32 Motion_PassesFrame(DrawObjFull *, u8, f32, f32);
void start_actor_ce8_highbyte_increase();
void Actor_StartDoorModelProgram(void *o, u8 model);

void Char_StepOpenDoorFromSpot(DrawObjFull *o);

#endif
