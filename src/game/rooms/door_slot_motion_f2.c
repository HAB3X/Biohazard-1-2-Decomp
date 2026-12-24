/* FILE 2 ONLY | game > rooms > door_slot_motion_f2.c */
/* Door slot motion, File 2.

   File 2's side of the door slots described in door_slot_motion_f1.c. It matches the swinging task and the function
   that starts the sliding task; the sliding task itself and the rest of the door code are still assembly. The drafts
   show what they do:
   - start_door_slide_along_z_task starts the task that slides a door's model along its own z;
   - the draft that sets a slot's pose from the first segment of its curve;
   - the draft that picks a slot's program from the door zone;
   - the task that swings the door (it matches). */

#include "common.h"
#include "world_state.h"
#include "character.h"
#include "gamedecl.h"
#include "room.h"
#include "vu0.h"
#include "door_slot_tasks.h"
#include "enums/actor_type.h"

/* For a player (type 0), starts the task that slides door model `model` along its own z; `set` picks the curve.
   File 2 only. */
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

/* Sets a door slot's pose from the first segment of its curve at the slot's time, without stepping the slot: the model
   slot's matrix is turned, slid or lifted by the curve's value, as the slot's mode says.
   File 2 only. */
#ifdef NON_MATCHING   /* 120 instructions against 192: the original copies the matrix in every arm */
void set_door_slot_pose_from_first_key(DoorSlot *t) {
    Mat44 *saved = &D_00470090.partMtx[t->model];
    DoorCurveKey *key = D_006ED8D0[t->curve];
    f32 value;
    Mat44 rot;
    f32 vec[3];
    f32 moved[3];
    s32 i;

    for (i = 0; i < 16; i++) {
        t->pose[i] = saved->m[0][i];
    }
    value = (key[1].value - key[0].value) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame) +
            key[0].value;
    switch (t->mode) {
    case 0:
        Mtx_SetAngles(0, flConvertRtoS(value) & 0xFFFF, 0, &rot);
        flmatInit(t->pose);
        flmatMul33(t->pose, &rot, saved);
        t->pose[12] = saved->m[3][0];
        t->pose[13] = saved->m[3][1];
        t->pose[14] = saved->m[3][2];
        t->pose[15] = saved->m[3][3];
        return;
    case 1:
        vec[0] = value;
        vec[1] = 0.0f;
        vec[2] = 0.0f;
        flvecApplyMat33(moved, vec, t->pose);
        t->pose[12] = saved->m[3][0] + moved[0];
        t->pose[14] = saved->m[3][2] + moved[2];
        return;
    case 2:
        t->pose[13] = saved->m[3][1] + value;
        return;
    case 3:
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = value;
        flvecApplyMat33(moved, vec, t->pose);
        t->pose[12] = saved->m[3][0] + moved[0];
        t->pose[14] = saved->m[3][2] + moved[2];
        return;
    }
}
#endif

/* Claims the slot of a door model and starts the program its door zone asks for: takes the model and the program set
   from the zone (kinds 0 and 2), picks the program from the set, binds the model's pose and starts the first move.
   Unlike the File 1 draft it takes no character: the zone alone decides.
   @bug: for any other kind of zone the original does not stop; it goes on with whatever the model and set registers
   held (this draft returns instead).
   File 2 only. */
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
    slot->unk3 = 1;
    slot->busy = 1;
    list = D_006ED840[slot->program];
    slot->cursor = 0;
    slot->mode = list[slot->cursor];
    slot->cursor++;
    slot->unk1 = D_006ED780[list[slot->cursor] * 2];
    if (gWorldState.rooms[gOptionsScenario[1]][3] & (1 << id)) {
        slot->curve = list[slot->cursor] * 4 + 2;
    } else {
        slot->curve = list[slot->cursor] * 4;
    }
}
#endif

/* Swings the door's model about the vertical axis by the curve of the character's motion group, asking for the
   curve's sounds as the frames pass. The swing ends when the last key passes or, for set 1, when the character's
   status asks for it (bit 0x04000000); the task then lets go of the slot. Written this way so it rebuilds the
   original exactly; the game plays the same. match: the character's motion group is read as an unsigned byte; the
   rotation is built in a plain f32 array that is passed as a Mat44; the room's matrices are read through a Room
   pointer in the last step. File 2 only.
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
        count = gOptionsHalfRate[0] ? 2 : 1;
        schedules = D_006EEE98[D_00472F10[t->slot]];
        for (i = 0; i < count; i++) {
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
        if (D_00472D10[t->slot] != t->pose) {
            Task_Free(t);
        }
        break;
    case 2:
        if (t->set == 0 || t->set == 6) {
            room->partMtx[t->slot] = *(Mat44 *)t->pose;
        }
        if (D_00472D10[t->slot] == t->pose) {
            Model_ClearSlotFlag(t->slot);
        }
        Task_Free(t);
        break;
    }
}
