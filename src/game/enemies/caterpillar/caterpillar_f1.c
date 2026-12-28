/* FILE 1 ONLY | game > enemies > caterpillar > caterpillar_f1.c */
/* The giant caterpillar (enemy type 10), File 1: its update each frame, setting it up, gliding to the pose another
   player's machine sent, and the reset before each new move.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "item.h"
#include "caterpillar_init_f1.h"
#include "enemy_splash.h"
#include "gamma_hunter.h"
#include "capcom/lobby_a.h"
#include "game_enemies_caterpillar_decls.h"
#include "actord.h"
#include "enums/act_caterpillar.h"


extern Thing *D_0023BE64; /* the enemy's target, kept for this frame */

f32 Enemy_GetPlayerDistance(Thing *t, s8 p);
void Actor_SetTrackRestartMarks(void *t);
void Caterpillar_TellOthersOfAction(Thing *t);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Caterpillar_SetMotion(Thing *t, f32 start, f32 blend, s32 motion, s32 unused);
void Enemy_MoveByMotion(Thing *t);
s8 Actor_AdvanceMotionTracks(void *t, f32 speed);

void Caterpillar_TellOthersOfAction(Thing *t);

/* Runs the giant caterpillar for one frame: everything it does on screen starts here.

   When the game runs it: every frame, for each caterpillar in the room (the enemy update table, update_slots_f1.c).
   In: t, the caterpillar. Out: nothing.

   Steps: clear this frame's marks; remember where it was; measure how far its target is; while it moves about or
   crawls, update how interested it is in each player; take a hit that landed; run its action; let its animation move
   it; let players' shots find it; tell the other players what changed.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_Update(Thing *t) {
    /* This frame's marks: its move switches (MOVE_NO_HITS, 4: "nothing can hit it" for this frame's move switches,
       and 0x10, whose use is not known yet), its no-hit timer cleared, its animation moves it, nothing to tell, and
       players and partners may aim at it. */
    t->moveFlags = MOVE_NO_HITS | 0x10;
    t->noHitTimer = 0;
    t->skipRootMotion = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x201;
    /* Remember last frame's place and turn, and clear the animation's move. */
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->rootMove[2] = 0;
    t->rootMove[1] = 0;
    t->rootMove[0] = 0;
    /* How far its target is. */
    if ((D_0023BE64 = t->target) != NULL) {
        t->targetDist = Enemy_GetPlayerDistance(t, D_0023BE64->kind);
    }
    /* Moving about or crawling at a target: see and hear the players (how far it sees, how wide, how near it senses
       someone behind it). */
    if (t->act[0] == CATERPILLAR_ACT_RUN_MOVE_ACTION || t->act[0] == CATERPILLAR_ACT_RUN_CRAWL_ACTION) {
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0);
    }
    /* A hit landed: it flinches or dies (Caterpillar_TakeHit). */
    if (t->hitPending != 0) {
        Caterpillar_TakeHit(t);
    }
    /* Run its action (the table of actions in step_tables_f1.c, D_006D7470). */
    D_006D7470[t->act[0]](t);
    /* Move it by its animation, unless the action moved it itself; then clear the move at 0xC0. */
    if (t->skipRootMotion == 0) {
        Enemy_MoveByMotion(t);
    } else {
        memset((u8 *)t + 0xC0, 0, 0xC);
    }
    Enemy_AddToHittableList(t); /* players' shots and blows can find it this frame */
    Caterpillar_TellOthersOfAction(t);
}

/* Action 7: online, the caterpillar glides to the pose another player's machine sent, over 20 frames, playing its
   crawl motion. Then it takes that pose's place, heading, action and timers, so both machines show it alike.

   When the game runs it: every frame of the action. In: t, the caterpillar. Out: nothing. The message that sent the
   pose left in the caterpillar's record where to end (slideEnd), the whole move and turn to cover (slideStep,
   slideTurn), and the action and timers to take at the end.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_GlideToSentPose(Thing *t) {
    t->moveFlags = MOVE_NO_WALLS | MOVE_NO_HITS;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        /* First frame: cut the whole move and turn into 20 equal pieces and start the crawl motion. */
        t->act[2]++; /* on to the next piece */
        t->slideTime = 20;
        t->slideStep[0] /= t->slideTime;
        t->slideStep[1] /= t->slideTime;
        t->slideStep[2] /= t->slideTime;
        t->slideTurn /= t->slideTime;
        Caterpillar_SetMotion(t, 0.0f, 10.0f, 4, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Each frame: one piece of the move and the turn. On the last frame, take the sent pose exactly. */
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->slideStep, t->pos);
        t->rot[1] += t->slideTurn;
        if (--t->slideTime <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            *(s16 *)t->unkC = t->slideTimer0;
            t->timer1 = t->slideTimer1;
        }
        break;
    }
}

/* Action 0: sets the giant caterpillar up when it comes into the room.

   When the game runs it: on its first frame, and each frame after while act[1] is not 0 and it waits for its set to
   be let loose. In: t, the caterpillar. Out: nothing.

   Steps: a caterpillar already dead stays hidden (not drawn) in action 4 with nothing to hit. A set-up one starts
   moving when its set is let loose. Otherwise it clears its timers, takes the first player in play as its target and
   sets its turn. A caterpillar whose set gives it no hiding place stands in action 0, step 1, playing its idle motion;
   one with a hiding place hangs there above the floor in action 6, waiting to drop in, with its drop delay (the
   set's start delay in seconds) and the floor's height below it, playing motion 0xE. It is drawn while it hangs:
   "hidden" is the set's word for a caterpillar that drops in, not "out of sight". Then it is drawn with a shadow, aim
   and partners skip it, and it gets its health, its hit sphere and its collision sphere.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_Init(Thing *t) {
    u8 kind;

    /* Dead already: hide it in action 4 at its last piece (99, 0x63: the death is over), with nothing to hit. */
    if (t->hp <= 0) {
        t->act[0] = CATERPILLAR_ACT_DIE_AND_SHRINK;
        t->act[1] = 0;
        t->act[2] = 0x63;
        t->act[3] = 0;
        t->visible = 0; /* not drawn */
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        t->hitShape = D_0023A840[1]; /* the second of its two hit shapes (a table in the game's data): none */
        return;
    }
    /* Set up already: start moving once its set is let loose. */
    if (t->act[1] != 0) {
        if (gEnemySets[t->set].released != 0) {
            Caterpillar_ChooseMoveStep(t);
        }
        return;
    }
    /* Clear the action it had before this one and its timers, take a target, and set its turn. */
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    t->target = D_0023BE64 = (Thing *)&gPlayers[Enemy_FindFirstPlayerInPlay(t)];
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    switch (gEnemySets[t->set].hiddenStep) {
    case 0:
        /* Not hidden: wait in step 1 with the idle motion. */
        t->act[1] = 1;
        Caterpillar_SetMotion(t, 0.0f, 0.0f, 0, 0);
        break;
    default:
        /* Hidden: hang in action 6 until it drops (Caterpillar_WaitAndDropIn). */
        t->act[0] = CATERPILLAR_ACT_WAIT_AND_DROP_IN;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->noFloor = 1; /* it is not put on the floor */
        t->timer0 = (60 / gFrameStep) * gEnemySets[t->set].startDelay; /* the set's delay, in seconds */
        t->floorY = Coll_GetFloorHeight(t->pos, &kind, 1);                /* where it will land */
        Caterpillar_SetMotion(t, 0.0f, 0.0f, 0xE, 0);
        break;
    }
    /* Drawn with a shadow, at its normal speed; aim and partners skip it; its health is full. */
    t->visible = 1; /* drawn */
    t->castsShadow = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->skipRootMotion = 0;
    t->unkCE6 = 0;
    t->enemyFlags = 0;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->nextNode = 0;
    t->node = 0;
    t->targetIndex = 0;
    t->maxHp = t->hp;
    /* Clear a mark (byte 0x1B) on each of its animation layers. */
    for (gCaterpillarLoop = 0; gCaterpillarLoop < ((u8 *)t->anims)[1]; gCaterpillarLoop++) {
        t->motionTracks[gCaterpillarLoop].keepMotion = 0;
    }
    /* No shadow shape, one hit sphere (radius 30 game units, 20 up: the first of its two hit shapes, D_0023A840), and
       its collision sphere (radius 30: from the game's table of collision spheres, D_006F4CA8), kept at 0xC70 and as
       this and last frame's sphere. */
    t->shadowDef = NULL;
    t->hitShape = D_0023A840[0];
    *(Vec4f *)&t->postureQuat = **D_006F4CA8[0];
    *(Vec4f *)t->sphere = *(Vec4f *)&t->postureQuat;
    *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    /* What it collides with. */
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 0;
    t->lookBone = 0;
}

/* Ends the caterpillar's current move and picks the next (Caterpillar_ChooseMoveStep). It may look for targets again
   (its "busy" mark cleared), and its hit sphere and collision sphere go back to their first values (the first of its
   hit shapes and the first collision sphere from the game's tables, D_0023A840 and D_006F4CA8).

   When the game runs it: whenever one of its moves ends. In: t, the caterpillar. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_ChooseNext(Thing *t) {
    t->unkCE6 = 0;
    Caterpillar_ChooseMoveStep(t);
    t->shadowDef = NULL;
    t->hitShape = D_0023A840[0];
    t->postureQuat = **D_006F4CA8[0];
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
}
