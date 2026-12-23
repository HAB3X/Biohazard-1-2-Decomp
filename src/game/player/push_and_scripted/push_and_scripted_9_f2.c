/* FILE 2 ONLY | game > player > push and scripted > push_and_scripted_9_f2.c */
/* Pushing objects, holding and releasing others, scripted walking. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "actor_f2.h"
#include "job.h"
#include "alpha_hunter_actions.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "game_player_push_and_scripted_decls.h"
#include "movement_2_decls.h"
#include "push_and_scripted_9_f2_decls.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"

void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.
   File 2 only. */
s32 func_00604AC0(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.
   File 2 only. */
s32 func_00604B00(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.
   File 2 only. */
s32 func_00604B40(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.
   File 2 only. */
s32 func_00604CA0(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.
   File 2 only. */
s32 func_00604E00(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* Ends a held action once button 0x10, or both buttons of 0x440, are let go: step 2 goes on to step 5 and tells the
   others, step 3 goes to action 2, substate 0xF.
   File 2 only. */
s32 route_actor_phase2_3_request_release(DrawObjFull *o) {
    u32 f;

    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 2:
        f = o->ctrl.cur;
        if (!(f & CTRL_RUN) || !(f & CTRL_AIM_ANY)) {
            o->act[2] = 5;
            Char_SendUpdate(o, 1);
        }
        break;
    case 3:
        f = o->ctrl.cur;
        if (!(f & CTRL_RUN) || !(f & CTRL_AIM_ANY)) {
            o->act[0] = 2;
            o->act[1] = 0xF;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.
   File 2 only. */
s32 func_00605130(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.
   File 2 only. */
s32 func_00605170(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.
   File 2 only. */
s32 func_00605220(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* Ends a held action once button 0x20, or both buttons of 0x440, are let go: step 2 goes on to step 5 and tells the
   others, step 3 goes to action 2, substate 0x13.
   File 2 only. */
s32 Player_CheckConfirmAimRelease(DrawObjFull *o) {
    u32 f;

    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 2:
        f = o->ctrl.cur;
        if (!(f & CTRL_CONFIRM) || !(f & CTRL_AIM_ANY)) {
            o->act[2] = 5;
            Char_SendUpdate(o, 1);
        }
        break;
    case 3:
        f = o->ctrl.cur;
        if (!(f & CTRL_CONFIRM) || !(f & CTRL_AIM_ANY)) {
            o->act[0] = 2;
            o->act[1] = 0x13;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
    return 0;
}

/* Plays the looping motion of action 0x2D and ticks its animation.
   File 2 only. */
void func_00606390(DrawObjFull *o) {
    o->moveFlags |= 0x14;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2D;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC170, 0.0f, 20.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    }
}
