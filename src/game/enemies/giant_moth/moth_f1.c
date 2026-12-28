// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > giant moth > moth_f1.c */
/* The giant moth (enemy type 9, model E09), File 1. docs/FOLLOW_ONE_ENEMY.md walks through this file.

   What it does in the game: the moth clings to a wall, or flies. On the wall it rests until it gets bored or sees
   someone; then it drops off and flies about, bobbing up and down, and dives at people. Hit often enough, it falls and
   dies.

   How to read it. Everything about one moth is in its record, "t". t->posture says where it is: 0 on a wall, 1 in the
   air. What it is doing is three numbers: t->act[0] its action, t->act[1] the step of that action, and t->act[2] how
   far through the step it is ("piece" in the comments). The game calls Moth_Update once a frame (a frame is one picture
   on the screen, 30 a second in play); it calls the action's function, which calls the step's. A count written
   N / gFrameStep is in 60ths of a second (gFrameStep is 2 in play).

   The actions and steps, and the function for each:
      action 0  Moth_Init     placing the moth when the room loads
      action 1  Moth_Move     moving about: step 0 Moth_Idle, 1 Moth_LeaveWall, 2 Moth_FlyAndPerch,
                              3 Moth_SwoopAcrossPit, 4 Moth_GlideToSentPose
      action 2  Moth_Attack   step 0 Moth_DiveAttack
      action 3  Moth_Hurt     steps 0 to 2 hit on the wall, 3 to 5 hit in the air, 6 Moth_DieInAir,
                              7 Moth_DieOnWall
      action 4  Moth_Gone     dead and hidden

   Words used: a "motion" is an animation, known by its number. A "flag" is a yes/no bit in a number: "|=" switches it
   on, "&= ~" switches it off. "Online, tell the others" is about network play, where one machine runs each enemy and
   sends the rest what it does.

   The functions are in the game's own order.

   How the games differ: File 2 has no giant moth.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "giant_moth.h"
#include "engine_maths_decls.h"
#include "enums/actor_type.h"

/* The moth's own part of an enemy's record. Every enemy has the same first 0xCD8 bytes (include/enemy.h); from there on
   each kind of enemy keeps its own facts, and these are the moth's. */
typedef struct {
    u8 thing[0xCD8]; /* the part every enemy has */
    u8 slots[0x10];    /* 0xCD8 */ /* the knock-back slots (Enemy_RunKnockbacks uses them) */
    s8 unkCE8;         /* 0xCE8 */
    u8 padCE9[0xCFC - 0xCE9];
    s8 unkCFC;         /* 0xCFC */
    u8 padCFD[3];
    f32 wallNormal[3]; /* 0xD00 */ /* which way the wall it is on, or found, faces */
    f32 wallPoint[3];  /* 0xD0C */ /* the point on that wall */
    f32 fallVel[3];    /* 0xD18 */ /* its speed while it falls */
    Vec3 lastPos;      /* 0xD24 */ /* where it was last frame, after all moves */
    u8 flyFlags;       /* 0xD30 */ /* flying: 1 turning one way, 2 the other, 4 rising, 8 sinking */
    s8 effectTimer;    /* 0xD31 */ /* frames until it next lets off its effect and shot */
} Moth;

/* A point or a direction: three numbers and a spare. */
typedef struct {
    f32 x, y, z, w;
} V4;

void Moth_EmitEffectAndShot(Thing *t);

/* Runs one moth for one frame. This is the function the game calls for every giant moth, every frame.

   What the player sees: everything the moth does comes from here: it moves, reacts to hits, and now and then lets off
   its effect and shot.
   When the game runs it: once a frame for each moth in the room.
   In: t, the moth. Out: nothing; the moth itself is changed.

   The order: remember last frame, clear this frame's flags, answer a hit, run the action, move, stay out of walls, let
   off its effect, queue the moth for the frame's later work, and (online) tell the others.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Moth_Update(Enemy *t) {
    Moth *moth = (Moth *)t; /* the same moth, seen as its own part of the record */

    /* Remember where it was and how it was turned, for anything that compares with last frame. */
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Vec4s *)t->prevRot = *(Vec4s *)t->rot;
    /* Start the frame clean: no movement flags, it does not stand on the floor (it clings or flies), its motion may
       move it, it can be hit, and there is nothing to tell the others yet. */
    t->moveFlags = 0;
    t->noFloor = 1;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    Enemy_UpdateTargetRelation((DrawObjFull *)t, t->target); /* how far away its target is and in which direction */
    Enemy_DecayKnockDown(t); /* the count of hits towards a knock-down runs down a little */
    /* A shot or blow landed on it this frame (unk13F, its hit-waiting byte, is not 0). If answering it started a new
       step, set that step's timers and tell the others. */
    if (t->unk13F != 0 && Moth_TakeHit(t) != 0) {
        Moth_StartTimers(t);
        Enemy_SendChangedMessage(t, 2);
    }
    t->unkC29 = t->posture; /* note the posture (wall or air) for this frame */
    /* The usual "where it can be hit" shape and the sphere that goes with it (a centre and a radius, 70 units in the
       air); the step may change them. */
    t->hitShape = D_0023AB58[0];
    t->postureQuat = *D_006F4CA4[0]->unk0;
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    /* Run the function of its action, the one for the action it is in (act[0]), from its list of actions. */
    D_006D8B60[t->act[0]](t);
    /* Unless the step said no, move the moth by what its motion asks. */
    if (t->skipRootMotion == 0) {
        Char_RotatedDisplacement((DrawObjFull *)t);
    }
    Moth_StayOutsideWalls(t); /* push it back out of any wall it went into */
    moth->lastPos = *(Vec3 *)t->pos; /* remember where it ended up */
    /* Dead: players' aim skips it (1) and partners ignore it (0x200). Alive: both off. */
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
    } else {
        t->enemyFlags &= ~1;
        t->enemyFlags &= ~0x200;
    }
    Moth_EmitEffectAndShot(t); /* now and then: an effect, a shot from bone 3 and a sound */
    Enemy_AddToHittableList(t); /* put it on this frame's list of things that can be hit */
    Enemy_RunKnockbacks((DrawObjFull *)t, D_006D8B50, moth->slots); /* any knock-back that is under way */
    Enemy_SendChangedMessage(t, t->tellOthers); /* (online) send what was noted in tellOthers */
}

/* Action 0: places the moth when the room loads.

   What the player sees: the moth is already on its wall (or in the air) when you walk in. One that was killed before
   stays gone.
   When the game runs it: once, on the moth's first frame.
   In: t, the moth. Out: nothing; the moth is set up and its action is 1 (moving about) or 4 (gone).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Moth_Init(Enemy *t) {
    Moth *moth = (Moth *)t; /* the same moth, seen as its own part of the record */
    u8 floorKind; /* the kind of floor under it (asked for, not used) */

    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx); /* build its turn from its three angles */
    t->visible = 1; /* it is drawn */
    t->moveScale = 1.0f; /* its motion moves it at normal size */
    /* Bytes of its record not named yet (unkC80, unkC89, unkC8A, unk551) start at fixed values. */
    t->unkC80 = 0;
    t->motion = -1; /* no motion yet */
    t->unkC89 = 0;
    t->unkC8A = 7;
    /* Until it has settled: players' aim skips it (1) and partners ignore it (0x200). */
    t->enemyFlags |= 0x201;
    /* Its shadow shape, its "where it can be hit" shape and the sphere that goes with it; what it collides with. */
    t->unk1A8 = D_0023AB50[0];
    t->hitShape = D_0023AB58[0];
    t->postureQuat = *D_006F4CA4[0]->unk0;
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    /* Its own facts and the timers start clean. "memset(x, 0, n)" fills n bytes with zeros. */
    moth->unkCE8 = 0;
    moth->unkCFC = 0;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    /* Its record in the room's list of enemies says it is dead (bits 1 and 2 of "dead"): show the dead pose (motion
       0x1E), go to action 4 (gone), hide it, no health. Done. */
    if (gEnemySets[t->set].dead & 3) {
        Moth_SetMotion(t, 0x1E);
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        t->hp = 0;
        return;
    }
    /* Alive: action 1. On the wall (posture 0) it starts idle (step 0); in the air it starts flying (step 2). */
    t->act[0] = 1;
    if (t->posture == 0) {
        t->act[1] = 0;
    } else {
        t->act[1] = 2;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    /* Its height. In scenario 0x23 (Below Freezing Point), room 0x18, the room with the pit, a fixed height of -900.
       Anywhere else, 300 above the floor under it. */
    if (gOptionsScenario[0] == 0x23 && gOptionsScenario[1] == 0x18) {
        t->pos[1] = -900.0f;
    } else {
        t->pos[1] = 300.0f + Coll_GetFloorHeight(t->pos, &floorKind, 0xFF);
    }
    /* On the wall: look for a wall ahead within 5000 units. With one found, walls no longer stop it this frame (flag 1)
       and it is put on the wall: the point found, plus the direction the wall faces. */
    if (t->posture == 0) {
        if (Moth_ProbeWall(t, moth->wallNormal, moth->wallPoint, 0, 5000.0f) != 0) {
            t->moveFlags |= 1;
            Vec3_Add(t->pos, moth->wallPoint, moth->wallNormal);
        }
    }
    t->lookBone = 0x16; /* the bone others look at: 0x16 */
    t->unk551 = 0x19;
    moth->effectTimer = 15; /* the first effect and shot in 15 frames */
    Moth_StartTimers(t); /* the timers of the step it starts in */
    t->tellOthers = 1; /* (online) tell the others it has been set up */
}

/* Action 1, moving about: updates how interested the moth is in each player (its sight range and view, the near range
   in unkBD0 where it senses players outside its view, and bone 0x16 to look from), then runs the step it is in, from
   D_006D8B80 (its list of moving steps; the list is at the top of this file).

   When the game runs it: once a frame while the moth is in action 1; you see it rest, take off and fly about.
   In: t, the moth. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Moth_Move(Enemy *t) {
    /* How far and how wide it sees come from its own record; it looks from bone 0x16 of its skeleton (which body
       part that is is not known yet). */
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x16);
    D_006D8B80[t->act[1]](t); /* the step's function, the one for the step it is in (act[1]), from its list of steps */
}

/* Action 1, step 0: the moth rests on its wall.

   What the player sees: the moth sits on the wall. After a while it drops off by itself; if it notices someone, it
   waits a moment and then drops off to go for them.
   When the game runs it: once a frame while the moth is in action 1, step 0.
   In: t, the moth. Out: nothing; the moth itself is changed.

   The pieces, by the number in t->act[2]:
        0  start the resting motion
        1  rest; when the motion comes round and the wait is over, change action
        2  someone was seen: count down, look again, then drop off or go back to resting

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Moth_Idle(Enemy *t) {
    /* For this frame: walls do not stop it (flag 1) and it cannot be hit (flag 4). The next line gives it the shape it
       has on the wall. */
    t->moveFlags |= 5;
    t->hitShape = D_0023AB5C[0];
    /* The smaller sphere it has on the wall (radius 45). */
    t->postureQuat = *D_006F4CA4[0]->unk4;
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    switch (t->act[2]) {
    case 0:
        /* Piece 0: start motion 0, resting. */
        t->act[2]++;
        Moth_SetMotion(t, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        break;
    case 1:
        /* Piece 1: play the motion. Each time it comes round (the answer 2: the animation has looped), count the
           wait down; when it is over, change action (from idle this starts "leave the wall"). */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            if (--t->timer1 < 0) {
                Moth_ChangeAction(t);
            }
        }
        break;
    case 2:
        /* Piece 2: count the second timer (timer0, set by piece 1 when it saw someone) down. When it is over, look for
           a target (interest of 250 or more): with one, leave idling; with none, back to piece 1. */
        if (--*(s16 *)t->unkC < 0) {
            if (Enemy_PickTarget(t, 250) != 0) {
                Moth_FinishIdle(t);
            } else {
                t->act[2] = 1;
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* keep the motion going */
        break;
    }
}

/* Action 1, step 1: the moth drops off the wall.

   What the player sees: the moth lets go, slides off sideways, turns round and is flying.
   When the game runs it: once a frame while the moth is in action 1, step 1.
   In: t, the moth. Out: nothing; at the end it is in the air (posture 1), flying (step 2).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Moth_LeaveWall(Enemy *t) {
    t->hitShape = D_0023AB5C[0];
    switch (t->act[2]) {
    case 0:
        /* Piece 0: start dropping off, to whichever side has more room. */
        t->act[2]++;
        Moth_SideStep(t, 0);
        break;
    case 1:
        /* Piece 1: play the motion. When it ends (the answer 1: the animation has ended): turn half a turn (0x8000),
           so it faces away from the wall; it is now in the air; start the flying motion (5) with no blend (straight
           into the new pose); go to step 2. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            /* Half a turn (0x8000; 0x10000 is a full turn). Code note: written as "a = a + 0x8000" so it rebuilds
               exactly. */
            t->rot[1] = t->rot[1] + 0x8000;
            t->posture = 1;
            Moth_KeepMotion(t, 5);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
            Moth_SetAction(t, 1, 2);
        }
        break;
    }
}


/* Action 1, step 2: the moth flies about.

   What the player sees: the moth flutters around the room, rising and sinking and turning this way and that, loosely
   towards its target. When it comes to a wall high enough up, it lands on it. Otherwise, after about a second, it
   chooses what to do next (often: attack).
   When the game runs it: once a frame while the moth is in action 1, step 2.
   In: t, the moth. Out: nothing; the moth itself is changed.

   The pieces, by the number in t->act[2]:
        0  start the flying motion and the timers (runs straight on into piece 1)
        1  fly: choose up or down, choose a turn, move, look for a wall to land on
        2  landing on the wall (below)

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Moth_FlyAndPerch(Thing *t) {
    Moth *moth = (Moth *)t; /* the same moth, seen as its own part of the record */
    f32 zero[3] = { 0.0f, 0.0f, 0.0f }; /* the centre point, for working out a direction */
    u8 kind; /* the kind of floor (asked for, not used) */
    f32 floorY; /* the height of the floor under it */
    f32 scale; /* how much its motion moves it */
    u8 bit; /* the "rising" (4) or "sinking" (8) flag chosen */
    u8 choice; /* a random pick from a small table: 0 or 1 a turn, 2 turn towards the target, anything else no turn */
    u8 turnBit; /* the turn flag chosen: 1 one way, 2 the other, 0 none */

    switch (t->act[2]) {
    case 0:
        /* Piece 0: start flying. Motion 5; the up/down and turn timers at 0 so both choose at once; one second (60
           ticks) until it may choose a new action. */
        t->act[2]++;
        Moth_SetMotion(t, 5);
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        t->timer3 = 0;
        t->timer2 = 0;
        t->timer1 = 60 / (s32)gFrameStep;
        moth->flyFlags = 0;
        /* no break: the next piece runs at once, in the same frame */
    case 1:
        /* Piece 1. When the up/down timer runs out, choose again. The floor's height is fixed at -1200 in the pit room
           (scenario 0x23, room 0x18). */
        if (--t->timer3 <= 0) {
            if (gOptionsScenario[0] == 0x23 && gOptionsScenario[1] == 0x18) {
                floorY = -1200.0f;
            } else {
                floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            }
            moth->flyFlags &= ~0xC;
            /* Lower than 220 above the floor: rise. Higher than 300: sink. In between: either, at random. Keep that for
               4 to 11 frames. */
            if (t->pos[1] <= floorY + 220.0f) {
                bit = 4;
            } else if (t->pos[1] >= floorY + 300.0f) {
                bit = 8;
            } else {
                bit = 1 << ((random_number(1) & 1) + 2);
            }
            t->timer3 = (random_number(1) & 7) + 4;
            moth->flyFlags |= bit;
        }
        /* Rising: 8 game units up a frame, and its motion carries it a little faster each frame (by 0.4, D_00239D14, up
           to 3.2 times, D_00239E50). Sinking: 8 units down, and the speed-up wears off again, down to 1. */
        if (((u8)(moth->flyFlags & 0xC)) & 4) {
            t->pos[1] += 8.0f;
            scale = t->moveScale + D_00239D14;
            t->moveScale = scale;
            if (scale >= D_00239E50) {
                t->moveScale = D_00239E50;
            }
        } else {
            t->pos[1] -= 8.0f;
            scale = t->moveScale - D_00239D14;
            t->moveScale = scale;
            if (scale <= 1.0f) {
                t->moveScale = 1.0f;
            }
        }
        /* When the turn timer runs out (every 2 frames), choose a turn at random from its table of eight turns
           (D_23A960). */
        if (--t->timer2 <= 0) {
            moth->flyFlags &= ~3;
            choice = D_23A960[random_number(1) & 7];
            switch (choice) {
            case 0:
            case 1:
                turnBit = 1 << choice;
                break;
            case 2:
                /* Choice 2, turn towards the target: with no target, either way at random; with the target more than 5
                   degrees off (0x38E), towards it; if it is nearly ahead, no turn. */
                if (t->target == NULL) {
                    turnBit = 1 << (random_number(1) & 1);
                } else if (t->targetAngle > 0x38E || t->targetAngle < -0x38E) {
                    if (t->targetAngle > 0) {
                        turnBit = 1;
                    } else {
                        turnBit = 2;
                    }
                } else {
                    turnBit = 0;
                }
                break;
            default:
                turnBit = 0;
                break;
            }
            t->timer2 = 2;
            moth->flyFlags |= turnBit;
        }
        /* Turn by 0x600 a frame (about 8 degrees) the chosen way. */
        if (moth->flyFlags & 1) {
            t->rot[1] += 0x600;
        } else if (moth->flyFlags & 2) {
            t->rot[1] -= 0x600;
        }
        /* play the flying motion; its movement carries the moth forward */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        /* A wall within 100 units ahead? If the moth is at least 250 above the floor, land: walls stop being solid for
           it this frame, it is put on the wall and turned to face out from it, its speed-up is cleared, and the landing
           motion (4) starts. Piece 2 finishes the landing. */
        if (Moth_ProbeWall(t, moth->wallNormal, moth->wallPoint, 0, 100.0f) != 0) {
            if (gOptionsScenario[0] == 0x23 && gOptionsScenario[1] == 0x18) {
                floorY = -1200.0f;
            } else {
                floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            }
            if (t->pos[1] >= floorY + 250.0f) {
                t->act[2]++;
                t->moveFlags |= 1;
                Vec3_Add(t->pos, moth->wallPoint, moth->wallNormal);
                t->posture = 0;
                t->rot[1] = Geom_HeadingTo(moth->wallNormal, zero);
                t->moveScale = 1.0f;
                Moth_SetMotion(t, 4);
                Actor_SetTrackRestartMarks((DrawObjFull *)t);
                t->hitShape = D_0023AB5C[0];
            }
        /* No wall: when the one-second timer runs out, choose the next action. */
        } else if (--t->timer1 < 0) {
            Moth_ChooseAction(t);
        }
        break;
    case 2:
        /* Piece 2: landing. It has the on-the-wall shape and sphere. When the landing motion ends (the answer 1: the
           animation has ended), walls stop being solid for it this frame and it goes back to resting (step 0). */
        t->hitShape = D_0023AB5C[0];
        t->postureQuat = *D_006F4CA4[0]->unk4;
        *(Vec4f *)t->sphere = t->postureQuat;
        *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->moveFlags |= 1;
            Moth_SetAction(t, 1, 0);
        }
        break;
    }
}

/* Action 1, step 3: the moth swoops down into the pit and comes up on the other side.

   What the player sees: in the room with the pit, the moth flies to the pit's edge, turns, dives down out of sight, and
   rises again somewhere else along the edge.
   When the game runs it: once a frame while the moth is in action 1, step 3. Moth_ChooseAction picks this step or plain
   flying at random.
   In: t, the moth. Out: nothing; at the end it is flying again (step 2).

   The pit's edge has 12 marked points in three groups of four (the table D_006D8BA0), and each point lists two points
   it can swoop to (D_006D8C00). Heights here: the pit's rim is about -1050 and its bottom -1200 (lower numbers are
   lower down).

   The pieces, by the number in t->act[2]:
        0  is there a pit below? pick a group of points it can reach, and the nearest point in it
        1  fly to that point
        2  pick where to swoop to, and turn to face it
        3  start the dive (runs straight on into piece 4)
        4  dive: forward and down, nose tipping down, until at the pit's depth
        5  climb: forward and up, nose levelling, until back near the rim; then fly on

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Moth_SwoopAcrossPit(Thing *t) {
    Moth *moth = (Moth *)t; /* the same moth, seen as its own part of the record */
    f32 from[3]; /* where it is, at the pit's depth */
    f32 goal[3]; /* the point it is looking at */
    f32 delta[3]; /* a difference between two places */
    f32 wallHit[3]; /* where a wall was found (not used after) */
    f32 wallNormal[3]; /* which way that wall faces (not used after) */
    s16 yawOff; /* the direction to a point, counted from the moth's heading */
    s16 i;
    s16 group; /* the first point of the group chosen, or -1 */
    s16 best; /* the nearest point of that group, or -1 */
    s32 base;
    s32 idx;
    f32 bestDist; /* the distance to the nearest point so far */
    f32 dist;
    f32 scale; /* the dive's speed, made into a length of 18 a frame */

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        /* Piece 0. Look 3000 units straight down. If the floor is in the way (the test's two numbers pick which kinds
           of surface count), there is no pit here: go back to flying. */
        delta[0] = 0.0f;
        delta[2] = 0.0f;
        delta[1] = -3000.0f;
        Vec3_Add(delta, delta, t->pos);
        if (Coll_IsLineBlocked(t->pos, delta, 0xFF, 0x81) == 1) {
            Moth_SetAction(t, 1, 2);
            return;
        }
        /* Try the three groups in turn. For each, take the group's first point and ask: at the pit's depth, is there a
           wall between the moth and that point? The moth is set at the depth for the test and put back after. The first
           group with a clear way is chosen. */
        group = -1;
        for (i = 0; i < 3 && group < 0; i++) {
            from[0] = t->pos[0];
            from[1] = -1200.0f;
            from[2] = t->pos[2];
            goal[0] = D_006D8BA0[i * 4].x;
            goal[1] = -1200.0f;
            goal[2] = D_006D8BA0[i * 4].z;
            yawOff = (s16)Geom_HeadingTo(from, goal) - t->rot[1];
            /* the difference between the two points (a maths function with no name yet) */
            func_340560(goal, goal, from);
            /* its flat length: the square root (func_341860) of the two squares added */
            dist = func_341860(goal[0] * goal[0] + goal[2] * goal[2]);
            from[1] = t->pos[1];
            t->pos[1] = -1200.0f;
            if (Moth_ProbeWall(t, wallNormal, wallHit, yawOff, dist) == 0) {
                group = i * 4;
            }
            t->pos[1] = from[1];
        }
        base = group;
        best = -1;
        /* No group can be reached: go back to flying. */
        if (base < 0) {
            Moth_SetAction(t, 1, 2);
            return;
        }
        /* In the chosen group, find the point nearest the moth. */
        for (i = 0; i < 4; i++) {
            idx = base + i;
            goal[0] = D_006D8BA0[idx].x - t->pos[0];
            goal[2] = D_006D8BA0[idx].z - t->pos[2];
            dist = func_341860(goal[0] * goal[0] + goal[2] * goal[2]);
            if (best < 0 || bestDist >= dist) {
                best = idx;
                bestDist = dist;
            }
        }
        if (best < 0) {
            Moth_SetAction(t, 1, 2);
            return;
        }
        t->timer2 = best; /* remember the point (timer2 is not counting down here: it only holds the point's number) */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        break;
    case 1:
        /* Piece 1: fly to the point. Keep the height between -1050 and -1080, 5 units a frame. */
        if (t->pos[1] > -1050.0f) {
            t->pos[1] -= 5.0f;
        } else if (t->pos[1] < -1080.0f) {
            t->pos[1] += 5.0f;
        }
        goal[0] = D_006D8BA0[t->timer2].x;
        goal[1] = -1050.0f;
        goal[2] = D_006D8BA0[t->timer2].z;
        delta[0] = goal[0] - t->pos[0];
        delta[2] = goal[2] - t->pos[2];
        /* Within 80 units of the point: go on, and pick one of the point's two swoop targets at random. */
        if (func_341860(delta[0] * delta[0] + delta[2] * delta[2]) <= 80.0f) {
            t->act[2]++;
            t->timer2 = D_006D8C00[t->timer2][random_number(1) & 1];
        }
        /* turn towards the point, at most 0xC00 a frame (about 17 degrees) */
        Actor_TurnTowardPoint((DrawObjFull *)t, goal, 0xC00);
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        break;
    case 2:
        /* Piece 2: holding still (its motion does not move it), keep the height and turn to face the swoop target. The
           turn function answers not 0 once it faces it. */
        t->skipRootMotion = 1;
        if (t->pos[1] > -1050.0f) {
            t->pos[1] -= 5.0f;
        } else if (t->pos[1] < -1080.0f) {
            t->pos[1] += 5.0f;
        }
        goal[0] = D_006D8BA0[t->timer2].x;
        goal[1] = -1200.0f;
        goal[2] = D_006D8BA0[t->timer2].z;
        if (Actor_TurnTowardPoint((DrawObjFull *)t, goal,
                                                                                      0xC00) != 0) {
            t->act[2]++;
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        break;
    case 3:
        /* Piece 3: start the dive. Walls do not stop it and nothing can hit it until the swoop is over. */
        t->moveFlags = 5;
        t->noHitTimer = NO_HIT_FOREVER;
        t->act[2]++;
        t->skipRootMotion = 1;
        /* The dive's speed: towards the target at 18 units a frame on the flat (kept in wallNormal: that field holds
           the wall's direction while it sits on a wall, and is not needed in flight), and a pull of 9 units a frame
           downwards added each frame. */
        goal[0] = D_006D8BA0[t->timer2].x;
        goal[1] = -1200.0f;
        goal[2] = D_006D8BA0[t->timer2].z;
        delta[0] = goal[0] - t->pos[0];
        delta[2] = goal[2] - t->pos[2];
        scale = 18.0f / func_341860(delta[0] * delta[0] + delta[2] * delta[2]);
        moth->wallNormal[0] = delta[0] * scale;
        moth->wallNormal[2] = delta[2] * scale;
        moth->wallNormal[1] = 0.0f;
        t->accel[1] = -9.0f;
        t->accel[0] = 0.0f;
        t->accel[2] = 0.0f;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        /* no break: the next piece runs at once, in the same frame */
    case 4:
        /* No "break" above: straight on into piece 4. Each frame: move by the speed, add the pull to the speed, and tip
           the nose down a little more (0x400 a frame, to at most 0x2000, an eighth of a turn). */
        t->moveFlags = 5;
        t->noHitTimer = NO_HIT_FOREVER;
        t->skipRootMotion = 1;
        Vec3_Add(t->pos, t->pos, moth->wallNormal);
        Vec3_Add(moth->wallNormal, moth->wallNormal, t->accel);
        if ((t->rot[0] += 0x400) >= 0x2000) {
            t->rot[0] = 0x2000;
        }
        /* At the pit's depth (-1200): next piece, and the pull now points up (5 a frame). */
        if (t->pos[1] <= -1200.0f) {
            t->act[2]++;
            t->accel[1] = 5.0f;
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        break;
    case 5:
        /* Piece 5: the climb. The same moves, the nose coming level again. Back at -1100, level out and fly on (step
           2). */
        t->moveFlags = 5;
        t->noHitTimer = NO_HIT_FOREVER;
        t->skipRootMotion = 1;
        Vec3_Add(t->pos, t->pos, moth->wallNormal);
        Vec3_Add(moth->wallNormal, moth->wallNormal, t->accel);
        if ((t->rot[0] -= 0x400) <= 0) {
            t->rot[0] = 0;
        }
        if (t->pos[1] >= -1100.0f) {
            t->rot[0] = 0;
            Moth_SetAction(t, 1, 2);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        break;
    }
}


/* Action 1, step 4: the moth glides to the place another player's machine sent for it.

   What the player sees: online, a moth that has drifted from where the other machine has it glides across in 20 frames
   and carries on.
   When the game runs it: once a frame while the moth is in action 1, step 4 (set when a place arrives from the machine
   that runs this moth).
   In: t, the moth, holding what was sent: the way to go (slideStep), the turn to make (slideTurn), and the place,
   heading, action and timers to end with (the "slide" fields).
   Out: nothing; after 20 frames the moth is exactly as the other machine has it.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Moth_GlideToSentPose(Enemy *t) {
    s32 frames; /* frames left */

    /* For this frame: walls do not stop it, nothing can hit it, and its motion does not move it. */
    t->moveFlags = 5;
    t->skipRootMotion = 1;
    switch (t->act[2]) {
    case 0:
        /* Piece 0: divide the way and the turn by 20, giving one frame's share of each; start the flying motion. */
        t->act[2]++;
        t->slideTime = 20;
        t->slideStep[0] = t->slideStep[0] / (f32)t->slideTime;
        t->slideStep[1] = t->slideStep[1] / (f32)t->slideTime;
        t->slideStep[2] = t->slideStep[2] / (f32)t->slideTime;
        t->slideTurn /= t->slideTime;
        Moth_SetMotion(t, 5);
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        break;
    case 1:
        /* Piece 1: move and turn by one share a frame. After the last, take the exact place and heading that were sent,
           and the action, step and timers that go with them. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        Vec3_Add(t->pos, t->slideStep, t->pos);
        t->rot[1] += t->slideTurn;
        frames = t->slideTime - 1;
        t->slideTime = frames;
        if ((s16)frames <= 0) {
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

/* Action 2, attacking: runs the step. The attack has one step, Moth_DiveAttack.

   When the game runs it: once a frame while the moth is in action 2.
   In: t, the moth. Out: nothing.

   Games: File 1 only.
   Versions: Japanese. */
void Moth_Attack(Enemy *t) {
    (&jtbl_23A968)[t->act[1]](t);
}


/* Action 2, step 0: the moth dives at its target.

   What the player sees: the moth hovers for half a second, turning to face you, then flies straight at your upper body
   with a cry. If it touches you the hit lands. Then it flies on.
   When the game runs it: once a frame while the moth is in action 2, step 0. Nothing happens if it has no target.
   In: t, the moth. Out: nothing; at the end it is flying again (action 1, step 2).

   The pieces, by the number in t->act[2]:
        0  start the hovering motion and a half-second wait
        1  turn towards the target; when the wait is over, aim and launch
        2  fly along the aimed line until the time is up

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Moth_DiveAttack(Thing *t) {
    Enemy *target = t->target; /* who it attacks */
    u8 kind; /* the kind of floor (asked for, not used) */
    Vec3 dir; /* the way from the moth to the target */
    s16 ang[3]; /* the angles that face along that way */
    f32 dist; /* how far that is */
    f32 floorY; /* the height of the floor under the moth */
    f32 minY; /* the lowest the moth may go */

    if (target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        /* Piece 0: half a second (30 ticks) of hovering, motion 6. */
        t->act[2]++;
        t->timer1 = 30 / (s32)gFrameStep;
        Moth_SetMotion(t, 6);
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        break;
    case 1:
        /* Piece 1: turn towards the target, at most turnSpeed2 a frame. The motion is moved on twice a frame here, so
           it plays at double speed. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed2);
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        /* The wait is over: aim. The way to the target's bone 11 (in its upper body), and its length. The speed is 40
           units a frame along that way, and the flight lasts as many frames as that takes, plus 4. */
        if (--t->timer1 < 0) {
            t->act[2]++;
            /* The way to the target's upper body (bone 11 of its model): func_340410 takes one point from another,
               func_341860 is a square root, func_3405D0 scales a direction, func_346CD0 gives the angles to a point
               (main-program helpers with no names yet). */
            func_340410(&dir.x, ((Mat44 **)target->model->blockTable)[11]->m[3], t->pos);
            dist = func_341860(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
            func_3405D0(t->accel, &dir.x, 40.0f / dist);
            t->timer1 = (s16)(dist / 40.0f) + 4;
            /* Face the target's bone exactly. */
            dir = *(Vec3 *)((Mat44 **)target->model->blockTable)[11]->m[3];
            func_346CD0(ang, t->pos, &dir.x);
            t->rot[1] = ang[1];
            t->contactFlags &= ~1; /* contact flag 1 off: it now takes part in hits, so touching someone counts */
            Sound_StartFromBank((SndOwner *)t, 0x13, 1); /* its attack cry, sound 0x13 */
            Moth_SetMotion(t, 7); /* the diving motion */
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
        }
        break;
    case 2:
        /* Piece 2: the flight. It cannot be hit, and only the aimed speed moves it. */
        t->moveFlags |= 4;
        t->skipRootMotion = 1;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        Vec3_Add(t->pos, t->pos, t->accel);
        /* Never lower than 20 above the floor (the pit room has a fixed floor height of -1100). */
        if (gOptionsScenario[0] == 0x23 && gOptionsScenario[1] == 0x18) {
            floorY = -1100.0f;
        } else {
            floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        }
        minY = floorY + 20.0f;
        if (t->pos[1] <= minY) {
            t->pos[1] = minY;
        }
        /* It touched a character: the hit has landed. Contact flag back on, so it cannot land twice, and a sound. */
        if (Enemy_HasTouchedCharacter(t) != 0) {
            t->contactFlags |= 1;
            request_spatial_actor_sound_bank12(t, 9, 0);
        }
        /* The time is up: contact flag on, the flying motion again, and back to flying (action 1, step 2). */
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->contactFlags |= 1;
            Moth_SetMotion(t, 5);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
            Moth_SetAction(t, 1, 2);
        }
        break;
    }
}


/* Action 3, hurt: marks the moth's enemy set as hurt this frame and runs the step for the kind of hit, from
   jtbl_006D8C20 (its list of hurt steps; the list is at the top of this file).
   The mark is bit 0x10 of the set's dead byte: the game clears it before every enemy's update, and the computer
   partners' fighting plans read it to see the enemy reeling.

   When the game runs it: once a frame while the moth is in action 3; you see it flinch, fall or die.
   In: t, the moth. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Moth_Hurt(Enemy *t) {
    /* bit 0x10 of its enemy set's dead byte: on while it is being hurt (cleared every frame) */
    gEnemySets[t->set].dead |= 0x10;
    /* The step's function, the one for the step it is in (act[1]), from its list of steps. */
    jtbl_006D8C20[t->act[1]](t);
}

/* Action 3, step 0: a light hit while on the wall.

   What the player sees: the moth flinches to the side away from you, drops off the wall and flies; if the hit killed
   it, it dies instead.
   When the game runs it: once a frame while the moth is in action 3, step 0.
   In: t, the moth. Out: nothing.

   The pieces, by the number in t->act[2]:
        0  start the flinch, to the left or right by where the attacker stands
        1  play it; then die (step 6) if it has no health, or start dropping off
        2  play the drop; then turn round and fly

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Moth_HurtOnWall(Enemy *t) {
    Enemy *attacker = t->partner; /* whoever hit it ("partner" is who did the last thing to it) */
    s16 side; /* the attacker's direction, counted from the moth's heading */

    /* On the wall: the wall's "where it can be hit" shape and its smaller sphere. */
    t->hitShape = D_0023AB5C[0];
    t->postureQuat = *D_006F4CA4[0]->unk4;
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    switch (t->act[2]) {
    case 0:
        /* Piece 0: the attacker on one side, motion 8; on the other, motion 9. */
        t->act[2]++;
        side = (s16)Geom_HeadingTo(t->pos, attacker->pos) - t->rot[1];
        if (side >= 0) {
            Moth_SetMotion(t, 8);
        } else {
            Moth_SetMotion(t, 9);
        }
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        break;
    case 1:
        /* Piece 1: when the flinch ends, a moth with health below 0 goes to dying in the air (step 6); a live one drops
           off to the side with more room. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                t->act[2]++;
                Moth_SideStep(t, 0);
            }
        }
        break;
    case 2:
        /* Piece 2: when the drop ends: half a turn, in the air, the flying motion, and flying (action 1, step 2). */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x8000;
            t->posture = 1;
            Moth_KeepMotion(t, 5);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
            Moth_SetAction(t, 1, 2);
        }
        break;
    }
}

/* Action 3, step 1: a harder hit while on the wall.

   What the player sees: the moth is knocked loose, slides down the wall, then drops off and flies; or dies.
   When the game runs it: once a frame while the moth is in action 3, step 1.
   In: t, the moth. Out: nothing.

   The pieces, by the number in t->act[2]:
        0  start the "knocked" motion (0xA)
        1  play it, then start the sliding motion (0xC)
        2  slide down, 4 game units a frame; then die (step 6) or start dropping off
        3  play the drop; then turn round and fly

   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Moth_KnockedOffWall(Enemy *t) {
    /* On the wall: the wall's "where it can be hit" shape and its smaller sphere. */
    t->hitShape = D_0023AB5C[0];
    t->postureQuat = *D_006F4CA4[0]->unk4;
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, 0xA);
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++;
            Moth_SetMotion(t, 0xC);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
        }
        break;
    case 2:
        /* Piece 2: slide down the wall while the motion plays. */
        t->pos[1] = t->pos[1] - 4.0f;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                t->act[2]++;
                Moth_SideStep(t, 1);
            }
        }
        break;
    case 3:
        /* Piece 3: when the drop ends: half a turn, in the air, flying. (0x7FFF + 1 is 0x8000, half a turn.) */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x7FFF + 1;
            t->posture = 1;
            Moth_KeepMotion(t, 5);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
            Moth_SetAction(t, 1, 2);
        }
        break;
    }
}

/* Action 3, step 2: the hardest hit while on the wall. The same as Moth_KnockedOffWall above with its own first motion
   (0xB) and a slide twice as fast (8 game units a frame).

   What the player sees: the moth is knocked hard off the wall, slides down fast, then drops off and flies; or dies.
   When the game runs it: once a frame while the moth is in action 3, step 2 (Moth_ChooseHurtStep picks it for the
   hardest hit, hitStrength 2).
   In: t, the moth. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Moth_KnockedOffWallFast(Enemy *t) {
    /* On the wall: the wall's "where it can be hit" shape and its smaller sphere. */
    t->hitShape = D_0023AB5C[0];
    t->postureQuat = *D_006F4CA4[0]->unk4;
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, 0xB);
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++;
            Moth_SetMotion(t, 0xC);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
        }
        break;
    case 2:
        /* Piece 2: slide down, 8 units a frame; then die or drop off. */
        t->pos[1] = t->pos[1] - 8.0f;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                t->act[2]++;
                Moth_SideStep(t, 1);
            }
        }
        break;
    case 3:
        /* Piece 3: when the drop ends: half a turn, in the air, flying. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x7FFF + 1;
            t->posture = 1;
            Moth_KeepMotion(t, 5);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
            Moth_SetAction(t, 1, 2);
        }
        break;
    }
}

/* Action 3, step 3: a light hit while flying.

   What the player sees: the moth reels in the air, then flies on; if the hit killed it, it starts to die.
   When the game runs it: once a frame while the moth is in action 3, step 3.
   In: t, the moth. Out: nothing.

   Games: File 1 only.
   Versions: Japanese. */
void Moth_HurtInAir(Enemy *t) {
    switch (t->act[2]) {
    case 0:
        /* Piece 0: start the reeling motion (Moth_HurtMotion chooses which). */
        t->act[2]++;
        Moth_SetMotion(t, Moth_HurtMotion(t));
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        break;
    case 1:
        /* Piece 1: when it ends: health below 0, die in the air (step 6); if not, the flying motion and back to flying.
           */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                Moth_SetMotion(t, 5);
                Actor_SetTrackRestartMarks((DrawObjFull *)t);
                Moth_SetAction(t, 1, 2);
            }
        }
        break;
    }
}

/* Action 3, step 4: a harder hit while flying. The game has a separate function for it that does exactly what
   Moth_HurtInAir above does.

   What the player sees: the moth reels in the air and flies on.
   When the game runs it: once a frame while the moth is in action 3, step 4 (Moth_ChooseHurtStep picks it for a harder
   hit, hitStrength 1, in the air).
   In: t, the moth. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Moth_HurtInAir2(Enemy *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, Moth_HurtMotion(t));
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                Moth_SetMotion(t, 5);
                Actor_SetTrackRestartMarks((DrawObjFull *)t);
                Moth_SetAction(t, 1, 2);
            }
        }
        break;
    }
}

/* Action 3, step 5: the hardest hit while flying. A third copy of Moth_HurtInAir.

   What the player sees: the moth reels in the air and flies on.
   When the game runs it: once a frame while the moth is in action 3, step 5 (Moth_ChooseHurtStep picks it for the
   hardest hit, hitStrength 2, in the air).
   In: t, the moth. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Moth_HurtInAir3(Enemy *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, Moth_HurtMotion(t));
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                Moth_SetMotion(t, 5);
                Actor_SetTrackRestartMarks((DrawObjFull *)t);
                Moth_SetAction(t, 1, 2);
            }
        }
        break;
    }
}


/* Action 3, step 6: the moth dies in the air.

   What the player sees: the dying moth flutters on for a moment, steering away from walls, until it is over open floor;
   then it folds up, falls and hits the ground.
   When the game runs it: once a frame while the moth is in action 3, step 6.
   In: t, the moth. Out: nothing; at the end it lies dead.

   The pieces, by the number in t->act[2]:
        0  start: the flying motion, slowed
        1  flutter through three rounds of the motion, turning away from any wall within 300 units
        2  flutter on until there has been clear space below (nothing within 3000 units) for 5 frames in a row
        3  start the fall and the dying motion
        4  fall slowly while the motion plays to frame 60
        5  fall faster until it reaches the ground (below)

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Moth_DieInAir(Thing *t) {
    Moth *moth = (Moth *)t; /* the same moth, seen as its own part of the record */
    u8 kind; /* the kind of floor (asked for, not used) */
    f32 wallHit[3]; /* the point where a wall was found */
    f32 wallNormal[3]; /* which way that wall faces */
    f32 below[3]; /* a point far below the moth */
    f32 away[3]; /* a point 300 units out from the wall */
    f32 floorY; /* the height of the floor */
    u8 bit; /* the "rising" (4) or "sinking" (8) flag chosen */

    /* While it dies: it cannot be hit, players' aim skips it (1), and partners ignore it (0x200). */
    t->moveFlags |= 4;
    t->noHitTimer = NO_HIT_FOREVER;
    t->enemyFlags |= 0x201;
    switch (t->act[2]) {
    case 0:
        /* Piece 0: three rounds of the flying motion to go; its motion carries it at 0.7 of its normal reach
           (D_00239D80). */
        t->act[2]++;
        t->timer1 = 3;
        t->timer2 = 0;
        t->moveScale = D_00239D80;
        Moth_SetMotion(t, 5);
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        break;
    case 1:
        /* Piece 1. A wall within 300 game units ahead: work out the point 300 units out from the wall and start turning
           towards it, 0x200 a 60th of a second (about 3 degrees), for 4 60ths: 2 frames in play. */
        if (Moth_ProbeWall(t, wallNormal, wallHit, 0, 300.0f) != 0) {
            func_3405D0(away, wallNormal, 300.0f);
            Vec3_Add(away, away, wallHit);
            if ((s16)((s16)Geom_HeadingTo(t->pos, away) - t->rot[1]) >= 0) {
                t->spin[1] = (s32)gFrameStep * 0x200;
            } else {
                t->spin[1] = (s32)gFrameStep * -0x200;
            }
            t->timer2 = 4 / (s32)gFrameStep;
        }
        /* Carry out the turn while its timer runs. */
        if (t->timer2 != 0) {
            if (--t->timer2 <= 0) {
                t->timer2 = 0;
            }
            t->rot[1] += t->spin[1];
        }
        /* Each time the motion comes to its end, count one round; after three, go on. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            if (--t->timer1 <= 0) {
                t->act[2]++;
                t->timer1 = 0;
            }
        }
        /* Rising and sinking as in normal flight (Moth_FlyAndPerch), but a little higher: between 280 and 420 above the
           floor. */
        if (--t->timer3 <= 0) {
            if (gOptionsScenario[0] == 0x23 && gOptionsScenario[1] == 0x18) {
                floorY = -1200.0f;
            } else {
                floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            }
            moth->flyFlags &= ~0xC;
            if (t->pos[1] <= floorY + 280.0f) {
                bit = 4;
            } else if (t->pos[1] >= floorY + 420.0f) {
                bit = 8;
            } else {
                bit = 1 << ((random_number(1) & 1) + 2);
            }
            t->timer3 = (random_number(1) & 7) + 4;
            moth->flyFlags |= bit;
        }
        if (((u8)(moth->flyFlags & 0xC)) & 4) {
            f32 scale;
            t->pos[1] += 8.0f;
            scale = t->moveScale + D_00239D14;
            t->moveScale = scale;
            if (scale >= D_00239E50) {
                t->moveScale = D_00239E50;
            }
        } else {
            f32 scale;
            t->pos[1] -= 8.0f;
            scale = t->moveScale - D_00239D14;
            t->moveScale = scale;
            if (scale <= 1.0f) {
                t->moveScale = 1.0f;
            }
        }
        break;
    case 2:
        /* Piece 2: the same steering away from walls, */
        if (Moth_ProbeWall(t, wallNormal, wallHit, 0, 300.0f) != 0) {
            func_3405D0(away, wallNormal, 300.0f);
            Vec3_Add(away, away, wallHit);
            if ((s16)((s16)Geom_HeadingTo(t->pos, away) - t->rot[1]) >= 0) {
                t->spin[1] = (s32)gFrameStep * 0x200;
            } else {
                t->spin[1] = (s32)gFrameStep * -0x200;
            }
            t->timer2 = 4 / (s32)gFrameStep;
        }
        if (t->timer2 != 0) {
            if (--t->timer2 <= 0) {
                t->timer2 = 0;
            }
            t->rot[1] += t->spin[1];
        }
        /* the same rising and sinking, */
        if (--t->timer3 <= 0) {
            if (gOptionsScenario[0] == 0x23 && gOptionsScenario[1] == 0x18) {
                floorY = -1200.0f;
            } else {
                floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            }
            moth->flyFlags &= ~0xC;
            if (t->pos[1] <= floorY + 280.0f) {
                bit = 4;
            } else if (t->pos[1] >= floorY + 420.0f) {
                bit = 8;
            } else {
                bit = 1 << ((random_number(1) & 1) + 2);
            }
            t->timer3 = (random_number(1) & 7) + 4;
            moth->flyFlags |= bit;
        }
        if (((u8)(moth->flyFlags & 0xC)) & 4) {
            f32 scale;
            t->pos[1] += 8.0f;
            scale = t->moveScale + D_00239D14;
            t->moveScale = scale;
            if (scale >= D_00239E50) {
                t->moveScale = D_00239E50;
            }
        } else {
            f32 scale;
            t->pos[1] -= 8.0f;
            scale = t->moveScale - D_00239D14;
            t->moveScale = scale;
            if (scale <= 1.0f) {
                t->moveScale = 1.0f;
            }
        }
        /* and a look 3000 units straight down. If something is in the way, the count starts again; after 5 frames in a
           row with clear space below (the pit room), go on. (The test's two numbers pick which surfaces count.) */
        below[0] = 0.0f;
        below[2] = 0.0f;
        below[1] = -3000.0f;
        Vec3_Add(below, below, t->pos);
        if (Coll_IsLineBlocked(t->pos, below, 0xFF, 0x81) == 1) {
            t->timer1 = 0;
        } else if (++t->timer1 >= 5) {
            t->act[2]++;
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        break;
    case 3:
        /* Piece 3: start the fall. A first speed of 3 a frame upwards, changed each frame by the pull in D_00239D54
           (-0.3). Note the height it will land at: the floor under it, or -3200 in the pit room. Start the dying motion
           (0x1E). */
        t->act[2]++;
        moth->fallVel[0] = 0.0f;
        moth->fallVel[1] = 3.0f;
        moth->fallVel[2] = 0.0f;
        t->accel[0] = 0.0f;
        t->accel[1] = D_00239D54;
        t->accel[2] = 0.0f;
        if (gOptionsScenario[0] == 0x23 && gOptionsScenario[1] == 0x18) {
            below[0] = 0.0f;
            below[2] = 0.0f;
            below[1] = -3000.0f;
            Vec3_Add(below, below, t->pos);
            Coll_IsLineBlocked(t->pos, below, 0xFF, 0x81);
            moth->wallPoint[1] = -3200.0f;
        } else {
            moth->wallPoint[1] = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        }
        Moth_SetMotion(t, 0x1E);
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        break;
    case 4:
        /* Piece 4: move by the speed and add the pull, while the motion plays. At frame 60 of the motion: next piece,
           with the stronger pull in D_00239E54 (-0.9). */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        Vec3_Add(t->pos, t->pos, moth->fallVel);
        Vec3_Add(moth->fallVel, moth->fallVel, t->accel);
        if (t->motionTracks[0].frame >= 60.0f) {
            t->act[2]++;
            t->accel[1] = D_00239E54;
        }
        break;
    case 5:
        /* Piece 5: fall to the height noted in piece 3. The speed grows by the pull each frame, to at most 30 a frame
           downwards. On reaching that height it is set exactly on it and goes to action 4 (gone). */
        floorY = moth->wallPoint[1];
        Vec3_Add(t->pos, t->pos, moth->fallVel);
        Vec3_Add(moth->fallVel, moth->fallVel, t->accel);
        if (moth->fallVel[1] <= -30.0f) {
            moth->fallVel[1] = -30.0f;
        }
        if (t->pos[1] <= floorY) {
            t->pos[1] = floorY;
            Moth_SetAction(t, 4, 0);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        break;
    }
}


/* Action 3, step 7: the moth dies while on the wall.

   What the player sees: the moth comes loose, slides down the wall and drops off; from there it dies as it does in the
   air (Moth_DieInAir).
   When the game runs it: once a frame while the moth is in action 3, step 7.
   In: t, the moth. Out: nothing.

   The pieces, by the number in t->act[2]:
        0  start the "knocked" motion (0xA)
        1  play it, then start the sliding motion (0xC)
        2  slide down, 4 game units a frame; then start dropping off
        3  play the drop; then turn round, in the air, and go to step 6 (dying in the air)

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Moth_DieOnWall(Enemy *t) {
    /* On the wall: the wall's "where it can be hit" shape and its smaller sphere. */
    t->hitShape = D_0023AB5C[0];
    t->postureQuat = *D_006F4CA4[0]->unk4;
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, 0xA);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
            Moth_SetMotion(t, 0xC);
        }
        break;
    case 2:
        t->pos[1] -= 4.0f;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
            Moth_SideStep(t, 1);
        }
        break;
    case 3:
        /* Piece 3: when the drop ends: half a turn, in the air, the flying motion, then action 3, step 6. The four
           numbers are set here by hand, so the step's timers are not started again and the others are not told. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x7FFF + 1;
            t->posture = 1;
            Moth_KeepMotion(t, 5);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
            t->act[0] = 3;
            t->act[1] = 6;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Action 4, gone: runs the step. There is one, Moth_Hide.

   When the game runs it: once a frame while the moth is in action 4.
   In: t, the moth. Out: nothing.

   Games: File 1 only.
   Versions: Japanese. */
void Moth_Gone(Enemy *t) {
    (&jtbl_23A96C)[t->act[1]](t);
}

/* Action 4, step 0: the dead moth is hidden and out of play.

   What the player sees: the moth's body is gone.
   When the game runs it: once a frame for as long as the moth stays dead.
   In: t, the moth. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Moth_Hide(Enemy *t) {
    t->visible = 0; /* not drawn */
    /* All five move flags (0x1F): walls do not stop it and nothing can hit it, among others. It is not put on the
       floor either (noFloor, below). */
    t->moveFlags = 0x1F;
    t->noHitTimer = NO_HIT_FOREVER;
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8; /* flag 8 (not known yet) */
}

/* The moth moves between its two calm steps: from resting on the wall to leaving it, or from anything else to resting.

   When the game runs it: when the rest is over, or when the resting moth has seen a target.
   In: t, the moth. Out: nothing; the new step is set, with its timers, and (online) the others are told.

   Games: File 1 only.
   Versions: Japanese. */
void Moth_ChangeAction(Enemy *t) {
    /* Remember what it was doing, and start the new step from its first piece. */
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    /* It was resting (step 0): next is leaving the wall (step 1). Anything else: next is resting. */
    if (t->prevAct[1] == 0) {
        t->nextStep = 1;
    } else {
        t->nextStep = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    Moth_StartTimers(t);
    t->tellOthers = 1;
}

/* Ends the moth's rest once it has seen a target. It only calls Moth_ChangeAction; the game has it as a function of its
   own.

   In: t, the moth. Out: nothing.

   Games: File 1 only.
   Versions: Japanese. */
void Moth_FinishIdle(void *t) {
    Moth_ChangeAction(t);
}

/* Chooses what a flying moth does next.

   What the player sees: a flying moth keeps flying, swoops across the pit, or dives at someone.
   When the game runs it: when the flying step's one-second timer runs out.
   In: t, the moth. Out: nothing; the new action and step are set, with their timers, and the others are told.

   How it chooses:
      no target, or not interested enough in it (under 250):  fly on; one time in four, swoop across the pit
      a target, and the game's shared reaction test
      (Enemy_ChooseAnswerToTarget) answers...
        1 or 2:  fly on; one time in four, swoop across the pit
        3:       dive at the target, but only when the moth is down to a fifth of its health or less
        4:       dive at the target
      In answers 3 and 4 a target that is already down or badly off (the status flags in 0x02000178, or in
      action 5) is left alone: the moth flies on.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Moth_ChooseAction(Enemy *t) {
    Enemy *target = t->target; /* who it is after */
    s32 code; /* the answer of the response test */

    /* Remember what it was doing, and start from the first piece. */
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (target == NULL || t->interest[(u8)t->targetIsNpc][t->targetIndex] < 250) {
        if (!(random_number(1) & 3)) {
            t->act[0] = 1;
            t->act[1] = 3;
        } else {
            t->act[0] = 1;
            t->act[1] = 2;
        }
    } else {
        /* The response test looks at the target within 400 units and a view of 0x2AA8 (60 degrees) each side; it
           looks from bone 0x16 of its skeleton (which body part that is is not known yet). */
        code = (s8)Enemy_ChooseAnswerToTarget(t, 0x2AA8, 0x16, 400.0f);
        switch (code) {
        case 1:
        case 2:
            if (random_number(1) & 3) {
                t->act[0] = 1;
                t->act[1] = 2;
            } else {
                t->act[0] = 1;
                t->act[1] = 3;
            }
            break;
        case 3:
            if ((((DrawObjFull *)target)->status & 0x02000178) || target->act[0] == 5) {
                t->act[0] = 1;
                t->act[1] = 2;
            /* (With answer 3 and more than a fifth of its health, nothing is chosen: it stays in the step it was in.)
               */
            } else if (t->hp <= t->maxHp / 5) {
                t->act[0] = 2;
                t->act[1] = 0;
            }
            break;
        case 4:
            if ((((DrawObjFull *)target)->status & 0x02000178) || target->act[0] == 5) {
                t->act[0] = 1;
                t->act[1] = 2;
            } else {
                t->act[0] = 2;
                t->act[1] = 0;
            }
            break;
        }
    }
    Moth_StartTimers(t);
    t->tellOthers = 1;
}

/* Starts an action at a step, from its first piece.

   When the game runs it: whenever a step of the moth decides what comes next.
   In: t, the moth; act, the action; step, the step.
   Out: nothing; the old action and step are remembered, the new step's timers are set, and the others are told.

   Games: File 1 only.
   Versions: Japanese. */
void Moth_SetAction(Enemy *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Moth_StartTimers(t);
    t->tellOthers = 1;
}

/* Looks at how far through its step the moth is, and does nothing with the answer. Left over in the original game; it
   changes nothing the player can see.

   When the game runs it: at the end of Moth_StartTimers, every time the moth starts a step.
   In: t, the moth. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
static void Moth_CheckStepDoesNothing(Enemy *t) {
    if (t->target != NULL) {
        if (t->act[0] == 1) {
            /* Code note: an empty test of the piece, kept so it rebuilds exactly; the game plays the same. */
            switch (t->act[2]) {
            case 0:
                return;
            }
        }
    }
}

/* Sets the timers of the step the moth is starting.

   What the player sees: the moth rests on the wall for a random time, and takes a random time over leaving it.
   When the game runs it: every time the moth starts a step.
   In: t, the moth. Out: nothing; its timers are set.
   Its rest (action 1, step 0) lasts 1 to 6 rounds of its resting motion (one of eight counts from D_006D8C40: 1, 1, 1,
   1, 2, 3, 5, 6); leaving the wall (step 1) waits the random time every enemy uses (Enemy_RandomWaitFrames).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Moth_StartTimers(Enemy *t) {
    /* Both timers start at zero. Only two steps of action 1 get a time: */
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            /* resting: one of eight times from the table D_006D8C40, at random */
            t->timer1 = D_006D8C40[random_number(1) & 7];
            break;
        case 1:
            t->timer1 = Enemy_RandomWaitFrames(); /* leaving the wall: the random wait every enemy uses */
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
        break;
    }
    Moth_CheckStepDoesNothing(t); /* the leftover look that does nothing */
}


/* The moth has been hit: works out the damage and what it does about it.

   What the player sees: your shot or blow lands on the moth: a burst of effect 82 (what it looks like is not known
   yet), and the moth flinches, is knocked about, or starts to die.
   When the game runs it: from Moth_Update, in any frame in which the moth has a hit to answer.
   In: t, the moth. Out: always 1 (a new step may have started). The moth's health, action and step are changed.

   What it starts, by what the moth was doing:
      attacking (action 2)        the attack is called off; then a hurt step, or a death step if the hit killed it
      already dying (3, step 6/7) only a knock-back
      already hurt (action 3)     a death step if the hit killed it, else a knock-back
      gone (action 4)             the same
      anything else               a hurt step, or a death step
   When the hit kills it, its record in the room's list is marked dead and event flag 0x4F is raised (what the scenario
   does with it is not known yet).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Moth_TakeHit(Thing *t) {
    Moth *moth = (Moth *)t; /* the same moth, seen as its own part of the record */
    Enemy *attacker; /* whoever hit it */
    s32 res; /* what the damage did: 0 it lives, 1 it died */

    attacker = Enemy_FindAttacker(t); /* find who did it, and note them as the last to do something to the moth */
    t->partner = attacker;
    /* The moth was holding on to someone (grabAnswer 1: it holds someone): let go, and tell a player or computer-run
       person (answer 6) that the hold is over. */
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        if (attacker != NULL && (attacker->type == ACTOR_TYPE_PLAYER || attacker->type == ACTOR_TYPE_NPC)) {
            attacker->grabAnswer = 6;
        }
    }
    /* Note where the hit came from: which side (1 or 2, by the direction to the attacker), and bit 8 when the attacker
       is at or below the moth's height, bit 4 when above. */
    if (Enemy_BearingToPlayer((DrawObjFull *)t,
                                                                                (u8 *)attacker) > 0x8000) {
        t->hitWhere = 2;
    } else {
        t->hitWhere = 1;
    }
    if (attacker->pos[1] <= t->pos[1]) {
        t->hitWhere |= 8;
    } else {
        t->hitWhere |= 4;
    }
    gHitEffects[t->hitKind](t, 9); /* the effect for this kind of hit, from a list of functions by hitKind */
    /* Damage was done: clear a frame counter of the attacker's (what it counts is not known yet). */
    if (t->damage > 0) {
        Player_ClearFrameCounterD2C((DrawObjFull *)attacker);
    }
    /* Take the damage off: 100 is the share of the hit's damage it takes (all of it). The call answers 1 when the
       moth dies; any other answer, 2 included, is "it lives". */
    res = (u8)Enemy_ApplyHitDamage(t, attacker, 100);
    if (res == 2) {
        res = 0;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->shadowDef = D_0023AB50[0]; /* its shadow shape */
    Effect_Spawn82Cluster((DrawObjFull *)t, 2); /* a burst of effect 82 on the moth */
    /* It was attacking: whoever it had caught is told the hold is over, the hit is reported to the other players'
       machines, its contact flag goes back on (the dive can no longer land), and it takes a hurt or death step. */
    if (t->act[0] == 2) {
        if (t->found != NULL) {
            ((Enemy *)t->found)->grabAnswer = 6;
        }
        Net_ReportHit((DrawObjFull *)t);
        t->contactFlags |= 1;
        if (res != 0) {
            Moth_ChooseDeathStep(t);
        } else {
            Moth_ChooseHurtStep(t);
        }
    } else if (t->act[0] == 3) {
        if (t->act[1] == 6 || t->act[1] == 7) {
            Knockback_StartRandomPair(D_23A958, (Knock *)moth->slots); /* a shake (D_23A958: its knockback pairs) */
        } else if (res != 0) {
            Moth_ChooseDeathStep(t);
        } else {
            Knockback_StartRandomPair(D_23A958, (Knock *)moth->slots);
        }
    } else if (t->act[0] == 4) {
        if (res != 0) {
            Moth_ChooseDeathStep(t);
        } else {
            Knockback_StartRandomPair(D_23A958, (Knock *)moth->slots);
        }
    } else {
        if (res != 0) {
            Moth_ChooseDeathStep(t);
        } else {
            Moth_ChooseHurtStep(t);
        }
    }
    /* It died: start its group's reaction timer, mark its record dead, and raise event flag 0x4F as this player's. */
    if ((u8)res == 1) {
        Enemy_StartReactionTimerAtStep((Thing *)t, 0);
        gEnemySets[t->set].dead = 1;
        EvFlag_PutAsOurs(0x4F, 1);
    }
    return 1;
}


/* Picks the "hurt" step for a hit the moth survives.

   When the game runs it: from Moth_TakeHit, when a hit lands that does not kill it.
   In: t, the moth. Its hitStrength (0 light, 1 harder, 2 hardest) and whether it is in the air decide.
   Out: always 0. The moth is put in action 3 at:
      on the wall:  step 0, 1 or 2 (Moth_HurtOnWall, Moth_KnockedOffWall, Moth_KnockedOffWallFast)
      in the air:   step 3, 4 or 5 (the three Moth_HurtInAir functions)
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 Moth_ChooseHurtStep(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->hitStrength) {
    case 0:
        if (t->posture == 1) {
            t->act[1] = 3;
        } else {
            t->act[1] = 0;
        }
        break;
    case 1:
        if (t->posture == 1) {
            t->act[1] = 4;
        } else {
            t->act[1] = 1;
        }
        break;
    case 2:
        if (t->posture == 1) {
            t->act[1] = 5;
        } else {
            t->act[1] = 2;
        }
        break;
    }
    return 0;
}

/* Picks the "dying" step for a hit that kills the moth: step 6 in the air (Moth_DieInAir), step 7 on the wall
   (Moth_DieOnWall).

   In: t, the moth. Out: nothing; the moth is put in action 3 at that step.

   Games: File 1 only.
   Versions: Japanese. */
void Moth_ChooseDeathStep(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->posture) {
    case 1:
        t->act[1] = 6;
        break;
    case 0:
        t->act[1] = 7;
        break;
    }
}

/* Starts a motion (an animation) for the moth, unless that motion is playing already.

   When the game runs it: from the moth's steps, whenever it changes what it does.
   In: t, the moth; motion, the motion's number.
   Out: nothing.

   The change is blended (the old motion fades into the new) over 5 x gFrameStep animation frames, 5 frames in play,
   while the moth is moving about (action 1) or gone (action 4); in the other actions it snaps.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Moth_SetMotion(Thing *t, s32 motion) {
    f32 blend = 0.0f; /* how many frames the change takes */
    s16 cur = t->motion; /* the motion playing now */

    if (cur != motion) {
        if (t->act[0] == 1 || t->act[0] == 4) {
            blend = 5.0f * gFrameStep;
        }
        Enemy_StartMotion(t, motion, 0.0f, blend);
    }
}

/* Starts a motion with no blend (straight into the new pose); if it is playing already, moves it on one frame instead.

   In: t, the moth; motion, the motion's number. Out: nothing.
   How it differs from Moth_SetMotion above: never a blend, and a motion that is already playing is moved on.

   Games: File 1 only.
   Versions: Japanese. */
void Moth_KeepMotion(Thing *t, s32 motion) {
    if (t->motion != motion) {
        Enemy_StartMotion(t, motion, 0.0f, 0.0f);
    } else {
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
    }
}

/* Which reeling motion the moth plays for a hit in the air.

   In: t, the moth. How it was hit (hitStrength, hitMotion) decides.
   Out: the motion's number.

   How it is worked out: a base number plus the side the attacker is on.
      side:  0 in front or behind, 1 to one side (between about 30 and 150 degrees), 2 to the other
      base:  light hit 0xF; harder hit 0x12 if the attacker is at or below the moth, 0x15 if above;
             hardest hit 0x18 at or below, 0x1B above

   When the game runs it: from the Moth_HurtInAir steps, when a hit in the air starts.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Moth_HurtMotion(Thing *t) {
    Thing *attacker = t->attacker; /* whoever hit it */
    s32 angle; /* the direction to the attacker, counted from the moth's heading (0 to 0xFFFF for a full turn) */
    s32 side; /* 0, 1 or 2 */

    angle = ((u16)Geom_HeadingTo(t->pos, attacker->pos) - t->rot[1]) & 0xFFFF;
    if (angle >= 0x1555 && angle < 0x6AAC) {
        side = 1;
    } else if (angle >= 0x9555 && angle < 0xEAAC) {
        side = 2;
    } else {
        side = 0;
    }
    switch (t->hitStrength) {
    case 0:
        side += 0xF;
        break;
    case 1:
        if (t->hitWhere & 8) {
            side += 0x12;
        } else {
            side += 0x15;
        }
        break;
    case 2:
        if (t->hitWhere & 8) {
            side += 0x18;
        } else {
            side += 0x1B;
        }
        break;
    }
    return side;
}

/* The moth drops off its wall, to the side with more room.

   What the player sees: the moth slides off the wall to the left or to the right.
   When the game runs it: when a step on the wall ends with the moth leaving it.
   In: t, the moth; falling, 1 when it is sliding down already (it then uses the two "falling" motions).
   Out: nothing; the motion is started.

   Games: File 1 only.
   Versions: Japanese. */
void Moth_SideStep(Thing *t, s32 falling) {
    f32 rightHit[3]; /* where a wall was found on the right */
    f32 leftHit[3]; /* and on the left */
    f32 normal[3]; /* which way the wall found faces (not used) */
    f32 right; /* the room to the right */
    f32 left; /* the room to the left */
    f32 dx;
    f32 dz;

    /* Look a quarter turn to each side (0x4000), up to 1000 units, for a wall. With none, the room on that side counts
       as 1000. */
    right = left = 1000.0f;
    if (Moth_ProbeWall(t, normal, rightHit, 0x4000, 1000.0f) != 0) {
        dx = rightHit[0] - t->pos[0];
        dz = rightHit[2] - t->pos[2];
        right = Math_SafeSqrt(dx * dx + dz * dz);
    }
    if (Moth_ProbeWall(t, normal, leftHit, -0x4000, 1000.0f) != 0) {
        dx = leftHit[0] - t->pos[0];
        dz = leftHit[2] - t->pos[2];
        left = Math_SafeSqrt(dx * dx + dz * dz);
    }
    /* The right has at least as much room: motion 2 (0xD when falling). */
    if (!(right < left)) {
        if (falling != 0) {
            Moth_SetMotion(t, 0xD);
        } else {
            Moth_SetMotion(t, 2);
        }
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        return;
    }
    /* The left has more: motion 3 (0xE when falling). */
    if (falling != 0) {
        Moth_SetMotion(t, 0xE);
    } else {
        Moth_SetMotion(t, 3);
    }
    Actor_SetTrackRestartMarks((DrawObjFull *)t);
}

/* Is there a wall near the moth, in a given direction?

   When the game runs it: whenever the moth needs to find a wall: to cling to, to land on, or to keep clear of.
   In: t, the moth; yawOffset, the direction to look in, counted from its heading; reach, how far to look.
   Out: 1 when there is a wall, else 0. With a wall, normalOut gets the way the wall faces and hitOut the point on it.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Moth_ProbeWall(Thing *t, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach) {
    s32 kind; /* what kind of surface was found */
    f32 hit[3]; /* the point found */
    f32 normal[3]; /* the way the surface faces */
    f32 to[3]; /* the far end of the line to test */
    s16 yaw; /* the direction to look in */

    /* The far end: "reach" units from the moth, in that direction, at its own height. (func_3400C0 and func_340100 are
       the sine and cosine of an angle; they have no names yet.) */
    yaw = t->rot[1] + yawOffset;
    to[0] = reach * func_3400C0(yaw);
    to[2] = reach * func_340100(yaw);
    to[1] = 0;
    Vec3_Add(to, to, t->pos);
    /* Ask the room's collision for the first surface that line meets. It counts unless its surface kind has bit 2 (a
       kind the moth cannot cling to). */
    if (Grid_ShortenSegment(
            t->pos, to, hit, normal, 0x20FFFF, 0, &kind) != 0 && !(kind & 2)) {
        *(Vec3 *)normalOut = *(Vec3 *)normal;
        *(Vec3 *)hitOut = *(Vec3 *)hit;
        return 1;
    }
    return 0;
}



/* Keeps the moth from flying through three extra walls of the pit room: it stays on the room's side of them.

   What the player sees: in scenario 0x23 (Below Freezing Point), room 0x18, the moth cannot fly out through three
   particular walls.
   When the game runs it: once a frame, from Moth_Update, after the moth has moved.
   In: t, the moth. Out: nothing; the moth is put back 20 game units on the room's side if this frame's move crossed a
   wall.

   How: for each of the three walls (four corners each, D_006D8C60) that the move runs into from the front, it
   finds where the line of the move meets the wall's flat; when that point lies on this frame's move and inside the
   wall's outline, the moth is placed 20 game units out from the wall at that point.
   Code note (match): the move's height and the wall's corners are reached through pointers set once, which gives
   the original's code.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Moth_StayOutsideWalls(Thing *t) {
    Vec3 dir;
    Vec3 rel;
    Vec3 hit;
    Vec3 start;
    Vec3 normal;
    QuadSet quads = D_006D8C60;
    f32 at;
    f32 along;
    f32 den;
    u16 i;
    f32 *dy;
    f32 *q2;
    f32 *q1;
    f32 *q;

    if ((gOptionsScenario[0] != 0x23) || (gOptionsScenario[1] != 0x18)) {
        return;
    }
    /* This frame's move: from where it was to where it is. */
    start = ((Moth *)t)->lastPos;
    Vec3_Sub(&dir.x, t->pos, &start.x);
    for (i = 0, dy = &dir.y; i < 3; i++) {
        q = quads.v[i];
        q2 = q + 6;
        q1 = q + 3;
        /* Skip a wall with no facing, and one the move does not run into from the front. */
        if (get_triangle_normal(q, q1, q2, &normal.x) != 1) {
            continue;
        }
        if (flvecInnerProduct(&normal.x, &dir.x) >= 0.0f) {
            continue;
        }
        /* Where the line of the move meets the wall's flat, and how far along the move that is (0 to 1). */
        Vec3_Sub(&rel.x, q, &start.x);
        along = flvecInnerProduct(&rel.x, &normal.x);
        den = flvecInnerProduct(&dir.x, &normal.x);
        hit.x = start.x + dir.x * along / den;
        hit.y = start.y + *dy * along / den;
        hit.z = start.z + dir.z * along / den;
        if (dir.x != 0.0f) {
            at = (hit.x - start.x) / dir.x;
        } else if (*dy != 0.0f) {
            at = (hit.y - start.y) / *dy;
        } else {
            at = (hit.z - start.z) / dir.z;
        }
        if (at <= 0.0f || !(at <= 1.0f)) {
            continue;
        }
        /* Inside either of the wall's two triangles: put the moth 20 units out from the wall there. */
        if (NormalClipCheckF3(q, q1, q2, &hit.x) != 0 || NormalClipCheckF3(q1, q + 9, q2, &hit.x) != 0) {
            Vec3_Scale(&normal.x, &normal.x, 20.0f);
            Vec3_Add(t->pos, &hit.x, &normal.x);
            return;
        }
    }
}

/* Now and then the moth lets off an effect and a shot.

   What the player sees: at intervals a burst of effect comes off the moth (what it looks like is not known yet), with a
   sound; the shot it fires can harm whoever it reaches.
   When the game runs it: once a frame, from Moth_Update.
   In: t, the moth. Out: nothing.

   How often: every 60 frames (2 seconds) while it rests on the wall, every 15 frames (half a second) in any other step
   of moving about and while attacking or hurt. Never while it is being set up or is gone.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Moth_EmitEffectAndShot(Thing *t) {
    Moth *moth = (Moth *)t; /* the same moth, seen as its own part of the record */
    s32 mode; /* which form of the effect: 0 moving about, 1 attacking or hurt */
    s32 timer; /* first the action, then the frames between bursts */

    timer = t->act[0];
    switch (timer) {
    case 1:
        if (t->act[1] > 0) {
            mode = 0;
            timer = 15;
        } else {
            mode = 0;
            timer = 60;
        }
        break;
    case 2:
    case 3:
        mode = 1;
        timer = 15;
        break;
    default:
        return;
    }
    /* Count down; at zero, start the count again and let off: the effect, a shot of kind 5 (it can harm a player who
       touches it) from bone 3 along the way the moth faces, and sound 8. */
    if (--moth->effectTimer <= 0) {
        moth->effectTimer = timer;
        Effect_Spawn82Cluster((DrawObjFull *)t, mode);
        Shot_Create((DrawObjFull *)t, t->mtx, ((Mat44 **)t->model->blockTable)[3]->m[3], t->rot, 5, 0);
        request_spatial_actor_sound_bank12(t, 8, 0);
    }
}
