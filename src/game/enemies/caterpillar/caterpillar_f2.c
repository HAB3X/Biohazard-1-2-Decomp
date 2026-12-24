/* FILE 2 ONLY | game > enemies > caterpillar > caterpillar_f2.c */
/* The giant caterpillar (enemy type 10), File 2's own version.
 *
 * a->act[0] is its action, a->act[1] the step of that action and a->act[2] where in the step it is (0xFF: just begun,
 * the other players are still to be told). Its actions and the steps that are in this file:
 *
 *   action 0  Caterpillar_Enter
 *   action 1  Caterpillar_RunMoveActionF2, steps 3 and 4 Caterpillar_ClimbAway
 *   action 2  Caterpillar_Attack, steps 0 and 1 Caterpillar_AttackSingle, 4 Caterpillar_LungeAttack, 5 and 6
 * Caterpillar_AttackDouble
 *   action 3  step 0 Caterpillar_NoHurtStep, 3 Caterpillar_KnockedDown
 *   action 4  Caterpillar_Die, dying
 *   action 6  Caterpillar_RunAction6
 *   action 7  Caterpillar_GlideToSentPose, gliding to the pose another machine sent
 *   action 8  Caterpillar_Hide, hidden */

#include "common.h"
#include "caterpillar_moves_f2.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
#include "actor_f2.h"
#include "options.h"
#include "enemy.h"
#include "item.h"
#include "vu0.h"
#include "actord.h"
#include "actorm.h"
#include "ver.h"
#include "zone.h"
#include "game_enemies_caterpillar_decls.h"
#include "enemy_zone.h"
#include "enums/act_caterpillar.h"
#include "enums/actor_type.h"


extern EnemySet gEnemySets[];
extern u8 gFrameStep;
s32 Actor_AdvanceMotionTracks(ActorF2 *a, f32 speed);
void Caterpillar_SetMotion(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
s32 Caterpillar_IsPlayerNearAfterFrame(ActorF2 *a, f32 range);
void Enemy_SendChangedMessage(ActorF2 *a, s32 action);
s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(f32 *out, s32 node);
extern ActorF2 *gCaterpillarTarget;       /* its target */
s32 Char_IsOutOfGame(ActorF2 *a, s32 x);
extern ActorF2 *D_24B1F0;
void Actor_ClearTrackRestartMarks(Actor *a);
void or_primary_motion_track_flags_82(ActorF2 *a);
void Enemy_RunHitReaction();
void Player_CountHit(ActorF2 *o);
s32 Enemy_SwitchTargetToAttacker();
s16 Enemy_RollWaitByDifficulty(ActorF2 *a, u8 kind);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);

/* Written this way so it rebuilds the original exactly; the game plays the same. match: an identity inline, so that
   the divisor is read first, as in the original. File 2 only.
   Games: File 2 only.
   Versions: Japanese. */
static inline s16 Identity_S16(s16 v) {
    return v;
}
extern u8 gPlayers[];
f32 Enemy_MeasurePlayerDistance(ActorF2 *t, s8 p);
s32 func_00611900(ActorF2 *a, ActorF2 *p, s32 mask, s32 id, f32 range);
s32 Enemy_IsInView(Actor *a, f32 *pos, s32 range);
void Actor_SetTrackRestartMarks(ActorF2 *a);
void start_motion_on_unmarked_tracks(ActorF2 *a, s16 motion,
                                                                                         s32 blend, f32 start);
void Model_SetBoneAngles(Actor *t, u8 node, s16 *ang);

/* An entry of a wait record: an active flag, a value and a timer. */
typedef struct {
    u8 pad0[0x24];
    u8 active; /* 0x24 */
    u8 value; /* 0x25 */
    s8 timer; /* 0x26 */
} WaitRec;

/* Action 0: runs the step.
   File 2 only. */
void Caterpillar_Enter(Thing *t) {
    (&jtbl_249FB0)[t->act[1]](t);
}

/* Action 6: runs the step.
   File 2 only. */
void Caterpillar_RunAction6(Thing *t) {
    (&jtbl_249FB8)[t->act[1]](t);
}

/* Waits until its set starts and then as many seconds as the set says, plays motion 0xA and then 0x10, and picks
   the next move when that ends or a player is within 400 from frame 24 on. A sub-step of 0xFF waits for the set and
   tells the other players; 0 skips that.
   File 2 only. */
void Caterpillar_WaitThenAppear(ActorF2 *a) {
    a->moveFlags = 7;
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->contactFlags |= 1;
    a->unkD89 = 1;
    switch (a->act[2]) {
    case 0xFF:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (gEnemySets[a->set].released != 0) {
            a->act[2] = 1;
            a->timer0 = 0x3C / gFrameStep * gEnemySets[a->set].startDelay;
            gEnemySets[a->set].hiddenStep = 0;
            a->unkC48 = 0;
            Nav_GetNodePos(a->unkC60, flGetHierarchySI(a->pos, -1) & 0xFF);
            Enemy_SendChangedMessage(a, 0x5A);
        }
        break;
    case 0:
        a->act[2]++; /* on to the next piece */
        a->timer0 = 0x3C / gFrameStep * gEnemySets[a->set].startDelay;
        gEnemySets[a->set].hiddenStep = 0;
        a->unkC48 = 0;
        break;
    case 1:
        if (--a->timer0 < 0) {
            a->act[2]++; /* on to the next piece */
            Caterpillar_SetMotion(a, 0xA, 0, 0.0f, 10.0f);
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (a->unk1F1 & 0x40) {
            a->act[2]++; /* on to the next piece */
            Caterpillar_SetMotion(a, 0x10, 0, 0.0f, 0.0f);
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(a, 1.0f) != 0 || Caterpillar_IsPlayerNearAfterFrame(a, 24.0f) != 0) {
            func_0069E9E0(a, 0);
        }
        break;
    }
}

/* Action 1: runs the step.
   File 2 only. */
void Caterpillar_RunMoveActionF2(Thing *t) {
    jtbl_0073C600[t->act[1]](t);
}

/* Whether it should let go of its target: a player or NPC that is out of the game or in one of three listed states;
   with any other target, whether its own flag is 0.
   File 2 only. */
s32 Caterpillar_ShouldDropTarget(ActorF2 *a) {
    ActorF2 *player;

    player = gCaterpillarTarget;
    switch (player->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        if (Char_IsOutOfGame(player, 0) == 0) {
            player = gCaterpillarTarget;
            if (!(player->unkBB8 & 0x400)) {
                if (player->motionKind != 0xA && !(player->unkBB8 & 8)) {
                    break;
                }
            }
        }
        return 1;
    default:
        if (a->unkC4A == 0) {
            return 1;
        }
        break;
    }
    return 0;
}

/* The opposite of Caterpillar_ShouldDropTarget for a player or NPC: 1 while the target is in the game and none of that
   holds. With any other target, the enemy's own flag.
   File 2 only. */
u8 Caterpillar_CanKeepTarget(ActorF2 *a) {
    ActorF2 *player;

    player = gCaterpillarTarget;
    switch (player->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        if (Char_IsOutOfGame(player, 0) == 0) {
            player = gCaterpillarTarget;
            if (!(player->unkBB8 & 0x400)) {
                if (player->motionKind != 0xA && !(player->unkBB8 & 8)) {
                    return 1;
                }
            }
        }
        break;
    default:
        return a->unkC4A;
    }
    return 0;
}

/* Action 1, steps 3 and 4. Finishes its motion, plays 0xE, 9 and 0x10 one after the other (it is put at height 400
   for the last) and goes on to action 1, step 8 when that ends or a player is within 400 from frame 24 on.
   File 2 only. */
void Caterpillar_ClimbAway(ActorF2 *a) {
    a->moveFlags = 7;
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (a->act[2]) {
    case 0xFF:
        a->unkC54 = 0x40;
    case 0:
        a->unkC9E = 1;
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (a->unk1F1 & 0x40) {
            a->act[2] = 1;
            a->contactFlags |= 1;
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(a);
            Caterpillar_SetMotion(a, 0xE, 0, 14.0f, 10.0f);
        }
        a->unkD87--;
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (!(a->motionTracks < 20.0f)) {
            a->act[2]++; /* on to the next piece */
            Caterpillar_SetMotion(a, 9, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(&a->actor);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (a->unk1F1 & 0x40) {
            a->act[2]++; /* on to the next piece */
            a->pos[1] = 400.0f;
            Caterpillar_SetMotion(a, 0x10, 0, 0.0f, 0.0f);
        }
        if (!(a->motionTracks < 26.0f)) {
            a->noFloor = 1; /* it is not put on the floor */
            a->moveFlags = 1;
            a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        }
        break;
    case 3:
        a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        if (Actor_AdvanceMotionTracks(a, 1.0f) != 0 || Caterpillar_IsPlayerNearAfterFrame(a, 24.0f) != 0) {
            a->act[0] = CATERPILLAR_ACT_RUN_MOVE_ACTION_F2;
            a->act[1] = 8;
            a->act[2] = 0xFF;
            a->act[3] = 0;
        }
        break;
    }
}

/* Starts action 1, step 4, facing its saved heading.
   File 2 only. */
void Caterpillar_StartMoveStep4(ActorF2 *a) {
    a->act[0] = CATERPILLAR_ACT_RUN_MOVE_ACTION_F2;
    a->act[1] = 4;
    a->act[2] = 0xFF;
    a->act[3] = 0;
    a->rot[1] = a->unkD78;
}

/* Whether its saved point and its goal are the same.
   File 2 only. */
u8 Caterpillar_IsGoalSavedPoint(ActorF2 *a) {
    if (((ActorAltF2 *)a)->unkD30[0] != a->unkC60[0]) {
        return 0;
    }
    if (((ActorAltF2 *)a)->unkD30[1] != a->unkC60[1]) {
        return 0;
    }
    return ((ActorAltF2 *)a)->unkD30[2] == a->unkC60[2];
}

/* Whether it faces within 0x2000 of its saved heading and stands between z 1475 and 1505; it tests no saved position.
   What place that z band is is unknown (unknowns.tsv).
   File 2 only. */
s32 Caterpillar_IsInZBandAtHeading(ActorF2 *a) {
    u16 centre;
    u16 heading;
    f32 z;

    centre = a->unkD78;
    heading = a->rot[1];
    if (heading >= centre - 0x2000 && heading <= centre + 0x2000) {
        z = a->pos[2];
        if (!(z < 1475.0f) && z <= 1505.0f) {
            return 1;
        }
    }
    return 0;
}

/* Action 2: runs the step.
   File 2 only. */
void Caterpillar_Attack(Thing *t) {
    jtbl_0073C630[t->act[1]](t);
}

/* Action 2, steps 0 and 1. An attack: plays motion 0xD or 0x12 until it ends or, from frame 56 on, a player is within
   400. With a player that near it picks the next move at once, otherwise it idles for a second first.
   File 2 only. */
void Caterpillar_AttackSingle(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
    case 0:
        a->contactFlags |= 1;
        Caterpillar_SetMotion(a, a->act[1] * 5 + 0xD, 0, 10.0f, 10.0f);
        Actor_ClearTrackRestartMarks(&a->actor);
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x3C;
        }
        a->act[2] = 1;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) != 0 || Caterpillar_IsPlayerNearAfterFrame(a, 56.0f) != 0) {
            a->act[2]++; /* on to the next piece */
            if (Caterpillar_IsPlayerNearAfterFrame(a, 56.0f) != 0) {
                ((ActorAltF2 *)a)->unkD80 = 0x3C;
                func_0069E9E0(a, 1);
            } else {
                a->timer1 = 0x3C / gFrameStep;
                Caterpillar_SetMotion(a, 0, 0, 0.0f, 10.0f);
            }
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            ((ActorAltF2 *)a)->unkD80 = 0x3C;
            func_0069E9E0(a, 1);
        }
        break;
    }
}

/* Action 2, steps 5 and 6. A double attack: plays motions 0xD and 0x12, step 6 the other way round, cutting each
   short when a player is within 400 from frame 50 or 54 on. It ends as steps 0 and 1 do.
   File 2 only. */
void Caterpillar_AttackDouble(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
    case 0:
        a->contactFlags |= 1;
        Caterpillar_SetMotion(a, a->act[1] == 5 ? 0xD : 0x12, 0, 10.0f, 10.0f);
        Actor_ClearTrackRestartMarks(&a->actor);
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x3C;
        }
        a->act[2] = 1;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) != 0 || Caterpillar_IsPlayerNearAfterFrame(a, 50.0f) != 0) {
            a->act[2]++; /* on to the next piece */
            Caterpillar_SetMotion(a, a->act[1] == 6 ? 0xD : 0x12, 0, 12.0f, 10.0f);
            Actor_ClearTrackRestartMarks(&a->actor);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) != 0 || Caterpillar_IsPlayerNearAfterFrame(a, 54.0f) != 0) {
            a->act[2]++; /* on to the next piece */
            if (Caterpillar_IsPlayerNearAfterFrame(a, 54.0f) != 0) {
                ((ActorAltF2 *)a)->unkD80 = 0x3C;
                func_0069E9E0(a, 1);
            } else {
                a->timer1 = 0x3C / gFrameStep;
                Caterpillar_SetMotion(a, 0, 0, 0.0f, 10.0f);
            }
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            ((ActorAltF2 *)a)->unkD80 = 0x3C;
            func_0069E9E0(a, 1);
        }
        break;
    }
}

/* Action 2, step 4. Plays motion 0xE for a frame, then 0xF. When it was hit meanwhile it goes to action 3,
   step 2 and may turn on the one who hit it; otherwise it plays motion 0x10 and goes to action 5 when that ends or a
   player is within 400 from frame 24 on.
   File 2 only. */
void Caterpillar_LungeAttack(ActorF2 *a) {
    s16 left;

    a->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (a->act[2]) {
    case 0xFF:
    case 0:
        a->unkD82 = 0;
        a->timer0 = 1;
        Caterpillar_SetMotion(a, 0xE, 0, 0.0f, 10.0f);
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x3C;
        }
        a->act[2] = 1;
        a->contactFlags |= 1;
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        left = a->timer0 - 1;
        a->timer0 = left;
        if (left <= 0) {
            a->act[2]++; /* on to the next piece */
            Caterpillar_SetMotion(a, 0xF, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(&a->actor);
        }
        break;
    case 2:
        a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (a->unk1F1 & 0x40) {
            if (a->unkD82 != 0) {
                a->act[0] = CATERPILLAR_ACT_RUN_HURT_ACTION;
                a->act[1] = 2;
                a->act[2] = 0xFF;
                a->act[3] = 0;
                Enemy_SwitchTargetToAttacker(a, a->unkC41);
                a->unkD82 = 0;
            } else {
                a->act[2]++; /* on to the next piece */
                Caterpillar_SetMotion(a, 0x10, 0, 0.0f, 0.0f);
                Actor_ClearTrackRestartMarks(&a->actor);
            }
        }
        break;
    case 3:
        a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        if (Actor_AdvanceMotionTracks(a, 1.0f) != 0 || Caterpillar_IsPlayerNearAfterFrame(a, 24.0f) != 0) {
            a->act[0] = 5;
            a->act[1] = 0;
            a->act[2] = 0xFF;
            a->act[3] = 0;
            a->unkD7E = 0x1E;
        }
        break;
    }
}

/* Action 3, step 0. Does nothing.
   File 2 only. */
void Caterpillar_NoHurtStep(void) {
}

/* Action 3, step 3. Knocked down: plays motion 0x1A, lies in motion 0x17 for a time that depends on the difficulty,
   gets up with motion 0x18 and picks the next move.
   File 2 only. */
void Caterpillar_KnockedDown(ActorF2 *a) {
    a->moveFlags |= 4; /* for this frame: nothing can hit it */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->contactFlags |= 1;
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (a->act[2]) {
    case 0:
        Enemy_RunHitReaction(a, a->kind);
    case 0xFF:
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Caterpillar_SetMotion(a, 0x1A, 0, 0.0f, 10.0f);
        Actor_ClearTrackRestartMarks(&a->actor);
        a->timer2 = Enemy_RollWaitByDifficulty(a, a->unkC47);
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x3E;
        }
        a->act[2] = 1;
        a->unkD7E = 0;
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (a->unk1F1 & 0x40) {
            a->act[2]++; /* on to the next piece */
            Caterpillar_SetMotion(a, 0x17, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (--a->timer2 <= 0) {
            a->act[2]++; /* on to the next piece */
            Caterpillar_SetMotion(a, 0x18, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (a->unk1F1 & 0x40) {
            func_0069E9E0(a, 0);
        }
        break;
    }
}

/* Action 4. Dies: counts it for the player who hit it, marks its set dead and plays motions 0x16, 0x1B and 0x17.
   After a second the first variant raises event flag 0x3D.
   File 2 only. */
void Caterpillar_Die(ActorF2 *a) {
    a->moveFlags |= 4; /* for this frame: nothing can hit it */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->contactFlags |= 1;
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    D_24B1F0 = (ActorF2 *)a->unk11C;
    switch (a->act[2]) {
    case 0:
        Enemy_RunHitReaction(a, a->kind);
        Player_CountHit(D_24B1F0);
    case 0xFF:
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x46;
        }
        a->act[2] = 1;
        a->timer1 = 0x3C / gFrameStep;
        gEnemySets[a->set].hp = -1;
        gEnemySets[a->set].dead |= 1;
        Caterpillar_SetMotion(a, 0x16, 0, 0.0f, 10.0f);
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (!(a->motionTracks < 44.0f)) {
            a->act[2]++; /* on to the next piece */
            Caterpillar_SetMotion(a, 0x1B, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (a->unk1F1 & 0x40) {
            a->act[2]++; /* on to the next piece */
            Caterpillar_SetMotion(a, 0x17, 0, 0.0f, 10.0f);
        }
        break;
    default:
        a->moveFlags |= 1; /* for this frame: walls do not stop it */
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
    if (--a->timer1 <= 0) {
        a->timer1 = 0x7530;
        if (a->def == 0) {
            EvFlag_PutAsOurs(0x3D, 1);
        }
    }
}

/* Action 8. Hides the enemy and takes it out of play.
   File 2 only. */
void Caterpillar_Hide(ActorF2 *a) {
    a->visible = 0; /* not drawn */
    a->moveFlags = 0xF;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkC55 = 0;
}

/* Starts action 7, the glide to the pose another machine sent.
   File 2 only. */
void Caterpillar_StartGlide(ActorF2 *a) {
    a->act[0] = CATERPILLAR_ACT_GLIDE_TO_SENT_POSE;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Action 7. Glides to the pose another machine sent over 20 frames, then takes its position, heading, action and
   timers.
   File 2 only. */
void Caterpillar_GlideToSentPose(ActorF2 *a) {
    s16 n;

    a->moveFlags = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkCD4 = 20;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / Identity_S16(a->unkCD4);
        if (a->unkCE2 != 0) {
            Caterpillar_SetMotion(a, 3, 0, 0.0f, 10.0f);
        } else {
            Caterpillar_SetMotion(a, 2, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        Vec3_Add(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->timer0 = a->unkCDE;
            a->timer1 = a->unkCE0;
        }
        break;
    }
}

/* Whether it is in any action but 0 and 4.
   File 2 only. */
s32 Caterpillar_IsInPlay(ActorF2 *a) {
    if (a->act[0] == CATERPILLAR_ACT_ENTER) {
        return 0;
    }
    return a->act[0] != CATERPILLAR_ACT_DIE;
}

/* Looks for a player to catch: needs its wait timer to be spent, the enemy to be ours to run and its target player
   within 200, whose place becomes its goal. Tests the four players and returns the first answer with
   bit 0x8000, or 0xFFFF instead when the target's health is down to a third and a roll of 16 passes. 0
   when there is none.
   File 2 only. */
s32 Caterpillar_FindPlayerToCatch(ActorF2 *a) {
    u8 *p = gPlayers;
    s32 res;
    ActorF2 *player;
    s16 hp;

    if (((ActorAltF2 *)a)->unkD80 != 0) {
        return 0;
    }
    if (gCaterpillarTarget == NULL) {
        return 0;
    }
    *(Vec3 *)a->unkC60 = *(Vec3 *)gCaterpillarTarget->pos;
    if (!(Caterpillar_IsRoomOwner(a) & 0xFF)) {
        return 0;
    }
    if (!(a->targetDist < 200.0f)) {
        return 0;
    }
    for (gCaterpillarLoop = 0; gCaterpillarLoop < 4; gCaterpillarLoop++, p += 0x1100) {
        res = func_00611900(a, (ActorF2 *)p, 0x4718, 0x16, 200.0f) & 0xFFFF;
        if (res & 0x8000) {
            player = gCaterpillarTarget;
            hp = player->hp;
            if (hp <= player->maxHp / 3) {
                gCaterpillarRandom = random_number(1) & 0xF;
                if (a->unkBCD > gCaterpillarRandom) {
                    return 0xFFFF;
                }
            }
            return res;
        }
    }
    return 0;
}

/* When its target is in view (within 0x71C of straight ahead), starts action 1, step 2 with motion 3 (from frame 16
   when motion 0x6E was playing) and returns 1; otherwise returns 0.
   File 2 only. */
s32 Caterpillar_TryMoveAtTarget(ActorF2 *a) {
    if (Enemy_IsInView(&a->actor, gCaterpillarTarget->pos, 0x71C)) {
        a->act[0] = CATERPILLAR_ACT_RUN_MOVE_ACTION_F2;
        a->act[1] = 2;
        a->act[2] = 0xFF;
        a->act[3] = 0;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        if (a->unk1F2 == 0x6E) {
            Caterpillar_SetMotion(a, 3, 0, 16.0f, 10.0f);
        } else {
            Caterpillar_SetMotion(a, 3, 0, 0.0f, 10.0f);
        }
        return 1;
    }
    return 0;
}

/* For an enemy that is ours to run, with the player within 200 and a timer of it set: 5 times in 16 starts action 2
   step 7 when the player test finds the player to one side (bit 0 of its answer) and step 8 when not. Returns 1 when it
   did.
   File 2 only. */
s32 Caterpillar_TryCloseAttack(ActorF2 *a) {
    if (!(Caterpillar_IsRoomOwner(a) & 0xFF)) {
        return 0;
    }
    if (!(a->targetDist <= 200.0f)) {
        return 0;
    }
    if (a->unkD7C != 0) {
        gCaterpillarRandom = random_number(1) & 0xF;
        if (gCaterpillarRandom > 0xA) {
            a->act[0] = CATERPILLAR_ACT_ATTACK;
            a->act[2] = 0xFF;
            a->act[3] = 0;
            if ((u16)func_00611900(a, gCaterpillarTarget, 0x10000, 0x16, 200.0f) & 1) {
                a->act[1] = 7;
            } else {
                a->act[1] = 8;
            }
            return 1;
        }
        return 0;
    }
    return 0;
}

/* Unless Caterpillar_WaitIfNotRoomOwner is true, starts one of the sixteen moves of a pattern at random from a table
   (four action bytes, of which the third becomes 0xFF) with a random timer over gFrameStep.
   File 2 only. */
void Caterpillar_ChoosePatternMove(ActorF2 *a, s32 pattern) {
    u8 (*row)[4];
    s32 i;

    if (Caterpillar_WaitIfNotRoomOwner(a) == 0) {
        gCaterpillarRandom = random_number(1) & 0xF;
        gCaterpillarLoop = 0;
        row = D_0073C790[(u8)pattern];
        while ((i = gCaterpillarLoop) < 4) {
            a->act[i] = row[gCaterpillarRandom][i];
            gCaterpillarLoop++;
        }
        a->act[2] = 0xFF;
        a->timer1 = D_249FC8[random_number(1) & 3];
        a->timer1 = a->timer1 / gFrameStep;
    }
}

/* Unless Caterpillar_WaitIfNotRoomOwner is true, starts one of sixteen moves at random from a table (action, step and
   phase, where the phase then becomes 0xFF, and a flag) with a random timer over gFrameStep.
   File 2 only. */
void Caterpillar_ChooseMove(ActorF2 *a) {
    s32 i;
    u8 flag;

    if (Caterpillar_WaitIfNotRoomOwner(a) == 0) {
        gCaterpillarRandom = random_number(1) & 0xF;
        gCaterpillarLoop = 0;
        while ((i = gCaterpillarLoop) < 3) {
            a->act[i] = D_0073C890[gCaterpillarRandom][i];
            gCaterpillarLoop++;
        }
        a->act[2] = 0xFF;
        a->act[3] = 0;
        flag = D_0073C893[gCaterpillarRandom * 4];
        a->unkD83 = flag;
        if (flag != 0) {
            ((ActorAltF2 *)a)->unkD6E = 0x1E;
        }
        a->timer1 = D_249FC8[random_number(1) & 3];
        a->timer1 = a->timer1 / gFrameStep;
    }
}

/* Starts one of sixteen moves at random like Caterpillar_ChooseMove, from the second table; always returns 1.
   File 2 only. */
s32 Caterpillar_ChooseMoveFromTable2(ActorF2 *a) {
    s32 i;
    u8 flag;

    gCaterpillarRandom = random_number(1) & 0xF;
    gCaterpillarLoop = 0;
    while ((i = gCaterpillarLoop) < 3) {
        a->act[i] = D_0073C8D0[gCaterpillarRandom][i];
        gCaterpillarLoop++;
    }
    a->act[2] = 0xFF;
    a->act[3] = 0;
    /* @bug: the flag comes from the other table instead of this move's row. */
    flag = D_0073C893[gCaterpillarRandom * 4];
    a->unkD83 = flag;
    if (flag != 0) {
        ((ActorAltF2 *)a)->unkD6E = 0x1E;
    }
    a->timer1 = D_249FC8[random_number(1) & 3];
    a->timer1 = a->timer1 / gFrameStep;
    return 1;
}

/* Whether the enemy can go for the target player: not when it is hardly aware of them (interest below 250), and not
   while it is itself in action 0 or 3 or in action 1 step 5 or 6.
   File 2 only. */
s32 Caterpillar_CanGoForPlayer(ActorF2 *a) {
    u8 action;

    if (a->unkC00[a->targetIndex] < 0xFA) {
        return 0;
    }
    action = a->act[0];
    if (action == CATERPILLAR_ACT_ENTER || action == CATERPILLAR_ACT_RUN_HURT_ACTION) {
        return 0;
    }
    if (action == CATERPILLAR_ACT_RUN_MOVE_ACTION_F2 && a->act[1] == 6) {
        return 0;
    }
    if (action == CATERPILLAR_ACT_RUN_MOVE_ACTION_F2 && a->act[1] == 5) {
        return 0;
    }
    return 1;
}

/* Starts a motion with a start frame and a blend, after copying the layer settings of set `set`
   to each layer; when the actor already plays that motion it only plays on. While its twist switch is 0 there is
   no blend, and motion 0x64 starts at frame 60.
   File 2 only. */
void Caterpillar_SetMotion(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend) {
    s16 id;
    u8 *row;
    s32 i;

    id = D_0073C524[motion * 3];
    if (a->unk1F2 != id) {
        row = D_0073C928 + set * 5;
        gCaterpillarLoop = 0;
        while ((i = gCaterpillarLoop) < ((EnemyMotions *)a->anims)->per) {
            ((u8 *)a)[(i << 5) + 0x1FF] = row[i];
            gCaterpillarLoop++;
        }
        if (a->unkD69 != 0) {
            if (id == 0x64) {
                start = 60.0f;
            }
            start_motion_on_unmarked_tracks(a, (s16)motion, 0,
                                                                                                start);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
            return;
        }
        start_motion_on_unmarked_tracks(a, (s16)motion, (s32)blend,
                                                                                            start);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
    } else {
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
    }
}

/* Whether a player is within 400 units, once the actor's motion has reached `frame`.
   File 2 only. */
s32 Caterpillar_IsPlayerNearAfterFrame(ActorF2 *a, f32 frame) {
    s32 i;

    if (a->motionTracks < frame) {
        return 0;
    }
    gCaterpillarLoop = 0;
    while ((i = gCaterpillarLoop) < 4) {
        if (*(s8 *)(gPlayers + i * 0x1100) != 0 && Enemy_MeasurePlayerDistance(a, i) < 400.0f) {
            return 1;
        }
        gCaterpillarLoop++;
    }
    return 0;
}

/* A value for motions 0x78 and 0x79 by their frame: limits at 32, 54 and 122 pick it; 0 for any other motion.
   File 2 only. */
s32 Caterpillar_PickByMotionFrame(ActorF2 *a) {
    f32 frame;

    switch (a->unk1F2) {
    case 0x78:
        frame = a->motionTracks;
        if (frame <= 32.0f) {
            return 0x64;
        }
        if (frame <= 54.0f) {
            return 0x76;
        }
        if (frame <= 122.0f) {
            return 0x4E;
        }
        return 0x64;
    case 0x79:
        frame = a->motionTracks;
        if (frame <= 32.0f) {
            return 0x16;
        }
        if (frame <= 54.0f) {
            return 0x28;
        }
        if (frame <= 122.0f) {
            return 0xAA;
        }
        return 0x16;
    default:
        return 0;
    }
}

/* A value for motion 0x6E by its frame, for kind 5 or 6: limits at 26, 54 and 126 pick it; 0 for any other motion or
   kind.
   File 2 only. */
s32 Caterpillar_PickByMotionFrameKind(ActorF2 *a, s32 kind) {
    f32 frame;

    if (a->unk1F2 != 0x6E) {
        return 0;
    }
    if (kind == 5) {
        frame = a->motionTracks;
        if (frame <= 26.0f) {
            return 0x60;
        }
        if (frame <= 54.0f) {
            return 0x6C;
        }
        if (frame <= 126.0f) {
            return 0;
        }
        return 0x60;
    }
    if (kind == 6) {
        frame = a->motionTracks;
        if (frame <= 26.0f) {
            return 0x1E;
        }
        if (frame <= 54.0f) {
            return 0x36;
        }
        if (frame <= 126.0f) {
            return 0x6E;
        }
        return 0x1E;
    }
    return 0;
}

/* While its twist switch is 0, clears the angles of both turns;
   otherwise turns a bone of its model by the three angles of the first turn.
   File 2 only. */
void Caterpillar_UpdateBodyTwist(Thing *t) {
    if (FIELD(t, s8, 0xD69) == 0) {
        FIELD(t, s16, 0xD44) = 0;
        FIELD(t, s16, 0xD56) = 0;
        FIELD(t, s16, 0xD4C) = 0;
        FIELD(t, s16, 0xD5E) = 0;
    } else {
        Model_SetBoneAngles(&t->actor, FIELD(t, u8, 0xD55), (s16 *)((u8 *)t + 0xD44));
    }
}

/* Picks one of four table values at random for a wait record and starts its timer of 2 ticks over gFrameStep; a value
   of
   0xFF leaves the record off.
   File 2 only. */
void Caterpillar_PickWaitValue(u8 *values, WaitRec *rec) {
    rec->value = values[(random_number(1) & 3) * 2];
    rec->active = 1;
    rec->timer = 2 / gFrameStep;
    if (rec->value == 0xFF) {
        rec->active = 0;
    }
}
