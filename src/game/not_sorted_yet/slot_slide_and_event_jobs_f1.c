/* FILE 1 ONLY | game > not sorted yet > slot_slide_and_event_jobs_f1.c */
/* File 1's room jobs and tasks: a room model sliding along keyframes, letting go of the room camera, a shot with an
   effect and a blue light, and room models turned one way and back.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "room_model_keys.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "item.h"
#include "game.h"
#include "vu0.h"
#include "scenario_room_tasks.h"
#include "actor_motion_step.h"
#include "effect_parts.h"
#include "gamedecl.h"
#include "caterpillar_init_f1.h"
#include "actor_step.h"
#include "game_not_sorted_yet_f1_decls.h"
#include "slot_slide_and_event_jobs_f1_decls.h"

typedef struct {
    f32 m[16];
} Mat4;

/* A task that moves a bound model slot along keyframes, and the task that spawned it. */
typedef struct SlotTask SlotTask;
/* The job block of the task that spawned a slot task, at 0x60 of it. */
typedef struct {
    u8 pad0[0x14];
    SlotTask *children[2]; /* 0x74 */
    u8 pad1C;
    u8 done;               /* 0x7D: how many of its children have finished */
} SlotJob;

typedef struct {
    u8 pad0[0x60];
    SlotJob job; /* 0x60 */
} SlotOwner;

struct SlotTask {
    u8 pad0[4];
    u8 moveIndex;           /* 0x04: its entry in D_0023B320 */
    u8 pad5;
    u8 slot;                /* 0x06: the model slot it moves */
    u8 pad7;
    u8 step;                /* 0x08: 0 start, 1 and 3 move, 2 wait, 4 and up clean up */
    u8 pad9[3];
    s16 time;               /* 0x0C: frames into the current key pair */
    s16 key;                /* 0x0E: the current key */
    u8 pad10[2];
    s16 delay;              /* 0x12: frames to wait in step 2 */
    u8 pad14[0x28 - 0x14];
    SlotOwner *owner;       /* 0x28 */
    u8 pad2C[4];
    Mat4 pose;              /* 0x30: the slot's matrix when it started; moved along x */
};

extern u8 D_00470090[];
void bind_model_slot_to_pose(s32 slot, void *pose);
void Model_ClearSlotFlag(u8 n);

#define SLOT_MATRIX(slot) ((f32 *)(mats + ((slot) << 6) + 0xB20))
typedef struct {
    u8 unk0[5];
    u8 cur;
    s16 unk6;
    u8 unk8[0x34 - 8];
    u8 unk34;
    u8 unk35[0x198 - 0x35];
} Unk3AEF50;
extern Unk3AEF50 gRoomCameras[];
void Job_Clear(void *j);
typedef struct {
    u8 pad[0x60];
    s32 idx;
} IdxView;
void Shot_CreateFromItem(s32 a, f32 *m, Vec3 *pos, s32 b);
void *Effect_SpawnStandard(void *m, Vec3 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
void Light_SpawnBlueAt(Vec3 *pos);

/* Slides a model slot along a keyframed horizontal path in two moves with a delay between them, tells the job that
   started it when each move is done, and releases the slot at the end. It runs every frame; Job_SlideModelSlotPair
   starts two of them.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Task_SlideModelSlotKeyframes(SlotTask *t) {
    MoveKey *key;
    f32 x;
    Vec3 local;
    Vec3 step;
    s8 i;
    u8 *mats;
    f32 *localZ;
    f32 *localY;
    f32 *stepZ;

    mats = D_00470090;
    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        t->pose = ((Mat4 *)(mats + 0xB20))[t->slot];
        bind_model_slot_to_pose(t->slot, &t->pose);
        request_bank2_sound_remapped(&SLOT_MATRIX(t->slot)[12], 0x19);
        break;
    case 1:
    case 3:
        i = 0;
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the original keeps
           these three addresses in saved registers, so they are pointers of their own. */
        localZ = &local.z;
        localY = &local.y;
        stepZ = &step.z;
        for (; i < gOptionsHalfRate[0] + 1; i++) {
            key = &D_0023B320[t->moveIndex][t->key];
            x = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            x += key[0].offset;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
                if (t->owner != NULL) {
                    t->owner->job.done++;
                }
            }
            local.x = x;
            *localY = *localZ = 0.0f;
            flvecApplyMat33(&step.x, &local.x, t->pose.m);
            {
                f32 *m = SLOT_MATRIX(t->slot);

                t->pose.m[12] = m[12] + step.x;
            }
            {
                f32 *m = SLOT_MATRIX(t->slot);

                t->pose.m[14] = m[14] + *stepZ;
            }
        }
        break;
    case 2:
        if (--t->delay <= 0) {
            if (t->owner != NULL) {
                t->owner->job.done++;
            }
            request_bank2_sound_remapped(&SLOT_MATRIX(t->slot)[12], 0x1A);
            t->step++;
            t->time = 0;
            t->key = 0;
            t->moveIndex++;
        }
        break;
    default: {
        SlotJob *job = &t->owner->job;

        for (i = 0; i < 2; i++) {
            if (job->children[i] == t) {
                job->children[i] = NULL;
            }
        }
    }
        Model_ClearSlotFlag(t->slot);
        Task_Free(t);
        break;
    }
}

/* Lets go of the room camera this job held (if it is still the current one), puts the local player's character back
   to reaction 0, drops the job's player flag and ends the job.
   tick_actor_category_eight_four_digit_code_entry_candidate (the four-digit code entry) calls it when the entry
   ends.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_ReleaseCameraAndPlayerFlag(u8 *j) {
    s32 slot = FIELD(j, s32, 0x6C);

    if (slot != 0xFF) {
        u8 cur = gRoomCameras[0].cur;

        if (cur == slot) {
            gRoomCameras[0].unk6 = 0;
            gRoomCameras[cur].unk34 = 0;
        }
    }
    Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 0);
    PlayerFlag_Put(FIELD(j, s32, 0x60), 0, FIELD(j, u8, 0x100));
    Job_Clear(j);
}

/* Spawns a pose shot, effect 142 and a blue light at one of two preset positions (picked by the job), plays sound
   198 and ends the job. Effect 142 is 0x8E and sound 198 is bank-2 sound 0xC6. It is row 14 of the job table
   D_00708230; it runs every frame while the job lives.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_SpawnShotEffectAndLight(IdxView *j) {
    f32 m[16];
    PosPair b;
    PosPair a;

    b = D_007083E0;
    a = D_00708400;
    flmatInit(m);
    Shot_CreateFromItem(0, m, &b.v[j->idx], 2);
    Effect_SpawnStandard(0, &a.v[j->idx], 0, 0x8E, -1, 0x1A193);
    request_bank2_sound_remapped(0, 0xC6);
    Light_SpawnBlueAt(&a.v[j->idx]);
    Job_Clear(j);
}

/* Turns the room's models and back: it holds the local player (reaction 5), starts a Task_TurnRoomModelWithOwner for
   each model slot from first to 3, turns them one way for 45 frames while they sink (sound 200), sets bit 0x100000
   of gScriptGlobalMask, swaps bit 0x40000 for 0x80000 after 90 frames, turns them back for 45 frames while they rise
   (sound 0xCD), then lets them go, puts the bits back, frees the player and the camera and shows message 0xF1
   (setting player flag 0x58) when it started from slot 0, or 0xF0. It skips to the end when the player is held
   (status 0x20000) or lost control. At 30 frames a second 45 frames is 1.5 seconds and 90 frames 3 seconds. It is
   row 15 of the job table D_00708230; it runs every frame while the job lives.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_TurnRoomModelsAndBack(TurnModelsJob *j) {
    u8 *task;
    s32 i;

    switch (j->step) {
    case 0:
        Camera_ForceRoomCamera(4, 0xFFFF);
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 5);
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the byte is reached
           as an offset from the player (reactionPending, 0xAD4); the member form folds the offset into the address
           and swaps one instruction. */
        ((u8 *)&gPlayers[gGamePlayerNo[0]])[0xAD4] = 2;
        j->step = 1;
        for (i = j->first; i < 4; i++) {
            if ((task = create_callback_task(j, Task_TurnRoomModelWithOwner)) != NULL) {
                task[6] = resolve_resource_byte_id_table32(i);
                task[4] = i;
            }
        }
        j->wait = 30;
        j->height = 0.0f;
        j->turn = 0;
        break;
    case 1:
        j->wait = 45;
        j->step = 2;
        j->turn = 1;
        request_bank2_sound_remapped(0, 200);
        break;
    case 2:
        j->height -= D_00239DA8;
        if (--j->wait <= 0) {
            gWorldState.scriptGlobalMask |= 0x100000;
            j->wait = 90;
            j->turn = 0;
            j->step = 3;
        }
        break;
    case 3:
        if (--j->wait <= 0) {
            gWorldState.scriptGlobalMask &= ~0x40000;
            gWorldState.scriptGlobalMask &= ~0x100000;
            gWorldState.scriptGlobalMask |= 0x80000;
            j->step = 4;
            j->wait = 20;
        }
        break;
    case 4:
        if (--j->wait <= 0) {
            j->wait = 45;
            j->turn = 2;
            j->step = 5;
            request_bank2_sound_remapped(0, 0xCD);
        }
        break;
    case 5:
        j->height += D_00239DA8;
        if (--j->wait <= 0) {
            j->wait = 20;
            j->step = 6;
            j->turn = 0;
        }
        break;
    case 6:
        if (--j->wait <= 0) {
            j->step = 7;
            j->turn = 0xFF;
        }
        break;
    case 7:
        gWorldState.scriptGlobalMask &= ~0x80000;
        gWorldState.scriptGlobalMask |= 0x40000;
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 0);
        RoomCamera_ReleaseForced();
        if (j->first == 0) {
            PlayerFlag_Put(0x58, 1, j->player);
            TimedText_ShowMode0(0xF1, 0x3C);
        } else {
            TimedText_ShowMode0(0xF0, 0x3C);
        }
        Job_Clear(j);
        break;
    }
    if ((gPlayers[gGamePlayerNo[0]].status & 0x20000) || Player_IsBusy()) {
        j->step = 7;
        j->turn = 0xFF;
    }
}
