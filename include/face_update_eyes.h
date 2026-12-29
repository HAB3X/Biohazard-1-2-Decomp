/* BOTH GAMES | include > face_update_eyes.h */
#ifndef FACE_UPDATE_EYES_H
#define FACE_UPDATE_EYES_H

#include "ver.h"
#include "object.h"
#include "model.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "player_decls.h"
#include "game_player_decls.h"
#include "grabbed.h"
#include "hit_shapes.h"

/* How far one bone of an eye still swings after the head (it fades). */
typedef struct {
    Vec3 at;
    u8 unkC[0x24 - 0xC];
} EyeDrift;

/* The two bones of an eye. */
typedef struct {
    EyeDrift bone[2];
} EyeDriftPair;

/* A character, as far as its eyes' swing; the next eye's is one pair on. */
typedef struct {
    u8 unk0[CHR_VER(0xE58, 0xE68)];
    EyeDrift drift[2];
} EyeDrifts;

f32 flArcTan2(f32 y, f32 x);
f32 Math_SafeSqrt(f32 x);


#endif
