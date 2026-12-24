/* BOTH GAMES | game > enemies > severed arms > severed_arms_update.c */
/* The pair of severed arms (enemy type 59): their frame, and setting them up.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "script.h"
#include "actord.h"
#include "gamedecl.h"
#include "knockback.h"
#include "enemy_ai.h"
#include "collection_f2.h"
#include "severed_arms.h"
#include "game_enemies_severed_arms_decls.h"
#include "enums/act_severed_arms.h"

/* Where the room's script may ask for a first step: not 0 puts the arms away (action 5) at that step. */
typedef struct {
    u8 pad0[VER(0xC2B, 0xC48)];
    u8 startStep; /* 0xC2B */
} StartView;


void SeveredArms_SetStepTimers(Thing *t);

/* Runs the arms for one frame.

   What the player sees: the arms wait, reach, grab or flinch, by their action.
   When the game runs it: once a frame for each pair of arms in the room.
   In: t, the arms. Out: nothing.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_Update(Thing *t) {
    /* Keep last frame's place and turn, and start the frame's flags fresh. */
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    Enemy_UpdateTargetRelation(t, t->target); /* where the target is from here */
    Enemy_DecayKnockDown(t); /* wear off any shaking from earlier blows */
    /* Hit this frame: answer it, set the new step's wait and (online) tell the other players. */
    if (t->hitPending && SeveredArms_TakeHit(t, 0)) {
        SeveredArms_SetStepTimers(t);
        Enemy_SendChangedMessage(t, 2);
    }
    t->unkC29 = t->posture;
    /* Dead arms: partners ignore them. */
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->enemyFlags &= ~8;
    D_006FFED0[t->act[0]](t); /* run the current action */
    t->moveFlags |= 0x25; /* for this frame: walls do not stop it, nothing can hit it, it is carried along */
    t->noFloor = 1; /* it is not put on the floor */
    if (!t->skipRootMotion) {
        Char_RotatedDisplacement((DrawObjFull *)t); /* move by what the animation says */
    }
    enqueue_work_pointer_with_tags2_7(t); /* queue it for this frame's later work */
    Enemy_RunKnockbacks(t, D_006FFEE8, (Knock *)t->unkD1C); /* shake from blows */
    Enemy_SendChangedMessage(t, t->tellOthers); /* (online) tell the other players if the action changed */
}

/* Action 0: sets the arms up when their room is entered.

   In: t, the arms. Out: nothing; the arms start in one of four ways:
        the arms belong to another room: put away (action 5), not drawn
        the room's record says they are dead: dead (action 4), not drawn
        the room's script asks for a first step: put away (action 5) at that step, not drawn
        otherwise: waiting (action 1), with the first wait set

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_Init(Thing *t) {
    StartView *sv = (StartView *)t;
    u8 set;
    s32 start;

    /* Their turn as a matrix (the grid of numbers the drawing code uses), and fresh values everywhere. */
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1; /* drawn */
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->knockDown = 0;
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    t->node = 0xFF;
    t->nextNode = 0xFF;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->shadowDef = 0;
    t->hitShape = D_0023B268; /* the ball shape for hits */
    t->unk551 = 0;
    t->lookBone = 0;
    t->unkD2C = 0;
    t->unkD40 = 0;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    set = t->set;
    if (gOptionsRoom[0] != gEnemySets[set].room) {
        t->act[0] = SEVERED_ARMS_ACT_RESET;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0; /* not drawn */
        return;
    }
    if (gEnemySets[set].dead & 3) {
        SeveredArms_SetMotion(t, D_0023BFD8[t->unkB9E]);
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[2] = 0;
        t->act[3] = 0;
        t->hp = 0; /* no health left */
        t->visible = 0; /* not drawn */
    } else {
        start = sv->startStep;
        if (start != 0) {
            SeveredArms_SetMotion(t, D_0023BFDC[start & 0xFF]);
            t->act[0] = SEVERED_ARMS_ACT_RESET;
            t->act[1] = sv->startStep;
            t->act[2] = 0;
            t->act[3] = 0;
            t->visible = 0; /* not drawn */
            return;
        }
        SeveredArms_SetMotion(t, 0);
        t->posture = 0;
        t->act[0] = SEVERED_ARMS_ACT_RUN_WAIT_ACTION;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        SeveredArms_SetStepTimers(t);
    }
    t->tellOthers = 1; /* (online) tell the other players' machines */ /* (online) tell the other players' machines */
}
