/* BOTH GAMES | include > gamma_hunter_decls.h */
#ifndef GAMMA_HUNTER_DECLS_H
#define GAMMA_HUNTER_DECLS_H

#include "common.h"
#include "thing.h"
#include "game_enemies_gamma_hunter_types.h"

/* Its move each frame while it springs back into the water (0xD04), as the ambush step reads it. */
typedef struct {
    u8 pad0[0x115];
    u8 bits;            /* 0x115: bit 0 */
    u8 pad116[VER(0xB1E, 0xB36) - VER(0x116, 0x116)];
    u8 canGrab;         /* 0xB1E (File 2: 0xB36) */
    u8 padB1F[0xD04 - 0xB1F];
    f32 step[3];        /* 0xD04 */
} GammaAmbushView;

/* How far its lunge reaches, by frame rate (D_0023A838; 8-aligned in the data, so it is copied as one doubleword). */
typedef struct {
    f32 v[2];
} GammaReach __attribute__((aligned(8)));

extern Vec3 D_006D6310;

extern GammaReach D_0023A838;

extern f32 kTwoPi;

extern Vec3 D_006D6320;

s32 Grid_ShortenSegment(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);

s16 Geom_HeadingTo(f32 *from, f32 *to);

#endif
