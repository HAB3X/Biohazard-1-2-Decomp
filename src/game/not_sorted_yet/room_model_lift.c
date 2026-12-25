/* BOTH GAMES | game > not sorted yet > room_model_lift.c */
/* The task that lifts a room model along a fixed curve of keys.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "room_model_keys.h"
#include "crow_actions.h"
#include "game_types.h"
#include "room_model_lift_decls.h"

/* The members of a room model task this one uses. */
typedef struct {
    u8 pad0[6];
    u8 slot;                /* 0x06: the model slot it moves */
    u8 pad7;
    u8 step;                /* 0x08: 0 start, 1 move, 2 clean up */
    u8 pad9[3];
    s16 time;               /* 0x0C: frames into the current key pair */
    s16 key;                /* 0x0E: the current key */
    u8 pad10[0x30 - 0x10];
    f32 pose[16];           /* 0x30: the slot's matrix */
} SlotTask;


extern u8 D_00470090[];
void bind_model_slot_to_pose(s32 slot, void *pose);
void Model_ClearSlotFlag(u8 n);

/* Adds rise to height (both in game units). Task_LiftRoomModelWithSound uses it every frame only so the rebuilt code
   adds the two in the original's order; the game plays the same without it.
   Name: worked out from what it does.
   match: (kept this way to rebuild the original exactly) as a call, the model's height stays the first number of the
   sum.
   Games: Both games.
   Versions: Japanese. */
static inline f32 Raised(f32 height, f32 rise) {
    return height + rise;
}

#pragma push
#pragma opt_loop_invariants off
/* A small task that lifts a room model (a part of the room the game moves) along a set path, so the player sees it
   rise. Runs every frame until the model reaches the end of the path. The path is a list of points (D_0023B330), each a
   height in game units at a time in 60ths of a second; the model's height between two points is worked out in
   proportion. Each frame the task moves on two 60ths at 30 frames a second (one at 60), so the lift takes the same time
   at either rate. It plays a sound from sound table 2 when it starts, and at the end it lets the model go where it
   stopped. Job_StepPairVerticalCurve (File 1) and Job_StartRoomModelLift (File 2) start it.
   Name: worked out from what it does.

   How the games differ: File 1 plays sound 0xAA (170) and File 2 sound 3; File 2 also sets event flag 0x29 when it
   ends.
   match: (kept this way to rebuild the original exactly) a #pragma stops the compiler moving the end-of-path test out
   of the loop, because the original reads it again on every pass.

   Games: Both games.
   Versions: Japanese. */
void Task_LiftRoomModelWithSound(SlotTask *t) {
    u8 *base = D_00470090;
    MoveKey *key;
    f32 y;
    s8 i;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        bind_model_slot_to_pose(t->slot, t->pose);
        request_bank2_sound_remapped(NULL, VER(0xAA, 3));
        break;
    case 1:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
            key = &D_0023B330[t->key];
            y = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            y += key[0].offset;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
            }
            t->pose[12] = ((f32 *)(base + (t->slot << 6)))[0xB50 / 4];
            t->pose[13] = Raised(((f32 *)(base + (t->slot << 6)))[0xB54 / 4], y);
            t->pose[14] = ((f32 *)(base + (t->slot << 6)))[0xB58 / 4];
            t->pose[15] = ((f32 *)(base + (t->slot << 6)))[0xB5C / 4];
        }
        break;
    case 2:
#ifdef VERSION_F2
        EvFlag_PutAsOurs(0x29, 1);
#endif
        Model_ClearSlotFlag(t->slot);
        *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(Pose16 *)t->pose;
        Task_Free(t);
        break;
    }
}
#pragma pop
