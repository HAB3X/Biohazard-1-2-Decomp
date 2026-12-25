/* FILE 2 ONLY | game > player > player_41_f2.c */
/* Player. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "actor_f2.h"
#include "thing.h"
#include "job.h"
#include "options.h"
#include "vu0.h"
#include "game_types.h"
#include "actor_step.h"
#include "prompt_wait_step.h"
#include "game_player_f2_decls.h"
#include "engine_drawing_decls.h"
#include "player_41_f2_decls.h"

void Actor_SetTrackRestartMarks(ActorF2 *o);
s8 Actor_AdvanceMotionTracks(ActorF2 *o, f32 speed);
void Scissortail_StartMotion(ActorF2 *o, s32 id);

/* Moves the actor to its saved position and heading over 20 frames, playing motion 9 (far) or 8 (near), then puts its
   saved action back.
   File 2 only. */
void Enemy_SlideToSavedPos(ActorF2 *o) {
    o->moveFlags = 5;
    o->unkC9E = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkCD4 = 0x14;
        o->unkCC8[0] /= o->unkCD4;
        o->unkCC8[1] /= o->unkCD4;
        o->unkCC8[2] /= o->unkCD4;
        o->unkCD8 /= o->unkCD4;
        if (o->unkCE2 != 0) {
            Scissortail_StartMotion(o, 9);
            Actor_SetTrackRestartMarks(o);
        } else {
            Scissortail_StartMotion(o, 8);
            Actor_SetTrackRestartMarks(o);
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f);
        Vec3_Add(o->pos, o->unkCC8, o->pos);
        o->rot[1] = o->rot[1] + o->unkCD8;
        if (--o->unkCD4 <= 0) {
            *(Vec3 *)o->pos = *(Vec3 *)o->unkCBC;
            o->rot[1] = o->unkCD6;
            o->act[0] = o->unkCDA[0];
            o->act[1] = o->unkCDA[1];
            o->act[2] = o->unkCDA[2];
            o->act[3] = o->unkCDA[3];
            o->timer0 = o->unkCDE;
            o->timer1 = o->unkCE0;
        }
        break;
    }
}

/* When the actor's saved action is 1 and its step one of those listed, works out the way and the turn back to the
   saved position; returns 1 when it is between 10 and 500 units away.
   File 2 only. */
s32 func_0065B580(Thing *t) {
    SavedPlace *v = (SavedPlace *)t;
    s32 r = 0;
    f32 d;

    if (v->unkCC2[0] == 1) {
        switch (v->unkCC2[1]) {
        case 0:
        case 1:
        case 3:
        case 5:
        case 6:
        case 8:
        case 9:
        case 11:
        case 12:
        case 13:
            Vec3_Sub(&v->unkCB0, &v->unkCA4, (Vec3 *)t->pos);
            d = flvecCalcLength(&v->unkCB0);
            v->unkCC0 = v->unkCBE - t->rot[1];
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                v->unkCCA = 0;
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* Applies the pending deltas of a variant E actor: builds its matrix from its three angles (the turn-angle builder
   unless its first state byte is 2), moves the position by the local delta turned by the matrix plus the world delta,
   clears both deltas and writes the new position into the matrix.
   File 2 only. */
void Actor_ApplyPush(DrawObjFull *o) {
    f32 moved[3];
    Mat44 *m = (Mat44 *)o->unk50;

    flmatInit(m->m[0]);
    if (o->act[0] == 2) {
        Mtx_RotAngles(o->rot[0], o->rot[1], o->rot[2], m);
    } else {
        Actor_BuildRotationFromTurns(o->rot[0], o->rot[1], o->rot[2], m);
    }
    flvecApplyMat33(moved, o->pushLocal, m->m[0]);
    o->pos[0] += moved[0] + o->pushWorld[0];
    o->pos[1] += moved[1] + o->pushWorld[1];
    o->pos[2] += moved[2] + o->pushWorld[2];
    o->pushLocal[0] = o->pushLocal[1] = o->pushLocal[2] = 0;
    o->pushWorld[0] = o->pushWorld[1] = o->pushWorld[2] = 0.0f;
    m->m[3][0] = o->pos[0];
    m->m[3][1] = o->pos[1];
    m->m[3][2] = o->pos[2];
}

/* Traces a segment of `length` forward from a variant E actor's position, turned by its pitch and its heading plus
   yawOffset, against the room; when it hits, returns 1 with the surface normal in `normal` and the hit point in `hit`.
   File 2 only. */
s32 Actor_ProbeForward(DrawObjFull *o, f32 *normal, f32 *hit, s16 yawOffset, f32 length) {
    s32 kind;
    f32 point[3];
    f32 forward[3];
    f32 end[3];
    Mat44 m;
    s16 pitch = o->rot[0];
    s16 yaw = o->rot[1] + yawOffset;

    forward[2] = length;
    forward[1] = 0;
    forward[0] = 0;
    flmatInit(m.m[0]);
    Mtx_RotAngles((s16)pitch, (s16)yaw, 0, &m);
    flvecApplyMat33(end, forward, m.m[0]);
    Vec3_Add(end, end, o->pos);
    if (Grid_ShortenSegment(o->pos, end, point,
            forward, 0x20FFFF, 0, &kind) != 0) {
        *(Vec3 *)normal = *(Vec3 *)forward;
        *(Vec3 *)hit = *(Vec3 *)point;
        return 1;
    }
    return 0;
}

/* A task that sinks an effect: after `delay` frames it finds the effect of kind `id` and moves it down by -200 / 60 a
   frame for 60 frames, then ends. A delay of 0xFF puts the effect at -200 at once and ends.
   File 2 only. */
void func_006F7F80(void *task) {
    SinkTask *t = task;
    Obj250L *fx;

    if (t->delay == 0xFF) {
        fx = Effect_FindByKind(t->id);
        if (fx != NULL) {
            fx->pos.y = fx->ofs[1] = -200.0f;
        }
        Task_Free(t);
        return;
    }
    if (t->state == 0) {
        if (t->delay != 0) {
            t->delay--;
            return;
        }
        t->state = 1;
        t->timer = 60;
        t->speed = D_24923C;
        t->fx = Effect_FindByKind(t->id);
    }
    if (t->fx != NULL) {
        t->fx->pos.y += t->speed;
    }
    if (--t->timer < 0) {
        Task_Free(t);
    }
}

/* Job: goes on to state 3, keeping the state it was in as its step, while the character has flag 0x40 of unkBA4 (a
   partner also has to be in room unk22); otherwise clears its two player flags and ends.
   File 2 only. */
void Job_WaitForActor(Job *j, DrawObjFull *a) {
    if ((a->isNpc == 0 || a->room == gOptions.nextRoom) && D_0048BF50[0] == 0 && (a->flags & 0x40)) {
        j->step = j->unk3;
        j->unk3 = 3;
        return;
    }
    PlayerFlag_Put(j->args[0], 0, j->player);
    PlayerFlag_Put(j->args[1], 0, j->player);
    Job_Clear(j);
}

/* Job: ends at once for a computer partner; otherwise sets event flag args[0] as the player's when script counter 0
   has reached the time D_0074FD60 gives for the difficulty (one row offline, the other online), then ends.
   File 2 only. */
void func_006FCFF0(Job *j) {
    Times8 t = D_0074FD60;
    DrawObjFull *p = &gPlayers[j->player];

    if (p->isNpc != 0) {
        Job_Clear(j);
        return;
    }
    if (t.v[is_session_offline() != 1][gGame.difficulty % 4] <= gScriptCounters[0]) {
        PlayerFlag_Put(j->args[0], 1, j->player);
    }
    Job_Clear(j);
}

/* When the actor's saved action is 1 and its step one of those listed, works out the way and the turn back to the
   saved position; returns 1 when it is between 10 and 500 units away.
   File 2 only. */
s32 Enemy_IsNearSavedPlaceB(Thing *t) {
    SavedPlace *v = (SavedPlace *)t;
    s32 r = 0;
    f32 d;

    if (v->unkCC2[0] == 1) {
        switch (v->unkCC2[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            Vec3_Sub(&v->unkCB0, &v->unkCA4, (Vec3 *)t->pos);
            d = flvecCalcLength(&v->unkCB0);
            v->unkCC0 = v->unkCBE - t->rot[1];
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                v->unkCCA = 0;
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* Fades the first effect of each of eleven kinds in or out over half a second, or at once, and frees itself when all
   are done.
   File 2 only. */
void Task_FadeKindEffects(FadeJob *job) {
    FadedEffect **list = (FadedEffect **)job->effects;
    FadedEffect *e;
    f32 *alpha;
    s32 i;
    s32 full;

    switch (job->step) {
    case 0:
        job->step = 1;
        job->timer = 30;
        job->fade = -0.06666667f;
        if (job->atOnce == 1) {
            job->timer = 0;
            job->fade = -1.0f;
        }
        if (job->fadeIn == 1) {
            job->fade = -job->fade;
        }
        for (i = 0; i < 11; i++) {
            list[i] = (FadedEffect *)Effect_FindByKind(i);
        }
    case 1:
        full = 0;
        for (i = 0; i < 11; i++) {
            e = list[i];
            if (e != NULL) {
                if ((1 << i) & 0x61E) {
                    e->unk214 = 1.0f;
                }
                alpha = &e->alpha;
                e->alpha += job->fade;
                if (*alpha < 0.0f) {
                    *alpha = 0.0f;
                    full--;
                }
                if (*alpha > 1.0f) {
                    *alpha = 1.0f;
                    full++;
                }
            }
        }
        if (--job->timer < 0 || full * full == 121) {
            Task_Free(job);
        }
        break;
    }
}
