/* BOTH GAMES | game > enemies > queen leech > queen_leech.c */
/* The Queen Leech (enemy type 19): a boss that stays in one place in the water, rears up to watch the players, strikes
   with its mouth, spits, and calls rusted rods down (see the rusted_rods folder).

   QueenLeech_Update runs one function per action (act[0]); that function runs the step in act[1]; act[2] is the piece
   inside a step (0xFF is "just started"):
      Action 1, waiting and watching (QueenLeech_RunMovingAction): 0 and 1 WaitIdleStep, 2 AlertStep,
        3 WatchTargetStep, 4 WatchPlayersStep, 5 EnterAttackStep, 6 watching while nothing can hurt it
        (queen_leech_helpers_f1.c and queen_leech_helpers_f2.c).
      Action 2, attacking (QueenLeech_RunAttackAction): 0 AttackWithWindupStep, 1 and 3 AttackStep, 2 SpitStep.
      Action 3, hurt (QueenLeech_RunHurtAction): 2 StaggerStep (queen_leech_stagger_and_glide.c), the others
        QueenLeech_Flinch (queen_leech_flinch.c).
      Action 4, dying: QueenLeech_PlayDeath. Action 5, gliding back to its saved place.
   QueenLeech_ChooseStep, QueenLeech_TryAttack and QueenLeech_PickAttackByDistance decide what it does next;
   QueenLeech_AnswerHit decides how it reacts to a hit. Animations named below: 0x66 and 0x67 are the reared-up pose
   (starting and holding); 0x70 is "ready to strike". An animation's "mark" is a frame the animation's maker flagged
   (bit 0x40 of the layer's event byte).

   How the games differ: File 2 differs where a function's opening says so ("How the games differ").

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "ver.h"
#include "object.h"
#include "script.h"
#include "gamedecl.h"
#include "actord.h"
#include "enemy_ai.h"
#include "hit_shapes.h"
#include "enums/act_queen_leech.h"
#ifdef VERSION_F2
#include "actor_f2.h"
#endif

/* How wide the Queen Leech sees when it looks for a target: 0x2AA8 of the 0x10000 in a full turn, 60 degrees (30 each
   side of straight ahead). */
#define QUEEN_LEECH_VIEW 0x2AA8

/* How one joint of the leech sways: its phase, the angles it is at, its speed and acceleration, and the bone it
   turns. */
typedef struct {
    u8 phase;
    s8 delay;
    Rot4 angles;
    Rot4 speed;
    Rot4 acceleration;
    u8 bone;
    u8 pad1B;
} JointSwing;

extern JointSwing gQueenLeechSwings[16];
extern void (*jtbl_006FB890[])(Thing *t);
extern void (*jtbl_006FB8B0[])(Thing *t);
extern void (*jtbl_006FB8C0[])(Thing *);
extern s16 D_006FBA98[16];
void QueenLeech_StartMotion(Thing *t, s32 motion, u32 blend, s32 unused, f32 start);
void QueenLeech_ChooseNext(Thing *t, s32 mode);
void QueenLeech_PickRandomAction(Thing *t);
void Actor_ClearTrackRestartMarks(Actor *t);
s32 Enemy_NoticesIfRunHere(f32 range, Thing *t, s32 a, s32 b, s32 c);
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);

/* One row of the Queen Leech's table of animations: the animation's number in the game's list. */
typedef struct {
    s16 frame;
    u16 pad[2];
} MotionRow;

extern MotionRow D_006FBA74[];
extern u8 D_0023AFE8[8];
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);

extern s16 D_0023AFF0[4];
u8 QueenLeech_PickAttackByDistance(Thing *t, f32 dist);

/* Runs the Queen Leech for one frame.

   What the player sees: the Queen Leech watches, strikes, spits, flinches or dies, by its action, and its eight pairs
   of side joints sway all the time.
   When the game runs it: once a frame while the Queen Leech is in the room.
   In: t, the Queen Leech. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 2 also copies the message for the other players into params[8].

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_Update(Thing *t) {
    LeechTail *v = (LeechTail *)t;
    JointSwing *joint;

    /* Start the frame's flags fresh (of the movement flags only mark 0x10 stays on; what that mark does is not known
       yet), let the players aim at it again (enemy flag 1 off), and keep last frame's place and turn. */
    t->moveFlags = 0x10;
    t->tellOthers = 0;
    t->enemyFlags &= ~1;
    v->step3Phase = 0; /* no rods are being called (the attack step sets this) */
    t->noFloor = 1; /* it is not put on the floor */
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->rootMove[0] = t->rootMove[1] = t->rootMove[2] = 0.0f;
    /* How far its target is, and which players it can see. */
    if ((gQueenLeechTarget = t->target) != NULL) {
        t->targetDist = Enemy_GetPlayerDistance(t, (s8)gQueenLeechTarget->kind);
    }
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0);
    /* Hit this frame (and not setting up or dying): answer the hit. */
    if (t->act[0] != QUEEN_LEECH_ACT_INIT && t->act[0] != QUEEN_LEECH_ACT_PLAY_DEATH && t->hitPending) {
        QueenLeech_AnswerHit(t);
    }
    /* Count down the waits before it may use attack 0 and attack 2 (the spit) again. */
    if (v->step0Timer > 0) {
        v->step0Timer--;
    }
    if (v->step2Timer > 0) {
        v->step2Timer--;
    }
    Enemy_DecayKnockDown(t); /* wear off the build-up toward a stagger */
    D_006FB870[t->act[0]](t); /* run the current action */
    /* Move by what the animation says, unless the action asked not to. */
    if (t->skipRootMotion == 0) {
        Enemy_MoveByMotion(t);
    } else {
        memset(t->vel, 0, 12);
    }
    /* A sound that an action asked for some frames ago: play it when its wait runs out. */
    if (v->soundTimer != 0 && --v->soundTimer <= 0) {
        request_spatial_actor_sound_bank12((DrawObjFull *)t, v->soundId, 0);
        v->soundTimer = 0;
    }
    Enemy_AddToHittableList(t); /* put it on this frame's list of things that can be hit */
    /* The side joints, unless it is dying. Each odd-numbered joint swings by itself; the even-numbered joint before it
       mirrors it on the other side of the body. */
    if (t->act[0] != QUEEN_LEECH_ACT_PLAY_DEATH && t->active) {
        for (gQueenLeechLoop = 1; gQueenLeechLoop < 16; gQueenLeechLoop += 2) {
            QueenLeech_StepJointSwing(t, gQueenLeechLoop);
        }
        for (gQueenLeechLoop = 1; gQueenLeechLoop < 16; gQueenLeechLoop += 2) {
            joint = &gQueenLeechSwings[gQueenLeechLoop];
            Model_SetBoneAngles(&t->actor, joint->bone, joint->angles.v);
        }
        for (gQueenLeechLoop = 0; gQueenLeechLoop < 16; gQueenLeechLoop += 2) {
            joint = &gQueenLeechSwings[gQueenLeechLoop];
            joint->angles = joint[1].angles;
            joint->angles.v[0] = -joint->angles.v[0];
            joint->angles.v[1] = -joint->angles.v[1];
            joint->angles.v[2] = -joint->angles.v[2];
            Model_SetBoneAngles(&t->actor, joint->bone, joint->angles.v);
        }
    }
#ifdef VERSION_F2
    t->params[8] = *(u8 *)&t->tellOthers;
#endif
    QueenLeech_SendActionOnline(t); /* (online) tell the other players if the action changed */
    /* Keep it 20 units above the floor, and write its health in the room's record of this enemy (D_0071A04C is the
       health in gEnemySets, read through a name of its own). */
    if (t->act[0] != QUEEN_LEECH_ACT_PLAY_DEATH) {
        t->pos[1] = 20.0f + v->floorHeight;
    }
    D_0071A04C[t->set].hp = t->hp;
}

/* Action 0: sets the Queen Leech up.

   When the game runs it: on its first frame in the room.
   In: t, the Queen Leech. Out: nothing; it is 20 units above the floor, aimed at the first player in play, with its
   next step chosen. With no health left it is not drawn and counts as dead.
   Name: worked out from what it does.

   How the games differ: File 2 also clears the two waits between attacks.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_Init(Thing *t) {
    LeechTail *v = (LeechTail *)t;
    u8 kind;
    DrawObjFull *actor;
    u8 player;

    if (t->hp <= 0) { /* already dead: hidden, at the last piece of dying */
        t->visible = 0; /* not drawn */
        t->act[0] = QUEEN_LEECH_ACT_PLAY_DEATH;
        t->act[1] = 0;
        /* The original writes the same number twice. */
        t->act[2] = 99;
        t->act[2] = 99;
        return;
    }
    actor = (DrawObjFull *)t;
    set_push_wall(0, &actor); /* its body becomes the room's push wall 0, a wall characters cannot walk through
                                 (cleared when it dies) */
    player = Enemy_FindFirstPlayerInPlay(t);
    /* Its first target: the first player who is in the game. */
    t->target = gQueenLeechTarget = &gPlayers[player];
    t->targetIndex = gQueenLeechTarget->kind;
    t->targetDist = (f32)99999999;
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    QueenLeech_ChooseStep(t); /* choose its first step */
    t->visible = 1; /* drawn */
    t->castsShadow = 0;
    t->enemyFlags |= 0x201; /* aim skips it, partners too; undone below */
    QueenLeech_StartMotion(t, 0, 0, 0, 0.0f);
    t->moveScale = 1.0f;
    t->unkC80 = 0; /* (what it holds is not known yet) */
    t->skipRootMotion = 0;
    v->randomAttack = 0; /* no attack picked at random is under way */
    t->knockDown = 0;
    /* All enemy flags off: this undoes the 0x201 set above (the original does both). */
    t->enemyFlags = 0;
#ifdef VERSION_F2
    v->step0Timer = 0;
    v->step2Timer = 0;
#endif
    t->nextNode = 0;
    t->node = 0;
    t->maxHp = t->hp;
    /* Find the floor under it and stand 20 units above. */
    v->floorHeight = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
    t->pos[1] = 20.0f + v->floorHeight;
    for (gQueenLeechLoop = 0; gQueenLeechLoop < t->anims->per; gQueenLeechLoop++) {
        t->motionTracks[gQueenLeechLoop].keepMotion = 0;
    }
    /* Its shadow, the shapes attacks can hit, and its body sphere (the ball round its body that hits and walls test:
       four numbers kept in
       postureQuat, sphere and prevSphere). */
    t->shadowDef = D_0023AFF8[0];
    t->hitShape = VER(D_0023B000, D_24A000)[0];
    t->postureQuat = **D_006F4CCC[0];
    *(Vec4f *)t->sphere = t->postureQuat;
    *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    /* What it bumps into (collMask: a number whose yes/no marks each stand for a kind of wall or floor; which kinds
       0x20FFFF picks is not known yet); unk551 is 12 (not known yet); others look at its first bone (0). */
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 12;
    t->lookBone = 0;
    gQueenLeech = (DrawObjFull *)t; /* the rusted rods find it through this */
    v->effectCount = random_number(0) & 0x7F; /* its spit effects start at a random one of 128 */
    QueenLeech_InitJointSwings(t); /* start the side joints swaying */
    Actor_StartFollowEffect(t, 0);
    memset(t->prevAct, 0, 4); /* no last action (4 bytes) */
    memset(&t->timer0, 0, 8); /* its four timers at 0 (8 bytes, timer0 to timer3) */
}

/* Action 1: waiting and watching. Runs the current step from its table of waiting steps (jtbl_006FB890).
   QueenLeech_Update runs it every frame the Queen Leech is in action 1.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_RunMovingAction(Thing *t) {
    jtbl_006FB890[t->act[1]](t);
}

/* Waiting, steps 0 and 1: the Queen Leech idles for a random time.

   What the player sees: it sways in its resting pose and makes a sound. A player who comes within 1100 units is
   attacked.
   When the game runs it: once a frame in action 1, step 0 or 1.
   In: t, the Queen Leech. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_WaitIdleStep(Thing *t) {
    LeechTail *v = (LeechTail *)t;
    u8 motion;

    switch (t->act[2]) {
    case 0xFF:
        /* Piece 0xFF (the step has just started): (online) tell the others its place, heading, wait and step (message
           0x3D); piece 0 then runs straight after. */
        t->tellOthers = 0x3D;
    case 0:
        /* Piece 0: ask for sound 3 in 10 frames (a third of a second at 30 a second), pick one of four waits at random
           (D_0023AFF0), and start the step's
           resting animation unless it is playing already. D_0023AFD8 gives each waiting step its resting animation, as
           a row of D_006FBA74, the Queen Leech's table of animations (each row holds the game's number for one). */
        t->act[2] = 1;
        v->soundId = 3;
        v->soundTimer = 10 / gFrameStep;
        motion = D_0023AFD8[t->act[1]];
        t->timer1 = D_0023AFF0[random_number(1) & 3];
        t->timer1 /= gFrameStep;
        if ((u16)t->motionTracks[0].motion != D_006FBA74[motion].frame) {
            QueenLeech_StartMotion(t, D_0023AFD8[t->act[1]], 10, 0, 0.0f);
            return;
        }
        t->timer3 = 1; /* (what reads timer3 in this step is not known yet) */
        break;
    case 1:
        /* Piece 1: when the wait is over, choose what to do next. If it has a target and notices it within 1100 units,
           pick an attack at random. */
        if (--t->timer1 <= 0) {
            QueenLeech_ChooseNext(t, 1);
        }
        if (Enemy_PickTarget(t, 250) &&
            Enemy_NoticesIfRunHere(1100.0f, t, (s32)gQueenLeechTarget, QUEEN_LEECH_VIEW, 0)) {
            QueenLeech_PickRandomAction(t);
            return;
        }
        break;
    }
    Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][0]); /* move the animation on by one frame */
}

/* Waiting, step 2: the Queen Leech rears up.

   What the player sees: it lifts itself (animation 2), then holds the reared-up pose (3). A player who comes within
   1100 units is attacked.
   When the game runs it: once a frame in action 1, step 2.
   In: t, the Queen Leech. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_AlertStep(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        /* Piece 0xFF (the step has just started): (online) tell the others its place, heading, wait and step (message
           0x3D); piece 0 then runs straight after. */
        t->tellOthers = 0x3D;
    case 0:
        /* Piece 0: start rearing up, unless it already is. */
        t->act[2] = 1;
        if ((u16)t->motionTracks[0].motion != 0x66) {
            QueenLeech_StartMotion(t, 2, 0xA, 0, 0.0f); /* row 2, fading in over 10 frames */
            Actor_ClearTrackRestartMarks(&t->actor);
            break;
        }
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][0]); /* move the animation on by one frame */
        break;
    case 1:
        /* Piece 1: when it is up, hold the pose (row 3, fading in over 10 frames). */
        if (Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][0]) > 0) {
            t->act[2]++; /* on to the next piece */
            QueenLeech_StartMotion(t, 3, 0xA, 0, 0.0f);
        }
        break;
    case 2:
        /* Piece 2: at the pose's mark, choose what to do next; attack a target it notices within 1100 units. */
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][0]); /* move the animation on by one frame */
        if ((s8)t->motionTracks[0].event & 0x40) {
            QueenLeech_ChooseNext(t, 0);
        }
        if (Enemy_PickTarget(t, 0xFA) != 0) {
            if (Enemy_NoticesIfRunHere(1100.0f, t, (s32)gQueenLeechTarget, QUEEN_LEECH_VIEW,
                                                                               0) != 0) {
                QueenLeech_PickRandomAction(t);
                return;
            }
        }
        break;
    }
}

/* Waiting, step 3: the Queen Leech watches its target.

   What the player sees: it plays its watching animation (6) and makes a sound. A player who comes within 1100 units is
   attacked.
   When the game runs it: once a frame in action 1, step 3.
   In: t, the Queen Leech. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_WatchTargetStep(Thing *t) {
    LeechTail *v = (LeechTail *)t;

    /* Its interest in this target (a score that builds while it senses a player; 4000 is strong) has dropped under
       250: choose something else. */
    if (((s16 *)t->interest)[t->targetIndex] < 0xFA) {
        QueenLeech_ChooseNext(t, 1);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        /* Piece 0xFF (the step has just started): (online) tell the others its place, heading, health and step
           (message 0x40); piece 0 then runs straight after. */
        t->tellOthers = 0x40;
    case 0:
        t->act[2] = 1;
        v->soundId = 3;
        v->soundTimer = 0xA / gFrameStep;
        /* D_006FBA98 is row 6 of its table of animations (the watching animation). */
        if (D_006FBA98[0] != (u16)t->motionTracks[0].motion) {
            QueenLeech_StartMotion(t, 6, 0xA, 0, 0.0f);
        }
        return;
    case 1:
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][1]); /* move the animation on by one frame */
        if (Enemy_PickTarget(t, 0xFA) != 0) {
            if (Enemy_NoticesIfRunHere(1100.0f, t, (s32)gQueenLeechTarget, QUEEN_LEECH_VIEW,
                                                                               0) != 0) {
                QueenLeech_PickRandomAction(t);
                return;
            }
        }
        break;
    }
}

/* Waiting, steps 4 and 6: reared up, the Queen Leech watches all the players.

   What the player sees: it rears up and holds. When a player comes within 1100 units it gets ready to strike.
   When the game runs it: once a frame in action 1, step 4 or 6. Step 6 is the same played at one and a half times the
   speed, after a hit that could not hurt it.
   In: t, the Queen Leech. Out: nothing.

   The pieces, by the number in o->act[2]: 0xFF and 0 start or carry on the rearing up; 1 finishes it; 2 holds the pose
   and looks for players; 3 only plays the animation.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_WatchPlayersStep(Thing *t) {
    f32 speed;
    u8 player;

    if (t->act[1] == 6) {
        speed = 1.5f;
    } else {
        speed = gEnemySpeeds[t->speedRow][0];
    }
    switch (t->act[2]) {
    default:
        return;
    case 0xFF:
        /* Piece 0xFF (the step has just started): (online) tell the others its place, heading, health and step
           (message 0x40); piece 0 then runs straight after. */
        t->tellOthers = 0x40;
    case 0:
        /* Step 6 comes after a hit it shrugged off: its count of hits towards a knock-down starts again. */
        if (t->act[1] == 6) {
            t->knockDown = 0;
        }
        /* Carry on from the animation it is in: rearing up (piece 1), holding (piece 2), or anything else (start
           rearing). */
        switch ((u16)t->motionTracks[0].motion) {
        case 0x66:
            t->act[2] = 1;
            break;
        case 0x67:
            t->act[2] = 2;
            break;
        default:
            t->act[2] = 1;
            QueenLeech_StartMotion(t, 2, 10, 0, 0.0f);
            Actor_ClearTrackRestartMarks(&t->actor);
            return;
        }
        Actor_AdvanceMotionTracks(t, speed); /* move the animation on by one frame */
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, speed); /* move the animation on by one frame */
        /* At the mark: is a player within 1100 game units? Then get ready to strike (step 5). If none (the answer
           0; a player found is answered as their number plus 1) or another machine runs the Queen Leech (0xFF), hold
           the pose. */
        if (t->motionTracks[0].event & 0x40) {
            player = QueenLeech_FindPlayerWithin(t, 1100.0f);
            switch (player) {
            case 0:
            case 0xFF:
                t->act[2]++; /* on to the next piece */
                QueenLeech_StartMotion(t, 3, 10, 0, 0.0f);
                break;
            default:
                t->act[0] = QUEEN_LEECH_ACT_RUN_MOVING_ACTION;
                t->act[1] = 5;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                break;
            }
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, speed); /* move the animation on by one frame */
        /* Piece 2: the same look for a player; if none, attack a target it notices within 1100 units. */
        player = QueenLeech_FindPlayerWithin(t, 1100.0f);
        if (player != 0xFF && player != 0) {
            t->act[0] = QUEEN_LEECH_ACT_RUN_MOVING_ACTION;
            t->act[1] = 5;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        if (Enemy_PickTarget(t, 250) &&
            Enemy_NoticesIfRunHere(1100.0f, t, (s32)gQueenLeechTarget, QUEEN_LEECH_VIEW, 0)) {
            QueenLeech_PickRandomAction(t);
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][0]); /* move the animation on by one frame */
        break;
    }
}

/* Waiting, step 5: the Queen Leech gets ready to strike.

   What the player sees: reared up, it draws back ("ready to strike": row 7 of its table, the game's animation 0x70),
   then strikes at a player in reach. If every player has
   moved more than 1100 units away it goes back to watching.
   When the game runs it: once a frame in action 1, step 5.
   In: t, the Queen Leech. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_EnterAttackStep(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        /* Piece 0xFF (the step has just started): (online) tell the others its place, heading, health and step
           (message 0x40); piece 0 then runs straight after. */
        t->tellOthers = 0x40;
    case 0:
        /* Piece 0: by the animation it is in: finish rearing up first (piece 1), or start "ready to strike" (piece 2).
           */
        switch ((u16)t->motionTracks[0].motion) {
        case 0x66:
            if (Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][0]) > 0) {
                t->act[2] = 2;
                QueenLeech_StartMotion(t, 7, 10, 0, 0.0f);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            } else {
                t->act[2] = 1;
            }
            break;
        case 0x67:
            t->act[2] = 2;
            QueenLeech_StartMotion(t, 7, 10, 0, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            break;
        case 0x70:
            t->act[2] = 2;
            Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][0]); /* move the animation on by one frame */
            break;
        default:
            t->act[2] = 1;
            QueenLeech_StartMotion(t, 2, 10, 0, 0.0f);
            Actor_ClearTrackRestartMarks(&t->actor);
            break;
        }
        break;
    case 1:
        /* Piece 1: at the rearing-up's mark, start "ready to strike". */
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][0]); /* move the animation on by one frame */
        if (t->motionTracks[0].event & 0x40) {
            t->act[2]++; /* on to the next piece */
            QueenLeech_StartMotion(t, 7, 10, 0, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        /* Piece 2: try an attack; with no player within 1100 units, back to watching (step 4). */
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][0]); /* move the animation on by one frame */
        Enemy_PickTarget(t, 250);
        if (QueenLeech_TryAttack(t)) {
            return;
        }
        if ((u8)QueenLeech_FindPlayerWithin(t, 1100.0f) == 0) {
            t->act[0] = QUEEN_LEECH_ACT_RUN_MOVING_ACTION;
            t->act[1] = 4;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        }
        break;
    }
}

/* Action 2: attacking. Runs the current step.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_RunAttackAction(Thing *t) {
    jtbl_006FB8B0[t->act[1]](t);
}

/* Attack, step 0: a strike with a wind-up. (The step 3 tests below never pass: step 3 runs QueenLeech_AttackStep.
   They are in the original.)

   What the player sees: the Queen Leech draws back (animation 12), then strikes with its mouth.
   When the game runs it: once a frame in action 2, step 0.
   In: t, the Queen Leech. Out: nothing; it may not use this attack again for 6 seconds.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_AttackWithWindupStep(Thing *t) {
    LeechTail *v = (LeechTail *)t;

    if (t->act[1] == 3) {
        v->step3Phase = 1; /* the rusted rods watch this number: 1 lets a falling cluster carry on */
    }
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        /* (online) tell the others its place and heading (message 0x4A); piece 0 then runs straight after */
        t->tellOthers = 0x4A;
    case 0:
        t->act[2]++; /* on to the next piece */
        QueenLeech_StartMotion(t, 12, 10, 0, 0.0f);
        break;
    case 1:
        /* Piece 1: at the wind-up's mark, start the strike for this step (D_0023AFE8 gives each attack step its
           animation row), ask for sound 2 in 10 frames, and pick a random number from 0 to 7 (unkC37; what reads it
           is not known yet). */
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][2]); /* move the animation on by one frame */
        if (t->motionTracks[0].event & 0x40) {
            t->act[2]++; /* on to the next piece */
            QueenLeech_StartMotion(t, D_0023AFE8[t->act[1]], 10, 0, 0.0f);
            v->soundId = 2;
            v->soundTimer = 10 / gFrameStep;
            Actor_ClearTrackRestartMarks(&t->actor);
            t->unkC37 = random_number(1) & 7;
        }
        return;
    case 2:
        /* Piece 2: at the strike's mark, start the 6-second wait and choose what to do next. */
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][2]); /* move the animation on by one frame */
        if (t->motionTracks[0].event & 0x40) {
            if (t->act[1] == 0) {
                v->step0Timer = 360 / gFrameStep;
            }
            QueenLeech_ChooseNext(t, 0);
        }
        break;
    }
}

/* Attack, steps 1 and 3: a strike with no wind-up. Step 3 is the attack that calls the rusted rods down.

   What the player sees: the Queen Leech strikes at once. In step 3, rods fall in ahead of it.
   When the game runs it: once a frame in action 2, step 1 or 3.
   In: t, the Queen Leech. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_AttackStep(Thing *t) {
    LeechTail *v = (LeechTail *)t;
    u8 motion;

    if (t->act[1] == 3) {
        v->step3Phase = 1; /* the rusted rods watch this number: 1 lets a falling cluster carry on */
    }
    switch (t->act[2]) {
    default:
        return;
    case 0xFF:
        t->act[2] = 0;
        /* (online) tell the others its place and heading (message 0x4A); piece 0 then runs straight after */
        t->tellOthers = 0x4A;
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->act[1] == 3) {
            v->step3Phase = 2; /* 2: the waiting rods take their places now */
        }
        /* Start the strike for this step (D_0023AFE8 gives its animation row; carry it on if it is playing), and ask
           for sound 2 in 10 frames. */
        motion = D_0023AFE8[t->act[1]];
        if ((u16)t->motionTracks[0].motion == D_006FBA74[motion].frame) {
            Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][2]); /* move the animation on by one frame */
        } else {
            QueenLeech_StartMotion(t, motion, 0xA, 0, 0.0f);
        }
        v->soundId = 2;
        v->soundTimer = 0xA / gFrameStep;
        t->unkC37 = random_number(1) & 7;
        break;
    case 1:
        /* Piece 1: at the strike's mark, choose what to do next. */
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][2]); /* move the animation on by one frame */
        if ((s8)t->motionTracks[0].event & 0x40) {
            if (t->act[1] == 0) { /* never true here (steps 1 and 3); kept from the original */
                v->step0Timer = 360 / gFrameStep;
            }
            QueenLeech_ChooseNext(t, 0);
        }
        break;
    }
}

/* Attack, step 2: the spit.

   What the player sees: the Queen Leech spits four shots at once from its head.
   When the game runs it: once a frame in action 2, step 2.
   In: t, the Queen Leech. Out: nothing; it may not spit again for 3 seconds, and goes back to waiting.
   Name: worked out from what it does.

   How the games differ: the shots are of kind 11 in File 1 and kind 6 in File 2.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_SpitStep(Thing *t) {
    LeechTail *v = (LeechTail *)t;
    s32 i;
    f32 *pos;

    switch (t->act[2]) {
    default:
        return;
    case 0xFF:
        t->act[2] = 0;
        /* (online) tell the others its place and heading (message 0x4A); piece 0 then runs straight after */
        t->tellOthers = 0x4A;
    case 0:
        t->act[2]++; /* on to the next piece */
        QueenLeech_StartMotion(t, D_0023AFE8[t->act[1]], 10, 0, 0.0f);
        Actor_ClearTrackRestartMarks(&t->actor);
        break;
    case 1:
        /* Piece 1: at frame 50 of the animation, fire four shots from bone 17 of its skeleton (probably its head), 90
           game units up and 90 back. The bone's own place is moved by that, not a copy of it. */
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][0]); /* move the animation on by one frame */
        if (!(t->motionTracks[0].frame < 50.0f)) {
            t->act[2]++; /* on to the next piece */
            pos = ((FlBone **)t->model->blockTable)[17]->world[3];
            pos[1] += 90.0f;
            pos[2] -= 90.0f;
            i = 0;
            do {
                Shot_Create((DrawObjFull *)t, t->mtx, pos, t->rot, VER(11, 6), i);
                i = (u8)(i + 1);
            } while (i < 4);
            v->effectCount++; /* the next of its 128 spit effects next time */
            v->effectCount &= 0x7F;
        }
        break;
    case 2:
        /* Piece 2: when the animation ends, start the 3-second wait and go to one of the waiting steps, picked at
           random from the eight in D_0023AFE0. */
        if (Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][0]) > 0) {
            v->step2Timer = 180 / gFrameStep;
            t->act[0] = QUEEN_LEECH_ACT_RUN_MOVING_ACTION;
            t->act[1] = D_0023AFE0[random_number(1) & 7];
            t->act[2] = 0xFF;
            t->act[3] = 0;
        }
        break;
    }
}

/* Action 3: hurt. QueenLeech_Update runs it every frame after a hit; you see it flinch or stagger. It notes in the
   room's record of this enemy that it was hurt (mark 0x10 of the record's dead byte), remembers who hurt it, and runs
   the current step.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_RunHurtAction(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    gQueenLeechAttacker = t->partner;
    jtbl_006FB8C0[t->act[1]](t); /* its hurt step, from its table of hurt steps */
}

/* Action 4: the Queen Leech dies.

   What the player sees: it thrashes (animation 13), then collapses (14) while bursts of water go off around it, and at
   the end it is gone.
   When the game runs it: once a frame in action 4.
   In: t, the Queen Leech. Out: nothing.

   The pieces, by the number in o->act[2]:
        0        (killed on this machine) the usual reaction to a hit, and the kill counted for the attacker
        0xFF     the start: no health, the room's record says dead, the thrashing animation
        1        thrash for 90 / gFrameStep (90 60ths: a second and a half) or until the animation ends; then
                 collapse; push wall 0 is cleared (its body no longer blocks characters)
        2        collapse up to frame 334
        3        to the animation's end; then it is not drawn
   Beside them, act[3] moves the body to a fixed place one frame after the collapse starts: x 5800, z 4525, 950 below
   the room's zero height (probably out of sight under the water). The animations play at 0.8 speed (kPointEight, the
   game's stored 0.8: eight tenths of a frame each frame).
   The field "pickup" counts the water bursts here (no item is involved).
   Name: worked out from what it does.

   How the games differ: File 1 also sets The Hive's room flag 0x13 (to 0 when the collapse starts, to 1 at the end;
   what it switches is not known yet). File 2 turns the body to face half a turn round at the start.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_PlayDeath(Thing *t) {
    f32 pos[3];
    f32 scale[3];
    u8 finished;
    s32 sound;
    s32 effect;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gQueenLeechAttacker = (Character *)t->partner;
    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
        Player_CountHit(gQueenLeechAttacker);
        /* Piece 0 then runs on into piece 0xFF, the start. */
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x46; /* (online) tell the others it died, and the hit that killed it (message 0x46) */
        }
        t->act[2] = 1;
        t->act[3] = 0;
        t->hasGoal = 0;
#ifdef VERSION_F2
        t->rot[1] = -0x8000;
#endif
        t->hp = -1;
        D_0071A04C[t->set].hp = -1;
        t->timer0 = 90 / gFrameStep;
        t->pickup = random_number(1) & 7;
        t->timer3 = 1;
#ifndef VERSION_F2
        /* File 1 writes the set health again after picking the first burst place at random (pickup above). */
        D_0071A04C[t->set].hp = -1;
#endif
        QueenLeech_StartMotion(t, 13, 0, 0, 0.0f);
        Actor_ClearTrackRestartMarks(&t->actor);
        break;
    case 1:
        finished = 0;
        if (--t->timer0 <= 0) {
            finished = 1;
        }
        if (Actor_AdvanceMotionTracks(t, kPointEight)) {
            finished = 1;
        }
        if (finished) {
            t->act[2]++; /* on to the next piece */
            QueenLeech_StartMotion(t, 14, 10, 0, 0.0f);
            Actor_ClearTrackRestartMarks(&t->actor);
#ifndef VERSION_F2
            Hive_SetRoomFlag(0x13, 0);
#endif
            clear_push_wall(0);
            t->act[3] = 1;
            t->timer0 = 1;
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, kPointEight); /* move the animation on by one frame */
        if (!(t->motionTracks[0].frame < 334.0f)) {
            t->act[2]++; /* on to the next piece */
            t->moveFlags |= 7; /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it */
        }
        break;
    case 3:
        t->moveFlags |= 7; /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it */
        if (Actor_AdvanceMotionTracks(t, kPointEight)) {
            t->act[2] = 99;
            t->visible = 0; /* not drawn */
#ifndef VERSION_F2
            Hive_SetRoomFlag(0x13, 1);
#endif
            clear_push_wall(0);
        }
        break;
    default:
        t->moveFlags |= 7; /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it */
        break;
    }
    /* The move to its final place, beside the pieces above. The timer that timed the thrashing now counts the one frame
       before the move. */
    switch (t->act[3]) {
    case 0:
        break;
    case 1:
        if (--t->timer0 < 0) {
            t->act[3]++;
            t->moveFlags |= 7; /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it */
            t->pos[0] = 5800.0f;
            t->pos[1] = -950.0f;
            t->pos[2] = 4525.0f;
            *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
        }
        break;
    default:
        t->moveFlags |= 7; /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it */
        break;
    }
    /* While it collapses, between frames 160 and 340: every 10 to 17 frames, two bursts on the water at the next of
       the places round the body (D_006FB8E0; at twice the usual size), with one of two sounds. The count goes from a
       random start to 6, then starts again at random; place 7 comes only from the random start. */
    if (D_006FBA74[14].frame == (u16)t->motionTracks[0].motion) {
        if (!(t->motionTracks[0].frame < 160.0f) && t->motionTracks[0].frame <= 340.0f && --t->timer3 <= 0) {
            sound = 0;
            t->timer3 = (random_number(1) & 7) + 10;
            scale[0] = 2.0f;
            scale[1] = 2.0f;
            scale[2] = 2.0f;
            t->pickup &= 7;
            effect = t->pickup;
            pos[0] = t->pos[0] + D_006FB8E0[effect].x;
            pos[1] = 100.0f + t->pos[1];
            pos[2] = t->pos[2] + D_006FB8E0[effect].z;
            Effect_SpawnSurfaceEffectOnFloor(pos, scale, 1);
            Effect_SpawnSurfaceEffectOnFloor(pos, scale, 4);
            sound += random_number(1) & 1;
            request_spatial_actor_sound_bank12((DrawObjFull *)t, sound, 0);
            t->pickup++;
            if (t->pickup >= 7) {
                t->pickup = random_number(1) & 7;
            }
        }
        /* Once a second, (online) tell the others again that it is dying (message 0x59, the same as 0x46). */
        if (Enemy_TickEverySecond(t)) {
            t->tellOthers = 0x59;
        }
    }
}

/* Chooses the Queen Leech's next step.

   When the game runs it: at set-up, and from the steps when one ends.
   In: t, the Queen Leech. Out: nothing; act[0] to act[3] are set for the next step.

   How it chooses:
        its target cannot be attacked (in motion kind 0x41, out of the game, or with status mark 8; what 0x41 and 8
        are is not known yet): watch the players (step 4)
        it is playing row 10 of its animations: rest (step 0)
        a player is in reach: attack (QueenLeech_TryAttack)
        otherwise: a waiting step at random from one of four rows of D_006FB900, eight steps each. The row depends on
        whether it is reared up, and whether a player is near (within 800 units when reared up, 500 when not).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_ChooseStep(Thing *t) {
    u8 row;
    u16 motion;

    if (Char2_IsInMotion41(gQueenLeechTarget) ||
        Char_IsOutOfGame(gQueenLeechTarget, 0) || (gQueenLeechTarget->status & 8)) {
        t->act[0] = QUEEN_LEECH_ACT_RUN_MOVING_ACTION;
        t->act[1] = 4;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        return;
    }
    if (D_006FBA74[10].frame == (u16)t->motionTracks[0].motion) {
        t->act[0] = QUEEN_LEECH_ACT_RUN_MOVING_ACTION;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        return;
    }
    if (QueenLeech_TryAttack(t)) {
        return;
    }
    motion = t->motionTracks[0].motion;
    if ((u32)(motion - 0x66) <= 1U || motion == 0x70) {
        if (QueenLeech_FindPlayerWithin(t, 800.0f)) {
            row = 3;
        } else {
            row = 2;
        }
    } else {
        if (QueenLeech_FindPlayerWithin(t, 500.0f)) {
            row = 1;
        } else {
            row = 0;
        }
    }
    gQueenLeechRandom = random_number(1) & 7;
    t->act[0] = QUEEN_LEECH_ACT_RUN_MOVING_ACTION;
    t->act[1] = D_006FB900[row][gQueenLeechRandom];
    t->act[2] = 0xFF;
    t->act[3] = 0;
}

/* Tries to start an attack on a player.

   In: t, the Queen Leech. Out: 1 when an attack was started (that player is now the target); 0 when not. Only the
   machine that runs the Queen Leech decides; on the other machines the answer is always 0.
   When the game runs it: as it picks its next step (QueenLeech_ChooseStep) and as it rears up to attack
   (QueenLeech_EnterAttackStep).
   Name: worked out from what it does.

   How the games differ: the status value for "cannot be attacked" (one exact value of the player's status marks;
   what it shows is not known yet) is 0x178 in File 1 and 0x1C8 in File 2.

   Games: Both games.
   Versions: Japanese. */
s32 QueenLeech_TryAttack(Thing *t) {
    s16 i;
    DrawObjFull *p;
    u8 r;

    if (!(Enemy_IsRunByThisMachine(t) & 0xFF)) {
        return 0;
    }
    /* Each of the four players in its list (unkBB6: player numbers; what orders the list is not known yet) who is in
       the game and can be attacked: does an attack suit the distance? Every player is judged by the distance to its
       current target (t->targetDist), as in the original. */
    for (i = 0; i < 4; i++) {
        p = &gPlayers[t->unkBB6[i]];
        if (p->status == VER(0x178, 0x1C8)) {
            continue;
        }
        if (Char_IsOutOfGame(p, 0) == 0) {
            r = QueenLeech_PickAttackByDistance(t, t->targetDist);
            if (r != 0xFF) {
                t->act[0] = QUEEN_LEECH_ACT_RUN_ATTACK_ACTION;
                t->act[1] = r;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                t->targetIndex = i;
                t->target = &gPlayers[t->unkBB6[i]];
                return 1;
            }
        }
    }
    return 0;
}

/* Picks the attack that suits how far the target is.

   In: t, the Queen Leech; dist, the distance to the target. Out: the attack step: 0 (strike with wind-up), 1 (strike),
   2 (spit), 3 (strike and call rods); or 0xFF for no attack.

   How it picks:
        another machine runs it: none
        the Queen Leech is at z under 3860 game units (its place front to back in the room): spit
        the target is over 1100 game units away: none
        reared up: strike within 700; strike and call rods within 900; else none
        not reared up: the wind-up strike within 700 if its 6-second wait is over; else the spit if its wait is over;
        else the wind-up strike
   When the game runs it: from QueenLeech_TryAttack, for each player who could be attacked.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
u8 QueenLeech_PickAttackByDistance(Thing *t, f32 dist) {
    LeechTail *v = (LeechTail *)t;
    u16 motion;

    if (!(Enemy_IsRunByThisMachine(t) & 0xFF)) {
        return 0xFF;
    }
    if (t->pos[2] < 3860) {
        return 2;
    }
    if (!(dist <= 1100)) {
        return 0xFF;
    }
    motion = t->motionTracks[0].motion;
    if ((u32)(motion - 0x66) <= 1U || motion == 0x70) {
        if (dist <= 700.0f) {
            return 1;
        }
        if (dist <= 900.0f) {
            return 3;
        }
        return 0xFF;
    }
    if (v->step0Timer == 0 && dist <= 700.0f) {
        return 0;
    }
    if (v->step2Timer <= 0) {
        return 2;
    }
    return 0;
}

/* Answers a hit on the Queen Leech.

   What the player sees: the hit's effect; the Queen Leech flinches, staggers, shrugs the hit off, or dies.
   When the game runs it: from QueenLeech_Update, on a frame in which it was hit.
   In: t, the Queen Leech. Out: 1 when the hit changed what it is doing; 0 when not (or when it died: action 4 is
   started).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 QueenLeech_AnswerHit(Thing *t) {
    LeechTail *v = (LeechTail *)t;
    u16 motion;
    u8 mode;
    s8 result;

    gQueenLeechAttacker = Enemy_FindAttacker(t);
    t->partner = gQueenLeechAttacker;
    /* Reared up, a hit from a player counts only for some weapons (Char_ClassifyByteBCD gives the class of what the
       player holds: classes 0 and 2 do nothing). */
    if (gQueenLeechAttacker->type == 0) {
        motion = t->motionTracks[0].motion;
        if ((u32)(motion - 0x66) <= 1U || motion == 0x70) {
            mode = Char_ClassifyByteBCD(gQueenLeechAttacker);
            if (mode == 2 || mode == 0) {
                t->hitPending = 0;
                return 0;
            }
        }
    }
    /* Take the damage off. result is 1 when the hit killed it, and 2 when its count of hits towards a knock-down
       reached 1000 (Enemy_ApplyHitDamage). */
    result = Enemy_ApplyHitDamage(t, gQueenLeechAttacker, 1000);
    gHitEffects[t->hitKind](t, 0x13); /* the effect for this kind of hit, on an enemy of type 19 (0x13) */
    D_0071A04C[t->set].hp = t->hp; /* the room's record of its health */
    Player_ClearFrameCounterD2C(gQueenLeechAttacker); /* (what this counter counts is not known yet) */
    /* Killed: start dying, and count the kill for the attacker. */
    if (result == 1) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        t->act[0] = QUEEN_LEECH_ACT_PLAY_DEATH;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        Player_CountHit(gQueenLeechAttacker);
        return 0;
    }
    QueenLeech_ShrugOffHitInPoses(t);
    v->response = Enemy_AddKnockDown(t);
    /* By the hit's strength: 0 nothing (or step 6 of waiting, when result is 2); 1 flinch; 2 stagger; anything else
       only goes back to step 0 of its action. When result is 2 the flinch or stagger gives way to step 6: reared up
       and watching, at speed. A flinch or stagger also stops its own attack touching anyone (contact flag 1) and
       sets timer2 to 8 / gFrameStep (8 60ths of a second, about a seventh of a second). */
    switch (t->hitStrength) {
    case 0:
        if (result == 2) {
            t->act[0] = QUEEN_LEECH_ACT_RUN_MOVING_ACTION;
            t->act[1] = 6;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return 1;
        }
        return 0;
    case 1:
        t->timer2 = 8 / gFrameStep;
        t->contactFlags |= 1;
        t->act[0] = QUEEN_LEECH_ACT_RUN_HURT_ACTION;
        t->act[1] = 1;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        if (result == 2) {
            t->act[0] = QUEEN_LEECH_ACT_RUN_MOVING_ACTION;
            t->act[1] = 6;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        } else {
            t->act[1] = 1;
        }
        break;
    case 2:
        t->timer2 = 8 / gFrameStep;
        t->contactFlags |= 1;
        t->act[0] = QUEEN_LEECH_ACT_RUN_HURT_ACTION;
        t->act[1] = 2;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        if (result == 2) {
            t->act[0] = QUEEN_LEECH_ACT_RUN_MOVING_ACTION;
            t->act[1] = 6;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        }
        break;
    default:
        t->act[1] = 0;
        break;
    }
    return 1;
}

/* On a machine that does not run the Queen Leech (another player's machine runs the room it is in, and so the Queen
   Leech): puts it in its resting step with a random wait.

   Out: 1 when that was done; 0 when this machine runs the Queen Leech (nothing is changed). Its random action pick
   (QueenLeech_PickRandomAction) asks it first. The wait is one of four (D_0023AFF0), in 60ths of a second, halved by
   gFrameStep.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 QueenLeech_YieldToRoomOwner(Thing *t) {
    if (!(Enemy_IsRunByThisMachine(t) & 0xFF)) {
        t->act[0] = QUEEN_LEECH_ACT_RUN_MOVING_ACTION;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->timer1 = D_0023AFF0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        return 1;
    }
    return 0;
}

/* Makes a hit count as the weakest kind (strength 0) while the Queen Leech is in one of four animations: 0x66 (rearing
   up) or 0xC8, 0xC9 and 0xD3 (what they show is not known yet). A hit from another enemy (hitter type 2) keeps its
   strength.

   What the player sees: in those poses your hits do not make it flinch or stagger.
   When the game runs it: as it answers each hit (QueenLeech_AnswerHit).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_ShrugOffHitInPoses(Thing *t) {
    u16 m;

    if (t->hitterType != 2) {
        m = t->motionTracks[0].motion;
        if (m == 0x66 || (u32)(m - 0xC8) <= 1U || m == 0xD3) {
            t->hitStrength = 0;
        }
    }
}

/* Returns 1 when the Queen Leech has a saved place to glide back to, 0 when not: when the action to take up after the
   glide (slideAct[0], sent by another player's machine with the place) is 1, waiting and watching.

   When the game runs it: from QueenLeech_CanGlideToSavedPlace.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 QueenLeech_HasSavedPlace(Thing *t) {
    return t->slideAct[0] == 1;
}
