/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_f1.c */
/* The mutant shark Neptune (enemy type 26), File 1: setting it up, the lunge and bite, and swimming. The top of
   neptune_shark_actions_f1.c explains the actions and the two kinds of shark.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "neptune_shark.h"
#include "actor_steps_f2.h"
#include "caterpillar.h"
#include "thanatos.h"
#include "caterpillar_init_f1.h"
#include "game_enemies_neptune_shark_decls.h"
#include "game_enemies_neptune_shark_types.h"
#include "enemy_splash.h"
#include "capcom/lobby_a.h"
#include "enums/act_neptune_shark.h"


extern Vec4f **D_006F4CE8[];
/* Returns 1 when the enemy notices the actor p within the view (range: how wide) and distance given. Code note:
   declared here as giving a full-size number so the call below tests the answer as the original does (match). */
s32 Enemy_Notices(Thing *t, void *p, u32 range, s32 a, f32 far);

/* Action 0: sets the shark up.

   When the game runs it: on the shark's first frame in the room.
   In: t, the shark. Out: nothing; it is at the water's surface, in action 1, aimed at the first player in play. A shark
   with no health starts as a floating body instead.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_Init(Thing *t) {
    DrawObjFull *p;
    Vec4f *q;

    /* Its first target: the first player who is in the game. */
    p = &gPlayers[Enemy_FindFirstPlayerInPlay(t)];
    gNeptuneTarget = (Thing *)p;
    t->target = p;
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    Neptune_StartIdleAction(t); /* action 1, at the step for its kind */
    t->visible = 1; /* drawn */
    t->castsShadow = 0;
    t->enemyFlags |= 0x201; /* aim skips it, partners too; undone below */
    Neptune_StartMotion(t, 0, 0, 0, 0.0f);
    t->moveScale = 1.0f;
    t->unkC80 = 0; /* (what unkC80 and unkCE6 hold is not known yet) */
    t->skipRootMotion = 0;
    t->unkCE6 = 0;
    /* All enemy flags off: this undoes the 0x201 set above (the original does both). */
    t->enemyFlags = 0;
    t->nextNode = 0;
    t->node = 0;
    t->targetIndex = 0;
    t->maxHp = t->hp;
    /* Clear every animation layer's "start over" mark (the mark makes a layer restart its animation). */
    for (gNeptuneLoop = 0; gNeptuneLoop < t->anims->per; gNeptuneLoop++) {
        t->motionTracks[gNeptuneLoop].keepMotion = 0;
    }
    /* Its shadow, the shapes attacks can hit, and its body sphere for its kind (the ball round its body that hits and
       walls test: four numbers, its centre and size, kept in postureQuat, sphere and prevSphere). */
    t->shadowDef = D_0023B0B8[0];
    t->hitShape = D_0023B0C0[0];
    q = D_006F4CE8[0][t->unk4];
    t->postureQuat = *q;
    *(Vec4f *)t->sphere = t->postureQuat;
    *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    t->pos[1] = -1280.0f; /* the water's surface */
    /* What it bumps into (collMask: a number whose yes/no marks each stand for a kind of wall or floor; which kinds
       0x20FFFF picks is not known yet); unk551 is 4 (not known yet); others look at bone 4. */
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 4;
    t->lookBone = 4;
    t->turnSpeed = 0x100; /* how fast it turns: 0x100 a tick (about 1.4 degrees) */
    t->turnSpeed2 = 0x180; /* and its faster turn: 0x180 (about 2.1 degrees) */
    Actor_StartFollowEffect(t, 1); /* the splash that follows the shark */
    /* Already dead: floating (action 4 at its last piece: act[2] 2 and act[3] 99 only hold the pose), 20 units
       higher, with no shadow and the floating animation (15). */
    if (t->hp <= 0) {
        t->act[0] = NEPTUNE_SHARK_ACT_DIE_AND_FLOAT;
        t->act[1] = 0;
        t->act[2] = 2;
        t->act[3] = 99;
        t->noFloor = 1; /* it is not put on the floor */
        t->pos[1] += 20.0f;
        t->shadowDef = NULL;
        Neptune_StartMotion(t, 15, 10, 0, 0.0f);
    }
    memset(t->prevAct, 0, 4); /* no last action (4 bytes) */
    memset(&t->timer0, 0, 8); /* its four timers at 0 (8 bytes, timer0 to timer3) */
}

/* Attack, steps 1 and 2: the swimming shark dives, comes up beside its target, lunges and bites.

   What the player sees: the shark goes under, surfaces 400 units from the character and lunges. A character it catches
   is bitten; if it misses, it turns away.
   When the game runs it: once a frame in action 2, step 1 or 2.
   In: t, the shark. Out: nothing.

   The pieces, by the number in o->act[2]:
        0xFF, 0  start the dive animation (6)
        1        when the dive ends: move to 400 units from the target, facing it, and start the lunge (7)
        2        when the lunge ends: bite (8) if it caught someone, else recover (9, piece 4)
        3        the bite; then recover (9)
        4        the recovery; then get ready for the next attack
   Beside them, act[3] watches for the catch: when the shark touches someone (the victim's side answers grabAnswer 1:
   caught) and can take them as its target, it marks them grabbed.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_LungeAndBite(Thing *t) {
    NeptuneGrabView *gv = (NeptuneGrabView *)t;
    Angles16 ang;
    f32 v[3];
    f32 out[3];
    f32 ref[3];

    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        /* (online) tell the others its place, heading, step and route point (message 0x41); then straight on into
           piece 0 */
        t->tellOthers = 0x41;
    case 0:
        t->act[2]++; /* on to the next piece */
        t->act[3] = 0;
        t->grabAnswer = 0;
        Neptune_StartMotion(t, 6, 10, 0, 0.0f);
        /* For the attack it takes the body sphere (the ball round its body that hits test) of kind 0 (D_006F4CE8
           holds one for each kind), kept in postureQuat, sphere and prevSphere. */
        t->postureQuat = *D_006F4CE8[0][0];
        *(Vec4f *)t->sphere = t->postureQuat;
        *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
        return;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            /* Where to come up: 400 units from the target, on the line from the target to a fixed point of the pool
               (1700, -1280, 6800; probably its middle, at the water's surface), then turned to face the target. */
            ref[0] = 1700.0f;
            ref[1] = -1280.0f;
            ref[2] = 6800.0f;
            Geom_PitchAndHeadingTo(&ang.x, gNeptuneTarget->pos, ref);
            v[2] = 400.0f;
            v[0] = 0.0f;
            v[1] = 0.0f;
            Vec_RotateByAngles(ang, v, out);
            t->pos[0] = gNeptuneTarget->pos[0] + out[0];
            t->pos[2] = gNeptuneTarget->pos[2] + out[2];
            Geom_PitchAndHeadingTo(&ang.x, t->pos, gNeptuneTarget->pos);
            t->rot[1] = ang.y;
            Neptune_StartMotion(t, 7, 10, 0, 0.0f);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            /* It caught someone: tell the victim it is caught (its grabAnswer becomes 0x62, 98, the caught answer the
               zombies' grabs also use) and bite. */
            if (t->grabAnswer == 1) {
                t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
                t->act[2]++; /* on to the next piece */
                ((Thing *)t->found)->grabAnswer = 0x62;
                Neptune_StartMotion(t, 8, 0, 0, 0.0f);
                Actor_ClearTrackRestartMarks(t);
            } else {
                t->act[2] = 4;
                Neptune_StartMotion(t, 9, 10, 0, 0.0f);
                Actor_ClearTrackRestartMarks(t);
                return;
            }
        }
        break;
    case 3:
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Neptune_StartMotion(t, 9, 10, 0, 0.0f);
            Actor_ClearTrackRestartMarks(t);
        }
        break;
    case 4:
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Neptune_ResetForNextAttack(t);
            return;
        }
        break;
    }
    /* The catch, beside the pieces above. */
    switch (t->act[3]) {
    case 0:
        if (t->grabAnswer == 1) {
            t->act[3] = 1;
            if (Enemy_TakeTouchedAsTarget(t) != 0) {
                t->act[3] = 2;
                gv->grabbed = 1;
            }
        }
        break;
    case 1:
        break;
    case 2:
        gv->grabbed = 1;
        break;
    }
}

/* Chase, step 1: the shark swims at a player who is in the water.

   What the player sees: the shark swims toward the character, turning round when it has swum past, and attacks from
   within 500 units.
   When the game runs it: once a frame in action 5, step 1.
   In: t, the shark. Out: nothing.

   The pieces, by the number in o->act[2]: 0xFF and 0 start swimming; 1 swims and looks for the target; 2 is the
   turn-round.
   "In the water" below: the player's motion is of kinds 21 to 24 (Char_IsMotionKind21To24);
   Neptune_TargetPlayerInAction21 tests that, and the 21 in its name is the first of those kinds, not an action.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_SwimAndSpotTarget(Thing *t) {
    /* No player is in motion kinds 21 to 24 any more (probably: in the water): stop the chase. */
    if (!(Neptune_TargetPlayerInAction21(t) & 0xFF)) {
        Neptune_ResetForNextAttack(t);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        /* (online) tell the others its place, heading, health and step (message 0x40); then straight on into
           piece 0 */
        t->tellOthers = 0x40;
    case 0:
        t->act[2] = 1;
        /* The place it swims to is out of its view (0x6388 wide, about 140 degrees) and the wait between turns
           (unkCE4, 4 seconds) is over: play one of the two turn animations (piece 2). */
        if (t->unkCE4 == 0 && Enemy_IsInView(&t->actor, t->goalPos, 0x6388) == 0) {
            t->act[2] = 2;
            t->unkCE4 = 240 / gFrameStep;
            Neptune_StartMotion(t, (gGamePlayFrames[0] & 1) + 2, 10, 0, 0.0f);
            Actor_ClearTrackRestartMarks(t);
            return;
        }
        /* Start swimming (row 0 of its motion table; D_006FC5D4 holds the game's motion number for each row), unless
           it is swimming already. */
        if (D_006FC5D4[0] != t->motionTracks[0].motion) {
            Neptune_StartMotion(t, 0, 10, 0, 0.0f);
        }
        break;
    case 1:
        /* The same test for a turn-round. */
        if (t->unkCE4 == 0 && Enemy_IsInView(&t->actor, t->goalPos, 0x6388) == 0) {
            t->act[2] = 2;
            t->unkCE4 = 240 / gFrameStep;
            Neptune_StartMotion(t, (gGamePlayFrames[0] & 1) + 2, 10, 0, 0.0f);
            Actor_ClearTrackRestartMarks(t);
            return;
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        /* This machine runs the shark and it notices the target within 500 units, in a view 0x5550 wide (about 120
           degrees): attack. */
        if (Enemy_IsRunByThisMachine(t) != 0 &&
            Enemy_Notices(t, gNeptuneTarget, 0x5550, 0, 500.0f) != 0) {
            Neptune_StartIdleOrAttackAction(t);
            return;
        }
        break;
    case 2:
        /* When the turn animation ends, face the other way and swim again. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            t->act[2] = 1;
            t->rot[1] ^= 0x8000;
            Neptune_StartMotion(t, 0, 0, 0, 0.0f);
            return;
        }
        return;
    }
    /* Steer toward the place it swims to; faster (turnSpeed2) when the target is out of sight. The fourth numbers
       (0x1FFE, about 45 degrees; 0x6AA4, about 150) are limits Enemy_TurnTowardPos takes; what they hold back is not
       known yet. */
    if (t->targetHidden != 0) {
        t->rot[1] = t->rot[1] + Enemy_TurnTowardPos(
                                    t, (SeePos *)t->goalPos, t->turnSpeed2, 0x1FFE, 0);
    } else {
        t->rot[1] = t->rot[1] + Enemy_TurnTowardPos(
                                    t, (SeePos *)t->goalPos, t->turnSpeed, 0x6AA4, 1);
    }
}

/* Four waits, in ticks; Neptune_SwimRoute picks one at random for how long to swim before it may turn round. */
extern s16 D_0023B0A8[4];

/* Action 1, steps 1 to 3: the shark swims its route round the pool.

   What the player sees: the shark circles, turning round where its way is behind it.
   When the game runs it: once a frame in action 1, steps 1 to 3 (kind 1, the shark that swims a route).
   In: t, the shark. Out: nothing; when a player goes into the water it starts the chase (action 5).

   The pieces, by the number in o->act[2]: 0xFF picks the next point of the route; 0 starts swimming; 1 swims; 3 is
   the turn-round. Piece 2 plays an animation out and gets ready for the next attack; nothing in this function sets
   piece 2.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_SwimRoute(Thing *t) {
    f32 dist;
    f32 dx;
    f32 dz;

    /* A player is in motion kinds 21 to 24 (probably: in the water): chase them. */
    if (Neptune_TargetPlayerInAction21(t)) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        /* the next point of the route, toward the place it is heading for */
        t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, t->routeGroup, t->rot[1]);
        t->timer1 = D_0023B0A8[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        /* (online) tell the others its place, heading, wait, step and route point (message 0x3B); then straight on
           into piece 0 */
        t->tellOthers = 0x3B;
    case 0:
        t->act[2] = 1;
        /* Swim (row 0 of its motion table, D_006FC5D4), unless it is swimming already. */
        if (D_006FC5D4[0] != t->motionTracks[0].motion) {
            Neptune_StartMotion(t, 0, 10, 0, 0.0f);
        }
        break;
    case 1:
        /* How far the next point is, on the flat. */
        dx = t->goalPos[0] - t->pos[0];
        dz = t->goalPos[2] - t->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        /* The point is out of its view (about 140 degrees wide) and the wait between turns is over: turn round
           (piece 3). */
        if (t->unkCE4 == 0 && Enemy_IsInView(&t->actor, t->goalPos, 0x6388) == 0) {
            t->act[2] = 3;
            t->unkCE4 = 240 / gFrameStep;
            Neptune_StartMotion(t, (gGamePlayFrames[0] & 1) + 2, 10, 0, 0.0f);
            Actor_ClearTrackRestartMarks(t);
            break;
        }
        if (dist <= 150.0f) { /* within 150 units of the point: pick the one after it */
            t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, t->routeGroup, t->rot[1]);
        }
        /* Steer toward the point: 0x2D8 a tick (about 4 degrees) when the target is out of sight, else 0x16C (about
           2 degrees). 0x3FFC (about 90 degrees) is the limit Enemy_TurnTowardPos takes. */
        if (t->targetHidden != 0) {
            t->rot[1] = t->rot[1] + Enemy_TurnTowardPos(
                                        t, (SeePos *)t->goalPos, 0x2D8, 0x3FFC, 0);
        } else {
            t->rot[1] = t->rot[1] + (s16)Enemy_TurnTowardPos(
                                        t, (SeePos *)t->goalPos, 0x16C, 0x3FFC, 1);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            Neptune_ResetForNextAttack(t);
        }
        return;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            t->act[2] = 1;
            t->timer0 = 6 / gFrameStep; /* 6 60ths of a second (a tenth of a second) before it may turn again */
            t->rot[1] ^= 0x8000;
            Neptune_StartMotion(t, 0, 0, 0, 0.0f);
        }
        break;
    }
}
