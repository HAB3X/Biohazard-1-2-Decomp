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
/* Returns 1 when the enemy notices the actor p within the range and distance given. match: declared s32 so the call
   site tests $v0 without s8 sign-extension shifts */
s32 Enemy_Notices(Thing *t, void *p, u32 range, s32 a, f32 far);

/* Action 0: sets the shark up.

   When the game runs it: on the shark's first frame in the room.
   In: t, the shark. Out: nothing; it is at the water's surface, in action 1, aimed at the first player in play. A shark
   with no health starts as a floating body instead.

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
    start_motion_and_activate_banks(t, 0, 0, 0, 0.0f);
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->skipRootMotion = 0;
    t->unkCE6 = 0;
    /* All enemy flags off: this undoes the 0x201 set above (the original does both). */
    t->enemyFlags = 0;
    t->nextNode = 0;
    t->node = 0;
    t->targetIndex = 0;
    t->maxHp = t->hp;
    /* No animation layer is marked to start over. */
    for (gNeptuneLoop = 0; gNeptuneLoop < t->anims->per; gNeptuneLoop++) {
        t->motionTracks[gNeptuneLoop].unk1B = 0;
    }
    /* Its shadow, hit shapes and body sphere. */
    t->shadowDef = D_0023B0B8[0];
    t->hitShape = D_0023B0C0[0];
    q = D_006F4CE8[0][t->unk4];
    t->postureQuat = *q;
    *(Vec4f *)t->sphere = t->postureQuat;
    *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    t->pos[1] = -1280.0f; /* the water's surface */
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 4;
    t->lookBone = 4;
    t->turnSpeed = 0x100; /* how fast it turns */
    t->turnSpeed2 = 0x180;
    Actor_StartFollowEffect(t, 1); /* the splash that follows the shark */
    /* Already dead: floating (action 4 at its last piece), 20 units higher, with no shadow and the floating animation
       (15). */
    if (t->hp <= 0) {
        t->act[0] = NEPTUNE_SHARK_ACT_DIE_AND_FLOAT;
        t->act[1] = 0;
        t->act[2] = 2;
        t->act[3] = 99;
        t->noFloor = 1; /* it is not put on the floor */
        t->pos[1] += 20.0f;
        t->shadowDef = NULL;
        start_motion_and_activate_banks(t, 15, 10, 0, 0.0f);
    }
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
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
   Beside them, act[3] watches for the catch: when the shark touches someone (grabAnswer 1) and can take them as its
   target, it marks them grabbed.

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
        t->tellOthers = 0x41; /* (online) message 0x41 */
        /* No "break": straight on into piece 0. */
    case 0:
        t->act[2]++; /* on to the next piece */
        t->act[3] = 0;
        t->grabAnswer = 0;
        start_motion_and_activate_banks(t, 6, 10, 0, 0.0f);
        t->postureQuat = *D_006F4CE8[0][0]; /* the body sphere of kind 0 for the attack */
        *(Vec4f *)t->sphere = t->postureQuat;
        *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
        return;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            /* Where to come up: 400 units from the target, on the line from the target to the fixed point (1700, -1280,
               6800), then turned to face the target. */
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
            start_motion_and_activate_banks(t, 7, 10, 0, 0.0f);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            /* It caught someone: tell the victim (answer 0x62) and bite. */
            if (t->grabAnswer == 1) {
                t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
                t->act[2]++; /* on to the next piece */
                ((Thing *)t->found)->grabAnswer = 0x62;
                start_motion_and_activate_banks(t, 8, 0, 0, 0.0f);
                Actor_ClearTrackRestartMarks(t);
            } else {
                t->act[2] = 4;
                start_motion_and_activate_banks(t, 9, 10, 0, 0.0f);
                Actor_ClearTrackRestartMarks(t);
                return;
            }
        }
        break;
    case 3:
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            start_motion_and_activate_banks(t, 9, 10, 0, 0.0f);
            Actor_ClearTrackRestartMarks(t);
        }
        break;
    case 4:
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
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
            if (Enemy_TakeCandidateTarget(t) != 0) {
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

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_SwimAndSpotTarget(Thing *t) {
    /* No player is in states 21 to 24 any more (probably: in the water): stop the chase. */
    if (!(Neptune_TargetPlayerInAction21(t) & 0xFF)) {
        Neptune_ResetForNextAttack(t);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x40; /* (online) message 0x40 (its place, heading, health and step) */
        /* No "break": straight on into piece 0. */
    case 0:
        t->act[2] = 1;
        /* The place it swims to is out of its view and the wait between turns (4 seconds) is over: play one of the two
           turn animations (piece 2). */
        if (t->unkCE4 == 0 && Enemy_IsInView(&t->actor, t->goalPos, 0x6388) == 0) {
            t->act[2] = 2;
            t->unkCE4 = 240 / gFrameStep;
            start_motion_and_activate_banks(t, (gGamePlayFrames[0] & 1) + 2, 10, 0, 0.0f);
            Actor_ClearTrackRestartMarks(t);
            return;
        }
        if (D_006FC5D4[0] != t->motionTracks[0].motion) {
            start_motion_and_activate_banks(t, 0, 10, 0, 0.0f);
        }
        break;
    case 1:
        /* The same test for a turn-round. */
        if (t->unkCE4 == 0 && Enemy_IsInView(&t->actor, t->goalPos, 0x6388) == 0) {
            t->act[2] = 2;
            t->unkCE4 = 240 / gFrameStep;
            start_motion_and_activate_banks(t, (gGamePlayFrames[0] & 1) + 2, 10, 0, 0.0f);
            Actor_ClearTrackRestartMarks(t);
            return;
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        /* This machine runs the shark and it notices the target within 500 units: attack. */
        if (Enemy_IsRunByThisMachine(t) != 0 &&
            Enemy_Notices(t, gNeptuneTarget, 0x5550, 0, 500.0f) != 0) {
            Neptune_StartIdleOrAttackAction(t);
            return;
        }
        break;
    case 2:
        /* When the turn animation ends, face the other way and swim again. */
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            t->act[2] = 1;
            t->rot[1] ^= 0x8000;
            start_motion_and_activate_banks(t, 0, 0, 0, 0.0f);
            return;
        }
        return;
    }
    /* Steer toward the place it swims to; faster (turnSpeed2) when the target is out of sight. */
    if (t->targetHidden != 0) {
        t->rot[1] = t->rot[1] + Enemy_TurnTowardPos(
                                    t, (SeePos *)t->goalPos, t->turnSpeed2, 0x1FFE, 0);
    } else {
        t->rot[1] = t->rot[1] + Enemy_TurnTowardPos(
                                    t, (SeePos *)t->goalPos, t->turnSpeed, 0x6AA4, 1);
    }
}

/* Four waits, in frames; Neptune_SwimRoute picks one at random. */
extern s16 D_0023B0A8[4];

/* Action 1, steps 1 to 3: the shark swims its route round the pool.

   What the player sees: the shark circles, turning round where its way is behind it.
   When the game runs it: once a frame in action 1, steps 1 to 3 (the second kind of shark).
   In: t, the shark. Out: nothing; when a player goes into the water it starts the chase (action 5).

   The pieces, by the number in o->act[2]: 0xFF picks the next point of the route; 0 starts swimming; 1 swims; 2 plays
   an animation out and resets; 3 is the turn-round.

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_SwimRoute(Thing *t) {
    f32 dist;
    f32 dx;
    f32 dz;

    /* A player is in states 21 to 24 (probably: in the water): chase them. */
    if (Neptune_TargetPlayerInAction21(t)) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        /* the next point of the route, toward the place it is heading for */
        t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, t->routeGroup, t->rot[1]);
        t->timer1 = D_0023B0A8[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        t->tellOthers = 0x3B; /* (online) message 0x3B */
        /* No "break": straight on into piece 0. */
    case 0:
        t->act[2] = 1;
        if (D_006FC5D4[0] != t->motionTracks[0].motion) {
            start_motion_and_activate_banks(t, 0, 10, 0, 0.0f);
        }
        break;
    case 1:
        /* How far the next point is, on the flat. */
        dx = t->goalPos[0] - t->pos[0];
        dz = t->goalPos[2] - t->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        /* The point is out of its view and the wait between turns is over: turn round (piece 3). */
        if (t->unkCE4 == 0 && Enemy_IsInView(&t->actor, t->goalPos, 0x6388) == 0) {
            t->act[2] = 3;
            t->unkCE4 = 240 / gFrameStep;
            start_motion_and_activate_banks(t, (gGamePlayFrames[0] & 1) + 2, 10, 0, 0.0f);
            Actor_ClearTrackRestartMarks(t);
            break;
        }
        if (dist <= 150.0f) { /* within 150 units of the point: pick the one after it */
            t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, t->routeGroup, t->rot[1]);
        }
        /* Steer toward the point; twice as fast when the target is out of sight. */
        if (t->targetHidden != 0) {
            t->rot[1] = t->rot[1] + Enemy_TurnTowardPos(
                                        t, (SeePos *)t->goalPos, 0x2D8, 0x3FFC, 0);
        } else {
            t->rot[1] = t->rot[1] + (s16)Enemy_TurnTowardPos(
                                        t, (SeePos *)t->goalPos, 0x16C, 0x3FFC, 1);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            Neptune_ResetForNextAttack(t);
        }
        return;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            t->act[2] = 1;
            t->timer0 = 6 / gFrameStep;
            t->rot[1] ^= 0x8000;
            start_motion_and_activate_banks(t, 0, 0, 0, 0.0f);
        }
        break;
    }
}
