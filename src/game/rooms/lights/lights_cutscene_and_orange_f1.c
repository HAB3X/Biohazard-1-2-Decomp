/* FILE 1 ONLY | game > rooms > lights > lights_cutscene_and_orange_f1.c */
/* Room lighting and fog. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "item.h"
#include "message.h"
#include "collection_f2.h"
#include "engine_maths_decls.h"
#include "game_rooms_lights_f1_decls.h"



/* A cutscene light's key record, and the block of values its light work starts from (0x34 bytes). */
typedef struct {
    u8 pad0[0x1 - 0x0];
    u8 unk1;                /* 0x1 */
    u16 time;               /* 0x2 */
    s16 flags;              /* 0x4 */
    s16 list;               /* 0x6 */
    Vec3 pos;               /* 0x8 */
    Vec3 unk14;             /* 0x14 */
    f32 unk20;              /* 0x20 */
    u8 colorA[3];           /* 0x24 */
    u8 pad27[0x28 - 0x27];
    u8 colorB[3];           /* 0x28 */
    u8 pad2B[0x2C - 0x2B];
    f32 unk2C;              /* 0x2C */
} LightKey;

typedef struct {
    f32 colorA[4];
    f32 colorB[4];
    f32 pos[3];
    f32 unk2C;
    f32 unk20;
} LightStart;


/* The light work: the floor class and kind, then the block of values (see LightStart). */
typedef struct {
    u8 unk0;
    u8 floorClass;      /* 0x01 */
    u8 kind;            /* 0x02: 2 mirrors the block into D_0023BF58's work */
    u8 unk3;
    LightStart v;       /* 0x04 */
} LightWork;


/* Moves a cutscene light's work on by one frame: between its key and the next one (position by a curve, colours,
   radius and the last value in even steps), or fixed to the key when it is the last.
   File 1 only. */
