/* FILE 2 ONLY | game > scripts > scripts_20_f2.c */
/* GAME.BIN (File 2): two room script ops for the players' points (a score: the results screen shows them, each point
   worth 10), and the task that slides a door along its own forward line.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "options.h"
#include "vu0.h"
#include "batch_gameplay_step.h"
#include "game_scripts_f2_decls.h"
#include "world_state.h"

/* A key of a scripted curve: the value at a frame. A key whose frame is -1 ends the list. */
typedef struct CurveKey {
    f32 value; /* 0x00 */
    s32 frame; /* 0x04 */
} CurveKey;

extern u8 D_00470090[];

/* Room script op 0x115: sets the four players' points to 0. Points are a score kept for each player (the results
   screen shows them; each is worth 10 in the score), not places. Answers 0 (go on). Runs from a room's script, for
   example as a points game starts. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Script_ClearPlayerTally(void) {
    s32 i;

    for (i = 3; i >= 0; i--) {
        gWorldState.points[i] = 0;
    }
    return 0;
}

/* Room script op 0x116: adds up the four players' points (their scores, see op 0x115) into script counter args[0]
   (a number the room's script keeps). The script can then test the total, for example to see whether the players
   scored enough. Answers 0 (go on). Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Script_SumPlayerTally(u32 *args) {
    u32 i;
    s32 n = args[0];
    s32 sum = 0;

    for (i = 0; i < 4; i++) {
        sum += gWorldState.points[i];
    }
    gScriptCounters[n] = sum;
    return 0;
}
#ifdef NON_MATCHING
/* A sound cue of a scripted curve: the sound to play once the task's frame passes the cue's frame. A cue whose frame is
   -1 ends the list. */
typedef struct CurveCue {
    s32 id; /* 0x00 */
    s32 frame; /* 0x04 */
} CurveCue;

/* A task that moves a model along scripted curves (File 2 layout), named by offset. */
typedef struct CurveTask {
    u8 pad00[4];
    u8 track; /* 0x04 */
    u8 pad05;
    u8 slot; /* 0x06: model slot */
    u8 pad07;
    u8 step; /* 0x08 */
    u8 pad09[0xC - 0x9];
    s16 frame; /* 0x0C */
    s16 keyIndex; /* 0x0E */
    s16 cueIndex; /* 0x10 */
    u8 pad12[0x28 - 0x12];
    ActorM *owner; /* 0x28 */
    u8 pad2C[0x30 - 0x2C];
    f32 mat[16]; /* 0x30: the model slot's matrix */
} CurveTask;

extern u8 D_00470090[];
extern u8 D_00472F10[];
extern CurveKey *D_249F50[];
extern CurveCue **D_249F60[];
void Model_ClearSlotFlag(u8 slot);

/* A task that slides a door's model along its own front-back line on a scripted curve: each frame (twice in normal
   play, when the half-rate setting gOptions.halfRate is set, since the curves count 60 frames a second) it moves the
   model to the curve's value for the frame and plays the curve's sound cues as their frames pass. At the last key it
   ends; for the first track (track 0) only, it also saves the model's final place (its 4x4 grid of numbers that
   places a model) as the model's resting place. Opening a sliding door starts it (start_door_slide_along_z_task,
   Player_StartZModelTask): you see the door slide open.
   Not finished: a draft that behaves the same but does not rebuild the original yet (its code is 200 four-byte words
   long, the original's 210: the original copies the 16 numbers two at a time, moving through both lists as it goes),
   so the game uses the original's code.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void task_slide_door_slot_along_z(CurveTask *t) {
    ActorM *owner = t->owner;
    f32 *source = (f32 *)(D_00470090 + (t->slot << 6) + 0x5540);
    CurveCue **cues;
    s32 passes;
    s32 pass;
    s32 i;

    switch (t->step) {
    /* first frame: start at key 0 with the slot's matrix (runs on into step 1) */
    case 0:
        t->frame = 0;
        t->keyIndex = 0;
        t->cueIndex = 0;
        t->step++;
        for (i = 0; i < 16; i++) {
            t->mat[i] = source[i];
        }
    /* every frame: follow the curve and play its sounds */
    case 1:
        cues = D_249F60[D_00472F10[t->slot]];
        passes = (*(u8 *)0x3137AC == 0) ? 1 : 2;
        for (pass = 0; pass < passes; pass++) {
            CurveKey *key = D_249F50[owner->unkBB1 + t->track * 2] + t->keyIndex;
            CurveCue *cue;
            f32 local[3];
            f32 moved[3];

            for (i = 0; i < 16; i++) {
                t->mat[i] = source[i];
            }
            local[0] = 0.0f;
            local[1] = 0.0f;
            local[2] = (key[1].value - key[0].value) * (f32)(t->frame - key[0].frame) / (f32)(key[1].frame
                    - key[0].frame) + key[0].value;
            flvecApplyMat33(moved, local, t->mat);
            t->mat[12] += moved[0];
            t->mat[14] += moved[2];
            if (cues[owner->unkBB1 + t->track * 2] != NULL && t->cueIndex != -1) {
                cue = cues[owner->unkBB1 + t->track * 2] + t->cueIndex;
                if (cue->frame < t->frame) {
                    request_bank2_sound_remapped(&t->mat[12], cue->id);
                    if (cue[1].frame == -1) {
                        t->cueIndex = -1;
                    } else {
                        t->cueIndex++;
                    }
                }
            }
            t->frame++;
            if (key[1].frame < t->frame) {
                t->keyIndex++;
                if (key[2].frame == -1) {
                    t->step++;
                    return;
                }
            }
        }
        break;
    /* done: keep the final place and free the task */
    case 2:
        if (t->track == 0) {
            f32 *saved = (f32 *)(D_00470090 + (t->slot << 6) + 0xB20);

            for (i = 0; i < 16; i++) {
                saved[i] = t->mat[i];
            }
        }
        Model_ClearSlotFlag(t->slot);
        Task_Free(t);
        break;
    }
}
#endif
