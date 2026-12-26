// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > actor_start_whole_model_motion_f2.c */
/* How File 2 starts a motion on a whole model. */

#include "common.h"
#include "actor_start_whole_model_motion_f2.h"

/* Starts a motion on the whole model at frame `start`, blended in over `blend` frames.
   File 2 only. */
void Actor_StartWholeModelMotion(DrawObjFull *o, u16 *ids, s32 motion, f32 start, f32 blend) {
    WholeMotion **m = (WholeMotion **)o->model;
    ActorMotionTrack *l = (ActorMotionTrack *)o->motionTracks;
    RootMotionView *r = (RootMotionView *)o;
    f32 speed;
    f32 scale;
    u32 id;

    id = ids[motion / 100 * 200 + motion % 100];
    if (id == 0) {
        return;
    }
    l->motion = motion;
    l->start = start;
    if (gOptions.halfRate) {
        speed = 2.0f;
    } else {
        speed = 1.0f;
    }
    blend /= speed;
    l->blendFrames = blend;
    l->flags &= ~8;
    r->v[2].x = 0.0f;
    r->v[2].y = 0.0f;
    r->v[2].z = 0.0f;
    r->v[0].x = 0.0f;
    r->v[0].y = 0.0f;
    r->v[0].z = 0.0f;
    if (blend) {
        if (blend < 0.0f) {
            l->flags |= 0x10;
            blend = flAbs(blend);
            l->blendFrames = blend;
        }
        l->flags |= 8;
        l->blendStep = 1.0f / (1.0f + blend);
        l->blendPos = 0.0f;
        r->v[2] = r->v[0];
    }
    id = (u16)id;
    bind_motion_offsets_to_nodes((*m)->anim, id);
    sample_whole_node_tree_tail_adapter((*m)->anim, start);
    if (start == 0.0f) {
        r->v[3].x = 0.0f;
        r->v[3].y = 0.0f;
        r->v[3].z = 0.0f;
        consume_model_root_translation_delta(o, *m);
    } else {
        switch (o->type) {
        case ACTOR_TYPE_PLAYER:
        case ACTOR_TYPE_NPC:
            scale = o->motionSpeed;
            break;
        default:
            scale = 1.0f;
        }
        flCalcTransVelocity(start - speed * scale, start, &r->v[0].x, (FlBone *)(*m)->root);
        r->v[3] = (*m)->root->delta;
        (*m)->root->delta.x = 0.0f;
        (*m)->root->delta.y = 0.0f;
        (*m)->root->delta.z = 0.0f;
    }
    l->unk4 = flGetMotionSetTime(id);
    l->unkC = flGetMotionSetLoopInfo(id, &l->unk8);
    if (l->unk8 < 0.0f) {
        l->unk8 = 0.0f;
    }
}
