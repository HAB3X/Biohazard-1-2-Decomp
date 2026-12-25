/* FILE 2 ONLY | game > rooms > door_slot_motion_f2.c */
/* Doors that move as a character goes through them (File 2).

   File 2's side of the door slots described in door_slot_motion_f1.c (a door slot is the record of a door's moving
   model; a task is a small job the game runs once a frame). The swinging task and the start of the sliding task
   rebuild the original; the sliding task itself and the rest of the door code are still assembly. Here:
   - start_door_slide_along_z_task starts the task that slides a door's model forwards (along its own z);
   - a draft that puts a slot's model at the first part of its curve;
   - a draft that picks a slot's program from the door zone;
   - the task that swings the door.

   Games: File 2 only.
   Versions: Japanese.
   Includes enemy code matched by zm2283145. */

#include "common.h"
#include "world_state.h"
#include "character.h"
#include "gamedecl.h"
#include "room.h"
#include "vu0.h"
#include "door_slot_tasks.h"
#include "enums/actor_type.h"

/* For a player (type 0), starts the task that slides door model `model` forwards (along its own z); `set` picks the
   curve. Other kinds of character start nothing here.
   What the player sees: the sliding door moves with the character.
   When the game runs it: as a player starts working a sliding door (Char_GoToDoorAndStartModelF2, step 0x71; File 2
   calls it under the name Player_StartZModelTask there).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void start_door_slide_along_z_task(Character *o, u8 model, u8 set) {
    DoorCurveTask *t;

    if (o->type == ACTOR_TYPE_PLAYER &&
        (t = create_callback_task(
             0, task_slide_door_slot_along_z)) != NULL) {
        bind_model_slot_to_pose(model, (Mat44 *)t->pose);
        t->slot = model;
        t->set = set;
        t->owner = o;
    }
}

/* Adds by to base. Written this way so it rebuilds the original exactly; the game plays the same. match: a helper,
   not a plain sum: it gives the original's operand order.

   Games: File 2 only.
   Versions: Japanese. */
static inline f32 Offset(f32 base, f32 by) {
    return base + by;
}

/* Puts a door slot's model where the first part of its curve puts it at the slot's time, without moving the slot on:
   the model is turned, slid or lifted by the curve's value, as the slot's mode says.
   What the player sees: the door (or switch) model jumps to its starting pose.
   When the game runs it: when a room switch is started from its zone (Switch_StartFromZone).
   The curve is a row of D_006ED8D0 (keys: a value at a set frame). Modes: 0 turn about the up line, 1 slide sideways,
   2 lift, 3 slide forward.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void set_door_slot_pose_from_first_key(DoorSlot *t) {
    Room *matrices = &D_00470090;
    DoorCurveKey *key;
    f32 v;
    f32 rot[16];
    f32 local[3];
    f32 out[3];

    *(Mat44 *)t->pose = matrices->partMtx[t->model];
    key = D_006ED8D0[t->curve];
    v = (key[1].value - key[0].value) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
    v += key[0].value;
    switch (t->mode) {
    case 0:
        Mtx_SetAngles(0, (u16)flConvertRtoS(v), 0, (Mat44 *)rot);
        flmatInit(t->pose);
        flmatMul33(t->pose, rot, matrices->partMtx[t->model].m);
        t->pose[12] = matrices->partMtx[t->model].m[3][0];
        t->pose[13] = matrices->partMtx[t->model].m[3][1];
        t->pose[14] = matrices->partMtx[t->model].m[3][2];
        t->pose[15] = matrices->partMtx[t->model].m[3][3];
        break;
    case 1:
        *(Mat44 *)t->pose = matrices->partMtx[t->model];
        local[0] = v;
        local[2] = 0.0f;
        local[1] = 0.0f;
        flvecApplyMat33(out, local, t->pose);
        t->pose[12] = Offset(matrices->partMtx[t->model].m[3][0], out[0]);
        t->pose[14] = Offset(matrices->partMtx[t->model].m[3][2], out[2]);
        break;
    case 2:
        *(Mat44 *)t->pose = matrices->partMtx[t->model];
        t->pose[13] = matrices->partMtx[t->model].m[3][1] + v;
        break;
    case 3:
        *(Mat44 *)t->pose = matrices->partMtx[t->model];
        local[2] = v;
        local[1] = 0.0f;
        local[0] = 0.0f;
        flvecApplyMat33(out, local, t->pose);
        t->pose[12] = Offset(matrices->partMtx[t->model].m[3][0], out[0]);
        t->pose[14] = Offset(matrices->partMtx[t->model].m[3][2], out[2]);
        break;
    }
}

/* Claims the slot of a door model and starts the program its door zone asks for: takes the model and the program set
   from the zone (kinds 0 and 2), picks the program from the set, binds the model's pose and starts the first move.
   Unlike the File 1 draft it takes no character: the zone alone decides.
   @bug: for any other kind of zone the original does not stop; it goes on with whatever model and set were left over
   from before (this draft returns instead).
   What the player sees: the door begins its own animation.
   When the game runs it: when the room's doors and switches are brought up to date (Room_UpdateDoorsAndSwitches), for
   each door slot that should start moving.
   Name: worked out from what it does.
   Code note: not yet rebuilt exactly (NON_MATCHING): the same 109 compiled instructions, but 98 differ: the original
   keeps the program's list in another of the places the compiler keeps numbers in.

   Games: File 2 only.
   Versions: Japanese. */
#ifdef NON_MATCHING   /* 109 instructions against 109, 98 differ: the original keeps the program list in v1 */
void start_door_slot_program_from_zone(u8 id) {
    DoorSlot *slot = &((RoomDoorTables *)&D_00470090)->doorSlot[id];
    DoorSlotZone *door = Zone_FindDoor(id);
    u8 *list;
    u8 set;
    u8 model;

    if (door == NULL) {
        return;
    }
    switch (door->kind) {
    case 0:
        set = door->motionSetA;
        model = door->modelA;
        break;
    case 2:
        model = door->modelB;
        set = door->motionSetB;
        break;
    default:
        return;
    }
    if (set == 3 || set == 1) {
        slot->program = 0x1C;
    } else if (set == 0) {
        slot->program = 0x10;
    }
    bind_model_slot_to_pose(model, (Mat44 *)slot->pose);
    slot->model = model;
    slot->unk3 = 1; /* the slot's byte 3 (what it marks is not known yet) */
    slot->busy = 1;
    list = D_006ED840[slot->program]; /* the program's list of numbers */
    slot->cursor = 0;
    slot->mode = list[slot->cursor];
    slot->cursor++;
    slot->unk1 = D_006ED780[list[slot->cursor] * 2]; /* the slot's byte 1: the model part to move */
    /* this door's mark in the room's fourth word of the world state (what it records is not known yet) picks the
       second curve */
    if (gWorldState.rooms[gOptionsScenario[1]][3] & (1 << id)) {
        slot->curve = list[slot->cursor] * 4 + 2;
    } else {
        slot->curve = list[slot->cursor] * 4;
    }
}
#endif

/* A task that swings the door's model about the up-down line by the curve the character's motion group picks,
   playing the curve's sounds as the frames pass. The swing ends when the last key passes or, for set 1, when the
   character's status asks for it (mark 0x04000000 of its status); the task then lets go of the slot.
   What the player sees: the door swings open (or shut) with the character.
   When the game runs it: once a frame while the task lasts; Player_StartYawModelTask starts it as a character works a
   swinging door.
   The curve is a row of D_006EED60 (keys: an angle at a set frame); the sounds come from D_006EEE98, by the door's kind
   (D_00472F10, 0 or 1 for each door model).
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the character's shared animation set is read as a
   number from 0 to 255; the turn is built in a plain list of 16 numbers handed over as a model's place and turn
   (Mat44, a 4 by 4 grid of numbers); the room's places are reached through the room's own type in the last piece.

   Games: File 2 only.
   Versions: Japanese. */
void task_swing_door_slot(DoorCurveTask *t) {
    DoorSoundCue **schedules;
    DoorSoundCue *sounds;
    DoorCurveKey *key;
    DoorSoundCue *due;
    RoomDoorTables *tables = (RoomDoorTables *)&D_00470090;
    Room *room = (Room *)tables;
    Character *owner = t->owner;
    f32 rot[16];
    s32 i;
    s32 count;
    f32 yaw;

    if (t->set == 1 && (owner->status & 0x04000000)) {
        t->step = 2;
    }
    switch (t->step) {
    case 0:
        t->time = 0;
        t->key = 0;
        t->cue = 0;
        t->step++;
        *(Mat44 *)t->pose = tables->homeMtx[t->slot];
        /* fall through */
    case 1:
        count = gOptionsHalfRate[0] ? 2 : 1; /* two steps a frame at 30 frames a second, one at 60 */
        schedules = D_006EEE98[D_00472F10[t->slot]]; /* the door kind's sound lists */
        for (i = 0; i < count; i++) {
            /* the curve's angle at this frame: the share of the way from this key to the next */
            key = &D_006EED60[(u8)owner->motionGroup + t->set * 2][t->key];
            yaw = (key[1].value - key[0].value) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            yaw += key[0].value;
            Mtx_SetAngles(0, (u16)flConvertRtoS(yaw), 0, (Mat44 *)rot);
            flmatInit(t->pose);
            flmatMul33(t->pose, rot, tables->homeMtx[t->slot].m);
            t->pose[12] = ((f32 *)tables->homeMtx[t->slot].m)[12];
            t->pose[13] = ((f32 *)tables->homeMtx[t->slot].m)[13];
            t->pose[14] = ((f32 *)tables->homeMtx[t->slot].m)[14];
            t->pose[15] = ((f32 *)tables->homeMtx[t->slot].m)[15];
            t->time++;
            sounds = schedules[(u8)owner->motionGroup + t->set * 2];
            if (sounds != NULL && t->cue != -1 && (due = &sounds[t->cue])->frame < t->time) {
                request_bank2_sound_remapped(&t->pose[12], due->sound);
                if (due[1].frame == -1) {
                    t->cue = -1;
                } else {
                    t->cue++;
                }
            }
            if (key[1].frame < t->time) {
                t->key++;
                if (key[2].frame == -1) {
                    if (t->set == 1) {
                        t->step = 3;
                        return;
                    }
                    t->step++;
                    return;
                }
            }
        }
        break;
    case 3:
        /* D_00472D10: for each model slot, the place and turn it is tied to; once that is no longer this task's, the
           model has been taken over: end the task */
        if (D_00472D10[t->slot] != t->pose) {
            Task_Free(t);
        }
        break;
    case 2:
        if (t->set == 0 || t->set == 6) { /* keep the door where it ended */
            room->partMtx[t->slot] = *(Mat44 *)t->pose;
        }
        if (D_00472D10[t->slot] == t->pose) { /* still tied to this task: untie the model */
            Model_ClearSlotFlag(t->slot);
        }
        Task_Free(t);
        break;
    }
}
