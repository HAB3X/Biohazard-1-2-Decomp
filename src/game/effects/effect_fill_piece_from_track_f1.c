/* FILE 1 ONLY | game > effects > effect_fill_piece_from_track_f1.c */
/* How a piece of an effect follows the effect's track (File 1). */

#include "common.h"
#include "effect_fill_piece_from_track_f1_decls.h"

/* Fills one piece of an effect from the effect's track (the list of values the piece follows over time) at `index`
   (counted from 1; 0 or no piece: nothing, answers 0): its place (with the effect's own offset, turned with the
   effect when it rides on something), colour, angles and size. Unless the effect has mark 0x80, the piece is pulled
   20 game units toward the camera (Effect_PushPartTowardCamera), so it draws in front of what it sits on; with the
   mark it turns by the effect's spin instead. Answers 1 when it filled the piece. The effect steps call it each frame
   for each piece (func_005426E0 and Effect_TurnParts in not_sorted_yet.c).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Effect_FillPieceFromTrack(JointProgram *p, EffectPiece *piece, s32 index) {
    Vec3 offset;
    SampledXform ch;

    if (piece != NULL && index != 0) {
        ch.trans.x = ch.trans.y = ch.trans.z = 0.0f;
        ch.scale.x = ch.scale.y = ch.scale.z = 1.0f;
        ch.rot.x = ch.rot.y = ch.rot.z = 0;
        Effect_SampleTrackPose((Obj250L *)p, &ch, p->trackGroup, index - 1);
        Eff_SamplePieceChannels((Obj250L *)p, (PieceScalePart *)piece);
        Effect_SampleTextureOffsets((Obj250L *)p, (TextureOffsets *)piece, p->trackGroup, index - 1);
        if (p->matrix != NULL) {
            flvecApplyMat33(&offset, &ch.trans, p->matrix);
        } else {
            offset = ch.trans;
        }
        piece->pos[0] = p->pos[0] + offset.x;
        piece->pos[1] = p->pos[1] + offset.y;
        piece->pos[2] = p->pos[2] + offset.z;
        piece->color[0] = p->color[0];
        piece->color[1] = p->color[1];
        piece->color[2] = p->color[2];
        if (!(p->flags & 0x80)) {
            piece->pos[0] += p->camOffset[0];
            piece->pos[1] += p->camOffset[1];
            piece->pos[2] += p->camOffset[2];
            Effect_PushPartTowardCamera((Obj250L *)p, (EffectPart *)piece, 20.0f);
            piece->pos[0] -= p->camOffset[0];
            piece->pos[1] -= p->camOffset[1];
            piece->pos[2] -= p->camOffset[2];
        } else {
            ch.rot.z += p->spin;
        }
        piece->angle = ch.rot;
        piece->scale = ch.scale;
        return 1;
    }
    return 0;
}
