/* FILE 2 ONLY | game > talk > speech > speech_2_f2.c */
/* GAME.BIN: File 2's timed text task, its room-part curve task, where the speech files sit, and the idle-line pick.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actorm.h"
#include "game.h"
#include "gamem.h"
#include "ver.h"
#include "gamedecl.h"
#include "item.h"
#include "effect.h"
#include "sce.h"
#include "itemm.h"
#include "options.h"
#include "object.h"
#include "actor_f2.h"
#include "job.h"
#include "thing.h"
#include "vu0.h"
#include "caterpillar_init_f1.h"
#include "game_talk_speech_types.h"
#include "game_talk_speech_decls.h"

/* A key of a scripted curve: the value at a frame. A key whose frame is -1 ends the list. */
typedef struct CurveKey {
    f32 value; /* 0x00 */
    s32 frame; /* 0x04 */
} CurveKey;

/* The task's list of ten channel entries: the offset of the channel's keys (0 when the channel is unused). */
typedef struct CurveChannel {
    s32 keyOffset; /* 0x00 */
    s32 unk4; /* 0x04 */
} CurveChannel;

/* A task that drives a model's matrix from ten scripted curves (File 2 layout), named by offset. */
typedef struct ChannelTask {
    u8 pad00[6];
    u8 slot; /* 0x06: model slot */
    u8 pad07;
    u8 step; /* 0x08 */
    u8 pad09[0xC - 0x9];
    s16 frame; /* 0x0C */
    s16 unkE; /* 0x0E */
    s16 delay; /* 0x10 */
    u8 pad12[0x24 - 0x12];
    CurveChannel *channels; /* 0x24 */
    u8 pad28[0x30 - 0x28];
    f32 mat[16]; /* 0x30: the model slot's matrix */
} ChannelTask;

extern u8 D_00470090[];

typedef struct PoseCopy {
    f32 m[16];
} PoseCopy;

/* Sets n bytes at dst to 0 (nothing when dst is NULL). SceneCurve_StepSlotMatrix clears its ten channel values with
   it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline void ClearBytes(void *dst, s32 n) {
    u8 *p = dst;
    s32 left = n;

    if (p != NULL) {
        do {
            *p++ = 0;
        } while (--left != 0);
    }
}

/* Adds rise to height; the curve steps add a channel offset to a room part's height through it so the code rebuilds
   the same.
   Name: worked out from what it does.
   Written this way so it rebuilds the original exactly; the game plays the same. match: the sum written as a call keeps
   the part's height first in the sum, as the original adds them.
   Games: File 2 only.
   Versions: Japanese. */
static inline f32 Raised(f32 height, f32 rise) {
    return height + rise;
}

#ifdef NON_MATCHING

extern u8 D_00470090[];
void Model_ClearSlotFlag(u8 slot);
#endif

extern u8 *D_007604B8[5];
extern u8 *D_007604CC[5];
extern u8 *D_007604E0[5];
extern s8 D_007604F4[];


HistoryPair *Talk_FindHistorySlot(s32 id);

/* A line of timed text at the bottom of the screen (the lock-pick and item messages and the like; TimedText_Request
   starts it as a task, which then runs every frame): waits delay frames, shows the line, keeps it up for timer
   frames (30 a second), then frees itself. It ends at once in two cases: the line is taken down (the game's "a
   line is up" mark, gGame.unk3A, is cleared, as a newer line does), or our player is busy (gGame.unk1E is set; the
   message-scene code clears it when a scene ends).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Task_ShowTimedSpeechText(TextShowTask *t) {
    if ((u8)gGame.unk3A == 0 || gGame.unk1E[0] != 0) {
        remove_text_bank_messages(t->unkE, t->unk12);
        gGame.unk3A = 0;
        t->step = 2;
    }
    switch (t->step) {
    case 0:
        if (t->delay != 0) {
            t->delay--;
            return;
        }
        Text_DrawBankAndApplyFlags(
            t->unkE, t->unk12, (s32)t->unk70, (s32)t->unk74, t->timer, t->unk5);
        t->step++;
        /* fall through */
    case 1:
        if (--t->timer <= 0) {
            t->step++;
            gGame.unk3A = 0;
        }
        break;
    case 2:
        Task_Free(t);
        break;
    }
}

/* A room-part curve task, every frame while it lives: moves a part of the room's model, such as a door or a
   lift (one of the room's model slots: its position and turn, kept as a 4x4 table of numbers, a matrix, in the
   room's data D_00470090 from 0xB20 on), along ten channels of keys (a key is a value at a frame; between keys the
   value moves in a straight line): three angles, three distances added to its place, three channels that nothing
   reads, and on the tenth channel a sound to play when its key is reached. You see the part swing or slide, with
   its sound. It waits delay frames first, then steps one key frame each
   game frame (30 a second); when every channel is past its last key it ends, writing the matrix back to the slot
   when channel 0 asks. Its keys are places in the room data (0x8000 bytes into the room script's memory). Room scripts
   (Scr_NewModelCallbackTask) and Job_PlayModelCurvesOnCountdowns start it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void SceneCurve_StepSlotMatrix(ChannelTask *t) {
    u8 *base = D_00470090;
    f32 rot[16];
    f32 value[10];
    CurveChannel *chan;
    CurveKey *key;
    s32 ch;
    s8 finished;
    f32 *sound;

    switch (t->step) {
    case 0:
        if (--t->delay >= 0) {
            return;
        }
        t->frame = 0;
        t->unkE = 0;
        t->delay = 0;
        t->step++;
        *(PoseCopy *)t->mat = *(PoseCopy *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
    case 1:
        chan = t->channels;
        finished = 0;
        ClearBytes(value, sizeof(value));
        for (ch = 0, sound = &value[9]; ch < 10; ch++, chan++) {
            if (chan->keyOffset == 0) {
                finished++;
                continue;
            }
            key = (CurveKey *)(chan->keyOffset + (u32)(*(u8 **)0x313814 + 0x8000));
            for (;;) {
                if (key[1].frame == -1) {
                    break;
                }
                if (key[1].frame > t->frame) {
                    break;
                }
                key++;
            }
            if (key[1].frame == -1) {
                value[ch] = key->value;
                finished++;
            } else {
                f32 y = (key[1].value - key->value) * (f32)(t->frame - key->frame) / (f32)(key[1].frame - key->frame);

                y += key->value;
                value[ch] = y;
            }
            if (ch == 9 && t->frame == key->frame) {
                request_bank2_sound_remapped(&t->mat[12], (s32)*sound);
            }
        }
        t->frame++;
        flmatInit(rot);
        flmatSetYXZ33(rot, value[0], value[1], value[2]);
        flmatInit(t->mat);
        flmatMul33(t->mat, rot, (f32 *)(base + (t->slot << 6) + 0xB20));
        t->mat[12] = Raised(((f32 *)((u8 *)((t->slot << 6) + (s32)base)))[0xB50 / 4], value[3]);
        t->mat[13] = Raised(((f32 *)((u8 *)((t->slot << 6) + (s32)base)))[0xB54 / 4], value[4]);
        t->mat[14] = Raised(((f32 *)((u8 *)((t->slot << 6) + (s32)base)))[0xB58 / 4], value[5]);
        t->mat[15] = ((f32 *)((u8 *)((t->slot << 6) + (s32)base)))[0xB5C / 4];
        if (finished == 10) {
            t->step = 2;
        }
        break;
    case 2:
        if (t->channels[0].unk4 != 0) {
            *(PoseCopy *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(PoseCopy *)t->mat;
        }
        Model_ClearSlotFlag(t->slot);
        Task_Free(t);
        break;
    }
}

/* File 2's bind_actor_or_common_spk_subtables: notes where speech file p for speech slot slot is. The game keeps
   five speech slots, one for each player's character's lines (0 to 3) and slot 4 for the non-player characters'.
   For kind 0 it notes the file's two line tables (the file says where they start, in the numbers at its bytes 0x10
   and 0x14); for any other kind the file itself. It also notes which slot each player uses. No caller has been
   found yet, in C or in the disassembly.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Talk_RegisterPack(u8 *p, s32 kind, s32 slot) {
    if (kind == 0) {
        D_007604CC[slot] = p + *(s32 *)(p + 0x10);
        D_007604B8[slot] = p + *(s32 *)(p + 0x14);
    } else {
        D_007604E0[slot] = p;
    }
    if (slot != 4) {
        D_007604F4[gPlayers[slot].kind] = slot;
    }
}

/* Does nothing: File 2's return_without_actor_spk_trigger_side, an empty hook Talk_AfterLine calls with 1 or 2.
   Games: File 2 only.
   Versions: Japanese. */
void func_00693D30(void) {
}

/* Offers line id as the idle line to say next (kind 3, the automatic lines): it replaces the current pick
   (D_007195A4) when it has been said fewer times than that one in the line history, or as often with a lower id.
   Each line gets a history entry when first offered. File 2's Talk_ScanIdleEntries calls it.
   Name: worked out from what it does.
   Games: File 2 only.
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
