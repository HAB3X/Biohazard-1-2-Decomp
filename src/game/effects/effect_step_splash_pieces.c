// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > effects > effect_step_splash_pieces.c */
/* The pieces of a splash that fly from what makes it.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "effect_step_splash_pieces.h"

/* Moves the pieces of a splash one frame: they follow their maker for the first 24 frames, then fly on from where it
   was; the second piece starts a splash on the floor. When its time is over the effect is hidden.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Effect_StepSplashPieces(Obj250L *e) {
    SplashPieceSet *set;
    s32 id;
    SplashPiece *p;
    f32 *m;
    s32 i;
    f32 at[3];
    Mat44 own;
    PieceSplash *s = (PieceSplash *)e;

    s->left -= 2;
    if (s->left >= 0) {
        m = s->from;
        set = &s->set;
        if (s->frame >= 24) {
            flmatInit(&own);
            m = (f32 *)&own;
            *(Vec3 *)own.m[0] = s->x;
            *(Vec3 *)own.m[1] = s->y;
            *(Vec3 *)own.m[2] = s->z;
            *(Vec3 *)own.m[3] = s->at;
        } else {
            s->x = *(Vec3 *)((Mat44 *)m)->m[0];
            s->y = *(Vec3 *)((Mat44 *)m)->m[1];
            s->z = *(Vec3 *)((Mat44 *)m)->m[2];
            s->at = *(Vec3 *)((Mat44 *)m)->m[3];
        }
        flvecApplyMat33(at, s->ofs, m);
        for (i = 0; i < s->count; i++) {
            SampledXform x;

            p = set->piece[i];
            id = set->id[i];
            if (i == 1) {
                s->mid = *(Vec3 *)p->pos;
            }
            if (id && p) {
                x.trans.z = 0.0f;
                x.trans.y = 0.0f;
                x.trans.x = 0.0f;
                x.scale.z = 1.0f;
                x.scale.y = 1.0f;
                x.scale.x = 1.0f;
                x.rot.x = x.rot.y = x.rot.z = 0;
                Effect_SampleTrackPose(e, &x, e->unk206, id - 1);
                Eff_SamplePieceChannels(e, (PieceScalePart *)p);
                p->pos[0] = at[0] + x.trans.x + m[12];
                p->pos[1] = at[1] + x.trans.y + m[13];
                p->pos[2] = at[2] + x.trans.z + m[14];
                p->rot[0] = x.rot.x;
                p->rot[1] = x.rot.y;
                if (!(p->flags & 0x800)) {
                    p->rot[1] += s->yaw;
                }
                p->rot[2] = x.rot.z;
                p->scale = x.scale;
                p->color[0] = p->color[1] = p->color[2] = 1.0f;
                p->unk20 = 0;
                p->unk1C = 0;
                s->shown[i] = 1;
            } else {
                s->shown[i] = 0;
            }
            if (i == 1) {
                Effect_StartSplashOnFloorHit(e, p->pos);
            }
        }
        s->frame += 2;
    } else {
        s->visible = 0;
        s->act[0] = 2;
    }
}
