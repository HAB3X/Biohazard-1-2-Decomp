/* FILE 2 ONLY | include > room_model_start_f2.h */
#ifndef ROOM_MODEL_START_F2_H
#define ROOM_MODEL_START_F2_H

#include "common.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "game_types.h"
#include "room_switch.h"
#include "world_state.h"

void bind_model_slot_to_pose(u8 k, Mat44 *m);
u8 Room_FindModelIndex(u8 k);

void RoomModel_StartDoorProgram(void *who, u8 model);

#endif
