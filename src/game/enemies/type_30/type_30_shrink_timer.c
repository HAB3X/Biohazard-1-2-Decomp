/* BOTH GAMES | game > enemies > type 30 > type_30_shrink_timer.c */
/* Enemy type 30, not identified. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "vu0.h"
#include "enemy_ai.h"
#include "gamedecl.h"
#include "giant_spider_decls.h"
#include "game_enemies_type_30_file_types.h"
#include "game_enemies_type_30_decls.h"

/* The pose and action an enemy glides to (as Thing has them for File 1). */
typedef struct {
    u8 pad0[VER(0xCA4, 0xCBC)];
    f32 savedPos[3];    /* 0xCA4 */
    f32 delta[3];       /* 0xCB0 */
    s16 count;          /* 0xCBC */
    s16 savedYaw;       /* 0xCBE */
    s16 turn;           /* 0xCC0 */
    u8 saved[4];        /* 0xCC2 */
    s16 savedC;         /* 0xCC6 */
    s16 savedE;         /* 0xCC8 */
    u8 flag;            /* 0xCCA */
} ActorLerp;
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void set_action_and_step_keeping_previous(Thing *t, s32 a, s32 b);
void switch_motion_with_action_blend(Thing *t, s32 a);

void Enemy30_SetStepTimers(Thing *t);

/* The members of an oscillating-turn actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0x10];
    s16 timer;
    u8 pad12[0x9A - 0x12];
    s16 bias;
    u8 pad9C[VER(0xC37, 0xC55) - 0x9C];
    u8 swing;
} ShrinkTurnView;

/* File 1 only. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: an identity inline, for the
   operand order of one address sum. File 2 only.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 IdS32(s32 v) {
    return v;
}

/* Glides an enemy to the pose another player sent over 20 frames, walking with motion 3 (4 when it is more than 200
   away), then takes over the action and timers sent with it.
   File 1 only. */
void Enemy30_GlideToSentPose(Thing *t) {
    ActorLerp *l = (ActorLerp *)t;

    t->moveFlags = 5;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        l->count = 0x14;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
            switch_motion_with_action_blend(t, 4);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        } else {
            switch_motion_with_action_blend(t, 3);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, l->delta, t->pos);
        t->rot[1] = t->rot[1] + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)l->savedPos;
            t->rot[1] = l->savedYaw;
            t->act[0] = l->saved[0];
            t->act[1] = l->saved[1];
            t->act[2] = l->saved[2];
            t->act[3] = l->saved[3];
            *(s16 *)t->unkC = l->savedC;
            t->timer1 = l->savedE;
        }
        break;
    }
}

/* Shrinks a dead enemy away over a second (its height scale runs to 0), then moves it to action 5.
   Both games. */
void tick_shrink_timer(Thing *t) {
    s16 frames;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->hp = 0; /* no health left */
        frames = 60 / gFrameStep;
        t->timer3 = frames;
        t->timer1 = frames;
        break;
    case 1:
        if (--t->timer1 <= 0) {
            set_action_and_step_keeping_previous(t, 5, 0);
        } else {
            t->scale[1] = (f32)t->timer1 / (f32)t->timer3;
        }
        break;
    }
}

/* As tick_shrink_timer, without clearing its health.
   Both games. */
void tick_fade_timer(Thing *t) {
    s16 frames;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        frames = 60 / gFrameStep;
        t->timer3 = frames;
        t->timer1 = frames;
        break;
    case 1:
        if (--t->timer1 <= 0) {
            set_action_and_step_keeping_previous(t, 5, 0);
        } else {
            t->scale[1] = (f32)t->timer1 / (f32)t->timer3;
        }
        break;
    }
}

/* An enemy hidden without health until its state byte is set again; when its timer then ends it goes for a target
   within 250 or stands.
   File 1 only. */
void Enemy30_ComeBack(Thing *t) {
    DrawObjFull *target = t->target;

    if (target != NULL) {
        t->noFloor = 1; /* it is not put on the floor */
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        t->enemyFlags |= 0x301;
        switch (t->act[1]) {
        case 0:
            t->act[1]++;
            t->visible = 0; /* not drawn */
            t->hp = 0; /* no health left */
            Enemy_ForgetTargets(t);
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
            gEnemySets[t->set].hiddenStep = 0;
            Enemy_SendChangedMessage(t, 0x32);
            break;
        case 1:
            if (FIELD(t, u8, VER(0xC2B, 0xC48)) != 0) {
                t->act[1]++;
            }
            break;
        case 2:
            if (--t->timer1 < 0) {
                if (Enemy_PickTarget(t, 0xFA) != 0 && target != NULL && !(target->status & 0x2000000)) {
                    set_action_and_step_keeping_previous(t, 2, 2);
                } else {
                    set_action_and_step_keeping_previous(t, 1, 0);
                }
            }
            break;
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/type_30/enemy30_actions_f2.c. */
/* Remembers the current action, picks the next step (a table entry, or 1 or 3 in step 2), and restarts the action.
   File 1 only. */
void pick_random_step(Thing *t) {
    Bytes4 steps = D_0023AB38;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
#ifdef VERSION_F2
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[1] == 2) {
        if (random_number(1) & 1) {
            t->act[1] = 1;
        } else {
            t->act[1] = 3;
        }
    } else {
        t->act[1] = steps.v[random_number(1) & 3];
    }
    Enemy30_SetStepTimers(t);
#else
    if (t->act[1] == 2) {
        if (random_number(1) & 1) {
            t->nextStep = 1;
        } else {
            t->nextStep = 3;
        }
    } else {
        t->nextStep = steps.v[random_number(1) & 3];
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    t->act[2] = 0;
    t->act[3] = 0;
    Enemy30_SetStepTimers(t);
#endif
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* NOT USED BY FILE 2: its own is in game/enemies/type_30/enemy30_actions_f2.c. */
/* Turns the actor towards a yaw relative to its heading, with a bias that swings to the other side every two seconds;
   the step of both follows from the limit.
   File 1 only. */
void update_swinging_turn(DrawObjFull *o, s32 yaw, s32 limit) {
    ShrinkTurnView *v = (ShrinkTurnView *)o;
    s16 step;
    s16 target;
    s32 count;

    step = (s16)limit / 120 * gFrameStep - 1;
    count = v->timer - 1;
    v->timer = count;
    if ((s16)count < 0) {
        v->swing ^= 1;
        v->timer = 120 / gFrameStep;
    }
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the identity inline
       makes the heading load after the yaw offset. */
    target = (s16)yaw + IdS32(o->rot[1]);
    v->bias += (v->swing & 1) ? step : -step;
    o->rot[1] += S16_ClampAbs(target + v->bias - o->rot[1], step);
}
