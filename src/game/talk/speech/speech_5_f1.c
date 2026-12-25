/* FILE 1 ONLY | game > talk > speech > speech_5_f1.c */
/* GAME.BIN: File 1's room-part tasks that move or turn a room part along keys (one still a draft under
   NON_MATCHING; the original's code builds in its place).
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "clearbytes.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "thing.h"
#include "vu0.h"
#include "game_types.h"
#include "alpha_hunter_actions.h"
#include "game_talk_speech_decls.h"
extern u8 D_00470090[];

/* A key of a move: the offset it reaches and the frame it is reached at (a negative frame ends the list). */
typedef struct {
    f32 offset;
    s32 frame;
} MoveKey;

/* A task that moves a bound model slot along keyframes, and the task that spawned it. */
typedef struct SlotTask SlotTask;
/* The two tasks a spawning task waits on. */
typedef struct {
    u8 pad0[0x14];
    SlotTask *tasks[2];     /* 0x74 of the owner */
} SlotChildren;
typedef struct {
    u8 pad0[0x60];
    SlotChildren children;  /* 0x60 */
    u8 pad7C;
    u8 done;                /* 0x7D: how many of its children have finished */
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
    SlotOwner *owner;      /* 0x28 */
    u8 pad2C[4];
    f32 pose[16];           /* 0x30: the slot's matrix when it started; moved along x */
    u8 pad70[0x10];
    f32 angle;              /* 0x80: (the yaw task) its angle in degrees */
    f32 angleStep;          /* 0x84: degrees per frame */
};

extern u8 D_00470090[];

/* The scene work memory gScreenWorkMem points to: its resident data and the table of model slots by scene model. */

extern SceneWork *gScreenWorkMem[];

/* A 4x4 matrix copied as one block. */

/* Adds rise to height; the curve step adds a channel offset to a room part's height through it so the code rebuilds
   the same.
   Name: worked out from what it does.
   Written this way so it rebuilds the original exactly; the game plays the same. match: the sum written as a call keeps
   the part's height first in the sum, as the original adds them.
   Games: File 1 only.
   Versions: Japanese. */
static inline f32 Raised(f32 height, f32 rise) {
    return height + rise;
}

/* One channel of the scene curve task: where its keys are (a byte offset from the scene's resident data, 0 when it has
   none) and, for channel 0, whether the matrix is written back at the end. */
typedef struct {
    s32 keysOffset;
    s32 commit;
} SceneChannel;

/* The scene curve task: ten channels of keys (three angles, three offsets, a sound) drive a model slot's matrix. */
typedef struct {
    u8 pad0[6];
    u8 slot;                /* 0x06 */
    u8 pad7;
    u8 step;                /* 0x08: 0 wait, 1 run, 2 clean up */
    u8 pad9[3];
    s16 time;               /* 0x0C */
    s16 key;                /* 0x0E */
    s16 delay;              /* 0x10 */
    u8 pad12[0x24 - 0x12];
    SceneChannel *channels; /* 0x24 */
    u8 pad28[0x30 - 0x28];
    f32 pose[16];           /* 0x30 */
} SceneCurveTask;

/* A room-part curve task, every frame while it lives: moves a part of the room's model, such as a door or a
   lift (one of the room's model slots: its position and turn, kept as a 4x4 table of numbers, a matrix, in the
   room's data D_00470090 from 0xB20 on), along ten channels of keys (a key is a value at a frame; between keys the
   value moves in a straight line): three angles, three distances added to its place, three channels that nothing
   reads, and on the tenth channel a sound to play when its key is reached. You see the part swing or slide, with
   its sound. It waits delay frames first, then steps one key frame each
   game frame (30 a second); when every channel is past its last key it ends, writing the matrix back to the slot
   when channel 0 asks. Its keys are places in the scene data (the part of the game's work memory that stays loaded,
   gScreenWorkMem's resident block). Room scripts (Scr_NewModelCallbackTask) and Job_PlayModelCurvesOnCountdowns start
   it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void SceneCurve_StepSlotMatrix(SceneCurveTask *t) {
    u8 *base = D_00470090;
    f32 rot[16];
    f32 chan[10];
    SceneChannel *ch;
    MoveKey *k;
    s32 i;
    s8 finished;
    f32 *sound;

    switch (t->step) {
    case 0:
        if (--t->delay >= 0) {
            return;
        }
        t->time = 0;
        t->key = 0;
        t->delay = 0;
        t->step++;
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        /* fall through */
    case 1:
        ch = t->channels;
        finished = 0;
        ClearBytes(chan, sizeof(chan));
        for (i = 0, sound = &chan[9]; i < 10; i++, ch++) {
            if (ch->keysOffset == 0) {
                finished++;
                continue;
            }
            k = (MoveKey *)(ch->keysOffset + (u32)gScreenWorkMem[0]->resident);
            for (;;) {
                if (k[1].frame == -1) {
                    break;
                }
                if (k[1].frame > t->time) {
                    break;
                }
                k++;
            }
            if (k[1].frame == -1) {
                chan[i] = k->offset;
                finished++;
            } else {
                f32 y = (k[1].offset - k->offset) * (f32)(t->time - k->frame) / (f32)(k[1].frame - k->frame);

                y += k->offset;
                chan[i] = y;
            }
            if (i == 9 && t->time == k->frame) {
                request_bank2_sound_remapped(&t->pose[12], (s32)*sound);
            }
        }
        t->time++;
        flmatInit(rot);
        flmatSetYXZ33(rot, chan[0], chan[1], chan[2]);
        flmatInit(t->pose);
        flmatMul33(t->pose, rot, (f32 *)(base + (t->slot << 6) + 0xB20));
        t->pose[12] = Raised(((f32 *)((u8 *)((t->slot << 6) + (s32)base)))[0xB50 / 4], chan[3]);
        t->pose[13] = Raised(((f32 *)((u8 *)((t->slot << 6) + (s32)base)))[0xB54 / 4], chan[4]);
        t->pose[14] = Raised(((f32 *)((u8 *)((t->slot << 6) + (s32)base)))[0xB58 / 4], chan[5]);
        t->pose[15] = ((f32 *)((u8 *)((t->slot << 6) + (s32)base)))[0xB5C / 4];
        if (finished == 10) {
            t->step = 2;
        }
        break;
    case 2:
        if (t->channels[0].commit != 0) {
            *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(Pose16 *)t->pose;
        }
        Model_ClearSlotFlag(t->slot);
        Task_Free(t);
        break;
    }
}


/* per mode: the keys of the turn (a key's frame may carry a sound in bits 16 to 30) */
extern MoveKey *D_006EF070[];
extern u8 D_0023AFA0[4];           /* per mode: write the matrix back to the slot at the end */

/* The sound packed into a key's frame, 0 for none. */
#define PACKED_BITS(frame) ((frame) & 0x7FFF0000)
#define PACKED_SOUND(frame) ((u16)(PACKED_BITS(frame) >> 16))

/* A room-part turn task, every frame while it lives (a room script's op starts it,
   script_op_create_actor_callback_task): turns a room part (model slot) about the up axis (modes 0 and 3) or the
   sideways axis (the others) by the mode's keyed angle (the table of key lists D_006EF070; radians turned into
   0x10000 a turn), playing the sound a key carries when it is reached (the key's frame number carries the sound number
   in its upper part: the frame divided by 65536). You see the part swing round, with its sound. It steps 2 key frames
   each game frame (keys are in 60ths of a second; 1 in the 60-a-second branch). At the end it writes its final turn
   back to the slot when the mode asks (the table D_0023AFA0, one yes or no per mode) and frees itself.
   Code note: a draft (written but not yet rebuilding the original exactly): 11 of its compiled steps differ, all
   in which working slots of the processor hold the numbers (the key place and the loop count have each other's),
   so the game uses the original's code.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
#define MATS_SLOT(slot) ((f32 *)(mats + ((slot) << 6) + 0xB20))
void SlotTask_TurnSlotMatrix(SlotTask *t);
/* SlotTask_TurnSlotMatrix, the turn task the comment above describes: it turns one part of the room's model.
   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING
void SlotTask_TurnSlotMatrix(SlotTask *t) {
    f32 rot[16];
    s32 count;
    u16 angle;
    f32 x;
    u8 *mats = D_00470090;
    s32 i;
    MoveKey *key;

    switch (t->step) {
    case 0:
        t->time = 0;
        t->key = 0;
        t->step++;
        *(Mat4 *)t->pose = ((Mat4 *)(mats + 0xB20))[t->slot];
        if (PACKED_BITS(D_006EF070[t->moveIndex][0].frame) != 0) {
            request_bank2_sound_remapped(&t->pose[12], PACKED_SOUND(D_006EF070[t->moveIndex][0].frame));
        }
        /* fall through */
    case 1:
        count = gOptionsHalfRate[0] != 0 ? 2 : 1;
        for (i = 0; i < count; i++) {
            key = &D_006EF070[t->moveIndex][t->key];
            x = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            x += key[0].offset;
            angle = flConvertRtoS(x);
            if (t->moveIndex == 0 || t->moveIndex == 3) {
                Mtx_SetAngles(0, angle, 0, (Mat44 *)rot);
            } else {
                Mtx_SetAngles(angle, 0, 0, (Mat44 *)rot);
            }
            flmatInit(t->pose);
            flmatMul33(t->pose, rot, MATS_SLOT(t->slot));
            t->pose[12] = MATS_SLOT(t->slot)[12];
            t->pose[13] = MATS_SLOT(t->slot)[13];
            t->pose[14] = MATS_SLOT(t->slot)[14];
            t->pose[15] = MATS_SLOT(t->slot)[15];
            t->time++;
            if (key[1].frame < t->time) {
                t->key++;
                if (PACKED_BITS(key[1].frame) != 0) {
                    request_bank2_sound_remapped(&t->pose[12], PACKED_SOUND(key[1].frame));
                }
                if (key[2].frame == -1) {
                    t->step = 2;
                    return;
                }
            }
        }
        break;
    case 2:
        if (D_0023AFA0[t->moveIndex] != 0) {
            ((Mat4 *)(mats + 0xB20))[t->slot] = *(Mat4 *)t->pose;
        }
        Model_ClearSlotFlag(t->slot);
        Task_Free(t);
        break;
    }
}
#endif
#undef MATS_SLOT
extern u8 D_00470090[];
