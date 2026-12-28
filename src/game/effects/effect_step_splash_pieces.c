// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > effects > effect_step_splash_pieces.c */
/* The pieces of a splash that fly from what makes it.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "effect_step_splash_pieces.h"

enum {
    FOLLOW_TIME = 24,       /* sixtieths of a second */
    PIECE_THAT_SPLASHES = 1
};

/* Moves the pieces of a splash one frame. For its first 24 sixtieths of a second (12 frames) they follow their maker,
   then they fly on from where it was. The second piece starts a splash where it meets the floor. When its time is over
   the effect is hidden.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Effect_StepSplashPieces(Obj250L *e) {
    SplashPieceSet *set;
    s32 id;
    ChildXform *p;
    Mat44 *m;
    s32 i;
    Vec3 at;
    Mat44 own;
    PieceSplash *s = (PieceSplash *)e;

    s->left -= 2;
    if (s->left >= 0) {
        m = s->from;
        set = &s->set;
        if (s->frame >= FOLLOW_TIME) {
            flmatInit(&own);
            m = &own;
            *(Vec3 *)own.m[0] = s->x;
            *(Vec3 *)own.m[1] = s->y;
            *(Vec3 *)own.m[2] = s->z;
            *(Vec3 *)own.m[3] = s->at;
        } else {
            s->x = *(Vec3 *)m->m[0];
            s->y = *(Vec3 *)m->m[1];
            s->z = *(Vec3 *)m->m[2];
            s->at = *(Vec3 *)m->m[3];
        }
        flvecApplyMat33(&at, s->ofs, m);
        for (i = 0; i < s->count; i++) {
            SampledXform x;

            p = set->piece[i];
            id = set->id[i];
            /* @bug: the second piece is read before the test that it could be made, here and at the end of the loop. */
            if (i == PIECE_THAT_SPLASHES) {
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
                p->pos[0] = at.x + x.trans.x + m->m[3][0];
                p->pos[1] = at.y + x.trans.y + m->m[3][1];
                p->pos[2] = at.z + x.trans.z + m->m[3][2];
                p->rot.x = x.rot.x;
                p->rot.y = x.rot.y;
                if (!(p->flags & EFFECT_PART_FACES_CAMERA)) {
                    p->rot.y += s->yaw;
                }
                p->rot.z = x.rot.z;
                p->scale = x.scale;
                p->colour[0] = p->colour[1] = p->colour[2] = 1.0f;
                p->slide[1] = 0;
                p->slide[0] = 0;
                s->shown[i] = 1;
            } else {
                s->shown[i] = 0;
            }
            if (i == PIECE_THAT_SPLASHES) {
                Effect_StartSplashOnFloorHit(e, p->pos);
            }
        }
        s->frame += 2;
    } else {
        s->visible = 0;
        s->act[0] = 2;
    }
}
