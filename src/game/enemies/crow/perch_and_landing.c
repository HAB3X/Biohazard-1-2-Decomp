/* BOTH GAMES | game > enemies > crow > perch_and_landing.c */
/* Perching, landing, take-off and recoil steps that both games' crows share.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers: play runs at 30 frames a second. A count written N / gFrameStep (the frame step, 2 in play) lasts N 60ths
   of a second, so 60 / gFrameStep is one second. Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: Both games.
   Versions: Japanese. */

#include "crow_actions.h"
#include "perch_and_landing_decls.h"
#include "crow.h"

#ifdef VERSION_F2
/* File 2's crow has its own routines for starting an action (which also handles action 10) and for taking off or
   choosing the next step. */
void Crow_StartActionF2(Thing *t, s32 act, s32 step);
void Crow_TakeOffOrChooseNextStepF2(Thing *t);
#define Crow_StartAction Crow_StartActionF2
#define Crow_TakeOffOrChooseNextStep Crow_TakeOffOrChooseNextStepF2
#endif

/* Action 1, step 5: a standing crow pecks or looks about. It plays one of two idle animations once, picked at random
   (motion 5 or 0x1B), then picks its next standing step. When it becomes interested enough in someone (an interest
   of 250, of 8191) it waits a random time and, if they are still there, takes off; a stirred crow takes off at once.
   Runs once a frame while a standing crow is in this step; you see it peck at the ground or look round.
   Where it sits: action 1, step 5 in File 1's crow tables (step_tables_f1.c), and action 1, step 5 in File 2's.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Crow_IdlePeckOrLook(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if ((random_number(1) & 1) != 0) {
            Crow_SetMotion(t, 5, 0.0f);
        } else {
            Crow_SetMotion(t, 0x1B, 0.0f);
        }
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(t);
            break;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            Crow_ChooseNextMoveStep(t);
            break;
        }
        if (Enemy_PickTarget(t, 0xFA)) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = Enemy_RollWaitFrames(t->waitRow);
        }
        break;
    case 2:
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(t);
        } else if (--t->timer0 < 0) {
            if (Enemy_PickTarget(t, 0xFA)) {
                Crow_TakeOffOrChooseNextStep(t);
            } else {
                t->act[2] = 1;
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, step 9: the crow comes down to land. It levels out (no lean to either side, nose flat) while it sinks 4.5
   game units a frame; 22.5 game units above the floor it starts its landing animation (8), and once that ends it
   stands (action 1, step 0).
   Runs once a frame while a flying crow lands; you see it drop and settle on the ground.
   Where it sits: action 1, step 9 in File 1's crow tables (step_tables_f1.c), and action 1, step 9 in File 2's.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Crow_DescendAndLand(Thing *t) {
    u8 kind;
    f32 floorY;

    if (t->rot[2] > 0) {
        if ((t->rot[2] -= 0x400) <= 0) {
            t->rot[2] = 0;
        }
    } else {
        if ((t->rot[2] += 0x400) >= 0) {
            t->rot[2] = 0;
        }
    }
    t->rot[0] = 0;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        SetVector((Vec3 *)t->accel, 0.0f, -4.5f, 0.0f);
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->pos, t->accel);
        if (22.5f + Coll_GetFloorHeight(t->pos, &kind, 0xFF) >= t->pos[1]) {
            t->act[2]++; /* on to the next piece */
            Crow_SetMotion(t, 8, 0.0f);
            Actor_ClearTrackRestartMarks(&t->actor);
        }
        break;
    case 2:
        Vec3_Add(t->pos, t->pos, t->accel);
        floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (floorY >= t->pos[1]) {
            t->pos[1] = floorY;
            t->noFloor = 0;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            Crow_StartAction(t, 1, 0);
        }
        break;
    }
}

/* Action 1, step 11: the crow drops to the ground and springs up again. During motion 0x1A it moves by its up-and-down
   speed, which grows by 0.8 game units a frame each frame (so it slows its fall, then rises), never going below its
   ground height; when that motion ends it starts flying (motion 7), and once it rises at 1 game unit a frame or more
   it goes after its target (action 1, step 8).
   Runs once a frame in that step, for example when Crow_DiveAndLand has not landed in time; you see it bounce off
   the ground and fly up.
   Where it sits: action 1, step 11 in File 1's crow tables (step_tables_f1.c), and action 1, step 11 in File 2's.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Crow_DropAndTakeOff(Thing *t) {
    CrowWork *crow = (CrowWork *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->accel[1] = kPointEight;
        t->accel[0] = 0.0f;
        t->accel[2] = 0.0f;
        Crow_SetMotion(t, 0x1A, 20.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        t->pos[1] += crow->speedY;
        crow->speedY += t->accel[1];
        if (t->pos[1] <= crow->groundY) {
            t->pos[1] = crow->groundY;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            Crow_SetMotion(t, 7, 20.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        t->pos[1] += crow->speedY;
        crow->speedY += t->accel[1];
        if (t->pos[1] <= crow->groundY) {
            t->pos[1] = crow->groundY;
        }
        if (crow->speedY >= 1.0f) {
            Crow_StartAction(t, 1, 8);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

#ifdef VERSION_F1
/* Action 1, step 12: the crow flies about with no one to chase. It flies from route point to route point (points laid
   out in the room for enemies to move between), swerving from walls and leaning into its turns, and keeps 200 to 250
   game units above its ground. As soon as its interest in someone reaches 250 (of 8191), it goes after them (action
   1, step 8).
   Runs once a frame while a flying crow has no target; you see it wheel round the room.
   Where it sits: action 1, step 12 in File 1's crow tables (step_tables_f1.c).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Crow_RoamFlyStep(Thing *t) {
    CrowChaseFlyView *c = (CrowChaseFlyView *)t;
    Thing *target = t->target;
    s32 flag;
    Vec3 hit;
    Vec3 away;
    Vec3 nrm;
    s16 step;
    f32 dx;
    f32 dz;

    switch (t->act[2]) {
    default:
        return;
    case 0:
        /* Piece 0: set up the flight: off the floor, a climb of 3.5 game units a frame, 180 frames (6 seconds) to the
           first caw, the flying animation (7) and the first route point. Coming from another step, forget the last
           turn. */
        t->act[2]++; /* on to the next piece */
        c->noFloor = 1; /* it is not put on the floor */
        c->climbVec[0] = 0.0f;
        c->climbVec[2] = 0.0f;
        c->climbVec[1] = 3.5f;
        t->timer2 = 180;
        if (c->prevAct0 != 1 || c->prevAct1 != 12) {
            c->prevTurnStep = 0;
            c->avoidTimer = 0;
        }
        Crow_SetMotion(t, 7, 20.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        t->nextNode = flGetHierarchySI(t->pos, -1);
        t->node = t->nextNode;
        t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, (s8)t->node, 0, -1, t->rot[1]);
        /* Piece 0 runs on into piece 1 in the same frame (there is no break between them). */
    case 1:
        /* Piece 1, every frame: move by the flying animation, then turn. Still swerving from a wall: keep the same
           turn. */
        c->pushActive = 1;
        Crow_MoveByMotionStep(t);
        c->turnStep = 0;
        flag = 0;
        if (c->avoidTimer > 0) {
            if (--c->avoidTimer <= 0) {
                c->avoidTimer = 0;
            }
            c->turnStep = c->prevTurnStep;
        /* A wall within 100 game units ahead: swerve (about 15 degrees a frame at the normal 30 frames a second) for
           4 / frame step frames (2 frames), the same way as last frame if it was turning, else toward the side the
           wall faces. */
        } else if (probe_variant_e_forward((DrawObjFull *)t, &nrm.x, &hit.x, 0, 100.0f) != 0) {
            if ((step = c->prevTurnStep) != 0) {
                if (step >= 0) {
                    c->turnStep = gFrameStep * 0x555;
                } else {
                    c->turnStep = gFrameStep * -0x555;
                }
            } else {
                Vec3_Scale(&away.x, &nrm.x, 300.0f);
                Vec3_Add(&away.x, &away.x, &hit.x);
                if ((s16)(Geom_HeadingTo(t->pos, &away.x) - t->rot[1]) >= 0) {
                    c->turnStep = gFrameStep * 0x555;
                } else {
                    c->turnStep = gFrameStep * -0x555;
                }
            }
            c->avoidTimer = 4 / gFrameStep;
        } else {
            /* No wall: within 125 game units of the route point, pick the next one; turn toward the point, by at most
               its turning speed. */
            dx = t->goalPos[0] - t->pos[0];
            dz = t->goalPos[2] - t->pos[2];
            if (Math_SafeSqrt(dx * dx + dz * dz) <= 125.0f) {
                t->node = t->nextNode;
                t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, (s8)t->node, 0, -1, t->rot[1]);
            }
            c->turnStep = S16_ClampAbs(Geom_HeadingTo(t->pos, t->goalPos), t->turnSpeed2);
            c->avoidTimer = 0;
        }
        /* The lean: up to an eighth of a turn into the turn, a 64th of a turn a frame, and back to level when flying
           straight. */
        if (c->turnStep > 0) {
            flag = 2;
        } else if (c->turnStep < 0) {
            flag = 1;
        }
        t->rot[1] += c->turnStep;
        c->prevTurnStep = c->turnStep;
        if (flag != 0) {
            if ((s8)flag == 1) {
                if ((t->rot[2] += 0x400) >= 0x2000) {
                    t->rot[2] = 0x2000;
                }
            } else {
                if ((t->rot[2] -= 0x400) < -0x1FFF) {
                    t->rot[2] = -0x2000;
                }
            }
        } else if (t->rot[2] > 0) {
            if ((t->rot[2] -= 0x400) <= 0) {
                t->rot[2] = 0;
            }
        } else {
            if ((t->rot[2] += 0x400) >= 0) {
                t->rot[2] = 0;
            }
        }
        /* The height. In a room with a low ceiling: stay 20 to 100 game units under it. Otherwise: climb while under
           200 above its ground (or under 200 above its target), sink once 250 or more above its ground. Nose up
           while climbing, level otherwise. */
        flag = 0;
        if (c->ceilingClamp != 0) {
            if (D_0047092C[0] - 100.0f > t->pos[1]) {
                Vec3_Add(t->pos, t->pos, c->climbVec);
                flag = 1;
            } else if (D_0047092C[0] - 20.0f < t->pos[1]) {
                Vec3_Sub(t->pos, t->pos, c->climbVec);
            }
        } else if (200.0f + c->groundY > t->pos[1] || 200.0f + target->pos[1] >= t->pos[1]) {
            Vec3_Add(t->pos, t->pos, c->climbVec);
            flag = 1;
        } else if (250.0f + c->groundY <= t->pos[1]) {
            Vec3_Sub(t->pos, t->pos, c->climbVec);
        }
        if (flag != 0) {
            if ((t->rot[0] -= 0x400) < -0xFFF) {
                t->rot[0] = -0x1000;
            }
        } else {
            if ((t->rot[0] += 0x400) >= 0) {
                t->rot[0] = 0;
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        /* Every 180 frames (6 seconds), 15 times in 16: the crow's cry (with its effect). */
        if (--t->timer2 <= 0) {
            t->timer2 = 180;
            if ((random_number(1) & 0xF) != 0) {
                spawn_actor_effect_c6_with_random_mode_count_candidate(t, 2);
            }
        }
        /* Someone it is interested in enough (250): go after them. */
        if (Enemy_PickTarget(t, 0xFA)) {
            Crow_StartAction(t, 1, 8);
        }
        break;
    }
}
#endif

/* Hurt step 3: the crow recoils from a hit in the air. During its hurt animation (motion 0x12) it slides away from
   whoever hit it (the way it noted when the hit came) at 1.5 game units a tick (3 a frame at the normal 30 frames a
   second), and back again for the second half of the animation; then it flies after its target again (motion 7 from
   frame 20, action 1, step 8).
   Runs once a frame while a crow hit in the air is in that step; you see it jerk back, then fly on.
   Where it sits: action 3, step 3 in File 1's crow tables (step_tables_f1.c).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Crow_RecoilAndFlyOff(Thing *t) {
    CrowWork *crow = (CrowWork *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        crow->speedX = 1.5f * gFrameStep;
        Crow_SetMotion(t, 0x12, 0.0f);
        break;
    case 1:
        t->pos[0] += crow->speedX * Angle_Sin16(crow->glideYaw);
        t->pos[2] += crow->speedX * Angle_Cos16(crow->glideYaw);
        if (t->motionTracks[0].frame >= t->motionTracks[0].endFrame / 2.0f) {
            crow->speedX = -1.5f * gFrameStep;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Crow_SetMotion(t, 7, 20.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            Crow_StartAction(t, 1, 8);
        }
        break;
    }
}

/* Hurt steps 4 and 5: a hit crow drops to the ground and gets up again. It plays motion 0x19, and from frame 16 of it
   falls, starting at 8 game units a frame downward and speeding up by 1.8 a frame. When it reaches its ground height
   it lands (motions 0x14 and 0x16) and flies off after its target (action 1, step 8). If it has not landed within half
   a second (30 / frame step frames), it springs up instead (action 1, step 11, Crow_DropAndTakeOff).
   Runs once a frame while the crow is in one of those hurt steps; you see it tumble down, then take off again.
   Name: worked out from what it does (the "// src: BEHAVIOUR" tag below says the same).

   Games: Both games.
   Versions: Japanese. */
// src: BEHAVIOUR (action 1 dive and land)
void Crow_DiveAndLand(Thing *t) {
    CrowWork *cw = (CrowWork *)t;
    f32 groundY;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Crow_SetMotion(t, 0x19, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(t->motionTracks[0].frame < 16.0f)) {
            t->act[2]++; /* on to the next piece */
            SetVector((Vec3 *)&cw->speedX, 0.0f, -8.0f, 0.0f);
            SetVector((Vec3 *)t->accel, 0.0f, kMinusOnePointEight, 0.0f);
            t->timer1 = 30 / gFrameStep;
        }
        break;
    case 2:
        Vec3_Add(t->pos, t->pos, &cw->speedX);
        Vec3_Add(&cw->speedX, &cw->speedX, t->accel);
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(cw->groundY + 17.0f < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            Crow_SetMotion(t, 0x14, 0.0f);
        } else if (--t->timer1 <= 0) {
            Crow_StartAction(t, 1, 0xB);
        }
        break;
    case 3:
        Vec3_Add(t->pos, t->pos, &cw->speedX);
        Vec3_Add(&cw->speedX, &cw->speedX, t->accel);
        groundY = cw->groundY;
        if (groundY > t->pos[1]) {
            t->pos[1] = groundY;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 0;
            t->pos[1] = groundY;
            Crow_SetMotion(t, 0x16, 0.0f);
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Crow_SetMotion(t, 7, 20.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            Crow_StartAction(t, 1, 8);
        }
        break;
    }
}

/* Answers whether one mark is set in a word of marks (word AND mask; not 0 when it is set). Crow_WaitReleaseTakeOff
   below uses it to test the room's event mark that the crow sets when it flies out.

   Code note: the test is a separate tiny function because the original was built that way; written in place, the
   rebuilt game would not match byte for byte. The game plays the same.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline u32 CrowFlagBit(u32 word, u32 mask) {
    return word & mask;
}

/* Action 5, step 2: a crow waits out of sight until the room lets it out, then flies in. It stays hidden until its
   enemy set is let loose (by the room's script) and its start delay (a number of seconds its set gives) has run out.
   Then it shows itself, sets its event mark (a numbered mark the room's scripts can test) if it is not set yet,
   starts flying (motion 7 from frame 20), takes the nearest route point as its goal and tells the other players
   (message 30); after 10 more frames (a third of a second) it goes after its target (action 1, step 8).
   File 2 also keeps it hidden on every frame it waits to be let loose.
   Runs once a frame while the crow waits; you see nothing, then a crow flies in.
   Where it sits: action 5, step 2 in File 1's crow tables (step_tables_f1.c).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Crow_WaitReleaseTakeOff(Thing *t) {
    u8 flag;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = 0xFF; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        Crow_SetMotion(t, 0, 0.0f);
        break;
    case 1:
        t->skipRootMotion = 1; /* its animation does not move it this frame */
#ifdef VERSION_F2
        t->visible = 0; /* not drawn */
#endif
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            t->visible = 1; /* drawn */
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: the animation is held still */
        break;
    case 2:
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            t->timer1 = 10;
            flag = t->params[5];
            if (!CrowFlagBit(gWorldState.flagBanks[6][flag >> 5], 1 << (flag & 0x1F))) {
                EvFlag_PutAsOurs(flag, 1);
            }
            Crow_SetMotion(t, 7, 20.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            t->unkC2B = 0;
            Nav_GetNodePos(t->goalPos, (u8)flGetHierarchySI(t->pos, -1));
            Enemy_SendChangedMessage(t, 0x1E);
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Crow_StartAction(t, 1, 8);
        }
        break;
    }
}
