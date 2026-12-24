/* BOTH GAMES | game > enemies > tentacle tip > tentacle_tip_motions.c */
/* Severed tentacle tip (type 55). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "job.h"
#include "regis_licker.h"
#include "game_enemies_tentacle_tip_file_types.h"
#include "game_enemies_tentacle_tip_decls.h"

extern MotionsSpeedRow gEnemySpeeds[];
void Actor_SetTrackRestartMarks(void *o);   /* a DrawObjFull or a Thing */
void Enemy_StartRandomAction1Step(Thing *t);
void TentacleTip_ChooseAction(Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 a);
s32 get_first_room_owner(s32 room);
void Variant_KeepOrPickMotion(Thing *t, s32 motion, f32 start);
void TentacleTip_StartActionSavingOld(Thing *t, s32 act, s32 step);
s8 Actor_AdvanceMotionTracks(void *o, f32 speed);   /* a DrawObjFull or a Thing */
u8 ItemActor_FindNearestToPos(f32 *pos, f32 *out);
void Enemy_ForgetTargets(Thing *o);
void request_spatial_actor_sound_bank12(Thing *o, s32 a, s32 b);
void spawn_linked_effects_72_73_74(Thing *o);

/* Plays motion 0, counts waits at each animation loop, then picks a random state or reacts to a target.
   Both games. */
void TentacleTip_IdleLoops(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
#ifdef VERSION_F2
        Variant_KeepOrPickMotion(o, 0, 0.0f);
#else
        Variant_KeepOrPickMotion(o, 0, 0.0f);
#endif
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            t = o->timer1 - 1;
            o->timer1 = t;
            if (t < 0) {
                Enemy_StartRandomAction1Step(o);
            }
        } else if (TentacleTip_PickTarget(o)) {
            TentacleTip_ChooseAction(o);
        }
        break;
    }
}

/* Plays motion 1, counts down the actor's wait, then picks a random state or reacts to a target.
   Both games. */
void TentacleTip_IdleTimed(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
#ifdef VERSION_F2
        Variant_KeepOrPickMotion(o, 1, 0.0f);
#else
        Variant_KeepOrPickMotion(o, 1, 0.0f);
#endif
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        t = o->timer1 - 1;
        o->timer1 = t;
        if (t < 0) {
            Enemy_StartRandomAction1Step(o);
        } else if (TentacleTip_PickTarget(o)) {
            TentacleTip_ChooseAction(o);
        }
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[o->speedRow].col0); /* move the animation on by one frame */
        break;
    }
}

/* Starts motion 0xA with linked effects and a sound, then sends the actor to action 4 when the animation ends.
   File 1 only. */
void TentacleTip_DieA(Thing *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Variant_KeepOrPickMotion(o, 0xA, 0.0f);
        Enemy_ForgetTargets(o);
        spawn_linked_effects_72_73_74(o);
        request_spatial_actor_sound_bank12(o, 0xC, 0);
        o->hp = 0; /* no health left */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            TentacleTip_StartActionSavingOld(o, 4, 3);
        }
        break;
    }
}

/* Starts motion 0xB with linked effects and a sound, then sends the actor to action 4 when the animation ends.
   File 1 only. */
void TentacleTip_DieB(Thing *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Variant_KeepOrPickMotion(o, 0xB, 0.0f);
        Enemy_ForgetTargets(o);
        spawn_linked_effects_72_73_74(o);
        request_spatial_actor_sound_bank12(o, 0xC, 0);
        o->hp = 0; /* no health left */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            TentacleTip_StartActionSavingOld(o, 4, 3);
        }
        break;
    }
}

/* Hides the actor until its room's owner is this player and its record is active, then sends the actor to action
   5.
   File 1 only. */
void TentacleTip_HideUntilOurs(Thing *o) {
    o->moveFlags |= 1; /* for this frame: walls do not stop it */
    o->noFloor = 1; /* it is not put on the floor */
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->visible = 0; /* not drawn */
        break;
    case 1:
        if (gGame.playerNo == get_first_room_owner(o->room)) {
            if (gEnemySets[o->set].released != 0) {
                o->unkC2B = 2;
                gEnemySets[o->set].hiddenStep = 2;
                Enemy_SendChangedMessage(o, 0x32);
                TentacleTip_StartActionSavingOld(o, 5, 1);
            }
        }
        break;
    }
}

/* Hides the actor until its room's owner is this player and its record is active, then sends the actor to action
   5, substate 3.
   File 1 only. */
void TentacleTip_HideThenDrop(Thing *o) {
    o->moveFlags |= 1; /* for this frame: walls do not stop it */
    o->noFloor = 1; /* it is not put on the floor */
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->visible = 0; /* not drawn */
        break;
    case 1:
        if (gGame.playerNo == get_first_room_owner(o->room)) {
            if (gEnemySets[o->set].released != 0) {
                o->unkC2B = 4;
                gEnemySets[o->set].hiddenStep = 4;
                Enemy_SendChangedMessage(o, 0x32);
                TentacleTip_StartActionSavingOld(o, 5, 3);
            }
        }
        break;
    }
}

/* While the actor is in an early substate, looks for the nearest pickup and, when one is found, sends the actor to
   fetch it.
   File 1 only. */
void TentacleTip_LookForItem(Thing *o) {
    u8 found;

    if (o->act[1] < 7) {
        found = ItemActor_FindNearestToPos(o->pos, o->goalPos);
        if (found != 0) {
            TentacleTip_StartActionSavingOld(o, 1, 7);
            o->act[3] = found;
        }
    }
}
