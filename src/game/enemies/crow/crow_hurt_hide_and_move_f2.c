/* FILE 2 ONLY | game > enemies > crow > crow_hurt_hide_and_move_f2.c */
/* GAME.BIN (File 2): three of the crow's steps: hurt and take off (action 3, steps 1 and 2), hide (action 5,
   step 3), and move by its motion.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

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

/* Action 3, steps 1 and 2: plays motions 0x18, 0x14 and 22 one after another, then takes to the air (action 1,
   step 8) with motion 7 from frame 20.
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

/* A fall: plays motions 0x11, 0x14 and 0x17 in turn, then goes to action 4, step 1 when its set's respawn byte is 1
   (it comes back) and step 0 otherwise (Enemy_ThreePartMotion's code, with the crow's own motion and action calls).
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

/* Action 5, step 3: hides the crow, takes it out of play and marks its set.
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

/* Action 10: runs its step from jtbl_249820 (func_005B96C0).
   Games: File 2 only.
   Versions: Japanese. */
void func_005B96A0(Thing *t) {
    jtbl_249820[t->act[1]](t);
}

/* Action 10, step 0: keeps the crow off the floor, unhittable and out of others' notice; shows it at full colour
   flying (motion 7 from frame 20) for ten frames per unit of its parameter 8, then takes to the air (action 1,
   step 8).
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
