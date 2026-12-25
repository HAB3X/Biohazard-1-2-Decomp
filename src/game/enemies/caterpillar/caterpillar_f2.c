/* FILE 2 ONLY | game > enemies > caterpillar > caterpillar_f2.c */
/* The giant caterpillar (enemy type 10), File 2's own version: most of its actions, how it picks its next move, and
   how it times its motions.

   File 2's caterpillar is a fuller enemy than File 1's: it climbs away and comes back, attacks with single, double
   and lunging blows, can be knocked down, and catches players. Every enemy keeps what it is doing in act[0..3]
   (docs/GLOSSARY.md, "action"): act[0] its action, act[1] the step, act[2] where it is inside the step. act[2] = 0xFF
   is the first frame of a step the other players' machines have not heard of yet.

   The actions (step_tables_f2.c), with their steps ("not in C" steps are code not turned into C yet):
     0  set up (Caterpillar_Enter)
     1  moving about (Caterpillar_RunMoveActionF2): 0 and 1 not in C, 2 crawl after the target, 3 and 4 climb away,
        5 go to a route point its callers set, 6 not in C, 7 wait then rear up, 8 the long crawl along its route
     2  attack (Caterpillar_Attack): 0 and 1 a single blow, 2 and 3 not in C, 4 a lunge, 5 and 6 a double blow, 7
        and 8 the close attack (not in C; Caterpillar_TryCloseAttack starts it)
     3  hurt: 0 nothing, 1 and 2 react to a hit, 3 knocked down, 4 not in C
     4  die (Caterpillar_Die)
     5  wait (a machine that does not run it waits here)
     6  hang hidden, then appear (Caterpillar_RunAction6)
     7  glide to the pose another player's machine sent
     8  hidden, out of play (Caterpillar_Hide)

   Games: File 2 only.
   Versions: Japanese. */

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
extern ActorF2 *gCaterpillarAttacker;
void Actor_ClearTrackRestartMarks(Actor *a);
void or_primary_motion_track_flags_82(ActorF2 *a);
void Enemy_RunHitReaction();
void Player_CountHit(ActorF2 *o);
s32 Enemy_SwitchTargetToAttacker();
s16 Enemy_RollWaitByDifficulty(ActorF2 *a, u8 kind);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);

/* Hands back the number it is given. Caterpillar_GlideToSentPose uses it as it splits the glide into shares.
   Code note: going through this tiny helper makes the compiler read the number it divides by first, as the original
   does, so the code rebuilds exactly.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s16 Identity_S16(s16 v) {
    return v;
}
extern u8 gPlayers[];
f32 Enemy_MeasurePlayerDistance(ActorF2 *t, s8 p);
s32 Enemy_GetSideInView(ActorF2 *a, ActorF2 *p, s32 mask, s32 id, f32 range);
s32 Enemy_IsInView(Actor *a, f32 *pos, s32 range);
void Actor_SetTrackRestartMarks(ActorF2 *a);
void start_motion_on_unmarked_tracks(ActorF2 *a, s16 motion,
                                                                                         s32 blend, f32 start);
void Model_SetBoneAngles(Actor *t, u8 node, s16 *ang);

/* A wait record, as Caterpillar_PickWaitValue fills it: on or off, the value picked and its timer. */
typedef struct {
    u8 pad0[0x24];
    u8 active; /* 0x24 */
    u8 value; /* 0x25 */
    s8 timer; /* 0x26 */
} WaitRec;

/* Action 0 (set up): runs the current step from action 0's list of steps (jtbl_249FB0), whose steps are not turned
   into C yet; they set the caterpillar up as its room loads.

   When the game runs it: every frame of the action. In: t, the caterpillar. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_Enter(Thing *t) {
    (&jtbl_249FB0)[t->act[1]](t);
}

/* Action 6 (hang in its hiding place, then appear): runs the current step from action 6's list of steps
   (jtbl_249FB8). Its one step is Caterpillar_WaitThenAppear. The name (ours) gives only the action's number.

   When the game runs it: every frame of the action. In: t, the caterpillar. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_RunAction6(Thing *t) {
    (&jtbl_249FB8)[t->act[1]](t);
}

/* Action 6, step 0: the caterpillar hangs hidden until its set is let loose, waits out the set's start delay, then
   comes out (motion 0xA, then 0x10) and picks its first move. It picks early when a player comes within 400 once
   motion 0x10 is past frame 24.

   When the game runs it: every frame of the step. In: a, the caterpillar. Out: nothing. Starting at piece 0xFF it
   waits for its set and then tells the other players (message 0x5A); starting at piece 0 it skips that wait. While
   hidden, walls do not stop it, it keeps off the floor, nothing can hit it and players and partners skip it, it is
   left out of hits and collision, and a mark of the caterpillar (unkD89) is set to 1 (what reads it is not known yet).

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_WaitThenAppear(ActorF2 *a) {
    a->moveFlags = MOVE_NO_WALLS | MOVE_KEEP_FLOOR | MOVE_NO_HITS;
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->contactFlags |= 1;
    a->unkD89 = 1;
    switch (a->act[2]) {
    case 0xFF:
        /* Wait for the set. Then: the delay (the set's seconds), no longer hidden, its goal the route point nearest
           it, and tell the other players. */
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (gEnemySets[a->set].released != 0) {
            a->act[2] = 1;
            a->timer0 = 0x3C / gFrameStep * gEnemySets[a->set].startDelay;
            gEnemySets[a->set].hiddenStep = 0;
            a->unkC48 = 0;
            Nav_GetNodePos(a->goalPos, flGetHierarchySI(a->pos, -1) & 0xFF);
            Enemy_SendChangedMessage(a, 0x5A);
        }
        break;
    case 0:
        /* The same without waiting for the set or telling anyone. */
        a->act[2]++; /* on to the next piece */
        a->timer0 = 0x3C / gFrameStep * gEnemySets[a->set].startDelay;
        gEnemySets[a->set].hiddenStep = 0;
        a->unkC48 = 0;
        break;
    case 1:
        /* Wait out the delay; then start coming out (motion 0xA). */
        if (--a->timer0 < 0) {
            a->act[2]++; /* on to the next piece */
            Caterpillar_SetMotion(a, 0xA, 0, 0.0f, 10.0f);
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        /* When motion 0xA reaches its end mark (event 0x40 on its first layer), play motion 0x10. */
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (a->unk1F1 & 0x40) {
            a->act[2]++; /* on to the next piece */
            Caterpillar_SetMotion(a, 0x10, 0, 0.0f, 0.0f);
        }
        break;
    case 3:
        /* When it ends, or a player is near, pick the first move (Caterpillar_ChooseNextF2, code not in C yet: it
           picks the caterpillar's next move). */
        if (Actor_AdvanceMotionTracks(a, 1.0f) != 0 || Caterpillar_IsPlayerNearAfterFrame(a, 24.0f) != 0) {
            Caterpillar_ChooseNextF2(a, 0);
        }
        break;
    }
}

/* Action 1 (moving about): runs the current step from action 1's list of steps (in step_tables_f2.c), so the player
   sees it idle, crawl or climb.

   When the game runs it: every frame of the action. In: t, the caterpillar. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_RunMoveActionF2(Thing *t) {
    jtbl_0073C600[t->act[1]](t);
}

/* Whether the caterpillar should let go of its target (gCaterpillarTarget).

   In: a, the caterpillar. Out: 1 to let go. A player or partner (NPC) is let go when out of the game, when either of
   two of its status switches is on (0x400 and 8, the two "dying" switches), or while it is busy at a door (motion kind
   10, 0xA). Any other target is let go when a byte of the caterpillar's (unkC4A) is 0; what that byte holds is not
   known yet. Caterpillar_ChaseTarget asks every frame it steers.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* The other side of Caterpillar_ShouldDropTarget: whether the caterpillar may keep its target.

   In: a, the caterpillar. Out: for a player or partner, 1 while none of the reasons to let go holds (out of the game,
   dying, busy at a door); for any other target, the caterpillar's byte unkC4A (its use is not known yet).
   Caterpillar_ChaseTarget asks while it waits to chase again.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Caterpillar_CanKeepTarget(ActorF2 *a) {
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

/* Action 1, steps 3 and 4: the caterpillar climbs up and away. It lets its current motion finish, plays motions 0xE
   and 9, and is put up at height 400 for motion 0x10. From frame 26 of motion 9 it is off the floor and nothing can
   hit it. When motion 0x10 ends, or a player comes within 400 once it is past frame 24, it goes on to step 8 (the
   long crawl along its route, caterpillar_long_crawl_f2.c).

   When the game runs it: every frame of the step. In: a, the caterpillar. Out: nothing. Each frame of piece 0 counts
   a countdown of the caterpillar's (unkD87) down by one; Caterpillar_SetGoalToNearestNode is later given it, and
   what it counts toward is not known yet.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_ClimbAway(ActorF2 *a) {
    a->moveFlags = MOVE_NO_WALLS | MOVE_KEEP_FLOOR | MOVE_NO_HITS;
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (a->act[2]) {
    case 0xFF:
        a->tellOthers = 0x40; /* tell the other players (message 0x40) */
        /* runs straight on into piece 0 */
    case 0:
        /* Let the current motion reach its end mark; then start motion 0xE from frame 14. */
        a->skipRootMotion = 1;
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
        /* At frame 20 of motion 0xE, start motion 9. */
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (!(a->motionTracks < 20.0f)) {
            a->act[2]++; /* on to the next piece */
            Caterpillar_SetMotion(a, 9, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(&a->actor);
        }
        break;
    case 2:
        /* At the end of motion 9, go up to height 400 and play motion 0x10. From frame 26 it leaves the floor and
           nothing can hit it. */
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (a->unk1F1 & 0x40) {
            a->act[2]++; /* on to the next piece */
            a->pos[1] = 400.0f;
            Caterpillar_SetMotion(a, 0x10, 0, 0.0f, 0.0f);
        }
        if (!(a->motionTracks < 26.0f)) {
            a->noFloor = 1; /* it is not put on the floor */
            a->moveFlags = MOVE_NO_WALLS;
            a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        }
        break;
    case 3:
        /* When motion 0x10 ends, or a player is near, go on to step 8. */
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

/* Starts action 1, step 4 (climb away), facing the heading it keeps for climbing (a value of the caterpillar's,
   unkD78). The player sees it turn and climb off.

   In: a, the caterpillar. Out: nothing. No C code calls it; it is called only from game code not turned into C yet.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_StartMoveStep4(ActorF2 *a) {
    a->act[0] = CATERPILLAR_ACT_RUN_MOVE_ACTION_F2;
    a->act[1] = 4;
    a->act[2] = 0xFF;
    a->act[3] = 0;
    a->rot[1] = a->unkD78;
}

/* Whether the caterpillar's goal is its saved point: the route point Caterpillar_SetGoalToNearestNode keeps for it
   (three numbers of the caterpillar's, unkD30).

   In: a, the caterpillar. Out: 1 when the two places are the same, else 0. No C code calls it; it is called only from
   game code not turned into C yet.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u8 Caterpillar_IsGoalSavedPoint(ActorF2 *a) {
    if (((ActorAltF2 *)a)->unkD30[0] != a->goalPos[0]) {
        return 0;
    }
    if (((ActorAltF2 *)a)->unkD30[1] != a->goalPos[1]) {
        return 0;
    }
    return ((ActorAltF2 *)a)->unkD30[2] == a->goalPos[2];
}

/* Whether the caterpillar faces within 45 degrees (0x2000) of the heading it keeps for climbing and stands in a band
   of the room 1475 to 1505 game units along its depth (z). Which place in the room that band is, and what the
   answer leads to in the game, are not known yet.

   In: a, the caterpillar. Out: 1 when both hold, else 0. No C code calls it; it is called only from game code not
   turned into C yet.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Action 2 (attack): runs the current attack step from action 2's list of steps (in step_tables_f2.c), so the player
   sees it strike, lunge or catch.

   When the game runs it: every frame of the action. In: t, the caterpillar. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_Attack(Thing *t) {
    jtbl_0073C630[t->act[1]](t);
}

/* Action 2, steps 0 and 1: a single blow (step 0 motion 0xD, step 1 motion 0x12). When the motion ends, or a player is
   within 400 game units once it is past frame 56, the blow is over. With a player that near it picks its next move at
   once (Caterpillar_ChooseNextF2); otherwise it idles for a second first. Either way it then may not catch
   anyone for a while: its catch wait (unkD80) is set to 60, and code not in C yet counts it down (at one a frame, 2
   seconds).

   When the game runs it: every frame of the step. In: a, the caterpillar. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_AttackSingle(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
    case 0:
        /* Start the blow from frame 10 (and tell the other players, message 0x3C, when the step is new). */
        a->contactFlags |= 1;
        Caterpillar_SetMotion(a, a->act[1] * 5 + 0xD, 0, 10.0f, 10.0f);
        Actor_ClearTrackRestartMarks(&a->actor);
        if (a->act[2] == 0xFF) {
            a->tellOthers = 0x3C;
        }
        a->act[2] = 1;
        break;
    case 1:
        /* The blow plays; when it is over, pick the next move now (player near) or idle for a second. */
        if (Actor_AdvanceMotionTracks(a, 1.0f) != 0 || Caterpillar_IsPlayerNearAfterFrame(a, 56.0f) != 0) {
            a->act[2]++; /* on to the next piece */
            if (Caterpillar_IsPlayerNearAfterFrame(a, 56.0f) != 0) {
                ((ActorAltF2 *)a)->unkD80 = 0x3C;
                Caterpillar_ChooseNextF2(a, 1);
            } else {
                a->timer1 = 0x3C / gFrameStep;
                Caterpillar_SetMotion(a, 0, 0, 0.0f, 10.0f);
            }
        }
        break;
    case 2:
        /* Idle for a second; then pick the next move. */
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            ((ActorAltF2 *)a)->unkD80 = 0x3C;
            Caterpillar_ChooseNextF2(a, 1);
        }
        break;
    }
}

/* Action 2, steps 5 and 6: a double blow, motion 0xD then 0x12 (step 6 the other way round). A player within 400 game
   units cuts the first blow short from frame 50 and the second from frame 54. At the end, with a player that near it
   picks its next move at once; otherwise it idles for a second first; either way its catch wait is set to 60.

   When the game runs it: every frame of the step. In: a, the caterpillar. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_AttackDouble(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
    case 0:
        a->contactFlags |= 1;
        /* The first blow, from frame 10 (message 0x3C when the step is new). */
        Caterpillar_SetMotion(a, a->act[1] == 5 ? 0xD : 0x12, 0, 10.0f, 10.0f);
        Actor_ClearTrackRestartMarks(&a->actor);
        if (a->act[2] == 0xFF) {
            a->tellOthers = 0x3C;
        }
        a->act[2] = 1;
        break;
    case 1:
        /* The first blow plays; then the second, from frame 12. */
        if (Actor_AdvanceMotionTracks(a, 1.0f) != 0 || Caterpillar_IsPlayerNearAfterFrame(a, 50.0f) != 0) {
            a->act[2]++; /* on to the next piece */
            Caterpillar_SetMotion(a, a->act[1] == 6 ? 0xD : 0x12, 0, 12.0f, 10.0f);
            Actor_ClearTrackRestartMarks(&a->actor);
        }
        break;
    case 2:
        /* The second blow plays; when it is over, pick the next move now (player near) or idle for a second. */
        if (Actor_AdvanceMotionTracks(a, 1.0f) != 0 || Caterpillar_IsPlayerNearAfterFrame(a, 54.0f) != 0) {
            a->act[2]++; /* on to the next piece */
            if (Caterpillar_IsPlayerNearAfterFrame(a, 54.0f) != 0) {
                ((ActorAltF2 *)a)->unkD80 = 0x3C;
                Caterpillar_ChooseNextF2(a, 1);
            } else {
                a->timer1 = 0x3C / gFrameStep;
                Caterpillar_SetMotion(a, 0, 0, 0.0f, 10.0f);
            }
        }
        break;
    case 3:
        /* Idle for a second; then pick the next move. */
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            ((ActorAltF2 *)a)->unkD80 = 0x3C;
            Caterpillar_ChooseNextF2(a, 1);
        }
        break;
    }
}

/* Action 2, step 4: a lunge. It plays motion 0xE for one frame, then the lunge (motion 0xF), during which nothing
   can hit it. If it was hit before the lunge ended (a "hit during the lunge" mark of the caterpillar's, unkD82), it
   goes to action 3, step 2 (react to a hit) and may turn on whoever hit it; otherwise it plays motion 0x10 and then
   waits in action 5 with a wait value of 30 (unkD7E; counted by code not in C yet, so its unit is not known). A player
   within 400 game units cuts motion 0x10 short from frame 24.

   When the game runs it: every frame of the step. In: a, the caterpillar. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_LungeAttack(ActorF2 *a) {
    s16 left;

    a->moveFlags |= MOVE_NO_HITS; /* for this frame: nothing can hit it */
    switch (a->act[2]) {
    case 0xFF:
    case 0:
        /* Clear the "hit during the lunge" mark and start motion 0xE for one frame (message 0x3C when new). */
        a->unkD82 = 0;
        a->timer0 = 1;
        Caterpillar_SetMotion(a, 0xE, 0, 0.0f, 10.0f);
        if (a->act[2] == 0xFF) {
            a->tellOthers = 0x3C;
        }
        a->act[2] = 1;
        a->contactFlags |= 1;
        break;
    case 1:
        /* After that frame, the lunge itself. */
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
        /* At the lunge's end mark: hurt if it was hit, else motion 0x10. */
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
        /* When motion 0x10 ends, or a player is near, wait in action 5. */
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

/* Action 3, step 0: does nothing (a hurt step that is never filled in).

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_NoHurtStep(void) {
}

/* Action 3, step 3: the caterpillar is knocked down. It falls (motion 0x1A), lies still (motion 0x17) for a wait that
   depends on the difficulty and the weapon (Enemy_RollWaitByDifficulty), gets up (motion 0x18) and picks its next
   move. Nothing can hit it, and players and partners skip it, the whole time.

   When the game runs it: every frame of the step. In: a, the caterpillar. Out: nothing. Piece 0 answers the hit
   first; a start at piece 0xFF tells the other players (message 0x3E).

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_KnockedDown(ActorF2 *a) {
    a->moveFlags |= MOVE_NO_HITS; /* for this frame: nothing can hit it */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->contactFlags |= 1;
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (a->act[2]) {
    case 0:
        Enemy_RunHitReaction(a, a->kind); /* the hit's own reaction */
        /* runs straight on into piece 0xFF */
    case 0xFF:
        /* Fall over, and roll how long it lies. */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Caterpillar_SetMotion(a, 0x1A, 0, 0.0f, 10.0f);
        Actor_ClearTrackRestartMarks(&a->actor);
        a->timer2 = Enemy_RollWaitByDifficulty(a, a->unkC47); /* unkC47: the kind of the hit it took */
        if (a->act[2] == 0xFF) {
            a->tellOthers = 0x3E;
        }
        a->act[2] = 1;
        a->unkD7E = 0;
        break;
    case 1:
        /* At the fall's end mark, lie still. */
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (a->unk1F1 & 0x40) {
            a->act[2]++; /* on to the next piece */
            Caterpillar_SetMotion(a, 0x17, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        /* When the wait runs out, get up. */
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (--a->timer2 <= 0) {
            a->act[2]++; /* on to the next piece */
            Caterpillar_SetMotion(a, 0x18, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        /* Up again: at the motion's end mark, pick the next move (Caterpillar_ChooseNextF2). */
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (a->unk1F1 & 0x40) {
            Caterpillar_ChooseNextF2(a, 0);
        }
        break;
    }
}

/* Action 4: the caterpillar dies. It is counted for whoever hit it and marked dead in its room record, then falls
   (motion 0x16), at frame 44 collapses (motion 0x1B) and lies dead (motion 0x17). A second after it died, a caterpillar
   of the first variant (def 0) puts event flag 0x3D on and the other players hear that it was ours
   (EvFlag_PutAsOurs).

   When the game runs it: every frame of the action. In: a, the caterpillar. Out: nothing. Piece 0 answers the hit
   first; a start at piece 0xFF tells the other players (message 0x46).

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_Die(ActorF2 *a) {
    a->moveFlags |= MOVE_NO_HITS; /* for this frame: nothing can hit it */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->contactFlags |= 1;
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gCaterpillarAttacker = (ActorF2 *)a->unk11C; /* who hit it (kept at 0x11C of its record) */
    switch (a->act[2]) {
    case 0:
        Enemy_RunHitReaction(a, a->kind); /* the hit's own reaction */
        Player_CountHit(gCaterpillarAttacker);        /* counted for whoever hit it */
        /* runs straight on into piece 0xFF */
    case 0xFF:
        /* Dead: start the one-second timer, mark it dead in its room record and fall. */
        if (a->act[2] == 0xFF) {
            a->tellOthers = 0x46;
        }
        a->act[2] = 1;
        a->timer1 = 0x3C / gFrameStep;
        gEnemySets[a->set].hp = -1;
        gEnemySets[a->set].dead |= 1;
        Caterpillar_SetMotion(a, 0x16, 0, 0.0f, 10.0f);
        break;
    case 1:
        /* At frame 44 of the fall, collapse. */
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (!(a->motionTracks < 44.0f)) {
            a->act[2]++; /* on to the next piece */
            Caterpillar_SetMotion(a, 0x1B, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        /* At the collapse's end mark, lie dead. */
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (a->unk1F1 & 0x40) {
            a->act[2]++; /* on to the next piece */
            Caterpillar_SetMotion(a, 0x17, 0, 0.0f, 10.0f);
        }
        break;
    default:
        /* Lying dead. */
        a->moveFlags |= MOVE_NO_WALLS; /* for this frame: walls do not stop it */
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
    /* A second after it died: set the event flag. Then the timer is put far off, 30,000 frames (about 16 minutes at
       30 frames a second), so it does not come round again. */
    if (--a->timer1 <= 0) {
        a->timer1 = 0x7530;
        if (a->def == 0) {
            EvFlag_PutAsOurs(0x3D, 1);
        }
    }
}

/* Action 8: the caterpillar is hidden and out of play: not drawn, not moved, nothing can hit it.

   When the game runs it: every frame of the action. In: a, the caterpillar. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_Hide(ActorF2 *a) {
    a->visible = 0; /* not drawn */
    a->moveFlags = MOVE_NO_WALLS | MOVE_KEEP_FLOOR | MOVE_NO_HITS | MOVE_UNSCALED;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkC55 = 0; /* a byte of the caterpillar's, cleared; its use is not known yet */
}

/* Puts the caterpillar in action 7, the glide to the pose another player's machine sent, from its first piece. The
   game's enemy message handler (online) calls it when such a pose arrives, so the player sees the caterpillar move
   smoothly to where the other machine has it.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_StartGlide(ActorF2 *a) {
    a->act[0] = CATERPILLAR_ACT_GLIDE_TO_SENT_POSE;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Action 7: online, the caterpillar glides to the pose another player's machine sent, over 20 frames, so both
   machines show it in the same place. Then it takes that pose's place, heading, action and timers. It plays motion
   3 for a long glide and motion 2 for a short one: its slideRun mark (1 when the sent place is more than 200 game
   units away) says which.

   When the game runs it: every frame of the action. In: a, the caterpillar. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_GlideToSentPose(ActorF2 *a) {
    s16 n;

    a->moveFlags = MOVE_NO_WALLS | MOVE_NO_HITS;
    a->skipRootMotion = 1;
    switch (a->act[2]) {
    case 0:
        /* First frame: cut the whole move and turn into 20 equal pieces, and start the glide's motion. */
        a->act[2]++; /* on to the next piece */
        a->slideTime = 20;
        a->slideStep[0] = a->slideStep[0] / (f32)a->slideTime;
        a->slideStep[1] = a->slideStep[1] / (f32)a->slideTime;
        a->slideStep[2] = a->slideStep[2] / (f32)a->slideTime;
        a->slideTurn = a->slideTurn / Identity_S16(a->slideTime);
        if (a->slideRun != 0) {
            Caterpillar_SetMotion(a, 3, 0, 0.0f, 10.0f);
        } else {
            Caterpillar_SetMotion(a, 2, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        /* Each frame: one piece of the move and the turn. On the last frame, take the sent pose exactly. */
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        Vec3_Add(a->pos, a->slideStep, a->pos);
        a->rot[1] = a->rot[1] + a->slideTurn;
        n = a->slideTime - 1;
        a->slideTime = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->slideEnd;
            a->rot[1] = a->slideHeading;
            a->act[0] = a->slideAct[0];
            a->act[1] = a->slideAct[1];
            a->act[2] = a->slideAct[2];
            a->act[3] = a->slideAct[3];
            a->timer0 = a->slideTimer0;
            a->timer1 = a->slideTimer1;
        }
        break;
    }
}

/* Whether the caterpillar is in play: in any action but 0 (set up) and 4 (dying).

   In: a, the caterpillar. Out: 1 in play, else 0. No C code calls it; it is called only from game code not turned
   into C yet.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Caterpillar_IsInPlay(ActorF2 *a) {
    if (a->act[0] == CATERPILLAR_ACT_ENTER) {
        return 0;
    }
    return a->act[0] != CATERPILLAR_ACT_DIE;
}

/* Looks for a player the caterpillar can catch: what the player sees is the caterpillar grabbing them.

   When the game runs it: when it picks its next move (Caterpillar_ChooseNextF2, calls it). In: a, the
   caterpillar. Out: 0 when it catches no one. Each player is put through a sight test (Enemy_GetSideInView, code not
   in C yet) in a wide view (0x4718, about 100 degrees) within 200 game units; its answer is a number whose top switch
   (0x8000) says "can be caught". For the first player that passes it answers that number, or 0xFFFF instead when the
   target's health is down to a third and a roll from 0 to 15 is under the caterpillar's catch chance (unkBCD).

   Steps: its catch wait (unkD80, set after each blow) must be over and it must have a target; the target's place
   becomes its goal; this machine must run it, and the target must be within 200 game units. Then the four players
   are tested.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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
    *(Vec3 *)a->goalPos = *(Vec3 *)gCaterpillarTarget->pos;
    if (!(Caterpillar_IsRoomOwner(a) & 0xFF)) {
        return 0;
    }
    if (!(a->targetDist < 200.0f)) {
        return 0;
    }
    for (gCaterpillarLoop = 0; gCaterpillarLoop < 4; gCaterpillarLoop++, p += 0x1100) { /* 0x1100: one player */
        res = Enemy_GetSideInView(a, (ActorF2 *)p, 0x4718, 0x16, 200.0f) & 0xFFFF;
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

/* When its target is in a narrow view straight ahead (0x71C, 10 degrees), the caterpillar starts crawling after it:
   action 1, step 2 (Caterpillar_ChaseTarget) with motion 3, from frame 16 when its crawl (animation 0x6E) was
   playing. It also puts two marks on the main animation (2 and 0x80; what they do is not known yet).

   In: a, the caterpillar. Out: 1 when it started, else 0. No C code calls it; it is called only from game code not
   turned into C yet.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* A close attack: on the machine that runs it, with its target within 200 game units and a switch of the
   caterpillar's (unkD7C) on, the caterpillar attacks 5 times in 16 (a roll from 0 to 15 above 10). It starts action
   2, step 7 or 8, the close attack (code not in C yet, so what it looks like is not known yet): step 7 when the
   lowest switch of a sight test's answer for the target is on (Enemy_GetSideInView, tested all round
   within 200), else step 8.

   In: a, the caterpillar. Out: 1 when it attacked, else 0. No C code calls it; it is called only from game code not
   turned into C yet.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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
            if ((u16)Enemy_GetSideInView(a, gCaterpillarTarget, 0x10000, 0x16, 200.0f) & 1) {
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

/* Picks the caterpillar's next move at random from one of four patterns (four 16-move tables in move_choices_f2.c,
   D_0073C790): it copies the move's four action bytes, starts the step at 0xFF and gives it a timer of 2, 3 or 5
   seconds. On a machine that does not run it, it waits in action 5 instead.

   In: a, the caterpillar; pattern, which of the four tables. Out: nothing. No C code calls it; it is called only from
   game code not turned into C yet.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Picks the caterpillar's next move at random from a 16-move table in the game's data (D_0073C890; every entry there
   is action 1, step 1): it copies the action, step and piece, starts the step at 0xFF and gives it a timer of 2, 3 or
   5 seconds. The entry's fourth byte is a mark the caterpillar keeps (unkD83); when it is on, a wait of the
   caterpillar's (unkD6E) gets 30 (counted by code not in C yet, so its unit is not known). Code note: the code reads
   that fourth byte through a name of its own (D_0073C893), as the original does. On a machine that does not run it,
   it waits in action 5 instead.

   In: a, the caterpillar. Out: nothing. No C code calls it; it is called only from game code not turned into C yet.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Picks an attack at random from a 16-move table in the game's data (D_0073C8D0): action 2, step 2 (code not in C
   yet, so what it looks like is not known yet) eleven times in 16, else step 4 (the lunge). It starts the step at
   0xFF, gives it a timer of 2, 3 or 5 seconds, and copies the entry's fourth byte into the caterpillar's mark (and
   sets its wait to 30 when that is on), as Caterpillar_ChooseMove does; but it does not check which machine runs it.
   Caterpillar_ChaseTarget calls it when the target is close in front.

   In: a, the caterpillar. Out: always 1.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Whether the caterpillar can go for its target: not while its interest in the target is under 250, and not while it
   is setting up (action 0), hurt (action 3), or in action 1, step 5 (going to a route point its callers set) or 6
   (not in C yet).

   In: a, the caterpillar. Out: 1 when it can, else 0. No C code calls it; it is called only from game code not turned
   into C yet.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Starts one of the caterpillar's motions, from frame "start", easing in from the old motion over "blend" frames.
   When that animation is playing already, it only moves it on by one frame. Its motions are rows of a table in the
   game's data (D_0073C524: six bytes a row, the first two the animation's number). Almost every caterpillar step
   calls it.

   In: a, the caterpillar; motion, the row; set, which row of a second table (D_0073C928) gives each animation layer a
   mark (one mark byte for each layer, the last byte of the layer's 32-byte record); start; blend. Out: nothing. When
   its twist switch (unkD69) is on (not 0), it starts with no easing, and animation 0x64 starts at frame 60;
   Caterpillar_UpdateBodyTwist reads the same switch.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Whether any player in the game is within 400 game units of the caterpillar, once its motion has reached "frame".
   The attacks and climbs use it to end a motion early when someone is close.

   In: a, the caterpillar; frame. Out: 1 when a player is that near, else 0.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Answers a number by how far animations 0x78 and 0x79 have played: frame 32, 54 and 122 split each into four parts
   with a number each. Any other animation answers 0. No C code calls it; it is called only from game code not turned
   into C yet, and what that code does with the number (so what the player sees) is not known yet.

   In: a, the caterpillar. Out: the number.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* As Caterpillar_PickByMotionFrame, for the crawl (animation 0x6E) and kind 5 or 6: frame 26, 54 and 126 split it. Any
   other animation or kind answers 0. No C code calls it; it is called only from game code not turned into C yet,
   and what the numbers are for is not known yet.

   In: a, the caterpillar; kind. Out: the number.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Twists the caterpillar's body: what the player sees is its body bending. With its twist switch (a byte of its
   record, unkD69) on, one bone of its model, which the caterpillar names, is turned by three angles it keeps. With the
   switch off it instead clears four of its kept angle values, so the body stays straight.

   When the game runs it: each frame, from its update (code not turned into C yet). In: t, the caterpillar. Out:
   nothing. (The values sit in its record: the bone at 0xD55, the three angles from 0xD44; those cleared are at 0xD44,
   0xD4C, 0xD56 and 0xD5E.)

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Picks one of four values at random for a wait record (every other byte of "values") and turns it on with a short
   timer (2 / gFrameStep: one frame at the game's 30 frames a second). A value of 0xFF leaves the record off.

   In: values; rec, the record. Out: nothing. No C code calls it; it is called only from game code not turned into C
   yet, so what the wait is for is not known yet.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_PickWaitValue(u8 *values, WaitRec *rec) {
    rec->value = values[(random_number(1) & 3) * 2];
    rec->active = 1;
    rec->timer = 2 / gFrameStep;
    if (rec->value == 0xFF) {
        rec->active = 0;
    }
}
