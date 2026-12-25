/* FILE 1 ONLY | game > effects > effect_drifting_fragment_and_fade_f1.c */
/* Effects (File 1): a drifting spark's flight, fading an effect's parts, and the update of an effect that makes one
   sound.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "savedtarget.h"
#include "effect.h"
#include "rwork.h"
#include "actorm.h"
#include "engine_sound_decls.h"
#include "game_effects_types.h"

/* A drifting thing (a spark or fragment) as its flight step sees it: it turns, moves, speeds up and fades. */
typedef struct {
    u8 pad0[1];
    s8 visible;             /* 0x001 */
    u8 pad2[6];
    u8 step;                /* 0x008 */
    u8 pad9[3];
    s16 life;               /* 0x00C: frames left before it starts to fade */
    u8 padE[0x38 - 0xE];
    f32 pos[3];             /* 0x038 */
    f32 prevPos[3];         /* 0x044 */
    u8 pad50[0x90 - 0x50];
    s16 rot[3];             /* 0x090 */
    u8 pad96[2];
    s16 rotSpeed[3];        /* 0x098 */
    u8 pad9E[0xC0 - 0x9E];
    f32 vel[3];             /* 0x0C0 */
    f32 accel[3];           /* 0x0CC */
    u8 padD8[0xF0 - 0xD8];
    f32 fadeStep;           /* 0x0F0 */
    u8 padF4[0x214 - 0xF4];
    f32 fade;               /* 0x214 */
} DriftActor;

/* The members of a followed character that the child effect reads. */

s32 Grid_FirstTriangleHit(
    f32 *from, f32 *to, f32 *hit, f32 *normal, s32 a, s32 b, f32 *kind);
s32 Effect_Free();
void Effect_ReleaseParts();
void play_bank_12_sound_when_tagged(EffectFollowed *t, s32 id, f32 *pos);
void request_class1_actor_sound_bank13(DrawObjFull *t, s32 id);
s32 Effect_SamplePartPose();
void Effect_UpdateWithSound(EffectChild *e);

/* Moves a drifting spark one frame: it spins, moves by its speed and speeds up. Once its life (frames, 30 a second;
   Effect_InitSpark gives 5) runs out it fades a little each frame, and it ends when it has faded away or its path
   hits the room. It is the spark's flying step (step 1 of the spark effect's list of steps, which Effect_RunSparkStep
   runs every frame); it moves the spark to step 2, the end, when the spark is gone.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_UpdateDriftingFragment(DriftActor *t) {
    f32 normal[4];
    f32 hit[3];
    f32 kind[1];

    t->rot[0] += t->rotSpeed[0];
    t->rot[1] += t->rotSpeed[1];
    t->rot[2] += t->rotSpeed[2];
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    t->pos[0] += t->vel[0];
    t->pos[1] += t->vel[1];
    t->pos[2] += t->vel[2];
    t->vel[0] += t->accel[0];
    t->vel[1] += t->accel[1];
    t->vel[2] += t->accel[2];
    if (--t->life < 0) {
        t->fade -= t->fadeStep;
        if (t->fade < 0.0f) {
            t->fade = 0.0f;
            t->step = 2;
            t->visible = 0; /* not drawn */
        }
    }
    if (Grid_FirstTriangleHit(t->prevPos, t->pos, hit, normal, 0, 0, kind) != 0) {
        t->step = 2;
        t->visible = 0; /* not drawn */
    }
}

/* Code note: built with the compiler's optimisation turned down a notch, as the original was, so it rebuilds the
   original exactly. match: optimization level 4. */
#pragma push
#pragma optimization_level 4
/* Fades every part of an effect in or out by delta. Each part keeps a list of colour values (from 0, none, to 1,
   full); delta is added to each one, kept between 0 and 1. Effects
   that fade at their end call it every frame (Effect_UpdateThenFadeOut, Effect_UpdateThenFadeOnEventFlag).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_AdjustPartFade(RenderWork *e, f32 delta) {
    s16 block;
    RenderChild **list = e->list;
    RenderChild *part;
    BankData *bank;
    s32 i;
    u32 j;
    f32 v;

    for (i = 0; i < e->count; i++) {
        part = list[i + 8];
        bank = e->unk1F4->data;
        block = bank->map[part->unk2][part->unk1];
        for (j = 0; j < bank->entries[block].count; j++) {
            v = part->scalar[j] + delta;
            part->scalar[j] = v;
            if (v < 0.0f) {
                part->scalar[j] = 0.0f;
            } else if (!(v <= 1.0f)) {
                part->scalar[j] = 1.0f;
            }
        }
    }
}
#pragma pop

/* The every-frame update of an effect that makes one sound: hidden for its delay (frames, 30 a second), it shows,
   and after its sound delay plays its sound once (variant 1: at the character it follows, 2: a sound from sound bank
   12 at the effect, 3: a sound from bank 13 for the character, 0: none; a bank is one of the game's numbered sets of
   sounds). Each frame it places its parts from their tracks; it ends when its time (60ths of a second, 2 off each
   frame) runs out. Effect_FollowParentAndPlaySound runs it every frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_UpdateWithSound(EffectChild *e) {
    EffectFollowed *target;
    s16 *ids;
    s32 i;

    /* wait out the start delay hidden */
    if (e->started == 0) {
        if (--e->delay >= 0) {
            e->visible = 0; /* not drawn */
            return;
        }
        e->visible = 1; /* drawn */
        e->started = 1;
        e->sounded = 0;
    }
    /* play the sound once, after its own delay */
    if (e->sounded == 0) {
        if (--e->soundDelay < 0) {
            switch (e->variant) {
            case 1:
                target = e->target;
                attenuate_spatial_sound_and_request(target->kind + 8, e->soundId, target->kind, target->pos, 1, 0, 0);
                break;
            case 2:
                play_bank_12_sound_when_tagged(e->target, e->soundId,
                    e->pos);
                break;
            case 3:
                request_class1_actor_sound_bank13(e->target, e->soundId);
                break;
            case 0:
                break;
            }
            e->sounded = 1;
        }
    }
    /* time up: end the effect */
    if (e->unkE < 0) {
        Effect_ReleaseParts(e);
        Effect_Free(e);
        return;
    }
    ids = e->unk114;
    for (i = 0; i < e->count; i++) {
        /* Place part i from its track. Code note: the part's track number is reached from the id list's place in
           memory, as the original does, so it rebuilds exactly. */
        e->unkF4[i] = Effect_SamplePartPose(e, *(s32 *)((u8 *)ids + i * 4 + 0x20), ids[i]);
    }
    /* Time left goes down, and time run so far goes up, by 2 sixtieths of a second (one frame at 30 a second). */
    e->unkE -= 2;
    e->unk10 += 2;
}
