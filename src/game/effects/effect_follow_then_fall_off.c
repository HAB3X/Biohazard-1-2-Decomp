// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > effects > effect_follow_then_fall_off.c */
/* Effect 0x65, which hangs on another effect (its owner, started by Eff_SpawnBoneFollow65) and falls off when that one
   goes. What it looks like is not known. act[0] sets it up, then act[1] is its step (FOLLOW_STEP_*). */

#include "common.h"
#include "object.h"
#include "game.h"
#include "thing.h"
#include "effect_follow_then_fall_off_decls.h"


/* The every-frame update of effect 0x65: it shows after five frames, plays its first ten, then rides on its owner. When
   the owner is gone it starts the two effects of the fall (Eff_StepBoneFollow65Children), plays the rest of its motion
   and frees itself. timer0 is the wait, timer3 the ten frames, timer1 what is left of the motion and timer2 its frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_FollowThenFallOff(Obj250L *e) {
    /* match: the two part loops below have a set of locals each; sharing one set changes 28 instructions. */
    f32 out[4];
    f32 out2[4];
    SampledXform x;
    SampledXform x2;
    s32 i;
    Obj250L *owner;
    EffectPartTable *parts;
    ChildTrackPart *part;
    owner = e->target;

    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->visible = 0;
        e->unk1F8 = (s32)((PieceTrackSets *)e->unk1F4)->a;
        e->timer0 = 5;
        e->timer3 = 10;
        /* fall through */
    case 1:
        switch (e->act[1]) {
        case FOLLOW_STEP_WAIT:
            if (--e->timer0 >= 0) {
                break;
            }
            e->timer0 = 0;
            e->visible = 1;
            e->act[1]++;
            e->pos.x = e->ofs[0];
            e->pos.y = e->ofs[1];
            e->pos.z = e->ofs[2];
            /* fall through */
        case FOLLOW_STEP_APPEAR:
            if (--e->timer3 < 0) {
                e->act[1]++;
            }
            goto step_parts;
        case FOLLOW_STEP_FALL:
            if (e->timer1 < 0) {
                Effect_ReleaseParts((Obj250L *)e);
                Effect_Free((Obj250L *)e);
                break;
            }
        /* match: the other steps jump (goto) into this one copy of the part loop, as in the original; as a helper the
           code is 229 instructions longer. */
        step_parts:
            parts = (EffectPartTable *)e->partIds;
            e->timer1--;
            for (i = 0; i < e->nparts; i++) {
                part = parts->parts[i];
                /* match: the original tests the list, which is never NULL, and not the part; testing the part adds an
                   instruction, and no test changes 47. */
                if (parts != NULL) {
                    x.trans.x = x.trans.y = x.trans.z = 0.0f;
                    x.scale.x = x.scale.y = x.scale.z = 1.0f;
                    x.rot.x = x.rot.y = x.rot.z = 0;
                    Effect_SampleTrackPose(e, &x, e->unk206, parts->ids[i] - 1);
                    Eff_SamplePieceChannels(e, (PieceScalePart *)part);
                    if (e->mtx != NULL) {
                        x.trans.x += e->boneOfs[0];
                        x.trans.y = owner->pos.y;
                        x.trans.z += e->boneOfs[2];
                        flvecApplyMat33(out, &x.trans.x, (f32 *)e->mtx);
                    } else {
                        out[0] = x.trans.x + e->boneOfs[0];
                        out[1] = x.trans.y + e->boneOfs[1];
                        out[2] = x.trans.z + e->boneOfs[2];
                    }
                    part->pos[0] = e->ofs[0] + out[0];
                    part->pos[1] = FOLLOW_PART_LIFT + (e->ofs[1] + out[1]);
                    part->pos[2] = e->ofs[2] + out[2];
                    part->rot = x.rot;
                    part->scale = x.scale;
                    part->origin[0] = part->origin[1] = part->origin[2] = 1.0f;
                    part->clearA = part->clearB = 0;
                }
            }
            e->timer2 += 2;
            break;
        case FOLLOW_STEP_RIDE:
            parts = (EffectPartTable *)e->partIds;
            if (owner->active == 0) {
                e->act[1] = e->act[1] + 1;
                e->unkD0 = 0.0f;
                e->boneOfs[1] = 0.0f;
                Eff_StepBoneFollow65Children(e);
                goto step_parts;
            }
            for (i = 0; i < e->nparts; i++) {
                part = parts->parts[i];
                x2.trans.x = x2.trans.y = x2.trans.z = 0.0f;
                x2.scale.x = x2.scale.y = x2.scale.z = 1.0f;
                x2.rot.x = x2.rot.y = x2.rot.z = 0;
                Effect_SampleTrackPose(e, &x2, e->unk206, parts->ids[i] - 1);
                Eff_SamplePieceChannels(e, (PieceScalePart *)part);
                if (e->mtx != NULL) {
                    x2.trans.x += e->boneOfs[0];
                    x2.trans.y = owner->pos.y;
                    x2.trans.z += e->boneOfs[2];
                    flvecApplyMat33(out2, &x2.trans.x, (f32 *)e->mtx);
                } else {
                    out2[0] = x2.trans.x + e->boneOfs[0];
                    out2[1] = x2.trans.y + e->boneOfs[1];
                    out2[2] = x2.trans.z + e->boneOfs[2];
                }
                part->pos[0] = e->ofs[0] + out2[0];
                part->pos[1] = e->ofs[1] + out2[1];
                part->pos[2] = e->ofs[2] + out2[2];
                Effect_PushPartTowardCamera(e, (EffectPart *)part, FOLLOW_PUSH_TO_CAMERA);
            }
            e->timer2 += 2;
            break;
        }
        break;
    }
}
