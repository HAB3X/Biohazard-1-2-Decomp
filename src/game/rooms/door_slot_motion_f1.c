/* FILE 1 ONLY | game > rooms > door_slot_motion_f1.c */
/* Doors that move as a character goes through them (File 1).

   When a character goes through a door, the door's model gets a "door slot" record and plays a short program of
   moves: turn, slide sideways, lift or slide forward. Each move follows a curve: key values (an angle or a distance)
   at set frames, with the value in between worked out each frame. A "task" is a small job the game runs once a
   frame until it ends. The functions here:
   - start a slot's program for a character (a draft), and the empty spot where File 2 starts one;
   - the tasks that carry a move out frame by frame (swinging, sliding along the door's own z in a draft, sliding in
     two moves), each playing its sounds as the frames pass;
   - put a slot's model at the first part of its curve (a draft).

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "character.h"
#include "game.h"
#include "gamedecl.h"
#include "room.h"
#include "vu0.h"
#include "door_slot_tasks.h"
#include "enums/condition.h"
#include "enums/actor_type.h"

/* Adds by to base: a model's place plus this frame's slide. task_slide_door_slot_in_two_moves uses it for the door's
   new place each frame (and Job_RunLightPuzzleB in another file has the same helper).
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) a helper, not a plain sum: the game then adds the
   two numbers in the original's order.

   Games: File 1 only.
   Versions: Japanese. */
static inline f32 Offset(f32 base, f32 by) {
    return base + by;
}

/* Claims the slot of the door model for the character going through it and starts the program the character's door
   action asks for. It does nothing when the room's state bit for this door is set (what that bit is for is not known)
   or when the slot is busy; a player takes a busy slot over when it is this machine's own player.
   What the player sees: the door moves with the character as it goes through: it swings, slides or lifts as the
   program says.
   When the game runs it: as a character starts to go through a door (Actor_StartDoorModelProgram).
   The door action (the character's doorAction) picks the program: for people, actions 2, 1, 6, 5, 0x1A, 0x29, 0x1D,
   0x1E, 0x20, 0x1F, 0x2E, 0x2F and 0x30 take programs 0, 1, 2, 3, 4, 0x16, 5, 6, 7, 8, 0x23, 9 and 0x17; enemies have
   their own for actions 2 and 1 (programs 0xA and 0xB). Which door each action is in the game is not worked out yet.
   A program (D_006ED840) is a list of numbers: the first is the slot's mode (how the model moves: 0 turn, 1 slide
   sideways, 2 lift, 3 slide forward), the next picks the model part (D_006ED780, two bytes for each number) and the
   curve (for people: by the character's shared animation set, and two further on in Danger).
   @bug: a door action that no case lists leaves the slot's program as it was and the script then runs from it; the
   draft's switch has no default, as the original's seems not to (not checked in the assembly).
   Name: worked out from what it does.

   Code note: not yet rebuilt exactly (NON_MATCHING): one compiled instruction more, and the character, slot and model
   sit in other places the compiler keeps numbers in, so the game uses the original's own code.

   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING   /* 258 instructions against 257: character, slot and model are in s2, s0, s1, not s0, s1, s2 */
void start_door_slot_program_for_character(Character *o, s8 model) {
    DoorSlot *slot;
    u8 *script;
    u16 room;
    u8 id;

    id = Room_FindModelIndex(model);
    room = gOptionsScenario[1];
    if (gRoomState[room][2] & (1 << id)) {
        return;
    }
    slot = &((RoomDoorTables *)&D_00470090)->doorSlot[id];
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (gGame.playerNo != o->kind) {
            if (slot->busy != 0) {
                return;
            }
        }
    } else if (slot->busy != 0) {
        return;
    }
    bind_model_slot_to_pose(model, (Mat44 *)slot->pose); /* the model now takes its place and turn from the slot */
    slot->model = model;
    slot->unk3 = 1; /* the slot's byte 3 (what it marks is not known yet) */
    slot->busy = 1;
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        switch (o->doorAction) {
        case 2: slot->program = 0; break;
        case 1: slot->program = 1; break;
        case 6: slot->program = 2; break;
        case 5: slot->program = 3; break;
        case 0x1A: slot->program = 4; break;
        case 0x29: slot->program = 0x16; break;
        case 0x1D: slot->program = 5; break;
        case 0x1E: slot->program = 6; break;
        case 0x20: slot->program = 7; break;
        case 0x1F: slot->program = 8; break;
        case 0x2E: slot->program = 0x23; break;
        case 0x2F: slot->program = 9; break;
        case 0x30: slot->program = 0x17; break;
        }
        script = D_006ED840[slot->program];
        slot->cursor = 0;
        slot->mode = script[slot->cursor];
        slot->cursor++;
        slot->unk1 = D_006ED780[script[slot->cursor] * 2]; /* the slot's byte 1: the model part to move */
        if (o->condition != CONDITION_DANGER) {
            slot->curve = o->motionGroup + script[slot->cursor] * 4;
        } else {
            slot->curve = o->motionGroup + (script[slot->cursor] * 4 + 2);
        }
        break;
    case ACTOR_TYPE_ENEMY:
        switch (o->doorAction) {
        case 2: slot->program = 0xA; break;
        case 1: slot->program = 0xB; break;
        case 6: slot->program = 2; break;
        case 5: slot->program = 3; break;
        case 0x1A: slot->program = 4; break;
        case 0x29: slot->program = 0x16; break;
        case 0x1D: slot->program = 5; break;
        case 0x1E: slot->program = 6; break;
        case 0x20: slot->program = 7; break;
        case 0x1F: slot->program = 8; break;
        }
        script = D_006ED840[slot->program];
        slot->cursor = 0;
        slot->mode = script[slot->cursor];
        slot->cursor++;
        slot->unk1 = D_006ED780[script[slot->cursor] * 2]; /* the slot's byte 1: the model part to move */
        slot->curve = script[slot->cursor] * 4;
        break;
    }
}
#endif

/* Does nothing in File 1. The player's door step calls it as it opens a door (player_start_action_steps.c); File 2
   starts the door slot's program from the same place.
   Name: worked out from what it does (a "hook" is an empty place left for code to be added).

   Games: File 1 only.
   Versions: Japanese. */
void Door_EmptySlotStartHook(Character *o, u8 model) {
}

/* A task that slides the door's model forwards (along its own z) by the curve the character's motion group picks,
   playing the curve's sounds as the frames pass; at the end it lets go of the slot.

   What the player sees: the door slides away as the character goes through.
   When the game runs it: once a frame while the task lasts; Player_StartZModelTask starts it as a character works a
   sliding door (step 0x71).
   The curve is a row of D_0023AF80 (keys: a value, here a distance in game units, at a set frame); the sounds come
   from D_006EF060, by the door's kind (D_00472F10, 0 or 1 for each door model).
   Pieces (t->step): 0 start at the first key, from the door's resting place, then on as 1; 1 each frame (twice on
   half-rate play), move along the curve; 2 done: keep the door's new place (set 0 only), free the slot and the task.
   Name: worked out from what it does.

   Code note: not yet rebuilt exactly (NON_MATCHING): three compiled instructions fewer; the original writes two of
   the three numbers to memory and reads one back from there, so the game uses the original's own code.

   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING   /* 208 instructions against 211: the original stores local[1], [2] and reads step[2] by address */
void task_slide_door_slot_along_z(DoorCurveTask *t) {
    s32 i;
    DoorSoundCue **schedules;
    Character *owner = t->owner;
    s32 count;
    DoorCurveKey *key;
    DoorSoundCue *sounds;
    RoomDoorTables *tables = (RoomDoorTables *)&D_00470090;

    switch (t->step) {
    case 0:
        t->time = 0;
        t->key = 0;
        t->cue = 0;
        t->step++;
        *(Mat44 *)t->pose = tables->homeMtx[t->slot];
        /* fall through */
    case 1:
        schedules = D_006EF060[D_00472F10[t->slot]]; /* the door kind's sound lists */
        count = gOptionsHalfRate[0] ? 2 : 1; /* two steps a frame at 30 frames a second, one at 60 */
        for (i = 0; i < count; i++) {
            f32 local[3];
            f32 step[3];
            f32 z;
            DoorSoundCue *due;

            /* the curve's value at this frame: the share of the way from this key to the next */
            key = &D_0023AF80[owner->motionGroup + t->set * 2][t->key];
            z = (key[1].value - key[0].value) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            z += key[0].value;
            *(Mat44 *)t->pose = tables->homeMtx[t->slot];
            local[1] = 0.0f;
            local[0] = 0.0f;
            local[2] = z;
            /* slide that far along the door's own forward line */
            flvecApplyMat33(step, local, t->pose);
            t->pose[12] += step[0];
            t->pose[14] += step[2];
            /* the next sound of the list, once its frame has passed (frame -1 ends the list) */
            sounds = schedules[owner->motionGroup + t->set * 2];
            if (sounds != NULL && t->cue != -1 && (due = &sounds[t->cue])->frame < t->time) {
                request_bank2_sound_remapped(&t->pose[12], due->sound);
                if (due[1].frame == -1) {
                    t->cue = -1;
                } else {
                    t->cue++;
                }
            }
            /* past the next key: on to the following part of the curve; frame -1 ends the curve */
            t->time++;
            if (key[1].frame < t->time) {
                t->key++;
                if (key[2].frame == -1) {
                    t->step++;
                    return;
                }
            }
        }
        break;
    case 2:
        if (t->set == 0) { /* keep the door where it ended, in the room's model places (D_00470090) */
            D_00470090.partMtx[t->slot] = *(Mat44 *)t->pose;
        }
        Model_ClearSlotFlag(t->slot);
        Task_Free(t);
        break;
    }
}
#endif

/* A task that swings the door's model about the up-down line by the curve the character's motion group picks,
   playing the curve's sounds as the frames pass. The swing ends when the last key passes or, for set 1, when the
   character's status asks for it (mark 0x20000 of its status); the task then lets go of the slot.
   What the player sees: the door swings open (or shut) with the character.
   When the game runs it: once a frame while the task lasts; Player_StartYawModelTask starts it as a character works a
   swinging door.
   The curve is a row of D_006EED60 (keys: an angle at a set frame); the sounds come from D_006EEE98, by the door's kind
   (D_00472F10, 0 or 1 for each door model).
   Pieces (t->step): 0 start from the door's resting place; 1 each frame (twice at 30 frames a second) swing along the
   curve; 2 done: keep the door's new place (sets 0 and 6), free the slot and the task; 3 (set 1) wait until another
   task takes the model over, then free this task.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the character's shared animation set is read as a
   number from 0 to 255; the turn is built in a plain list of 16 numbers handed over as a model's place and turn
   (Mat44, a 4 by 4 grid of numbers); the room's places are reached through the room's own type in the last piece.

   Games: File 1 only.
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

    if (t->set == 1 && (owner->status & 0x20000)) {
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

/* Puts a door slot's model where the first part of its curve puts it at the slot's time, without moving the slot on:
   the model is turned, slid or lifted by the curve's value, as the slot's mode says.
   What the player sees: the door (or switch) model jumps to its starting pose.
   When the game runs it: when a room switch is started from its zone (Switch_StartFromZone).
   The curve is a row of D_006ED8D0 (keys: a value at a set frame). Modes: 0 turn about the up line, 1 slide sideways,
   2 lift, 3 slide forward.
   Name: worked out from what it does.
   Code note: not yet rebuilt exactly (NON_MATCHING): 206 compiled instructions against the original's 192; the
   original copies the 16 numbers of a model's place in larger pieces.

   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING   /* 206 instructions against 192: the original unrolls the matrix copies (try 8-byte moves) */
void set_door_slot_pose_from_first_key(DoorSlot *t) {
    DoorCurveKey *key;
    f32 v;
    Mat44 rot;
    f32 local[3];
    f32 out[3];
    s32 i;

    for (i = 0; i < 16; i++) {
        t->pose[i] = D_00470090.partMtx[t->model].m[0][i];
    }
    key = D_006ED8D0[t->curve];
    v = (key[1].value - key[0].value) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame) +
        key[0].value;
    switch (t->mode) {
    case 0: /* turn about the up line by the curve's angle */
        Mtx_SetAngles(0, (u16)flConvertRtoS(v), 0, &rot);
        flmatInit(t->pose);
        flmatMul33(t->pose, D_00470090.partMtx[t->model].m, &rot);
        t->pose[12] = D_00470090.partMtx[t->model].m[3][0];
        t->pose[13] = D_00470090.partMtx[t->model].m[3][1];
        t->pose[14] = D_00470090.partMtx[t->model].m[3][2];
        t->pose[15] = D_00470090.partMtx[t->model].m[3][3];
        break;
    case 1: /* slide sideways (along its own x) by the curve's distance */
        for (i = 0; i < 16; i++) {
            t->pose[i] = D_00470090.partMtx[t->model].m[0][i];
        }
        local[0] = v;
        local[1] = 0.0f;
        local[2] = 0.0f;
        flvecApplyMat33(out, local, t->pose);
        t->pose[12] = D_00470090.partMtx[t->model].m[3][0] + out[0];
        t->pose[14] = D_00470090.partMtx[t->model].m[3][2] + out[2];
        break;
    case 2: /* lift by the curve's distance */
        for (i = 0; i < 16; i++) {
            t->pose[i] = D_00470090.partMtx[t->model].m[0][i];
        }
        t->pose[13] = D_00470090.partMtx[t->model].m[3][1] + v;
        break;
    case 3: /* slide forward (along its own z) by the curve's distance */
        for (i = 0; i < 16; i++) {
            t->pose[i] = D_00470090.partMtx[t->model].m[0][i];
        }
        local[0] = 0.0f;
        local[1] = 0.0f;
        local[2] = v;
        flvecApplyMat33(out, local, t->pose);
        t->pose[12] = D_00470090.partMtx[t->model].m[3][0] + out[0];
        t->pose[14] = D_00470090.partMtx[t->model].m[3][2] + out[2];
        break;
    }
}
#endif

/* A task that slides the door's model sideways (along x) by a curve (the second pair of the move lists), tells the
   task that started it when each part is done, and lets go of the slot at the end. File 1's sliding doors play
   sounds 0x19 and 0x1A at the start and between the two parts.
   What the player sees: a door that slides open in two moves, with a pause between them.
   When the game runs it: once a frame while the task lasts; Job_SlideTwoDoorSlots starts two of them (a door with two
   halves). The curve is a row of D_0023B198 (keys: a distance in game units at a set frame).
   Pieces (t->step): 0 start (sound 0x19); 1 the first move; 2 the pause (delay, counted down once a frame at 30 a
   second), then sound 0x1A; 3 the second move; then the end: tell the parent job, untie the model, free the task.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void task_slide_door_slot_in_two_moves(DoorSlideTask *t) {
    /* match: (kept this way to rebuild the original exactly) i is a one-byte number; the three pointers hold where
       local[2], local[1] and step[2] are, as the original does. */
    s8 i;
    Room *matrices = &D_00470090;
    DoorCurveKey *key;
    f32 x;
    f32 local[3];
    f32 step[3];
    f32 *localZ;
    f32 *localY;
    f32 *stepZ;
    DoorSlideChildren *children;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        *(Mat44 *)t->pose = matrices->partMtx[t->slot];
        bind_model_slot_to_pose(t->slot, (Mat44 *)t->pose);
        request_bank2_sound_remapped(&matrices->partMtx[t->slot].m[3][0], 0x19);
        break;
    case 1:
    case 3:
        for (i = 0, localZ = &local[2], localY = &local[1], stepZ = &step[2]; i < gOptionsHalfRate[0] + 1; i++) {
            key = &D_0023B198[t->move][t->key];
            x = (key[1].value - key[0].value) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            x += key[0].value;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
                if (t->parent != NULL) {
                    t->parent->done++;
                }
            }
            local[0] = x;
            *localZ = 0.0f;
            *localY = 0.0f;
            flvecApplyMat33(step, local, t->pose);
            t->pose[12] = Offset(matrices->partMtx[t->slot].m[3][0], step[0]);
            t->pose[14] = Offset(matrices->partMtx[t->slot].m[3][2], *stepZ);
        }
        break;
    case 2:
        if (--t->delay <= 0) {
            if (t->parent != NULL) {
                t->parent->done++;
            }
            request_bank2_sound_remapped(&matrices->partMtx[t->slot].m[3][0], 0x1A);
            t->step++;
            t->time = 0;
            t->key = 0;
            t->move++;
        }
        break;
    default: /* done: take this task off the parent job's list of two, untie the model, free the task */
        for (i = 0, children = &t->parent->children; i < 2; i++) {
            if (children->tasks[i] == t) {
                children->tasks[i] = NULL;
            }
        }
        Model_ClearSlotFlag(t->slot);
        Task_Free(t);
        break;
    }
}
