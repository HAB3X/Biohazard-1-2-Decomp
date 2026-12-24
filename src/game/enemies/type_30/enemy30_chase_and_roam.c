/* BOTH GAMES | game > enemies > type 30 > enemy30_chase_and_roam.c */
/* GAME.BIN: action states of several enemy kinds, a motion layer's step and a fading effect. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "vu0.h"
#include "gamma_hunter_f1.h"
#include "shared_decls.h"
#include "gamedecl.h"
#include "regis_licker.h"
#include "game_enemies_type_30_decls.h"

void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void pick_random_step(Thing *t);
void switch_motion_with_action_blend(Thing *t, s32 motion);
void update_swinging_turn(Thing *t, s16 yaw, s32 limit);

/* Runs at its target in swinging turns; picks the next state when the timer ends or the target is within 150.
   Both games. */
void tick_chase_turn(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(t, 4);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (t->prevAct[1] != 6) {
            t->turnStep = 0;
            t->timer2 = 60 / gFrameStep;
            t->unkC37 = t->act[3];
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            choose_approach_or_contact_step(t);
        } else {
            if (t->targetDist < 150.0f) {
                choose_approach_or_contact_step(t);
            } else {
                update_swinging_turn(t, t->targetAngle, 0x638E);
            }
        }
        Actor_AdvanceMotionTracks(t, kOnePointTwo); /* move the animation on by one frame */
        break;
    }
}

/* Stands with motion 0 until the timer ends; coming from action 4 step 1 it is first moved by a fixed offset turned
   to its heading.
   Both games. */
void Enemy30_StandAndWait(Thing *t) {
    Vec3 offset;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(t, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (t->prevAct[0] == 4 && t->prevAct[1] == 1) {
            offset = D_006DAD60;
            flvecRotY((f32 *)&offset, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
            Vec3_Add(t->pos, t->pos, (f32 *)&offset);
            *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            choose_approach_or_contact_step(t);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Roams in swinging turns around a random bias until the timer ends, unless a target comes within 250.
   Both games. */
void tick_roam(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(t, 3);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (t->prevAct[1] != 3) {
            t->turnStep = 0;
            t->timer2 = 60 / gFrameStep;
            t->unkC37 = random_number(1) & 1;
        }
        t->act[3] = (random_number(1) & 0x1F) - 0xF;
        break;
    case 1:
        if (--t->timer1 < 0) {
            pick_random_step(t);
        } else {
            update_swinging_turn(t, t->act[3], 0x2AAB);
            if (Enemy_PickTarget(t, 0xFA)) {
                choose_approach_or_contact_step(t);
            }
        }
        Actor_AdvanceMotionTracks(t, kOnePointTwo); /* move the animation on by one frame */
        break;
    }
}
