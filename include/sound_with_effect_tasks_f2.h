/* FILE 2 ONLY | include > sound_with_effect_tasks_f2.h */
#ifndef SOUND_WITH_EFFECT_TASKS_F2_H
#define SOUND_WITH_EFFECT_TASKS_F2_H

#include "common.h"
#include "effect.h"
#include "task.h"

/* A sound that waits for an effect: which one, and until when. */
typedef struct {
    u8 kind;
    u8 a;
    u8 b;
    u8 c;
    union {
        f32 f;
        u32 n;
    } at;
} SoundRow;

/* A task that starts a sound with an effect. */
typedef struct {
    u8 active;
    u8 unk1;
    u8 type;
    u8 kind;
    union {
        u8 unk4;
        u8 effectKind;  /* 0x04: the effect it waits for (Effect_FindByKind) */
    };
    union {
        u8 unk5;
        u8 sound;       /* 0x05 */
    };
    u8 unk6[2];
    union {
        struct {
            u8 unk8[3];
            u8 unkB;
        };
        u8 act[4];      /* 0x08: its step; [3] which way the effect must pass */
    };
    u8 unkC[8];
    void (*update)();
    void *draw;
    u8 unk1C[8];
    Obj250L *effect;    /* 0x24 */
    void *owner;        /* 0x28 */
    u8 unk2C[0x44];
    f32 at;             /* 0x70: the point the effect must pass */
    f32 lastSwingA;     /* 0x74: the effect's two swings one frame ago */
    f32 lastSwingB;     /* 0x78 */
} SoundTask;

Task *Task_Alloc(s32 last);
void Task_SoundWhenEffectDrops();
void Task_SoundWhenSwingPasses(SoundTask *t);
void Task_SoundAtEffectSize();
void Task_SoundAtEffectStage();
void Task_SoundWhenSizePasses();

void Sound_StartEffectTasks(SoundRow *row);

#endif
