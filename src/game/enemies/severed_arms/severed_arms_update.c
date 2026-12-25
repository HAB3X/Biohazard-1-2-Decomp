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
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_Update(Thing *t) {
    /* Keep last frame's place and turn, and start the frame's flags fresh. */
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->moveFlags = 0x10; /* movement flag 0x10 (what it does is not known yet) */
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
    t->unkC29 = t->posture; /* keep this frame's posture (unkC29 is not named yet) */
    /* Dead arms: players' aim and partners skip them; live ones may be aimed at. */
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->enemyFlags &= ~8; /* enemy flag 8 off each frame (what it does is not known yet) */
    gSeveredArmsActions[t->act[0]](t); /* run the current action */
    t->moveFlags |= 0x25; /* for this frame: walls do not stop it, nothing can hit it, it is carried along */
    t->noFloor = 1; /* it is not put on the floor */
    if (!t->skipRootMotion) {
        Char_RotatedDisplacement((DrawObjFull *)t); /* move by what the animation says */
    }
    Enemy_AddToHittableList(t); /* players' shots and blows can find it this frame */
    /* Shake from blows: gSeveredArmsKnockbacks is the arms' table of knock-backs, unkD1C their two knock slots. */
    Enemy_RunKnockbacks(t, gSeveredArmsKnockbacks, (Knock *)t->unkD1C);
    Enemy_SendChangedMessage(t, t->tellOthers); /* (online) tell the other players if the action changed */
}

/* Action 0: sets the arms up when their room is entered.

   What the player sees: nothing; the arms are hidden until a player comes near.
   When the game runs it: on the arms' first frame in the room.
   In: t, the arms. Out: nothing; the arms start in one of four ways:
        the arms belong to another room: put away (action 5), not drawn
        the room's record says they are dead: dead (action 4), not drawn
        the room's script asks for a first step: put away (action 5) at that step, not drawn
        otherwise: waiting (action 1), with the first wait set
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_Init(Thing *t) {
    StartView *sv = (StartView *)t;
    u8 set;
    s32 start;

    /* Their turn as a matrix (the grid of numbers the drawing code uses). */
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    /* Drawn, at normal speed, no motion yet, no knock-down built up, off the floor, skipped by aim and partners. */
    t->visible = 1; /* drawn */
    t->moveScale = 1.0f;
    t->unkC80 = 0; /* unkC80: not named yet */
    t->motion = -1;
    t->knockDown = 0;
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    /* No route point (0xFF is none). */
    t->node = 0xFF;
    t->nextNode = 0xFF;
    /* What it collides with, no shadow, and its hit ball. */
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->shadowDef = 0;
    t->hitShape = gSeveredArmsHitShape; /* the ball shape for hits */
    /* Clear the rest: unk551, the bone others look at, unkD2C and unkD40 (not named yet), the action it had before
       this one, and both timers (timer0 and timer1, at 0xC). */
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
    /* Dead in the room's record: hidden in action 4, at the step its record keeps (unkB9E), with that step's motion
       (gSeveredArmsDeadMotions, one motion per dead step). */
    if (gEnemySets[set].dead & 3) {
        SeveredArms_SetMotion(t, gSeveredArmsDeadMotions[t->unkB9E]);
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[2] = 0;
        t->act[3] = 0;
        t->hp = 0; /* no health left */
        t->visible = 0; /* not drawn */
    } else {
        /* The room's script asks for a first step: put away at that step, with its motion
           (gSeveredArmsPutAwayMotions, one motion per put-away step). */
        start = sv->startStep;
        if (start != 0) {
            SeveredArms_SetMotion(t, gSeveredArmsPutAwayMotions[start & 0xFF]);
            t->act[0] = SEVERED_ARMS_ACT_RESET;
            t->act[1] = sv->startStep;
            t->act[2] = 0;
            t->act[3] = 0;
            t->visible = 0; /* not drawn */
            return;
        }
        /* Otherwise: waiting, with its first wait. */
        SeveredArms_SetMotion(t, 0);
        t->posture = 0;
        t->act[0] = SEVERED_ARMS_ACT_RUN_WAIT_ACTION;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        SeveredArms_SetStepTimers(t);
    }
    t->tellOthers = 1; /* (online) tell the other players' machines */
}
