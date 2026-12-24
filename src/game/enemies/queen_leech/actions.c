/* BOTH GAMES | game > enemies > queen leech > actions.c */
/* The Queen Leech (enemy type 19): no functions are left in this file, only types and names once used by them.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "enemy.h"

#include "object.h"
#include "queen_leech.h"
#include "queen_leech_actions.h"
#include "game_enemies_queen_leech_types.h"
#include "game_enemies_types.h"
#include "giant_bee.h"



/* One row of the table of enemy speeds. */
typedef struct {
    f32 speed;
    f32 col1;
    f32 unk8;
} SpeedRow;




/* The Queen Leech's own values in its work area (the offsets are File 1's, then File 2's). */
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

/* One enemy's row in the room's record: its health comes first. */
typedef struct {
    s16 hp;
    u8 pad2[0x60 - 2];
} SetHealth;







#ifdef VERSION_F2
#define QueenLeech_Init QueenLeech_Init
#define D_006F4CCC D_0073508C
#endif

extern ThingVec4 **D_006F4CCC[];

#ifdef VERSION_F2
#define QueenLeech_Update QueenLeech_Update
#endif

/* A turn about three axes, with one spare number. */
typedef struct {
    s16 v[4];
} Rot4;

#ifdef VERSION_F2
void QueenLeech_SendActionOnline(Thing *arg);
#else
void QueenLeech_SendActionOnline(Thing *t);
#endif

#ifdef VERSION_F2
#define QueenLeech_PlayDeath QueenLeech_PlayDeath
#define D_006FB8E0 D_0073C9C0
#endif

/* A place on the floor, sideways and along. */
typedef struct {
    s16 x, z;
} EffectOffset;

extern EffectOffset D_006FB8E0[];
