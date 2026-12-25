/* FILE 2 ONLY | game > player > push and scripted > push_and_scripted_9_f2.c */
/* File 2's control checks: for steps of action 1 (from File 2's table D_0071ED30, game_ptr_tables_f2.c) and for the
   eight characters' own special actions in action 2, plus step 0x74 of action 1. A control check runs once a frame
   beside its step and may start a new action from what the player presses.

   File 2's step runner for action 2, Char_CheckAimStep (not in C yet), calls the special-action checks twice over (by
   the order of its cases): for steps 0x14 to 0x1B (File 1's numbers) and for steps 0x1E to 0x25 (the ones File 2's
   Char_StartOwnSpecialStep starts), one per character from Kevin to Cindy.

   Games: File 2 only.
   Versions: Japanese. */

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

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);

/* File 2's control check for step 0xB7 of action 1: for a player, tries a zone action or the push start
   (Char_CheckZonesAndIdle). Answers 1 when one started.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00604AC0(DrawObjFull *o) {
    /* a player may start a zone action or a push instead */
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* File 2's control check for step 0x60 of action 1: for a player, tries a zone action or the push start
   (Char_CheckZonesAndIdle). Answers 1 when one started.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00604B00(DrawObjFull *o) {
    /* a player may start a zone action or a push instead */
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* File 2's control check for step 0xB8 of action 1: for a player, tries a zone action or the push start
   (Char_CheckZonesAndIdle). Answers 1 when one started.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00604B40(DrawObjFull *o) {
    /* a player may start a zone action or a push instead */
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* File 2's control check for step 0x3C of action 1: for a player, tries a zone action or the push start
   (Char_CheckZonesAndIdle). Answers 1 when one started.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00604CA0(DrawObjFull *o) {
    /* a player may start a zone action or a push instead */
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* Kevin's own special action check (action 2, steps 0x14 and 0x1E, called by Char_CheckAimStep): it only tries a zone
   action or the push start for a player. Answers 1 when one started.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00604E00(DrawObjFull *o) {
    /* a player may start a zone action or a push instead */
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* George's own special action check (action 2, steps 0x17 and 0x21, called by Char_CheckAimStep; File 2's copy of File
   1's step_held_release_to_five_or_action_2f). When the player lets go of the run or aim control: in piece 2 it moves
   on to the closing piece 5 and tells the other players' machines; in piece 3 it starts step 0xF of action 2.
   In: o, the character. Out: 1 when a zone or push action started instead, else 0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 route_actor_phase2_3_request_release(DrawObjFull *o) {
    u32 f;

    /* a player may start a zone action or a push instead */
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 2:
        f = o->ctrl.cur;
        if (!(f & CTRL_RUN) || !(f & CTRL_AIM_ANY)) {
            o->act[2] = 5;
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        }
        break;
    case 3:
        f = o->ctrl.cur;
        if (!(f & CTRL_RUN) || !(f & CTRL_AIM_ANY)) {
            o->act[0] = 2;
            o->act[1] = 0xF;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        }
        break;
    }
    return 0;
}

/* David's own special action check (action 2, steps 0x18 and 0x22, called by Char_CheckAimStep): it only tries a zone
   action or the push start for a player. Answers 1 when one started.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00605130(DrawObjFull *o) {
    /* a player may start a zone action or a push instead */
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* Alyssa's own special action check (action 2, steps 0x19 and 0x23, called by Char_CheckAimStep): it only tries a zone
   action or the push start for a player. Answers 1 when one started.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00605170(DrawObjFull *o) {
    /* a player may start a zone action or a push instead */
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* Cindy's own special action check (action 2, steps 0x1B and 0x25, called by Char_CheckAimStep): it only tries a zone
   action or the push start for a player. Answers 1 when one started.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00605220(DrawObjFull *o) {
    /* a player may start a zone action or a push instead */
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* Yoko's own special action check for step 0x24 of action 2 (called by Char_CheckAimStep; for step 0x1A it calls
   Yoko_CheckSpecialAction instead). When the player lets go of the action button or the aim control: in
   piece 2 it moves on to the closing piece 5 and tells the other players' machines; in piece 3 it starts step 0x13 of
   action 2.
   In: o, the character. Out: 1 when a zone or push action started instead, else 0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Player_CheckConfirmAimRelease(DrawObjFull *o) {
    u32 f;

    /* a player may start a zone action or a push instead */
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 2:
        f = o->ctrl.cur;
        if (!(f & CTRL_CONFIRM) || !(f & CTRL_AIM_ANY)) {
            o->act[2] = 5;
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        }
        break;
    case 3:
        f = o->ctrl.cur;
        if (!(f & CTRL_CONFIRM) || !(f & CTRL_AIM_ANY)) {
            o->act[0] = 2;
            o->act[1] = 0x13;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        }
        break;
    }
    return 0;
}

/* Step 0x74 of action 1 (File 2's Char_PlayAction2DMotion): the held pose of the special way of moving of steps 0x74
   to 0x7E (the one step 0x63 leads into after a climb). The character holds the animation D_006DC170; nothing can hit
   it. Others see motion kind 0x2D.
   When the game runs it: once a frame while the character is in step 0x74.
   In: o, the character. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00606390(DrawObjFull *o) {
    o->moveFlags |= 0x14; /* for this frame: nothing can hit it, flag 0x10 (not known yet) */
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2D; /* what others see it doing: number 0x2D (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC170);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}
