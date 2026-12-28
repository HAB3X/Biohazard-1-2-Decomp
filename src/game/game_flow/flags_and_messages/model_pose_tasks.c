/* BOTH GAMES | game > game flow > flags and messages > model_pose_tasks.c */
/* Small tasks that bind one of the room's model slots to a pose, so that the model follows a moving thing.
   Player_StartYawModelTask (both games) and Player_StartZModelTask (File 1 only, for the local z curve) each create a
   task for a character of type 0 and fill in the model slot, a second byte and the owner.
   Door_SetLockedAndBindPose (door_flags.c) binds the slot the same way. Actor_StartDoorModelProgram only hands the
   model slot of a door to the function that picks the program for it.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "job.h"
#include "gamedecl.h"
#include "game_flow_flags_and_messages_decls.h"
#include "enums/actor_type.h"

void bind_model_slot_to_pose(u8 slot, void *pose);
#ifdef VERSION_F2
void RoomModel_StartDoorProgram(void *o, u8 model);
#else
void start_door_slot_program_for_character(void *o, u8 model);
void task_slide_door_slot_along_z();
#endif

/* Passes actor o and a door's model number on to the function that picks the model's program: the list of moves
   that swing or slide the door. Zombies call it with their door model, so you see the door open as a zombie comes
   through. File 2's function for this has no name yet (RoomModel_StartDoorProgram); File 1's is
   start_door_slot_program_for_character.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Actor_StartDoorModelProgram(void *o, u8 model) {
#ifdef VERSION_F2
    RoomModel_StartDoorProgram(o, model);
#else
    start_door_slot_program_for_character(o, model);
#endif
}

/* For a player (type 0): starts a small job (a task: code the game runs each frame) that holds the door's model
   (model, its number in the room) in the job's own pose and turns it round its upright line (its yaw) with the
   player, so a door the player swings turns with them. b, the turn's mode from the room script (room_model_turn.c
   passes 0 or 6), goes in the task's byte 4 for the job to read.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Player_StartYawModelTask(u8 *o, u8 model, u8 b) {
    u8 *e;

    if (o[2] == 0 &&
        (e = create_callback_task(
             0, task_swing_door_slot)) != NULL) {
        bind_model_slot_to_pose(model, e + 0x30);
        e[6] = model;
        e[4] = b;
        FIELD(e, u8 *, 0x28) = o;
    }
}

#ifndef VERSION_F2
/* Like Player_StartYawModelTask, with the job that slides the model straight along its own forward line (a sliding
   door) as the player goes through. b goes in the task's byte 4 (the door walk passes 0).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Player_StartZModelTask(DrawObjFull *o, u8 slot, s32 b) {
    u8 *t;

    if (o->type == ACTOR_TYPE_PLAYER) {
        if ((t = create_callback_task(
                 NULL, task_slide_door_slot_along_z)) != NULL) {
            bind_model_slot_to_pose(slot, t + 0x30);
            t[6] = slot;
            t[4] = b;
            FIELD(t, DrawObjFull *, 0x28) = o;
        }
    }
}
#endif
