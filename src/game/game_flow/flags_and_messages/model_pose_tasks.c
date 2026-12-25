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
void func_00690E30(void *o, u8 model);
#else
void start_door_slot_program_for_character(void *o, u8 model);
void task_slide_door_slot_along_z();
#endif

/* Passes actor o and a door's model slot on to the function that picks the model's program (how the door model
   moves). Zombies call it with their door model.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Actor_StartDoorModelProgram(void *o, u8 model) {
#ifdef VERSION_F2
    func_00690E30(o, model);
#else
    start_door_slot_program_for_character(o, model);
#endif
}

/* For a player (type 0): starts a task that ties model slot model to the task's own pose and keeps it with the
   player, so a door the player swings turns with them. b goes in the task's byte 4.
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
/* Like Player_StartYawModelTask, with the task that slides the model along its own z line (a sliding door).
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
