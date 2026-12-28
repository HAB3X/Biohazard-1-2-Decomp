// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > actor_start_whole_model_motion_f2.c */
/* Starting a motion on a whole model, in File 2. File 1's copy is actor_start_whole_model_motion_f1.c. */

#include "common.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "actor_start_whole_model_motion_f2.h"
#include "enums/actor_type.h"

/* Starts motion on the whole model of o (one layer) from frame start, blended in over blend frames. The motion's own
   number comes from ids, 200 to every hundred motions; when it is 0 nothing happens. The move the motion gives the
   actor starts again at nothing, and the root bone's first move is taken off the bone and kept. Last, the layer gets
   the motion's length, the frame it loops back to (not below 0) and whether it loops.
   blend below 0 blends over as many frames, with flag 0x10 set besides flag 8 (blending in); what 0x10 changes is not
   known here.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Actor_StartWholeModelMotion(DrawObjFull *o, u16 *ids, s32 motion, f32 start, f32 blend) {
    ModelMotion **m = (ModelMotion **)o->model;
    ActorMotionTrack *l = (ActorMotionTrack *)o->motionTracks;
    RootMotion *r = (RootMotion *)o;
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
    r->savedMove.x = 0.0f;
    r->savedMove.y = 0.0f;
    r->savedMove.z = 0.0f;
    r->move.x = 0.0f;
    r->move.y = 0.0f;
    r->move.z = 0.0f;
    if (blend) {
        if (blend < 0.0f) {
            l->flags |= 0x10;
            blend = flAbs(blend);
            l->blendFrames = blend;
        }
        l->flags |= 8;
        l->blendStep = 1.0f / (1.0f + blend);
        l->blendPos = 0.0f;
        /* match: both are nothing here; without the copy the function is six instructions shorter. */
        r->savedMove = r->move;
    }
    id = (u16)id;
    bind_motion_offsets_to_nodes((*m)->anim, id);
    sample_whole_node_tree_tail_adapter((*m)->anim, start);
    if (start == 0.0f) {
        r->delta.x = 0.0f;
        r->delta.y = 0.0f;
        r->delta.z = 0.0f;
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
        flCalcTransVelocity(start - speed * scale, start, &r->move.x, (FlBone *)(*m)->root);
        r->delta = (*m)->root->delta;
        (*m)->root->delta.x = 0.0f;
        (*m)->root->delta.y = 0.0f;
        (*m)->root->delta.z = 0.0f;
    }
    l->length = flGetMotionSetTime(id);
    l->loops = flGetMotionSetLoopInfo(id, &l->loopFrame);
    if (l->loopFrame < 0.0f) {
        l->loopFrame = 0.0f;
    }
}
