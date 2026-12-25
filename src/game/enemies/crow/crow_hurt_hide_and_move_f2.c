/* FILE 2 ONLY | game > enemies > crow > crow_hurt_hide_and_move_f2.c */
/* GAME.BIN (File 2): three of the crow's steps: hurt and take off (action 3, steps 1 and 2), hide (action 5,
   step 3), and move by its motion.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers: play runs at 30 frames a second. A count written N / gFrameStep (the frame step, 2 in play) lasts N 60ths
   of a second, so 60 / gFrameStep is one second. Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "room_model_keys.h"
#include "object.h"
#include "job.h"
#include "thing.h"
#include "effect.h"
#include "vu0.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "cam_height_step.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "game_types.h"
#include "partner_ai_file2.h"
#include "player_movement.h"
#include "enemy_splash.h"
#include "motionm.h"
#include "game_not_sorted_yet_f2_decls.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "crow_hurt_hide_and_move_f2_decls.h"


void Crow_SetMotion(DrawObjFull *o, s32 motion, f32 start);
void Crow_StartActionF2(DrawObjFull *o, s32 act, s32 step);

/* Action 3, steps 1 and 2: after a harder hit the crow plays three reactions one after another (motions 0x18, 0x14
   and 0x16), then takes to the air after its target (action 1, step 8) with its flying motion (7) from frame 20.
   Runs once a frame while File 2's crow is in this hurt step (from its table of hurt steps); you see it flinch three
   times, then fly off.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Crow_HurtAndTakeOffStepF2(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Crow_SetMotion(o, 0x18, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
            Crow_SetMotion(o, 0x14, 0.0f);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
            Crow_SetMotion(o, 0x16, 0.0f);
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Crow_SetMotion(o, 7, 20.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            Crow_StartActionF2(o, 1, 8);
        }
        break;
    }
}

/* Hurt step 6 of File 2's crow: it falls dead. It plays motions 0x11, 0x14 and 0x17 in turn (its fall and landing),
   then lies down (action 4): step 1 when its set is one that fades out and later comes back (the set's "respawn"
   value is 1), else step 0. It is Enemy_ThreePartMotion's code with the crow's own motion and action calls.
   Runs once a frame while the crow is in that hurt step (from File 2's table of hurt steps); you see it drop and lie
   still.
   Games: File 2 only.
   Versions: Japanese. */
void func_005B8B20(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Crow_SetMotion((DrawObjFull *)t, 0x11, 0.0f);
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Crow_SetMotion((DrawObjFull *)t, 0x14, 0.0f);
        }
        break;
    case 2:
        if ((s8)Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Crow_SetMotion((DrawObjFull *)t, 0x17, 0.0f);
        }
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (gEnemySets[t->set].respawn == 1) {
                Crow_StartActionF2((DrawObjFull *)t, 4, 1);
            } else {
                Crow_StartActionF2((DrawObjFull *)t, 4, 0);
            }
        }
        break;
    }
}

/* Action 5, step 3: hides the crow and takes it out of play: it is not drawn, cannot be hit, is not put on the floor,
   and players' aim and partners skip it. It also notes hidden step 3 (the step it waits in, plus one) in itself and in
   its enemy set.
   Runs once a frame after File 2's crow has climbed away (Crow_ClimbAwayStepF2 ends here); the crow is gone.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Crow_HideStepF2(Thing *t) {
    t->visible = 0; /* not drawn */
    t->moveFlags = 0x1F;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x209;
    FIELD(t, u8, 0xC48) = 3;
    D_0071A05A[t->set * 96] = 3;
}

/* Action 10 of File 2's crow, a delayed appearance: runs the step it is in from its list of steps. The list holds one
   step, func_005B96C0: the crow appears flying and after a while takes to the air. What starts action 10 is not known
   yet (Crow_StartActionF2 sends message 32 for it).
   Runs once a frame while the crow is in action 10.
   Games: File 2 only.
   Versions: Japanese. */
void func_005B96A0(Thing *t) {
    jtbl_249820[t->act[1]](t);
}

/* Action 10, step 0: keeps the crow off the floor, unhittable and out of others' notice; shows it at full colour,
   flying (motion 7 from frame 20), for a time the room sets (its ninth set-up number times 10 frames, a third of a
   second each at the normal 30 frames a second), then takes to the air after its target (action 1, step 8).
   Runs once a frame while the crow is in that step; you see it appear flying, then come for you.
   Games: File 2 only.
   Versions: Japanese. */
void func_005B96C0(Thing *t) {
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        t->timer1 = t->params[8] * 10;
        t->unkD27 = 0;
        Crow_SetMotion((DrawObjFull *)t, 7, 20.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        Enemy_SetFullColour((ActorF2 *)t);
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Crow_StartActionF2((DrawObjFull *)t, 1, 8);
        }
        break;
    }
}

/* Moves the crow by what its motion moves it this frame, turned by its heading and scaled by its size and speed.
   Runs once a frame while File 2's crow climbs away (Crow_ClimbAwayStepF2); you see it fly forward as its wings beat.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Crow_MoveByMotionStepF2(Thing *t) {
    Mat44 turn;
    Mat44 scale;
    f32 move[3];

    flmatInit((f32 *)&turn);
    Mtx_SetAngles(0, t->rot[1], 0, &turn);
    if (!(t->moveFlags & 8)) {
        flmatMakeScale((f32 *)&scale, t->scale[0], 1.0f, t->scale[2]);
        flmatMul2((f32 *)&turn, (f32 *)&scale);
    }
    t->moveFlags &= ~8;
    flvecApplyMat33(move, t->rootMove, (f32 *)&turn);
    move[0] *= t->moveScale;
    move[1] *= t->moveScale;
    move[2] *= t->moveScale;
    t->pos[0] += move[0];
    t->pos[1] += move[1];
    t->pos[2] += move[2];
}
