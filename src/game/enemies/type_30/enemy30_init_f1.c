/* FILE 1 ONLY | game > enemies > type 30 > enemy30_init_f1.c */
/* Enemy type 30 (probably the small creatures the G mutant lets loose), File 1: its set-up.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "collection_f2.h"
#include "game_enemies_type_30_file_types.h"
#include "alpha_hunter_actions.h"


/* Enemy type 30 as its set-up reads it. Most members are Enemy's under other names (Enemy.castsShadow 0x553,
   Enemy.prevAct 0xBE8, Enemy.interest 0xBF8, Enemy.unkC2B "entered", Enemy.tellOthers 0xC36, Enemy.postureQuat 0xC70,
   Enemy.enemyFlags 0xC94); the bytes from 0xCD8 on are type 30's own (0xD0C and 0xD0D: the character it clings to and
   the place, see Type30Flight in flight.c). Kept as a view because some sizes differ from Enemy's (0xCE8 is one byte
   here, two in Enemy). */
typedef struct {
    u8 pad0[0xAC];
    f32 fallSpeed;           /* 0xAC */
    u8 padB0[0xD0 - 0xB0];
    f32 gravity;             /* 0xD0 */
    u8 padD4[0x551 - 0xD4];
    s8 unk551;               /* 0x551 */
    u8 unk552;               /* 0x552 */
    s8 unk553;               /* 0x553 */
    u8 pad554[0xBA3 - 0x554];
    u8 alignMode;            /* 0xBA3 */
    u8 padBA4;
    s8 unkBA5;               /* 0xBA5 */
    u8 padBA6[0xBE8 - 0xBA6];
    u8 look[4];              /* 0xBE8 */
    u8 padBEC[0xBF8 - 0xBEC];
    s16 metric[2][10];       /* 0xBF8 */
    u8 padC20[0xC25 - 0xC20];
    u8 metricRow;            /* 0xC25 */
    u8 metricCol;            /* 0xC26 */
    u8 unkC27;               /* 0xC27 */
    u8 padC28[0xC2B - 0xC28];
    u8 unkC2B;               /* 0xC2B */
    u8 padC2C[0xC36 - 0xC2C];
    s8 unkC36;               /* 0xC36 */
    u8 padC37[0xC40 - 0xC37];
    f32 dropHeight;          /* 0xC40 */
    u8 padC44[0xC70 - 0xC44];
    SetupVec4f unkC70;            /* 0xC70 */
    u8 padC80[0xC89 - 0xC80];
    s8 unkC89;               /* 0xC89 */
    s8 unkC8A;               /* 0xC8A */
    u8 padC8B[0xC94 - 0xC8B];
    u32 flags;               /* 0xC94 */
    u8 padC98[0xCE8 - 0xC98];
    s8 unkCE8;               /* 0xCE8 */
    u8 padCE9[0xCFC - 0xCE9];
    s8 unkCFC;               /* 0xCFC */
    u8 padCFD[0xD00 - 0xCFD];
    f32 hitNormal[3];        /* 0xD00 */
    union {
        f32 hitPoint[3];
        u8 unkD0C[2];
    } uD0C;                  /* 0xD0C */
    u8 padD18[0xD2C - 0xD18];
    f32 surfaceOfs;          /* 0xD2C */
    u8 padD30;
    s8 unkD31;               /* 0xD31 */
} ActorView;
extern s32 D_0023AC38[];
extern s32 D_0023AC3C[];
extern SetupVec4f *D_0023AC40[];
void Enemy_StartMotion(DrawObjFull *o, s16 motion, f32 start, f32 blend);
void Enemy30_SetStepTimers();
void Enemy_ForgetTargets();
f32 Enemy_GetScale(DrawObjFull *o);

/* Action 0 (File 1): sets enemy type 30 up on its first frame. It gets its shadow and hit shapes, its collision sphere
   (D_0023AC40, kept at 0xC70 and as this and last frame's sphere), its size and timers, and forgets every target.
   Players' aim and partners skip it (enemy flags 0x201). An enemy that has already come in (0xC2B, "entered") starts
   drawn in action 1, step 1 (standing idle); any other starts hidden in action 5.

   When the game runs it: once, on the enemy's first frame. In: o, the enemy. Out: nothing; the other players are told
   (0xC36, tellOthers).

   How the games differ: flight.c has a copy written for both games with Enemy's names.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy30_Init(DrawObjFull *o) {
    ActorView *v = (ActorView *)o;
    f32 scale;

    Mtx_SetAngles(o->unk90, o->rot[1], o->unk94, (Mat44 *)o->unk50);
    o->visible = 1; /* drawn */
    v->unk553 = 1;
    o->moveScale = 1.0f;
    o->unkC80[0] = 0;
    o->motion = -1;
    o->unk1A8 = D_0023AC38[0];
    o->unk1D8 = D_0023AC3C[0];
    v->unkC70 = *D_0023AC40[0];
    *(SetupVec4f *)&o->unk1AC = v->unkC70;
    *(SetupVec4f *)&o->unk1BC = *(SetupVec4f *)&o->unk1AC;
    v->flags |= 0x201;
    o->collMask = 0x20FFFF;
    *(s32 *)o->unk194 = 0;
    v->unk551 = 3;
    v->unk552 = 0xB;
    v->unkCE8 = 0;
    v->unkCFC = 0;
    memset(v->look, 0, 4);
    memset(&o->timer0, 0, 8);
    v->uD0C.unkD0C[0] = 0;
    v->uD0C.unkD0C[1] = 0;
    gEnemySetTimer[o->character] = 0xFF;
    scale = Enemy_GetScale(o);
    o->scale[2] = scale;
    o->scale[1] = scale;
    o->scale[0] = scale;
    v->unkC27 = 0;
    if (v->unkC2B != 0) {
        o->act[0] = 1;
        o->act[1] = 1;
        v->unkC2B = 1;
    } else {
        o->act[0] = 5;
        o->act[1] = 0;
        v->unkC2B = 0;
        o->visible = 0; /* not drawn */
    }
    Enemy_StartMotion(o, 0, 0.0f, 0.0f);
    o->act[2] = 0;
    o->act[3] = 0;
    Enemy_ForgetTargets(o);
    Enemy30_SetStepTimers(o);
    v->unkC36 = 1;
}
