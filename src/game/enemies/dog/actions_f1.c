/* FILE 1 ONLY | game > enemies > dog > actions_f1.c */
/* Cerberus, the zombie dog (enemy type 2), File 1: biting a character it holds, being knocked through the air, lying
   down and twitching, choosing how to go at its target, taking a hit, and dropping in from above.

   The action and step lists are in dog.c's file top.

   Games: File 1 only.
   Versions: Japanese. */

#include "dog_f1.h"
#include "crow_actions.h"
#include "game_enemies_dog_file_types.h"
#include "game_enemies_dog_decls.h"
#include "game_enemies_licker_decls.h"
#include "enums/act_dog.h"
#include "enums/floor_kind.h"

/* Action 2, step 2: the dog bites the character it has grabbed.

   What the player sees: the dog hangs on to the character and bites four times, then lets go and drops. A character
   who shakes it off hurts it badly (500 damage). In: t, the dog. Out: nothing. Without a target it does nothing.
   Nothing can hit it meanwhile.

   The dog and the character it holds tell each other how the grab goes through one number each, the "grab answer":
   4 the character got loose, 5 the character shook the dog off, 0x63 the dog lets go.

   Pieces:
     0  the target does not show it is held by an enemy: choose again. Else start biting (animation 0x18, the bite)
        with 4 bites to go, and put the dog in front of the target: 170 game units off (166 for character 1, 178 for
        character 6), scaled by the target's size and turned the way the dog faces
     1  shaken off (answer 5): take 500 damage, animation 0x1B, on to piece 3. Got loose (answer 4) or the target no
        longer held: animation 0x19 (letting go), on to piece 3. Else count a bite each time the animation comes round;
        after the fourth, tell the target the bite is over (answer 0x63)
     2  start letting go (animation 0x19)
     3  when the animation ends: on a slope, tumble off it (action 3, step 5); else go down (Dog_StartDown)
   In pieces 0 and 1 walls do not stop it.
   Runs once a frame while the dog holds someone in its jaws (action 2, step 2, after Dog_LungeAndGrabStep).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Dog_BiteHeldTarget(Thing *t) {
    Thing *target = t->target;
    Vec3 ofs;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->moveFlags |= 1; /* for this frame: walls do not stop it */
        if (target->motionKind != 0xB0) {
            Dog_ChooseNextAction(t);
        } else {
            t->act[2]++; /* on to the next piece */
            Dog_ChangeMotion(t, 0x18, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            t->timer1 = 4;
            ofs = gDogBiteOffset;
            if (target->set == 1) {
                ofs.z = -166.0f;
            } else if (target->set == 6) {
                ofs.z = -178.0f;
            }
            Vec3_Scale(&ofs.x, &ofs.x, target->scale[2]);
            flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
            t->pos[0] = target->pos[0] + ofs.x;
            t->pos[2] = target->pos[2] + ofs.z;
        }
        break;
    case 1:
        t->moveFlags |= 1; /* for this frame: walls do not stop it */
        if (t->grabAnswer == 5) {
            t->act[2] = 3;
            t->hp -= 500;
            Dog_ChangeMotion(t, 0x1B, 0.0f);
        } else if (t->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2] = 3;
            t->skipRootMotion = 1; /* its animation does not move it this frame */
            Dog_ChangeMotion(t, 0x19, 0.0f);
        } else if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            target->grabAnswer = 0x63;
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        Dog_ChangeMotion(t, 0x19, 0.0f);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->rot[0] != 0) {
                Dog_StartAction(t, 3, 5);
            } else {
                Dog_StartDown(t);
            }
        }
        break;
    }
}

/* Action 3, step 4: a hit knocks the dog through the air.

   What the player sees: the dog flies back away from whoever hit it, lands and falls over. In: t, the dog. Out:
   nothing. With no attacker kept it does nothing (the dog keeps the one who last hit it as its "partner").

   Pieces:
     0  turn to face the attacker (Enemy_GetBearingToPlayer gives the direction from the dog to them), lift the dog to
        its body's height and start the flight (animation 0x22). It moves 10 game units a frame away from the
        attacker; its timer gets the time it takes to fall to the floor (Dog_StartJumpTimer). Already on the floor:
        land at once (animation 0x23, piece 2)
     1  fly: the pull of the floor slows its rise; the flight animation runs to fit the fall. At its end, land (0x23)
     2  when the landing ends: on a slope, tumble off it (action 3, step 5); else go down (Dog_StartDown)
   Runs once a frame while the dog is in that hurt step, after a hit during a leap (Dog_TakeHit).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Dog_StepBallisticRecoil(Thing *t) {
    DogRecoilView *dog = (DogRecoilView *)t;
    Thing *hit = t->partner;
    f32 dir[3];
    f32 len;
    f32 dy;

    if (hit == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->noFloor = 1; /* it is not put on the floor */
        t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)hit->kind);
        t->pos[1] = ((DogModelBones *)t->model)->jointMtx->m[3][1];
        Dog_ChangeMotion(t, 0x22, 0.0f);
        PointToPoint(dir, t->pos, hit->pos);
        dir[1] = 0.0f;
        len = flvecCalcLength(dir);
        if (len != 0.0f) {
            Vec3_Scale(dir, dir, 10.0f / len);
        } else {
            dir[0] = dir[2] = 0.0f;
        }
        *(Vec3 *)dog->recoilVel = *(Vec3 *)dir;
        dy = t->pos[1] - t->floorY;
        if (dy == 0.0f) {
            dy = D_00239E14;
        }
        Dog_StartJumpTimer(t, dy, 0.0f);
        if (t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            Dog_ChangeMotion(t, 0x23, 0.0f);
        }
        break;
    case 1:
        t->noFloor = 1; /* it is not put on the floor */
        dog->recoilVel[1] -= t->accel[1];
        Vec3_Add(t->pos, t->pos, dog->recoilVel);
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 18.0f / (f32)t->timer1) > 0) {
            t->act[2]++; /* on to the next piece */
            Dog_ChangeMotion(t, 0x23, 0.0f);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->pos[1] = t->floorY;
            if (t->rot[0] != 0) {
                Dog_StartAction(t, 3, 5);
            } else {
                Dog_StartDown(t);
            }
        }
        break;
    }
}

/* Action 4, step 1: the dog lies on the ground (animation 0x2B, from frame 102), twitching now and then (animation
   0x27).

   What the player sees: a downed dog that jerks every second or two. A living one gets up when its time is up; a dead
   one stays until its set lets it come back. In: t, the dog. Out: nothing. Nothing can hit it or aim at it meanwhile.

   Animations by number: 0x2B lying, 0x27 a twitch; it fell with 0x1F (thrown back), 0x23 (landing from a knock),
   0x25 (tumbling off a ledge), 0x19 or 0x1B (letting go of a bite).

   Pieces:
     0  turn it to fit the animation it fell with (0x1F, 0x23, 0x25, or 0x19 and 0x1B, which also flip it), lie down
        and forget its targets. No end to its wait (timer1 below 0): it is dead; start its reaction wait and go to piece
        2. The first twitch comes in half a second to a second
     1  (alive) when timer1 runs out, get up (action 4, step 2); when timer3 runs out, twitch (piece 3)
     2  (dead) when timer3 runs out, twitch (piece 4); when its set's wait timer has stopped (it reads 255, "off"),
        get up (step 2)
     3, 4  the twitch; when it ends, back to lying (piece 1 or 2), next twitch in 1 to 3 seconds
     5  (a dog set up already down) lie down, as piece 2
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_LieDownAndTwitch(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->motion == 0x1F) {
            t->rot[1] -= 0x4000;
        } else if (t->motion == 0x23) {
            t->rot[1] += 0x16C1;
        } else if (t->motion == 0x25) {
            t->rot[1] -= 0x24F9;
        } else if (t->motion == 0x19 || t->motion == 0x1B) {
            t->rot[0] = -t->rot[0];
            t->rot[1] += -0x8000;
        }
        Dog_ChangeMotion(t, 0x2B, 102.0f);
        Enemy_ForgetTargets(t);
        if (t->timer1 < 0) {
            Enemy_StartReactionTimer(t);
            t->act[2] = 2;
            t->hp = 0; /* no health left */
        }
        t->timer3 = ((random_number(1) % 30) + 30) / gFrameStep;
        break;
    case 1:
        if (--t->timer1 < 0) {
            Dog_StartAction(t, 4, 2);
        } else if (--t->timer3 < 0) {
            t->act[2] = 3;
            Dog_ChangeMotion(t, 0x27, 0.0f);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        if (--t->timer3 < 0) {
            t->act[2] = 4;
            Dog_ChangeMotion(t, 0x27, 0.0f);
        }
        if (gEnemySetTimer[t->set] == 0xFF) {
            Dog_StartAction(t, 4, 2);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 3:
    case 4:
        t->timer1--;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] -= 2;
            t->timer3 = ((random_number(1) % 120) + 60) / gFrameStep;
            Dog_ChangeMotion(t, 0x2B, 102.0f);
        }
        break;
    case 5:
        t->act[2] = 2;
        Dog_ChangeMotion(t, 0x2B, 102.0f);
        t->timer3 = ((random_number(1) % 120) + 60) / gFrameStep;
        break;
    }
}

/* Chooses how the dog goes at its target, by setting its action and step (the caller starts it).

   In: t, the dog. Out: nothing. Without a target it does nothing.

   In order (distances in game units):
   - the target has status mark 0x02000000 (its use is not known yet): watch the target (action 1, step 10 or 11, at
     random);
   - the target 300 game units or more away but within reach (500 game units, within 30 degrees): leap at it (action
     2, step 0);
   - within 200 game units and 60 degrees: attack. A lunge (step 1) when both stand on unmarked floor, the dog is level
     and the target is facing the dog (the dog within a quarter turn of straight ahead of it); else a leap (step 0);
   - otherwise move: rush (step 5) at a target whose motion kind is 3 (what others see it doing; what kind 3 is is not
     known yet); further than 800 game units, chase (step 4, 6 times in 16) or rush (step 5); further than 500, chase
     (step 4); nearer, at random turn to it (step 12, 2 times in 8; then a leap, or a lunge when it is within 300 game
     units and facing the dog; idle, step 0, when they are not both on unmarked floor), or watch it (step 10, 3 in 8;
     step 11, 3 in 8).
   Called when the dog picks its next move at a target (Dog_ChooseNextAction).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Dog_ChooseTargetAction(Thing *t) {
    s16 diff;
    s32 r;
    Thing *target = t->target;

    if (target == NULL) {
        return;
    }
    if (((DogTargetFlags *)target)->targetFlags & 0x02000000) {
        t->act[0] = DOG_ACT_RUN_MOVE_ACTION;
        if (random_number(1) & 1) {
            t->act[1] = 10;
        } else {
            t->act[1] = 11;
        }
        return;
    }
    diff = Enemy_GetAngleFromPlayer(&t->actor, (s8)target->kind) - target->rot[1];
    if (!(t->targetDist < 300.0f) &&
        Npc_MayInteractWith(
            t, (DrawObjFull *)target, 0x1554, 0x11, 500.0f) != 0) {
        t->act[0] = DOG_ACT_ATTACK;
        t->act[1] = 0;
    } else if (Npc_MayInteractWith(
                   t, (DrawObjFull *)target, 0x2AA8, 0x11, 200.0f) != 0) {
        t->act[0] = DOG_ACT_ATTACK;
        if (Enemy_BothOnUnmarkedFloor(t) == 0) {
            t->act[1] = 0;
        } else if (t->rot[0] == 0 && diff < 0x4000 && diff > -0x4000) {
            t->act[1] = 1;
        } else {
            t->act[1] = 0;
        }
    } else {
        t->act[0] = DOG_ACT_RUN_MOVE_ACTION;
        if (target->motionKind == 3) {
            t->act[1] = 5;
        } else if (!(t->targetDist <= 800.0f)) {
            if ((random_number(1) & 0xF) < 6) {
                t->act[1] = 4;
            } else {
                t->act[1] = 5;
            }
        } else if (!(t->targetDist <= 500.0f)) {
            t->act[1] = 4;
        } else {
            r = random_number(1) & 7;
            if (r < 2) {
                t->act[1] = 12;
                t->timer3 = 1;
                if (Enemy_BothOnUnmarkedFloor(t) == 0) {
                    t->act[1] = 0;
                } else if (t->targetDist < 300.0f && diff < 0x4000 && diff > -0x4000) {
                    t->act[3] = 1;
                } else {
                    t->act[3] = 0;
                }
            } else if (r < 5) {
                t->act[1] = 10;
            } else {
                t->act[1] = 11;
            }
        }
    }
}

/* Starts the dog's next action.

   In: t, the dog. Out: nothing. Without a target it does nothing.

   With less than 250 interest in its target it idles (Dog_PickIdleStep), unless it was at step 5 (rush). Otherwise the
   shared reaction test (Enemy_ChooseAnswerToTarget, within 60 degrees and 500 game units) says how the target stands
   toward it:
   - 1: rush (step 5) or chase (step 4), by the target's motion kind and distance;
   - 2: step 7 or 8, at random;
   - 3: lunge (action 2, step 1) at a target within 200 game units, level with the dog, in front of it and facing it;
     leap (step 0) within 500; else watch it (step 10 or 11). A target with status mark 0x02000000 is only watched;
   - 4: Dog_ChooseTargetAction;
   - anything else: Dog_ChooseTargetAction, or watch the target while the dog's byte 0xC27 is set (its use is
     not known).
   A dog that was circling (step 9), or whose target is not ahead of it, turns to the target first (step 12, which keeps
   the chosen step in piece 3); one that was rushing slows down first (step 6). It then starts the step's timers.
   Runs when the dog has finished a step and has a target.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Dog_ChooseNextAction(Thing *t) {
    s8 code;
    Thing *target = t->target;
    s16 diff;

    if (target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->interest[t->targetIsNpc][t->targetIndex] < 0xFA && t->act[1] != 5) {
        Dog_PickIdleStep(t);
        return;
    }
    code = Enemy_ChooseAnswerToTarget(t, 0x2AA8, 0x11, 500.0f);
    switch (code) {
    case 1:
        t->act[0] = DOG_ACT_RUN_MOVE_ACTION;
        if (target->motionKind == 3) {
            t->act[1] = 5;
        } else if (!(t->targetDist <= 800.0f)) {
            if ((random_number(1) & 0xF) < 6) {
                t->act[1] = 4;
            } else {
                t->act[1] = 5;
            }
        } else {
            t->act[1] = 4;
        }
        break;
    case 2:
        t->act[0] = DOG_ACT_RUN_MOVE_ACTION;
        if (random_number(1) & 1) {
            t->act[1] = 7;
        } else {
            t->act[1] = 8;
        }
        break;
    case 3:
        if (!(((Character *)target)->status & 0x02000000)) {
            diff = Enemy_GetAngleFromPlayer(&t->actor, (s8)target->kind) - target->rot[1];
            if (t->targetDist < 200.0f && flAbs(target->pos[1] - t->pos[1]) < 20.0f &&
                /* match: the cast through s32, so the compiler reads the status afresh here */
                !(((Character *)(s32)target)->status & 0x800000) &&
                Enemy_BothOnUnmarkedFloor(t) != 0 && t->targetAngle > -0x4000 &&
                t->targetAngle < 0x4000 && diff > -0x4000 && diff < 0x4000) {
                t->act[0] = DOG_ACT_ATTACK;
                t->act[1] = 1;
            } else if (t->targetDist < 500.0f && t->targetAngle > -0x3000 && t->targetAngle < 0x3000) {
                t->act[0] = DOG_ACT_ATTACK;
                t->act[1] = 0;
            } else {
                t->act[0] = DOG_ACT_RUN_MOVE_ACTION;
                if (random_number(1) & 1) {
                    t->act[1] = 10;
                } else {
                    t->act[1] = 11;
                }
            }
        } else {
            t->act[0] = DOG_ACT_RUN_MOVE_ACTION;
            if (random_number(1) & 1) {
                t->act[1] = 10;
            } else {
                t->act[1] = 11;
            }
        }
        break;
    case 4:
        Dog_ChooseTargetAction(t);
        break;
    default:
        if (t->unkC27 == 0) {
            Dog_ChooseTargetAction(t);
            break;
        }
        t->act[0] = DOG_ACT_RUN_MOVE_ACTION;
        if (random_number(1) & 1) {
            t->act[1] = 10;
        } else {
            t->act[1] = 11;
        }
        break;
    }
    if (t->prevAct[0] == 1 && t->prevAct[1] == 9 && ((s8)code == 3 || (s8)code == 4) && t->act[1] != 9 &&
        t->act[1] != 8) {
        if (t->targetAngle >= 0x1556 || t->targetAngle < -0x1555) {
            if (t->act[0] == DOG_ACT_ATTACK) {
                t->timer3 = 1;
            } else {
                t->timer3 = 0;
            }
            t->act[3] = t->act[1];
            t->act[0] = DOG_ACT_RUN_MOVE_ACTION;
            t->act[1] = 12;
        }
    } else if (t->prevAct[0] == 1 && t->prevAct[1] == 5 && t->act[0] == DOG_ACT_RUN_MOVE_ACTION && t->act[1] != 5) {
        t->act[3] = t->act[1];
        t->act[0] = DOG_ACT_RUN_MOVE_ACTION;
        t->act[1] = 6;
    } else if (((s8)code == 3 || (s8)code == 4) && t->act[1] != 9 && t->act[1] != 8 &&
               (t->targetAngle >= 0x1001 || t->targetAngle < -0x1000)) {
        if (t->act[0] == DOG_ACT_ATTACK) {
            t->timer3 = 1;
        } else {
            t->timer3 = 0;
        }
        t->act[3] = t->act[1];
        t->act[0] = DOG_ACT_RUN_MOVE_ACTION;
        t->act[1] = 12;
    }
    Dog_StartStepTimers(t);
    t->tellOthers = 1; /* online: send where it is and what it does */
}

/* Answers a hit on the dog: finds the attacker, plays the hit effect and sound 6, takes the damage and picks the dog's
   reaction.

   When the game runs it: from Dog_Update, on a frame the dog was hit. In: t, the dog. Out: 0 no new step (a hit in the
   bite's first two pieces: the held character is let go and the hit is sent online); 2 knocked about without a new
   step (Knockback_StartRandomPair); 1 a new step was chosen:
   - attacking (its bite stops hurting): biting, answer 0 or 2 as above; leaping, knocked through the air (action 3,
     step 4); lunging, thrown back (step 1);
   - hurt: thrown back (step 1) when the damage counted, else knocked about (answer 2);
   - down: falls again (action 4, step 0) when the damage counted and it was lying or getting up; else goes down (step
     4);
   - rushing (action 1, step 5): falls over (action 3, step 3);
   - anything else: a flinch (action 3, step 0) for a light hit, thrown back (step 1) for a strong one.
   On every hit, before any of that: when the dog had just grabbed someone (its grab answer 1), the one who hit it is
   sent grab answer 6 (the grab was broken from outside), and the set is marked with Enemy_ApplyHitDamage's answer (1
   killed, 2 knocked down).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Dog_TakeHit(Thing *t) {
    Thing *hit;
    s8 res;
    u8 act0;

    hit = Enemy_FindAttacker(t);
    t->partner = hit;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        hit->grabAnswer = 6;
    }
    gHitEffects[t->hitKind](t, 2);
    request_spatial_actor_sound_bank12(t, 6, 0);
    if (t->damage > 0) {
        Player_ClearFrameCounterD2C((DrawObjFull *)hit);
    }
    res = Enemy_ApplyHitDamage(t, hit, 1000);
    if (res == 1) {
        gEnemySets[t->set].dead = 1;
    } else if (res == 2) {
        gEnemySets[t->set].dead = 2;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    act0 = t->act[0];
    if (act0 == DOG_ACT_ATTACK) {
        t->contactFlags |= 1;
        if (t->act[1] == 2) {
            if (t->act[2] < 2) {
                if (t->found != NULL) {
                    ((Thing *)t->found)->grabAnswer = 6;
                }
                Net_ReportHit((DrawObjFull *)t);
                return 0;
            }
            Knockback_StartRandomPair(D_0023AB10, (Knock *)t->unkCD8);
            return 2;
        }
        if (t->act[1] == 0) {
            t->act[0] = DOG_ACT_RUN_HURT_ACTION;
            t->act[1] = 4;
        } else {
            t->act[0] = DOG_ACT_RUN_HURT_ACTION;
            t->act[1] = 1;
        }
    } else if (act0 == DOG_ACT_RUN_HURT_ACTION) {
        if (res != 0) {
            t->act[0] = DOG_ACT_RUN_HURT_ACTION;
            t->act[1] = 1;
        } else {
            Knockback_StartRandomPair(D_0023AB10, (Knock *)t->unkCD8);
            return 2;
        }
    } else if (act0 == DOG_ACT_RUN_DOWN_ACTION) {
        if (res == 1 && (t->act[1] == 2 || t->act[1] == 3)) {
            t->act[0] = DOG_ACT_RUN_DOWN_ACTION;
            t->act[1] = 0;
        } else if (t->act[1] == 1 && res == 1) {
            t->act[0] = DOG_ACT_RUN_DOWN_ACTION;
            t->act[1] = 0;
        } else {
            t->act[0] = DOG_ACT_RUN_DOWN_ACTION;
            t->act[1] = 4;
        }
    } else if (act0 == DOG_ACT_RUN_MOVE_ACTION && t->act[1] == 5) {
        t->act[0] = DOG_ACT_RUN_HURT_ACTION;
        t->act[1] = 3;
    } else {
        t->act[0] = DOG_ACT_RUN_HURT_ACTION;
        if (t->hitStrength == 0) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}



/* Action 5, step 3: the dog drops in from above.

   What the player sees: a dog appears (animation 0x14) and drops to the floor (animation 0x15), then rushes at its
   target. In: t, the dog. Out: nothing.

   Pieces:
     0  show it and start the animation at frame 18. Its event mark (the number in its sixth set-up value) is set if
        it is not yet. How far the drop carries it comes from a table, picked by its seventh set-up value: 150, 100,
        200 or 300, divided by 400
     1  when the animation ends, go on
     2  start the drop (animation 0x15). Over a floor, the timer gets the time it takes to fall (Dog_StartJumpTimer);
        with no floor, the pull is the frame step (2 game units a frame) and the timer is 14. Never less than 14
     3  fall; the animation runs to fit the fall. At its end it stands on the floor, rushes at its target (action 1,
        step 5), is no longer hidden, and the other players are told (message 50)
   Each frame walls do not stop it, nothing can hit it and it is not put on the floor.
   Runs once a frame while a hidden dog drops in (action 5, step 3).

   Code note: the event-mark word, then the floor height and the animation speed, are read into a working value first,
   as the original did, so the rebuilt game matches byte for byte; the game plays the same.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_DropInStep(Thing *t) {
    DogRecoilView *dog = (DogRecoilView *)t;
    f32 dy;
    f32 floorY;
    u32 w;
    f32 rate;

    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    t->moveFlags |= 0xD;
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Dog_ChangeMotion(t, 0x14, 18.0f);
        w = gWorldState.flagBanks[6][t->params[5] >> 5];
        if (!(w & (1 << (t->params[5] & 0x1F)))) {
            EvFlag_PutAsOurs(t->params[5], 1);
        }
        {
            DogScaleRow sizes = gDogDropInReach;

            t->unkC40 = sizes.v[t->params[6] & 3] / 400.0f;
        }
        dog->recoilVel[1] = 0.0f;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, 0x15, 0.0f);
        if (t->floorKind != FLOOR_KIND_NONE) {
            dy = t->pos[1] - t->floorY;
            if (dy == 0.0f) {
                dy = D_00239E14;
            }
            Dog_StartJumpTimer(t, dy, 0.0f);
        } else {
            t->accel[1] = (u32)gFrameStep;
            t->timer1 = 14;
        }
        if (t->timer1 < 14) {
            t->timer1 = 14;
        }
        break;
    case 3:
        floorY = t->floorY;
        rate = 14.0f / (f32)t->timer1;
        dog->recoilVel[1] -= t->accel[1];
        t->pos[1] += dog->recoilVel[1];
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, rate) > 0) {
            t->pos[1] = floorY;
            Dog_StartAction(t, 1, 5);
            t->unkC2B = 0;
            D_0071A05A[t->set * 0x60] = 0;
            Enemy_SendChangedMessage(t, 0x32);
        }
        if (t->pos[1] < floorY) {
            t->pos[1] = floorY;
        }
        break;
    }
}
