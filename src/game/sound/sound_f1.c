/* FILE 1 ONLY | game > sound > sound_f1.c */
/* File 1's sound lists for the giant moth, the dog, the licker and others (how to read them: the top of sound.c),
   a scenario's repeating sound, and a task that lowers a part of the room.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "thing.h"
#include "ver.h"
#include "gamedecl.h"
#include "vu0.h"
#include "actor_motion_step.h"
#include "crow_actions.h"
#include "motionm.h"
#include "game_sound_file_types.h"
#include "game_sound_decls.h"

void request_class1_actor_sound(Actor *o, s32 id, s32 flag);


typedef struct {
    f32 m[16];
} Mat16;

/* A task that lowers a bound model slot along the keys while it is awake. */
typedef struct {
    u8 pad0[4];
    u8 flagId;              /* 0x04: the event flag it raises */
    u8 pad5;
    u8 slot;                /* 0x06 */
    u8 pad7;
    u8 step;                /* 0x08 */
    u8 pad9[3];
    s16 time;               /* 0x0C */
    s16 key;                /* 0x0E */
    s16 awake;              /* 0x10: 1 while it moves */
    u8 pad12[0x30 - 0x12];
    Mat16 pose;             /* 0x30 */
} DropTask;

extern u8 D_00470090[];
void bind_model_slot_to_pose(s32 slot, void *pose);
void Model_ClearSlotFlag(u8 n);

/* The member of an actor that object.h does not name yet: its primary clip id at 0x1F2. */
typedef struct {
    u8 pad0[0x1F2];
    u16 clip;
} ClipView;


/* A sound task of the scenario "Outbreak" (its first in scenario_callbacks_f1.c): finds the computer-run person
   with the first model of the list D_23AAE0 (model 0x79) and has that person make sound 5 about every four seconds.

   What the player hears: the person repeats the same sound every 120 frames (a plain count that drops by 1 a frame,
   30 a second: 4 seconds), until the person is gone or reaches state 7 or 4 (which states those are has not been
   checked).
   When the game runs it: once a frame while the task lives; the scenario's table of room tasks starts it.
   In: e, the task. Step 0 sets the task's choice byte (unk4) to 0 before it looks, so it always takes the first
   model of the list. Out: nothing.

   The steps, by the number in e->act[0]:
        0  look for the person (none yet: look again next frame)
        1  count down; when the count goes below 0, play sound 5 from the person and start the 4 seconds again
        2  end the task

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void repeat_npc_sound(Obj250L *e) {
    Npc *npc;

    switch (e->act[0]) {
    case 0:
        e->timer0 = 0;
        e->timer1 = 0;
        e->unk4 = 0;
        /* the first active person with the model */
        for (npc = gNpcList; npc != NULL; npc = npc->next) {
            if (npc->active != 0 && npc->npcModel == D_23AAE0[e->unk4]) {
                e->act[0]++;
                e->target = npc;
                return;
            }
        }
        return;
    case 1:
        npc = e->target;
        /* gone, or in state 7 or 4: stop */
        if (npc->active == 0 || npc->state == 7 || npc->state == 4) {
            e->act[0] = 2;
            break;
        }
        if (--e->timer0 < 0) {
            e->timer0 = 0x78; /* 120 frames: 4 seconds at 30 a second */
            request_class1_actor_sound(&npc->actor, 5, 2);
        }
        break;
    case 2:
        Task_Free(e); /* end this task */
        break;
    }
}

#pragma push
#pragma opt_loop_invariants off
/* A child task that lowers one part of the room's model along a recorded path of heights while it is awake; at
   the path's end it raises its event flag and plays sound 0x82, then lets the part go and ends.

   What the player sees: a piece of the room sinks, and a sound plays as it stops.
   When the game runs it: once a frame while the task lives (two path steps a frame at 30 frames a second); a room
   counter task starts it (Job_DropRoomModelByChance).
   In: t, the task: slot, the room part; awake, 1 while it should move; flagId, the event flag. Out: nothing.

   The steps, by the number in t->step:
        0  copy the part's pose and make the part follow the copy (step 1 starts on the next frame)
        1  while awake, lower it along the recorded path of heights (the table D_0023AB08)
        2  keep the lowered pose as the part's own and end the task

   Written this way so it rebuilds the original exactly; the game plays the same. match: the original reads the step
   limit again on every pass of the loop, so the compiler's setting that would read it once before the loop
   (#pragma opt_loop_invariants) is switched off for this function.

   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void ModelSlot_LowerByKeys(DropTask *t) {
    DropKey *key;
    f32 drop;
    s8 i;
    u8 *base = D_00470090;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        t->pose = *(Mat16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        bind_model_slot_to_pose(t->slot, &t->pose);
        break;
    case 1:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
            if (t->awake != 1) {
                continue;
            }
            key = &D_0023AB08[t->key];
            drop = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            drop += key[0].offset;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
                EvFlag_PutAsOurs(t->flagId, 1);
                request_bank2_sound_remapped(NULL, 0x82);
            }
            t->pose.m[12] = ((f32 *)(base + (t->slot << 6)))[0xB50 / 4];
            t->pose.m[13] = ((f32 *)(base + (t->slot << 6)))[0xB54 / 4] - drop;
            t->pose.m[14] = ((f32 *)(base + (t->slot << 6)))[0xB58 / 4];
            t->pose.m[15] = ((f32 *)(base + (t->slot << 6)))[0xB5C / 4];
        }
        break;
    case 2:
        Model_ClearSlotFlag(t->slot);
        *(Mat16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = t->pose;
        Task_Free(t);
        break;
    }
}
#pragma pop

/* The giant moth's animation events: the sounds tied to frames of each of its animations. Enemy_RunMotionEvents runs
   it once a frame for each moth.
   In: o, the moth; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantMoth_PlayMotionEvents(Actor *o, f32 speed) {
    switch (((ClipView *)o)->clip) {
    case 0x69:
        Enemy_PlaySoundAtFrame(0x24, o, 0, 0, speed);
        break;
    case 0x6A:
        Enemy_PlaySoundAtFrame(4, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1A, o, 2, 0, speed);
        break;
    case 0x6B:
        Enemy_PlaySoundAtFrame(0x24, o, 0, 0, speed);
        break;
    case 0x6E:
        Enemy_PlaySoundAtFrame(4, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x28, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x34, o, 0, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(4, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x28, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x34, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x40, o, 0, 0, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(4, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x28, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x34, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x40, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, o, 0, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x131:
    case 0x132:
        Enemy_PlaySoundAtFrame(4, o, 6, 0, speed);
        break;
    case 0x12F:
    case 0x130:
        Enemy_PlaySoundAtFrame(0x16, o, 0, 0, speed);
        break;
    case 0x136:
    case 0x137:
    case 0x138:
        Enemy_PlaySoundAtFrame(4, o, 6, 0, speed);
        Enemy_PlaySoundAtFrame(8, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x14, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x2C, o, 0, 0, speed);
        break;
    case 0x139:
    case 0x13A:
    case 0x13B:
        Enemy_PlaySoundAtFrame(4, o, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0xA, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x2E, o, 0, 0, speed);
        break;
    case 0x13C:
    case 0x13D:
    case 0x13E:
    case 0x13F:
    case 0x140:
    case 0x141:
        Enemy_PlaySoundAtFrame(4, o, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0xC, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x18, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x24, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x30, o, 0, 0, speed);
        break;
    case 0x142:
    case 0x143:
    case 0x144:
        Enemy_PlaySoundAtFrame(4, o, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, o, 0, 0, speed);
        break;
    case 0x14A:
        Enemy_PlaySoundAtFrame(4, o, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x3C, o, 4, 0, speed);
        break;
    }
}

/* The dog's animation events: the sounds tied to frames of each of its animations. Enemy_RunMotionEvents runs it once
   a frame for each dog.
   In: o, the dog; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does.
   How the games differ: File 2 has its own copy, Dog_PlayMotionEventsF2 (sound_f2.c).

   Games: File 1 only.
   Versions: Japanese. */
void Dog_PlayMotionEvents(Actor *o, f32 speed) {
    switch (((ClipView *)o)->clip) {
    case 0x64:
        Enemy_PlaySoundAtFrame(0x16, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x32, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x7C, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x8E, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xB6, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xD0, o, 0, 0, speed);
        break;
    case 0x69:
        Enemy_PlaySoundAtFrame(0x2E, o, 12, 0, speed);
        break;
    case 0x6A:
        Enemy_PlaySoundAtFrame(0x24, o, 9, 2, speed);
        Enemy_PlaySoundAtFrame(0x3E, o, 9, 2, speed);
        Enemy_PlaySoundAtFrame(0x56, o, 9, 2, speed);
        Enemy_PlaySoundAtFrame(0x72, o, 9, 2, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(0x1C, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x36, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x5A, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x76, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x96, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x46, o, 2, 2, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(0x1C, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x32, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x40, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x5A, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x74, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x56, o, 2, 2, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x1A, o, 1, 0, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(0xA, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1A, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x30, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x5A, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x6E, o, 0, 0, speed);
        break;
    case 0xCC:
        Enemy_PlaySoundAtFrame(0x22, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x24, o, 0, 0, speed);
        break;
    case 0xCD:
    case 0xD2:
        Enemy_PlaySoundAtFrame(4, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(8, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1A, o, 0, 0, speed);
        break;
    case 0xCF:
        Enemy_PlaySoundAtFrame(0x28, o, 1, 0, speed);
        break;
    case 0xD5:
        Enemy_PlaySoundAtFrame(0xC, o, 0, 0, speed);
        break;
    case 0xD6:
    case 0xD7:
        Enemy_PlaySoundAtFrame(0x1E, o, 1, 0, speed);
        break;
    case 0xD9:
        Enemy_PlaySoundAtFrame(0x14, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x30, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x54, o, 0, 0, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(0xC, o, 8, 0, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(0xE, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x12, o, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x18, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, o, 0, 0, speed);
        break;
    case 0x130:
        Enemy_PlaySoundAtFrame(0x30, o, 16, 0, speed);
        Enemy_PlaySoundAtFrame(0x48, o, 16, 0, speed);
        Enemy_PlaySoundAtFrame(0x66, o, 16, 0, speed);
        break;
    case 0x131:
        Enemy_PlaySoundAtFrame(0x5A, o, 16, 0, speed);
        break;
    case 0x134:
        Enemy_PlaySoundAtFrame(0x10, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1A, o, 0, 0, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(0x14, o, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, o, 1, 0, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(0x4E, o, 15, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, o, 15, 0, speed);
        break;
    case 0x193:
        Enemy_PlaySoundAtFrame(0x22, o, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x30, o, 4, 0, speed);
        break;
    case 0x194:
        Enemy_PlaySoundAtFrame(4, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xC, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x14, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, o, 0, 0, speed);
        break;
    case 0x195:
        Enemy_PlaySoundAtFrame(4, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xE, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x18, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x28, o, 4, 0, speed);
        break;
    case 0x197:
        Enemy_PlaySoundAtFrame(2, o, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x28, o, 4, 0, speed);
        break;
    case 0x19A:
        Enemy_PlaySoundAtFrame(0x48, o, 4, 0, speed);
        break;
    case 0x19D:
        Enemy_PlaySoundAtFrame(0x1E, o, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x2C, o, 4, 0, speed);
        break;
    case 0x19E:
        Enemy_PlaySoundAtFrame(0x1E, o, 4, 0, speed);
        break;
    case 0x19F:
        Enemy_PlaySoundAtFrame(0xC, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x14, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x2E, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x54, o, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x68, o, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x74, o, 4, 0, speed);
        break;
    case 0x1A0:
        Enemy_PlaySoundAtFrame(0x1E, o, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x36, o, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x9E, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xA8, o, 0, 0, speed);
        break;
    case 0xD0:
    case 0xD3:
        Enemy_PlaySoundAtFrame(0x32, o, 1, 0, speed);
        break;
    }
}

/* The licker's animation events: the sounds tied to frames of each of its animations. Two animations (0x64, 0x65)
   play theirs only while its motion state is 0 or 1, and animation 0xCA only in motion state 0x14 (the motion state
   is the kind of move the licker's own code says it is making; what each number is has not been checked).
   Enemy_RunMotionEvents runs it once a frame for each licker.
   In: o, the licker; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does.
   How the games differ: File 2 has its own copy, Licker_PlayMotionEventsF2 (sound_f2.c).

   Games: File 1 only.
   Versions: Japanese. */
void Licker_PlayMotionEvents(Actor *o, f32 speed) {
    switch (((ClipView *)o)->clip) {
    case 0x64:
    case 0x65:
        if (o->motion == 0 || o->motion == 1) {
            Enemy_PlaySoundAtFrame(0x5A, o, 8, 2, speed);
        }
        break;
    case 0x67:
    case 0x68:
        Enemy_PlaySoundAtFrame(0x70, o, 8, 2, speed);
        break;
    case 0x96:
        Enemy_PlaySoundAtFrame(0x24, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x30, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5C, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x74, o, 0, 2, speed);
        break;
    case 0x97:
        Enemy_PlaySoundAtFrame(0xC, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, o, 0, 2, speed);
        break;
    case 0x98:
        Enemy_PlaySoundAtFrame(0x10, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x24, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, o, 0, 2, speed);
        break;
    case 0x99:
        Enemy_PlaySoundAtFrame(0x14, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x22, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x36, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x46, o, 0, 2, speed);
        break;
    case 0x9A:
    case 0x9B:
        Enemy_PlaySoundAtFrame(0x12, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2A, o, 0, 2, speed);
        break;
    case 0x9C:
    case 0x9D:
        Enemy_PlaySoundAtFrame(8, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, o, 0, 2, speed);
        break;
    case 0x9E:
    case 0x9F:
        Enemy_PlaySoundAtFrame(0x14, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2C, o, 0, 2, speed);
        break;
    case 0xA0:
    case 0xA1:
        Enemy_PlaySoundAtFrame(0x14, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x24, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x46, o, 0, 2, speed);
        break;
    case 0xCA:
        if (o->motion == 0x14) {
            Enemy_PlaySoundAtFrame(2, o, 2, 0, speed);
        }
        break;
    case 0xFA:
    case 0xFB:
        Enemy_PlaySoundAtFrame(6, o, 10, 0, speed);
        break;
    case 0xFC:
    case 0xFD:
        Enemy_PlaySoundAtFrame(0x20, o, 12, 0, speed);
        break;
    case 0x134:
        Enemy_PlaySoundAtFrame(6, o, 4, 0, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(4, o, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0xC6, o, 4, 0, speed);
        break;
    case 0x138:
        Enemy_PlaySoundAtFrame(0x14, o, 4, 0, speed);
        break;
    case 0x13A:
        Enemy_PlaySoundAtFrame(4, o, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0xAE, o, 4, 0, speed);
        break;
    case 0x15E:
        Enemy_PlaySoundAtFrame(0x36, o, 13, 0, speed);
        break;
    }
}
