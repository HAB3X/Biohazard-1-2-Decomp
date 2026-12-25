// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > effects > effect_spark_start_f1.c */
/* Effects (File 1): the start of a drifting spark. Code note: the file is built with its own compiler setting (the
   cc: line above); the game's usual setting would leave out a step the original keeps (a random number masked to 0).
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "crow_actions.h"
#include "actor_step.h"

/* A drifting spark, as its start sets it up (an Obj250L). */
typedef struct {
    u8 pad0[1];
    s8 active;          /* 0x01 */
    u8 pad2[6];
    s8 unk8;            /* 0x08 */
    s8 unk9;            /* 0x09 */
    u8 padA[2];
    s16 unkC;           /* 0x0C */
    u8 padE[0x38 - 0xE];
    Vec3 pos;           /* 0x38 */
    Vec3 prev;          /* 0x44 */
    u8 pad50[0x98 - 0x50];
    s16 spin1;          /* 0x98 */
    s16 spin0;          /* 0x9A */
    s16 spin2;          /* 0x9C */
    u8 pad9E[0xC0 - 0x9E];
    f32 velX;           /* 0xC0 */
    f32 velY;           /* 0xC4 */
    f32 velZ;           /* 0xC8 */
    f32 unkCC;          /* 0xCC */
    f32 unkD0;          /* 0xD0 */
    f32 unkD4;          /* 0xD4 */
    Vec3 start;         /* 0xD8 */
    u8 padE4[0xF0 - 0xE4];
    f32 unkF0;          /* 0xF0 */
} SparkFx;


/* Starts a drifting spark: it shows at its start point with two random spins, rises at 5 game units a frame, drifts
   sideways at random (up to 3.5 game units a frame either way) and lives 5 frames (a sixth of a second) before it
   fades. It is step 0 of the spark effect's list of steps, which Effect_RunSparkStep runs every frame; sparks are
   made at a spot on a room item (Eff_SpawnAtItemSlotOffset).
   @bug: the random drift along z is overwritten at once.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_InitSpark(SparkFx *p) {
    p->active = 1;
    p->unk8 = 1;
    p->unk9 = 0;
    p->pos = p->start;
    p->prev = p->pos;
    p->spin0 = random_number(1) & 0x7FFF;
    p->spin1 = random_number(1) & 0x7FFF;
    p->spin2 = random_number(1) & 0;
    p->velX = (f32)(random_number(1) & 7) - 3.5f;
    p->velY = 5.0f;
    /* @bug: the random drift along z is overwritten at once. */
    p->velZ = (f32)(random_number(1) & 0xF) / 10.0f;
    p->velZ = 0.0f;
    p->unkCC = 0.0f;
    /* The pull: -0.98 game units a frame added to its rising speed each frame (the word D_00239D20), so it slows and
       falls back. It lives 5 frames, then fades by 0.05 a frame (the word D_00239D24). */
    p->unkD0 = D_00239D20;
    p->unkD4 = 0.0f;
    p->unkC = 5;
    p->unkF0 = D_00239D24;
}
