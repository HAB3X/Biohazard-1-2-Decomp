/* BOTH GAMES | game > player > player_18.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "enemy_ai.h"
#include "enemy_update.h"
#include "giant_spider_decls.h"
#include "game_player_decls.h"
#include "player_18_decls.h"



typedef struct {
    f32 v[4];
} Quad;
extern Quad *D_0023B028;

/* Shows the actor, sets its start values and starts idle motion 0x64.
   Both games. */
void initialize_actor_parity_idle_motion64(Thing *t) {
    Quad *p;

    t->act[0]++;
    t->visible = 1; /* drawn */
    t->castsShadow = 0;
    t->moveScale = 1.0f;
    FIELD(t, s8, VER(0xC80, 0xC9C)) = 0;
    p = D_0023B028;
    FIELD(t, Quad, VER(0xC70, 0xC8C)) = *p;
    FIELD(t, Quad, 0x1AC) = FIELD(t, Quad, VER(0xC70, 0xC8C));
    FIELD(t, Quad, 0x1BC) = FIELD(t, Quad, 0x1AC);
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
#ifdef VERSION_F2
    start_motion_on_all_tracks_set_two(t, 0x64, 0.0f, 0.0f);
#else
    Enemy_StartMotion(t, 0x64, 0.0f, 0.0f);
#endif
    Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
}

/* Plays a random idle motion with a random wait and puts the actor in substate 1 when the longer timer ends.
   Both games. */
void func_00691C40(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->timer0 = (random_number(1) % 180 + 0x78) / gFrameStep;
    case 1:
        t->act[2] = 2;
        t->timer1 = (random_number(1) % 60 + 0x3C) / gFrameStep;
        Actor_KeepMotion(t, (random_number(1) & 1) + 0x64);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 2:
        if (--t->timer0 < 0) {
            t->act[1] = 1;
            t->act[2] = 0;
        }
        if (--t->timer1 < 0) {
            t->act[2] = 1;
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* The actor wanders for a random time, changing its turning speed now and then and turning sharply while it touches
   a wall.
   Both games. */
void Actor_WanderRandomly(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer0 = (random_number(1) % 180 + 120) / gFrameStep;
        t->timer1 = (random_number(1) % 30 + 30) / gFrameStep;
        t->timer2 = 0;
        Actor_KeepMotion(t, 0x66);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        t->spin[1] = 0;
        if (t->wallFlags) {
            t->timer1 = 0;
        }
        break;
    case 1:
        if (--t->timer0 < 0) {
            t->act[1] = 0;
            t->act[2] = 0;
        }
        if (!t->timer2 && t->wallFlags) {
            t->timer1 = 0;
        }
        if (--t->timer1 < 0) {
            if (t->wallFlags) {
                t->spin[1] = random_number(1) ? 0x800 : -0x800;
                t->timer1 = 30 / gFrameStep;
                t->timer2 = 1;
            } else {
                t->spin[1] = ((random_number(1) & 0x1FF) - 0xFF) * 4;
                t->timer1 = (random_number(1) % 60 + 60) / gFrameStep;
                t->timer2 = 0;
            }
        }
        t->rot[1] += t->spin[1];
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][0]); /* move the animation on by one frame */
        break;
    }
}
