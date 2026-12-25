/* FILE 1 ONLY | game > enemies > tentacle tip > init_f1.c */
/* The tentacle tip (enemy type 55), File 1: setting it up when it is placed in a room, and moving it by its animation.

When the game runs them: TentacleTip_Init runs once as the enemy is placed; TentacleTip_ApplyRootMotion runs every
   frame. The game runs at 30 frames a second. Distances are game units.

   Games: File 1 only.
   Versions: Japanese. */

#include "tentacle_tip.h"
#include "enums/act_tentacle_tip.h"

/* Hands back the number it is given. TentacleTip_ApplyRootMotion uses it every frame as it moves the tentacle tip.
   Code note: passing the height and depth through it makes the rebuilt program do the adds in the original's order;
   the game plays the same (g_mutant_f1.c has the same helper). Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
static inline f32 TentacleTip_F32Val(f32 v) {
    return v;
}

/* Action 0: set up a tentacle tip as it is placed in the room. It gets its shadow, its collision shapes, its size and
   its colour, then its first step:
    hidden, at the step it was in (unkC2B, the hidden step plus one), when it was hidden before;
 hidden and waiting to come back (action 5, step 8) when the lowest bit (the 1) of its set's unk45 number is on
    (what sets it is not known yet);
    else moving and idle (action 1, step 0), with full health if it had none.

   Runs once, on its first frame, from action 0 of the tentacle tip's action table (step_tables_f1.c); you see it
   appear in the room. In: t, the tentacle tip. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_Init(Thing *t) {
    f32 s;

    /* its matrix (where it is and which way it faces) from its angles */
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1; /* drawn */
    t->castsShadow = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0; /* cleared; what unkC80 is for is not known yet */
    t->motion = -1;
    /* Its shadow, its hit shape and its collision sphere (the ball that walls and players bump against), from the
       tentacle tip's three tables D_0023ABF8, D_0023ABFC and D_0023AC00. The sphere's four numbers (its centre and
       size) are first kept in the postureQuat field, a four-number store other enemies use for a turn, then copied
       to this and last frame's spheres. */
    t->shadowDef = D_0023ABF8[0];
    t->hitShape = D_0023ABFC[0];
    t->postureQuat = *D_0023AC00[0];
    *(ThingVec4 *)t->sphere = t->postureQuat;
    *(ThingVec4 *)t->prevSphere = *(ThingVec4 *)t->sphere;
    t->enemyFlags |= 0x40; /* enemy flag 0x40 (not known yet) */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->collMask = 0x20FFFF; /* what it collides with (0x20FFFF) and what its attack hurts (nothing yet) */
    t->collMask2 = 0;
    t->unk551 = 5; /* what 5 is for is not known yet */
    t->lookBone = 4; /* bone 4 is the one others look at */
    memset(t->prevAct, 0, 4); /* no old action */
    memset(&t->timer0, 0, 8); /* the four timers cleared */
    t->unkC40 = 1.0f; /* animations at normal speed */
    t->color[2] = 0xFF;
    t->color[1] = 0xFF;
    t->color[0] = 0xFF;
    s = Enemy_GetScale(t);
    t->scale[2] = s;
    t->scale[1] = s;
    t->scale[0] = s;
    /* Choose the first step. */
    if (t->unkC2B != 0) {
        t->act[0] = 5;
        t->act[1] = t->unkC2B - 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0; /* not drawn */
        if (t->act[1] == 8) {
            TentacleTip_SetStepTimers(t);
            t->tellOthers = 1; /* (online) tell the other players' machines */
        }
    } else if (gEnemySets[t->set].unk45 & 1) {
        t->act[0] = 5;
        t->act[1] = 8;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0; /* not drawn */
        TentacleTip_SetStepTimers(t);
        t->tellOthers = 1; /* (online) tell the other players' machines */
    } else {
        t->act[0] = TENTACLE_TIP_ACT_RUN_MOVE_ACTION;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        TentacleTip_SetStepTimers(t);
        t->tellOthers = 1; /* (online) tell the other players' machines */
    }
    TentacleTip_StartBaseMotion(t); /* start its first animation */
}

/* Move the tentacle tip by what its animation moves it this frame (rootMove). The move is turned to face its way and
   stretched first:
    in the leap (action 2, step 0) its height and forward distance (not sideways) are stretched by the leap's stretch,
    kept in unkC40 (TentacleTip_LeapAtTarget sets it); in The Hive (scenario 28), room 33 (0x21) the height by only
    half that;
    in two hidden steps (action 5, steps 3 and 5) half as high and twice as far forward;
    else sideways and forward by its size, unless move flag 8 says to keep the animation's own distance.

   Runs every frame from TentacleTip_Update, unless the step says not to; you see it move as its animation shows.
   In: t, the tentacle tip. Out: nothing; pos changes.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_ApplyRootMotion(Thing *t) {
    f32 py;
    f32 pz;
    f32 rotMat[16];
    f32 scaleMat[16];

    /* A matrix is a small table of numbers that turns or stretches a move in one go. rotMat starts as the one
       that turns a move to the way the tentacle tip faces. */
    flmatInit(rotMat);
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)rotMat);
    if (t->act[0] == TENTACLE_TIP_ACT_RUN_ATTACK_ACTION && t->act[1] == 0) {
        f32 z = t->unkC40;
        f32 y = z;

        if (gOptionsScenario[0] == 0x1C && gOptionsRoom[0] == 0x21) {
            y *= 0.5f;
        }
        /* stretch: sideways 1 (unchanged), up y, forward z; then join the stretch to the turn */
        flmatMakeScale(scaleMat, 1.0f, y, z);
        flmatMul33(rotMat, scaleMat, rotMat);
    } else if (t->act[0] == 5 && (t->act[1] == 3 || t->act[1] == 5)) {
        /* half as high, twice as far forward */
        flmatMakeScale(scaleMat, 1.0f, 0.5f, 2.0f);
        flmatMul33(rotMat, scaleMat, rotMat);
    } else if (!(t->moveFlags & 8)) {
        /* sideways and forward by its size; height unchanged */
        flmatMakeScale(scaleMat, t->scale[0], 1.0f, t->scale[2]);
        flmatMul33(rotMat, scaleMat, rotMat);
    }
    t->moveFlags &= ~8; /* flag 8 lasts one frame */
    /* Turn and scale the move, then scale it by moveScale and add it to the position. */
    flvecApplyMat33(t->vel, t->rootMove, rotMat);
    t->vel[0] *= t->moveScale;
    t->vel[1] *= t->moveScale;
    t->vel[2] *= t->moveScale;
    t->pos[0] += t->vel[0];
    py = TentacleTip_F32Val(t->pos[1]);
    t->pos[1] = py + t->vel[1];
    pz = TentacleTip_F32Val(t->pos[2]);
    t->pos[2] = pz + t->vel[2];
}
