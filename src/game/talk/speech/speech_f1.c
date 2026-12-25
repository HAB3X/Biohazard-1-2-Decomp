/* FILE 1 ONLY | game > talk > speech > speech_f1.c */
/* GAME.BIN: File 1's room-part curve task with direct keys, where the speech files sit, and the idle-line pick.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "clearbytes.h"
#include "gamedecl.h"
#include "ver.h"
#include "thing.h"
#include "vu0.h"
#include "caterpillar_init_f1.h"
#include "game_talk_speech_types.h"
#include "game_talk_speech_decls.h"

extern u8 *D_00719EB8[5];
extern u8 *D_00719ECC[5];
extern u8 *D_00719EE0[5];
extern s8 D_00719EF4[];

extern u8 D_00470090[];

/* A curve task that drives a model slot's matrix from ten channels of keyframes (three angles, three offsets, and a
   sound id): one channel's keyframes and the task. */
typedef struct {
    f32 value;          /* 0x00 */
    s32 time;           /* 0x04: the frame it is reached at; -1 ends the list */
} CurveKey;

typedef struct {
    CurveKey *keys;     /* 0x00: NULL when the channel has no keys */
    s32 commit;         /* 0x04: (channel 0) copy the matrix back to the slot at the end */
} CurveChannel;

typedef struct {
    u8 pad0[0x6 - 0x0];
    u8 slot;                /* 0x6 */
    u8 pad7[0x8 - 0x7];
    u8 step;                /* 0x8 */
    u8 pad9[0xC - 0x9];
    s16 time;               /* 0xC */
    s16 unkE;               /* 0xE */
    s16 delay;              /* 0x10 */
    u8 pad12[0x24 - 0x12];
    CurveChannel *channels; /* 0x24 */
    u8 pad28[0x30 - 0x28];
    Mat44 pose;             /* 0x30 */
} CurveTask;

/* The scene's block at D_00470090: each model slot's pose matrix from 0xB20. */
typedef struct {
    u8 pad0[0xB20];
    Mat44 pose[8];
} SlotPoses;

#define SLOT_POSE(i) (&base->pose[i])


HistoryPair *Talk_FindHistorySlot(s32 id);

/* A room-part curve task, every frame while it lives: moves a part of the room's model, such as a door or a
   lift (one of the room's model slots: its position and turn, kept as a 4x4 table of numbers, a matrix, in the
   room's data D_00470090 from 0xB20 on), along ten channels of keys (a key is a value at a frame; between keys the
   value moves in a straight line): three angles, three distances added to its place, three channels that nothing
   reads, and on the tenth channel a sound to play when its key is reached. You see the part swing or slide, with
   its sound. It waits delay frames first, then steps one key frame each
   game frame (30 a second); when every channel is past its last key it ends, writing the matrix back to the slot
   when channel 0 asks. Its keys are given as places in memory, not as places in the room data. Room_StartPairCurveOnce
   starts it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void CurveTask_StepSlotMatrix(CurveTask *t) {
    SlotPoses *base = (SlotPoses *)D_00470090;
    f32 rot[16];
    f32 chan[10];
    CurveChannel *ch;
    CurveKey *k;
    s32 i;
    s8 finished;
    f32 *sound;

    switch (t->step) {
    case 0:
        if (--t->delay >= 0) {
            return;
        }
        t->time = 0;
        t->unkE = 0;
        t->delay = 0;
        t->step++;
        t->pose = *SLOT_POSE(t->slot);
        /* fall through */
    case 1:
        ch = t->channels;
        finished = 0;
        ClearBytes(chan, sizeof(chan));
        for (i = 0, sound = &chan[9]; i < 10; i++, ch++) {
            if (ch->keys == NULL) {
                finished++;
                continue;
            }
            k = ch->keys;
            for (;;) {
                if (k[1].time == -1) {
                    break;
                }
                if (k[1].time > t->time) {
                    break;
                }
                k++;
            }
            if (k[1].time == -1) {
                chan[i] = k->value;
                finished++;
            } else {
                f32 y = (k[1].value - k->value) * (f32)(t->time - k->time) / (f32)(k[1].time - k->time);

                y += k->value;
                chan[i] = y;
            }
            if (i == 9 && t->time == k->time) {
                request_bank2_sound_remapped(&t->pose.m[3][0], (s32)*sound);
            }
        }
        t->time++;
        flmatInit(rot);
        flmatSetYXZ33(rot, chan[0], chan[1], chan[2]);
        flmatInit(&t->pose.m[0][0]);
        flmatMul33(&t->pose.m[0][0], rot, &SLOT_POSE(t->slot)->m[0][0]);
        t->pose.m[3][0] = SLOT_POSE(t->slot)->m[3][0] + chan[3];
        t->pose.m[3][1] = SLOT_POSE(t->slot)->m[3][1] + chan[4];
        t->pose.m[3][2] = SLOT_POSE(t->slot)->m[3][2] + chan[5];
        t->pose.m[3][3] = SLOT_POSE(t->slot)->m[3][3];
        if (finished == 10) {
            t->step = 2;
        }
        break;
    case 2:
        if (t->channels[0].commit != 0) {
            *SLOT_POSE(t->slot) = t->pose;
        }
        Model_ClearSlotFlag(t->slot);
        Task_Free(t);
        break;
    }
}

/* Notes where speech file p for speech slot slot is. The game keeps five speech slots, one for each player's
   character's lines (0 to 3) and slot 4 for the non-player characters'. For kind 0 it notes the file's two line
   tables (the file says where they start, in the numbers at its bytes 0x10 and 0x14); for any other kind the file
   itself. It also notes which slot each player's character uses. Called when the scenario's speech files load
   (refresh_spk_spm_resource_tables).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void bind_actor_or_common_spk_subtables(u8 *p, s32 kind, s32 slot) {
    if (kind == 0) {
        D_00719ECC[slot] = p + *(s32 *)(p + 0x10);
        D_00719EB8[slot] = p + *(s32 *)(p + 0x14);
    } else {
        D_00719EE0[slot] = p;
    }
    if (slot != 4) {
        D_00719EF4[gPlayers[slot].character] = slot;
    }
}

/* Offers line id as the idle line to say next (kind 3, the automatic lines): it replaces the current pick
   (D_007195A4) when it has been said fewer times than that one in the line history, or as often with a lower id.
   Each line gets a history entry when first offered. Talk_RunKind3 calls it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Talk_PickLeastUsedIdleLine(s32 id) {
    HistoryPair *cur;
    HistoryPair *next;
    s16 nextCount;
    s16 curCount;

    if (D_007195A4[0] < 0) {
        Talk_FindHistorySlot(id);
        D_007195A4[0] = id;
        return;
    }
    cur = Talk_FindHistorySlot(D_007195A4[0]);
    next = Talk_FindHistorySlot(id);
    if (cur != NULL && next != NULL) {
        nextCount = next->count;
        curCount = cur->count;
        if (nextCount < curCount) {
            D_007195A4[0] = id;
        } else if (curCount == nextCount) {
            if (cur->key > next->key) {
                D_007195A4[0] = id;
            }
        }
    }
}
