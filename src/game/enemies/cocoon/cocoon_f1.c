/* FILE 1 ONLY | game > enemies > cocoon > cocoon_f1.c */
/* Moth cocoon holding a victim (type 38). */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "item.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"
#include "enemy.h"
#include "room.h"
#include "savedtarget.h"
#include "alpha_hunter_actions.h"
#include "enemy_update.h"
#include "actor_step.h"
#include "game_enemies_cocoon_decls.h"

typedef struct {
    void (*fn[5])(DrawObjFull *o);
} StateTable;
extern StateTable D_006D57B0;
void Cocoon_OpenAfterDelay(DrawObjFull *o);

void Cocoon_PlayAndFade(DrawObjFull *o);
void Cocoon_ShowOpenedParts(DrawObjFull *o);

/* The cocoon's frame: runs its action from D_006D57B0 (0 set-up, 1 its event, 3 fading out, 4 hidden).
   File 1 only. */
void Cocoon_Update(DrawObjFull *o) {
    StateTable states = D_006D57B0;

    states.fn[o->act[0]](o);
}

/* Sets the cocoon up in action 1, waiting for its event; hidden and in action 4 when its enemy set says the event
   has already run (or event flag 0x10000000 is set).
   File 1 only. */
void Cocoon_Init(Thing *t) {
    t->act[0] = 1;
    t->visible = 1; /* drawn */
    t->moveFlags = 0x13;
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x1301;
    t->hitShape = NULL;
    *(s16 *)t->unkC = 0x1E;
    t->timer1 = D_0023A7E8;
    t->timer3 = 0x2328;
    if (gWorldState.flagBanks[6][0] & 0x10000000) {
        gEnemySets[t->set].posture = 1;
    }
    if (gEnemySets[t->set].posture == 1) {
        t->visible = 0; /* not drawn */
        t->act[0] = 4;
    }
}

/* Action 1: in step 0 follows the actor of its event (follow_linked_sequence_actor); in step 1 opens after a wait
   and fades out.
   File 1 only. */
void Cocoon_RunEventAction(DrawObjFull *o) {
    if (o->act[1] == 0) {
        follow_linked_sequence_actor(o);
    } else {
        Cocoon_OpenAfterDelay(o);
    }
}

/* Plays and fades the cocoon and, when its wait runs out, swaps in the opened cocoon's parts.
   File 1 only. */
void Cocoon_OpenAfterDelay(DrawObjFull *o) {
    Cocoon_PlayAndFade(o);
    if (o->act[2] == 0) {
        if (--o->timer2 < 0) {
            Cocoon_ShowOpenedParts(o);
            o->act[2] = 1;
        }
    }
}

/* Plays the cocoon's motion and moves it to action 3 when it ends; past the frame in timer1 the colour fades out
   evenly and the cocoon hides once its alpha runs out.
   File 1 only. */
void Cocoon_PlayAndFade(DrawObjFull *o) {
    s32 step;
    u8 alpha;

    if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
        o->act[0] = 3;
    }
    if (o->unk1E4 > (f32)o->timer1) {
        step = 0xFF / ((D_0023A7EC - D_0023A7E8) / 2);
        if (o->color[3] < step) {
            o->visible = 0; /* not drawn */
            return;
        }
        o->color[3] -= step;
        alpha = o->color[3];
        o->color[2] = alpha;
        o->color[1] = alpha;
        o->color[0] = alpha;
    }
}

/* Action 3: lowers the cocoon's colour by a fixed step each call and, once it is dark, hides it (action 4).
   File 1 only. */
void Cocoon_FadeOut(DrawObjFull *o) {
    s32 step = (D_0023A7EC - D_0023A7E8) / 2;
    s32 v = 0xFF / step;

    if (o->color[3] < v) {
        o->visible = 0; /* not drawn */
        o->act[0] = 4;
    } else {
        o->color[3] = o->color[3] - (u8)v;
        o->color[0] = o->color[1] = o->color[2] = o->color[3];
    }
}

/* Hides the actor.
   File 1 only. */
void Cocoon_Hide(DrawObjFull *o) {
    o->visible = 0; /* not drawn */
}

/* Starts a motion on all layers without a blend.
   File 1 only. */
void start_motion_tracks_with_zero_blend(void *t, s32 motion) {
    Enemy_StartMotion(t, motion, 0.0f, 0.0f);
}

/* Shows parts 3 to 5 of the model and hides 0, 1, 2 and 6: the cocoon as its event opens it.
   File 1 only. */
void Cocoon_ShowOpenedParts(DrawObjFull *o) {
    s32 i;

    for (i = 0; i < 7; i++) {
        o->unkF4[i] = ((1 << i) & 0x38) != 0;
    }
}
