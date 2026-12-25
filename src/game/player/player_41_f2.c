/* FILE 2 ONLY | game > player > player_41_f2.c */
/* File 2: online pose checks and the slide to a sent place, two character helpers (apply pushes, look ahead for a
   wall), an End of the Road room task, and two room-script job steps. Distances are in game units; frames are 30 a
   second.

   Games: File 2 only.
   Versions: Japanese. */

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

/* The scissortail's movement step 12 (D_0071F680) in File 2: online, it slides to the place and heading another machine
   sent, so all machines show it in the same spot. Piece 0 splits the move and the turn into 20 equal parts (20 frames,
   two thirds of a second) and starts motion 9 when unkCE2 is set, else motion 8. Piece 1 plays the animation and moves
   and turns one part a frame; after the last part it stands exactly on the saved place and heading and takes back its
   saved action, step and timers.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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

/* Online: can enemy types 18 and 64 slide to the place another machine sent? (their row of gEnemyPoseChecks). Only when
   the saved action is 1 (moving about) and its step is 0, 1, 3, 5, 6, 8, 9, 11, 12 or 13: it works out the way and the
   turn to the saved place, and answers 1 when that place is more than 10 and under 500 game units away (else 0).

   Games: File 2 only.
   Versions: Japanese. */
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

/* Moves a character by its pending pushes and clears them: it builds the character's turn from its three angles
   (another builder while in action 2), turns the local push (pushLocal) by it, adds that and the world push (pushWorld)
   to the position, and puts the new position into the character's matrix (its place-and-turn table). Its callers are
   not in C yet.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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

/* Looks ahead of a character for a wall: traces a line of `length` game units from its position, tipped by its pitch
   and turned by its heading plus yawOffset (0x10000 a full turn), against the room (collision mask 0x20FFFF). Out: 1
   when it hits, with the wall's facing in `normal` and the hit point in `hit`; else 0. Its callers are not in C yet.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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

/* A room task in the End of the Road scenario (entry 2 of D_0074ECF0): sinks an effect into the floor. After `delay`
   frames it finds the effect of kind `id` and moves it by D_24923C a frame (its speed) for about 60 frames (2 seconds),
   then ends. A delay of 0xFF puts the effect at height -200 at once and ends.

   Games: File 2 only.
   Versions: Japanese. */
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

/* A room-script job step: waits for a character. While the character has flag 0x40 (a partner must also be in the room
   the game goes to next, gOptions.nextRoom) and D_0048BF50 is 0, the job goes on to its state 3 and keeps the state it
   was in to come back to. Otherwise it clears the job's two player flags (args[0] and args[1]) for this player and
   ends.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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

/* A room-script job that raises an event flag once enough time has passed in the scenario. The player sees nothing
   directly; the room script can read the flag later. Runs once, as one of the jobs a room script starts for a player,
   and ends at once.
   In: j, the job: j->player is the player it is for; j->args[0] is the flag to raise. Out: nothing. Script counter 0
   counts the time. The table D_0074FD60 gives the time to reach: one row for offline and one for online, one time in
   each for each of the four difficulties. A computer-run partner never gets the flag.

   Games: File 2 only.
   Versions: Japanese. */
void func_006FCFF0(Job *j) {
    Times8 t = D_0074FD60; /* a copy of the table of times */
    DrawObjFull *p = &gPlayers[j->player]; /* the player the job is for */

    /* A computer-run partner: end the job, no flag. */
    if (p->isNpc != 0) {
        Job_Clear(j);
        return;
    }
    /* Row 0 when offline, row 1 when online; the column is the difficulty (0 to 3). If the counter has reached that
       time, raise the flag as this player's. */
    if (t.v[is_session_offline() != 1][gGame.difficulty % 4] <= gScriptCounters[0]) {
        PlayerFlag_Put(j->args[0], 1, j->player);
    }
    Job_Clear(j); /* either way the job is done */
}

/* Online: can enemy type 44 slide to the place another machine sent? (its row of gEnemyPoseChecks). The same test as
   func_0065B580 with other steps of action 1 (0 to 5 and 7).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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
