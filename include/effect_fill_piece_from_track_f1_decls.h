/* FILE 1 ONLY | include > effect_fill_piece_from_track_f1_decls.h */
#ifndef EFFECT_FILL_PIECE_FROM_TRACK_F1_DECLS_H
#define EFFECT_FILL_PIECE_FROM_TRACK_F1_DECLS_H

#include "common.h"
#include "effect_child_pose.h"
#include "game_types.h"
#include "vu0.h"

/* A piece the effect draws. */
typedef struct {
    u8 pad0[0xC];
    f32 color[3];           /* 0x0C */
    u8 pad18[0x24 - 0x18];
    f32 pos[3];             /* 0x24 */
    PieceAngles angle;          /* 0x30 */
    Vec3 scale;             /* 0x38 */
} EffectPiece;

s32 Effect_FillPieceFromTrack(JointProgram *p, EffectPiece *piece, s32 index);

#endif
