/* BOTH GAMES | game > enemies > giant bee > contact.c */
/* Giant bee. Select a contact action and return to the floor. */

#include "common.h"
#include "ver.h"
#include "enemy.h"


#ifdef VERSION_F2
#define D_0048AD94 D_0048FFF4
#endif

extern u32 D_0048AD94[];

typedef struct {
    u8 pad0[VER(0xD28, 0xD40)];
    f32 floorY;
    f32 ceilingY;
    Vec3 localOfs;
    u8 padD3C[0xD58 - 0xD3C];
    s16 wobbleTimer;
} OffsetView;


#ifdef VERSION_F2
#define D_00239E5C D_2492F8
#endif

extern f32 D_00239E5C;
