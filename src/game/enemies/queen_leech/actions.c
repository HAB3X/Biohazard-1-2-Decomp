/* BOTH GAMES | game > enemies > queen leech > actions.c */
/* Queen leech. Choose the next target, play the action and update the joints. */

#include "common.h"
#include "ver.h"
#include "enemy.h"

/* File 2 has this function at 0x6CBA10 under its address name. */
#ifdef VERSION_F2
#define func_006BBBD0 func_006CBA10
#endif
#include "object.h"
#include "queen_leech.h"
#include "queen_leech_actions.h"

typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60B;

extern Row60B gEnemySetsDead[];

typedef struct {
    f32 speed;
    f32 col1;
    f32 unk8;
} SpeedRow;



typedef struct {
    s16 frame;
    u16 pad[2];
} MotionRow;

/* The two action tables jtbl_006FB890 and jtbl_006FB8B0 share the sound delay and step timers. */
typedef struct {
    u8 pad0[VER(0xCD8, 0xCF0)];
    f32 floorHeight; /* 0xCD8 in File 1, 0xCF0 in File 2 */
    u8 padCDC[0xCE8 - 0xCDC];
    s32 soundId; /* 0xCE8 in File 1, 0xD00 in File 2 */
    s16 soundTimer; /* 0xCEC in File 1, 0xD04 in File 2 */
    s16 step0Timer; /* 0xCEE in File 1, 0xD06 in File 2 */
    s16 step2Timer; /* 0xCF0 in File 1, 0xD08 in File 2 */
    u8 effectCount; /* 0xCF2 in File 1, 0xD0A in File 2 */
    s8 step3Phase; /* 0xCF3 in File 1, 0xD0B in File 2 */
    u8 response; /* 0xCF4 in File 1, 0xD0C in File 2 */
    u8 unkCF5; /* 0xCF5 in File 1, 0xD0D in File 2 */
} WaitView;

typedef struct {
    s16 hp;
    u8 pad2[0x60 - 2];
} SetHealth;



extern Row60B gEnemySetsDead[];
void func_006BBBD0(Enemy *t);




#ifdef VERSION_F2
#define QueenLeech_Init QueenLeech_Init
#define Enemy_FindFirstPlayerInPlay Enemy_PickListedPlayer
#define D_006F4CCC D_0073508C
#endif

extern ThingVec4 **D_006F4CCC[];
u8 Enemy_FindFirstPlayerInPlay(DrawObjFull *o);

#ifdef VERSION_F2
#define QueenLeech_Update QueenLeech_Update
#define D_006FB870 D_0073C950
#endif

typedef struct {
    s16 v[4];
} Rot4;

#ifdef VERSION_F2
void QueenLeech_SendActionOnline(void *arg);
#else
void QueenLeech_SendActionOnline(Enemy *t);
#endif

#ifdef VERSION_F2
#define QueenLeech_PlayDeath QueenLeech_PlayDeath
#define D_00239D4C D_249198
#define D_006FB8E0 D_0073C9C0
#endif

typedef struct {
    s16 x, z;
} EffectOffset;

extern EffectOffset D_006FB8E0[];
extern f32 D_00239D4C; /* 0.8f in both games */
