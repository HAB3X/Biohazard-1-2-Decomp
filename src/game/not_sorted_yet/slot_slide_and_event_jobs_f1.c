/* FILE 1 ONLY | game > not sorted yet > slot_slide_and_event_jobs_f1.c */
/* File 1's Decisions, Decisions room jobs and tasks (scenario 41; its list of jobs is D_00708230): a room model slid
   along a set path, letting go of the room camera, a shot with an effect and a blue light, and room models turned one
   way and back. A job is a small program a room's script starts; it runs every frame (30 a second) until it ends.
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
#include "ctrl_bits.h"
#include "room.h"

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

/* A small task that slides one room model across the room along a set path, in two moves with a wait between, so the
   player sees it slide one way and then on (which model depends on the room; Job_SlideModelSlotPair starts two of
   these). The path is a list of points (D_0023B320, one list per move), each a distance in game units at a time in
   60ths of a second; the task moves on two 60ths each frame at 30 a second (one at 60). Each move starts with a sound
   from sound table 2 (0x19 for the first, 0x1A for the second); the wait between the moves is the job's (120 frames, 4
   seconds, in normal play). It tells the job each time a move or the wait ends, and lets the model go at the end. Runs
   every frame until it ends.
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

    mats = (u8 *)&D_00470090;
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
        /* match: (kept this way to rebuild the original exactly) the original keeps these three places in their own
           registers (the processor's own fast stores), so they are written as names of their own. */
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

/* Ends a job tidily: lets go of the room camera the job held (if it is still the one in use), frees our player to move
   again (reaction 0), clears the job's player flag and ends the job. The four-digit code entry job calls it when the
   entry is over.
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

/* Decisions, Decisions (one of its room jobs): a choice between two models of the room. Our player is held still
   (reaction 5) while left picks model 2 and right picks model 3; the picked one blinks. Confirm slides it along y
   (Task_SlideRoomModelAlongY). Two seconds later event flag 0x7A is set, and 0x96 too when the pick is the one that
   player flags 0x26 to 0x29 ask for (0x26 or 0x27: model 3; 0x28 or 0x29: model 2). If event flag 0x7B is set already,
   message 0xA2 comes up instead.
   Step map: 0 hold the player and show camera 2; 1 start on model 2; 3 ask (message 0xA1); 5 the choice; 6 cancelled:
   both models shown again; 7 player flag 0x39, when set, turns into 0x3D; 8 confirmed: wait, then start the slide;
   9 wait, then set the flags; 10 let go of the camera and the player, and end.
   A player who is busy goes back to step 6 every frame, so the job ends only once they are free.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_PickOneOfTwoModels(PickModelJob *j) {
    PickWork *w = &j->w;
    Room *room = &D_00470090;
    DrawObjFull *player;
    u8 *task;
    u32 pressed;

    if ((gPlayers[gGamePlayerNo[0]].status & 0x20000) || Player_IsBusy()) {
        j->step = 6;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 5);
        player = &gPlayers[gGamePlayerNo[0]];
        player->reactionPending = 2;
        Camera_ForceRoomCamera(2, 0xFFFF);
        return;
    case 1:
        j->step = 3;
        w->choice = 2;
        break;
    case 3:
        j->step = 5;
        w->unk64 = 0x4650;
        Prompt_ShowMessage(0xA1, 0x28);
        w->blink = 20;
        break;
    case 5:
        pressed = gMenuPad.pressed;
        if (pressed & CTRL_MENU_LEFT) {
            w->model = resolve_resource_byte_id_table32(3);
            room->partFlags[w->model] &= ~PART_HIDDEN;
            w->choice = 2;
            request_bank2_sound_remapped(NULL, 0xA9);
        } else if (pressed & CTRL_MENU_RIGHT) {
            w->model = resolve_resource_byte_id_table32(2);
            room->partFlags[w->model] &= ~PART_HIDDEN;
            w->choice = 3;
            request_bank2_sound_remapped(NULL, 0xA9);
        }
        pressed = gGame.pressed;
        if (pressed & CTRL_CONFIRM) {
            j->step = 8;
            play_bank_sound_default(0xC, 0);
            w->model = resolve_resource_byte_id_table32(2);
            room->partFlags[w->model] &= ~PART_HIDDEN;
            w->model = resolve_resource_byte_id_table32(3);
            room->partFlags[w->model] &= ~PART_HIDDEN;
        } else if (pressed & CTRL_MENU_CANCEL) {
            j->step = 6;
            w->model = resolve_resource_byte_id_table32(2);
            room->partFlags[w->model] &= ~PART_HIDDEN;
            w->model = resolve_resource_byte_id_table32(3);
            room->partFlags[w->model] &= ~PART_HIDDEN;
        } else {
            w->model = resolve_resource_byte_id_table32(w->choice);
            if (--w->blink == 0) {
                w->blink = 20;
            }
            /* shown down to 11, then hidden; the count drops twice on a frame that shows it */
            if (w->blink < 11) {
                room->partFlags[w->model] |= PART_HIDDEN;
            } else if (--w->blink < 21) {
                room->partFlags[w->model] &= ~PART_HIDDEN;
            }
        }
        break;
    case 6:
        j->step = 7;
        w->model = resolve_resource_byte_id_table32(2);
        room->partFlags[w->model] &= ~PART_HIDDEN;
        w->model = resolve_resource_byte_id_table32(3);
        room->partFlags[w->model] &= ~PART_HIDDEN;
        break;
    case 7:
        j->step = 10;
        if (FLAG_ON(gWorldState.flags, 0x39)) {
            PlayerFlag_Put(0x39, 0, j->player);
            PlayerFlag_Put(0x3D, 1, j->player);
        }
        break;
    case 8:
        if (--w->blink > 0) {
            break;
        }
        j->step = 9;
        w->blink = 60;
        if ((task = create_callback_task(j, Task_SlideRoomModelAlongY)) != NULL) {
            task[6] = resolve_resource_byte_id_table32(w->choice);
        }
        break;
    case 9:
        if (--w->blink > 0) {
            break;
        }
        j->step = 10;
        if (FLAG_ON(gEventFlags, 0x7B)) {
            Prompt_ShowMessage(0xA2, 0x28);
            break;
        }
        if (FLAG_ON(gWorldState.flags, 0x26)) {
            if (w->choice == 2) {
                EvFlag_PutAsOurs(0x7A, 1);
            } else {
                EvFlag_PutAsOurs(0x7A, 1);
                EvFlag_PutAsOurs(0x96, 1);
            }
        }
        if (FLAG_ON(gWorldState.flags, 0x27)) {
            if (w->choice == 2) {
                EvFlag_PutAsOurs(0x7A, 1);
            } else {
                EvFlag_PutAsOurs(0x7A, 1);
                EvFlag_PutAsOurs(0x96, 1);
            }
        }
        if (FLAG_ON(gWorldState.flags, 0x28)) {
            if (w->choice == 2) {
                EvFlag_PutAsOurs(0x7A, 1);
                EvFlag_PutAsOurs(0x96, 1);
            } else {
                EvFlag_PutAsOurs(0x7A, 1);
            }
        }
        if (FLAG_ON(gWorldState.flags, 0x29)) {
            if (w->choice == 2) {
                EvFlag_PutAsOurs(0x7A, 1);
                EvFlag_PutAsOurs(0x96, 1);
            } else {
                EvFlag_PutAsOurs(0x7A, 1);
            }
        }
        break;
    case 10:
        RoomCamera_ReleaseForced();
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 0);
        Job_Clear(j);
        break;
    }
}

/* Decisions, Decisions (job 14 of its list, D_00708230): at one of two set places (the script picks which), makes a
   shot (Shot_CreateFromItem, kind 2), effect 142 (0x8E; what it looks like is not known yet) and a blue light, plays
   sound 198 (0xC6 of sound table 2), and ends the same frame.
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

/* Decisions, Decisions (job 15 of its list, D_00708230): turns some of the room's models one way while they sink, then
   back while they rise, with the room seen from camera 4 and our player held still (reaction 5). It starts a turning
   task (Task_TurnRoomModelWithOwner) for each of the room's models from the job's first number up to 3. Steps: turn one
   way for 45 frames (1.5 seconds) with sound 200 while they sink 0.13 game units a frame (D_00239DA8; 6 in all); pause
   90 frames (3 seconds); pause 20 frames (two thirds of a second); turn back for 45 frames with sound 0xCD while they
   rise; pause 20 frames; then let them go. It also changes three marks the room's script reads (bits of
   gScriptGlobalMask; what each stands for is not known yet): it sets 0x100000 after the first turn, then clears it and
   swaps 0x40000 for 0x80000, and at the end swaps them back. At the end it frees our player and the camera and shows
   message 0xF1 for 60 frames (2 seconds) and sets player flag 0x58 when it started from model 0, else message 0xF0. It
   skips to the end when our player is busy (status bit 0x20000 or Player_IsBusy).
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
        /* match: (kept this way to rebuild the original exactly) our player's reactionPending byte (0xAD4) is written
           as a distance into the player's record; by its name one instruction moves. */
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
