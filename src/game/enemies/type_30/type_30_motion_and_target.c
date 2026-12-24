/* BOTH GAMES | game > enemies > type 30 > type_30_motion_and_target.c */
/* Enemy type 30, not identified. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "enemy_update.h"
#include "flight_decls.h"
#include "enums/act_type_30.h"


s32 Npc_MayInteractWith(Thing *t, void *p, u32 range, s32 a, f32 far);
void pick_random_step(Thing *t);
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);   /* > 0: the motion has ended */
void set_action_and_step_keeping_previous(Thing *t, s32 act, s32 step);
void choose_approach_or_contact_step(Thing *t);

/* NOT USED BY FILE 2: its own is in game/enemies/type_30/type_30_switch_motion_f2.c. */
/* Starts motion, blending by 10 in action 1 (except from motions 7, 0xC and 0xF) and, in action 2, from motion 8; the
   same motion just runs on.
   File 1 only. */
void switch_motion_with_action_blend(Thing *t, s32 motion) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == 1) {
            if (cur != 7 && cur != 0xC && cur != 0xF) {
                blend = 10.0f;
            }
        } else if (t->act[0] == TYPE_30_ACT_ATTACK) {
            if (cur == 8) {
                blend = 10.0f;
            }
        }
        Enemy_StartMotion(t, motion, 0.0f, blend);
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}

/* Picks what to do about its target. Without one it goes on as it was; when it knows the target too little (unkBF8
   under 250) it idles. It attacks (action 2) when it can hit the target, comes closer (action 1, step 5 or 6) when it
   is over 300 away, and otherwise turns to it (step 7) or stands (step 4).
   Both games. */
void choose_approach_or_contact_step(Thing *t) {
    s8 next = 0;
    void *p = t->target;
    u16 r;

    if (p == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] < 250) {
        pick_random_step(t);
        return;
    }
    if (Npc_MayInteractWith(t, p, 0x3FFC, 0xB, 300.0f)) {
        next = 4;
    } else if (!(t->targetDist <= 300.0f)) {
        next = 1;
    }
    switch (next) {
    case 1:
        r = random_number(1);
        t->act[0] = 1;
        if ((s16)(r & 0xF) < 2) {
            t->act[1] = 5;
        } else {
            t->act[1] = 6;
        }
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    case 4:
        t->act[0] = TYPE_30_ACT_ATTACK;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    default:
        t->act[0] = 1;
        if (t->targetAngle < -0x800 || t->targetAngle > 0x800) {
            t->act[1] = 7;
        } else {
            t->act[1] = 4;
        }
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    }
    Enemy30_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Starts action act at step step, keeping the old pair in unkBE8, with that step's wait, and tells the others (unkC36
   1).
   Both games. */
void set_action_and_step_keeping_previous(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Enemy30_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Starts a jump or fall: from its upward speed v (0xD04), the height h to fall and the gravity step, works out how many
   frames it takes (unkE).
   Both games. */
void init_vertical_flight_frames(Thing *t, f32 h, f32 v) {
    f32 step = gFrameStep;

    FIELD(t, f32, VER(0xD04, 0xD1C)) = v;
    t->unkD0 = step;
    t->timer1 = (v + Math_SafeSqrt(v * v + 2.0f * step * h)) / step;
}

/* After a hit that knocked it down (step 0 or 4): action 4 at step 2 or 6 when it is dead, 1 or 5 when it is alive.
   Both games. */
void select_action_4_step_by_hp(Thing *t) {
    if (t->hp <= 0) {
        if (t->act[1] == 0) {
            set_action_and_step_keeping_previous(t, 4, 2);
        } else if (t->act[1] == 4) {
            set_action_and_step_keeping_previous(t, 4, 6);
        }
    } else {
        if (t->act[1] == 0) {
            set_action_and_step_keeping_previous(t, 4, 1);
        } else if (t->act[1] == 4) {
            set_action_and_step_keeping_previous(t, 4, 5);
        }
    }
}

/* After a hit: dead it starts action 4 at step 7, and alive but worn down (unkC2E at 1000) at step 4; otherwise it
   picks what to do about its target.
   Both games. */
void select_action_4_by_hp_or_knockdown(Thing *t) {
    if (t->hp <= 0 || t->knockDown >= 1000) {
        if (t->hp < 0) {
            t->hp = 0; /* no health left */
        }
        if (t->hp > 0) {
            set_action_and_step_keeping_previous(t, 4, 4);
        } else {
            set_action_and_step_keeping_previous(t, 4, 7);
        }
    } else {
        choose_approach_or_contact_step(t);
    }
}

/* Starts a jump that rises for n whole frames: n from the speed v, the height h and the gravity step, the upward speed
   (0xD04) n times the step. Returns 2 * n, the frames to land on the same level.
   Both games. */
f32 derive_ballistic_duration_and_step(Thing *t, f32 h, f32 v) {
    f32 step = gFrameStep;
    f32 n = (s32)((-v + Math_SafeSqrt(v * v + 2.0f * step * h)) / step);

    t->unkD0 = step;
    FIELD(t, f32, VER(0xD04, 0xD1C)) = n * step;
    return 2.0f * n;
}
