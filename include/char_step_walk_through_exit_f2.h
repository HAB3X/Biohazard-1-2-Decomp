/* FILE 2 ONLY | include > char_step_walk_through_exit_f2.h */
#ifndef CHAR_STEP_WALK_THROUGH_EXIT_F2_H
#define CHAR_STEP_WALK_THROUGH_EXIT_F2_H

#include "object.h"
#include "char_step_helpers_f2.h"
#include "row_views_f2.h"
#include "doormot.h"
#include "motion_ref.h"

/* When a door is open in its motion, one row a door. */
typedef struct {
    f32 open;           /* 0x00 */
    u8 unk4[sizeof(DoorMot) - 4];
} DoorOpenRow;

extern DoorOpenRow D_006E78FC[];

void announce_own_player_left_room();
void Char_SetStopStatus();
void Npc_TakePartnerThroughDoor();
void Char_StartColorFade();
void Char_StepWalk();
void actor_action_one_states_09_0a_0b();

void Char_StepWalkThroughExit(DrawObjFull *o);

#endif
