/* FILE 1 ONLY | game > not sorted yet > follow_tasks_f1.c */
/* File 1's every-frame tasks that follow a room model: one plays a sound at it, one turns a room model with its
   owner.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "alpha_hunter_actions.h"
#include "follow_tasks_f1_decls.h"

extern DrawObjFull *gRoomModelList;

/* A task that watches a room thing: its state, the thing it follows and the table entry that picked it. */
typedef struct ActorTask {
    u8 pad0[4];
    u8 kind;           /* 0x04: index in D_0023B358 */
    u8 pad5[3];
    u8 state;          /* 0x08 */
    u8 pad9[3];
    s16 timer;         /* 0x0C */
    u8 padE[0x24 - 0xE];
    DrawObjFull *owner; /* 0x24 */
} ActorTask;

/* The parts of the followed thing that the sound tasks read. */
typedef struct {
    u8 pad0[0x38];
    f32 pos[3]; /* 0x38 */
    u8 pad44[0x1F0 - 0x44];
    f32 *mat;   /* 0x1F0 */
    u8 pad1F4[0x214 - 0x1F4];
    f32 param;  /* 0x214 */
} FollowedActor;

/* A task that finds the room part of its kind (the part whose number is row `kind` of D_0023B358) and, every frame
   while that part's value (its float at 0x214; what it holds is not known yet) is at or above a set level
   (D_00239DC4), plays one of two bank-2 sounds, 0x39 or 0x3A (picked at random), at the part. Steps: 0 find the part
   (none: go to 2); 1 play while the value is high enough; 2 end. It is row 1 of the task table D_00707F30. Which part
   and which sounds those are in the game is not known yet.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Task_PlaySoundAtFollowedPart(ActorTask *task) {
    DrawObjFull *o;
    FollowedActor *thing;
    f32 pos[4];

    switch (task->state) {
    case 0:
        for (o = gRoomModelList; o != NULL; o = o->next) {
            if (o->active != 0 && o->unk30 == D_0023B358[task->kind]) {
                break;
            }
        }
        if (o == NULL) {
            task->state = 2;
            return;
        }
        task->owner = o;
        task->state++;
    case 1:
        thing = (FollowedActor *)task->owner;
        flmatGetTrans(pos, thing->mat);
        if (thing->param < D_00239DC4) {
            return;
        }
        if (random_number(1) & 1) {
            request_bank2_sound_remapped(pos, 0x39);
            return;
        }
        request_bank2_sound_remapped(pos, 0x3A);
        return;
    case 2:
        Task_Free(task);
        break;
    }
}

/* A task that turns a model slot's pose: its kind, the slot, the pose copy and the thing whose state steers the
   turn. */
typedef struct {
    u8 pad0[4];
    u8 kind;     /* 0x04 */
    u8 pad5;
    u8 slot;     /* 0x06 */
    u8 pad7;
    u8 state;    /* 0x08 */
    u8 pad9[3];
    s16 angle;   /* 0x0C */
    u8 padE[0x28 - 0x0E];
    Thing *owner; /* 0x28 */
    u8 pad2C[4];
    f32 pose[12]; /* 0x30 */
    f32 pos[3];   /* 0x60 */
} SlotTurnTask;

/* One row of the slot table: the first float of the 0x40 byte row is the offset the pose is set to. */
typedef struct {
    f32 v;
    u8 pad[0x3C];
} SlotOffsetRow;

extern SlotOffsetRow D_00470BE0[];
extern SlotOffsetRow D_00470BE4[];
extern SlotOffsetRow D_00470BE8[];
void bind_model_slot_to_pose(s32 slot, void *pose);
void Model_ClearSlotFlag(u8 n);

/* A task that turns one of the room's models: each frame, for a task of kind 0 only, it turns the model's pose by
   0x100 (1/256 of a turn; 0x10000 is a full turn) one way while its owner's count (timer1) is 1 and the other way
   while it is 2; tasks of other kinds do not turn. It keeps the model at the slot's table place (lifted by the
   owner's height) and lets go of the model when the owner's count reaches 255. A full turn takes 256 frames, about
   8.5 seconds at 30 a second. Steps: 0 take the model's slot (its place in the list of movable models); 1 turn; 2
   let go. Job_TurnRoomModelsAndBack starts one for each model; the player sees the model turn.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Task_TurnRoomModelWithOwner(SlotTurnTask *task) {
    Thing *owner = task->owner;

    switch (task->state) {
    case 0:
        task->state++;
        bind_model_slot_to_pose(task->slot, task->pose);
        task->angle = 0;
    case 1:
        if (task->kind == 0) {
            if (owner->timer1 != 0) {
                if ((s16)owner->timer1 == 1) {
                    task->angle += 0x100;
                } else if ((s16)owner->timer1 == 2) {
                    task->angle -= 0x100;
                }
            }
        }
        Mtx_SetAngles(0, task->angle, 0, (Mat44 *)task->pose);
        task->pos[0] = D_00470BE0[task->slot].v;
        task->pos[1] = owner->mtx[1] + D_00470BE4[task->slot].v;
        task->pos[2] = D_00470BE8[task->slot].v;
        if (owner->timer1 != 0xFF) {
            return;
        }
        task->state++;
        return;
    case 2:
        Model_ClearSlotFlag(task->slot);
        Task_Free(task);
        break;
    }
}
