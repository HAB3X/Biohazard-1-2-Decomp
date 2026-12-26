// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_follow_then_fall_off_f2.c */
/* An effect of File 2 that hangs on its owner and falls off. */

#include "common.h"
#include "effect_follow_then_fall_off_f2.h"

/* Starts after five frames, hangs on its owner while that one is there, then falls off, and frees itself.
   File 2 only. */
void Effect_FollowThenFallOff(Obj250L *e) {
    Vec3 out;
    Vec3 near;
    SampledXform x;
    SampledXform y;
    s32 i;
    Thing *owner = (Thing *)e->target;
    FollowParts *tab;
    ChildXform *p;

    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->visible = 0;
        e->unk1F8 = ((s32 *)e->unk1F4)[6];
        e->timer0 = 5;
        e->timer3 = 10;
    case 1:
        switch (e->act[1]) {
        case 0:
            if (--e->timer0 >= 0) {
                break;
            }
            e->timer0 = 0;
            e->visible = 1;
            e->act[1]++;
            e->pos.x = e->ofs[0];
            e->pos.y = e->ofs[1];
            e->pos.z = e->ofs[2];
        case 1:
            if (--e->timer3 < 0) {
                e->act[1]++;
            }
            goto place;
        case 3:
            if (e->timer1 < 0) {
                Effect_ReleaseParts(e);
                Effect_Free(e);
                break;
            }
        place:
            tab = (FollowParts *)&e->partIds;
            e->timer1--;
            for (i = 0; i < e->nparts; i++) {
                p = tab->parts[i];
                if (tab != NULL) {
                    x.trans.x = x.trans.y = x.trans.z = 0.0f;
                    x.scale.x = x.scale.y = x.scale.z = 1.0f;
                    x.rot.x = x.rot.y = x.rot.z = 0;
                    Effect_SampleTrackPose(e, &x, e->unk206, tab->ids[i] - 1);
                    Eff_SamplePieceChannels(e, (PieceScalePart *)p);
                    if (e->mtx != NULL) {
                        x.trans.x += (*(f32 *)&e->unkC0[0xD8 - 0xC0]);
                        x.trans.y = owner->pos[1];
                        x.trans.z += (*(f32 *)&e->unkC0[0xE0 - 0xC0]);
                        flvecApplyMat33(&out, &x.trans, e->mtx);
                    } else {
                        out.x = x.trans.x + (*(f32 *)&e->unkC0[0xD8 - 0xC0]);
                        out.y = (f32)x.trans.y + (*(f32 *)&e->unkC0[0xDC - 0xC0]);
                        out.z = (f32)x.trans.z + (*(f32 *)&e->unkC0[0xE0 - 0xC0]);
                    }
                    p->pos[0] = e->ofs[0] + out.x;
                    p->pos[1] = 40.0f + (e->ofs[1] + out.y);
                    p->pos[2] = e->ofs[2] + out.z;
                    p->rot = x.rot;
                    p->scale = x.scale;
                    p->origin[0] = p->origin[1] = p->origin[2] = 1.0f;
                    p->unk20 = 0;
                    p->unk1C = 0;
                }
            }
            e->timer2 += 2;
            break;
        case 2:
            tab = (FollowParts *)&e->partIds;
            if (owner->active == 0) {
                e->act[1]++;
                (*(f32 *)&e->unkC0[0xD0 - 0xC0]) = 0.0f;
                (*(f32 *)&e->unkC0[0xDC - 0xC0]) = 0.0f;
                Eff_StepBoneFollow65Children(e);
                goto place;
            }
            for (i = 0; i < e->nparts; i++) {
                p = tab->parts[i];
                y.trans.x = y.trans.y = y.trans.z = 0.0f;
                y.scale.x = y.scale.y = y.scale.z = 1.0f;
                y.rot.x = y.rot.y = y.rot.z = 0;
                Effect_SampleTrackPose(e, &y, e->unk206, tab->ids[i] - 1);
                Eff_SamplePieceChannels(e, (PieceScalePart *)p);
                if (e->mtx != NULL) {
                    y.trans.x += (*(f32 *)&e->unkC0[0xD8 - 0xC0]);
                    y.trans.y = owner->pos[1];
                    y.trans.z += (*(f32 *)&e->unkC0[0xE0 - 0xC0]);
                    flvecApplyMat33(&near, &y.trans, e->mtx);
                } else {
                    near.x = y.trans.x + (*(f32 *)&e->unkC0[0xD8 - 0xC0]);
                    near.y = (f32)y.trans.y + (*(f32 *)&e->unkC0[0xDC - 0xC0]);
                    near.z = (f32)y.trans.z + (*(f32 *)&e->unkC0[0xE0 - 0xC0]);
                }
                p->pos[0] = e->ofs[0] + near.x;
                p->pos[1] = e->ofs[1] + near.y;
                p->pos[2] = e->ofs[2] + near.z;
                Effect_PushPartTowardCamera(e, (EffectPart *)p, 15.0f);
            }
            e->timer2 += 2;
            break;
        }
        break;
    }
}
