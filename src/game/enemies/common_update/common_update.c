/* BOTH GAMES | game > enemies > common update > common_update.c */
/* What every enemy shares: turning on whoever hit it, holding on to a target, the knock-down counter, moving by its
   animation, reading the interest numbers another machine sent, and the tables that send each enemy type to its own
   slide, door, hit and flag functions.

   Words used here: an enemy's "interest" in a player or NPC is a number that grows while it notices them; its "target"
   is the one it goes after; the "knock-down counter" adds up hits until the enemy falls over (docs/GLOSSARY.md).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "enemy_kind_handlers.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "vu0.h"
#include "gamedecl.h"
#include "actor_steps_f2.h"
#include "batch_gameplay_step.h"
#include "caterpillar_init_f1.h"
#include "gamma_hunter.h"
#include "avatar_scene_f1_decls.h"
#include "enemy_messages_f2_externs.h"
#include "enums/enemy_type.h"
#include "enums/actor_type.h"

s32 Char2_IsInMotion41(DrawObjFull *o);
void Enemy_ForgetTargets(Thing *t);

extern u8 D_006F7B20[];
extern s16 D_006F6EE0[][8];
u8 Enemy_TurnBy(Actor *t, s16 diff, s16 step);

typedef struct {
    s16 a[4];
} CommonAngles;
extern u8 D_00719F80[];
extern u8 gSetTimerByDifficulty[4][8][8];
extern u8 D_006F76E0[][8];

extern void (*D_006DD850[])(DrawObjFull *o);


/* NOT USED BY FILE 2: its own is in game/enemies/common_update/enemy_switch_target_f2.c. */
/* Makes an enemy turn on whoever just hit it, with a chance of the given number in 32.

   What the player sees: shoot an enemy that was after someone else, and now and then it comes after you.
   When the game runs it: from an enemy's hit answer.
   In: t, the enemy; chance, out of 32. Out: 1 when it took the attacker as its target, else 0.

   It does nothing when another machine runs the enemy, when it already holds on to a target (its "holding on" mark),
   or when a script moves it. The attacker must be a player or NPC in the same room, still in the game, not Jim playing
   dead, and without status mark 8 (what that mark is is not known yet). Then the attacker becomes its target, its
   enemy set gets the same "holding on" mark, its other targets are forgotten, its interest in the attacker is set to
   the highest value (8191), and it holds on for its type's number of seconds (from a table with one number per enemy
   type) and for 5 seconds on a second timer.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in enemy_switch_target_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
s32 Enemy_SwitchTargetToAttacker(Thing *t, u8 chance) {
    DrawObjFull *target;

    if (!(u8)Enemy_IsRunByThisMachine(t)) {
        return 0;
    }
    if (t->enemyFlags & 0x20) {
        return 0;
    }
    if (t->scripted == 1) {
        return 0;
    }
    if ((random_number(1) & 0x1F) >= chance) {
        return 0;
    }
    target = (DrawObjFull *)t->attacker;
    if (target->room != t->room) {
        return 0;
    }
    if (target->type != ACTOR_TYPE_PLAYER && target->type != ACTOR_TYPE_NPC) {
        return 0;
    }
    if (target->active == 0) {
        return 0;
    }
    if (Char_IsOutOfGame(target, 0)) {
        return 0;
    }
    if (Char2_IsInMotion41(target)) {
        return 0;
    }
    if (target->status & 8) {
        return 0;
    }
    t->target = target;
    t->enemyFlags |= 0x20;
    gEnemySets[t->set].dead |= 0x20;
    Enemy_ForgetTargets(t);
    t->targetIndex = target->kind;
    if (target->type == ACTOR_TYPE_PLAYER) {
        t->target = &gPlayers[target->index];
        t->targetIsNpc = 0;
    } else {
        t->target = &gNpcPool[target->index];
        t->targetIsNpc = 1;
    }
    t->interest[(u8)t->targetIsNpc][t->targetIndex] = 0x1FFF;
    t->targetHoldFrames = (s16)D_006F7B20[t->kind] * (s16)(60 / gFrameStep);
    FIELD(t, s16, VER(0xC32, 0xC50)) = 300 / gFrameStep;
    return 1;
}

/* Turns an actor toward a point by at most the given step this frame. Answers 1 once it faces the point, else 0.

   Runs each frame a step turns an enemy toward a place; you see it swing round. The step is in angle units (0x10000 is
   a full turn).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
u8 Actor_TurnTowardPoint(DrawObjFull *o, f32 *to, s16 step) {
    return Enemy_TurnBy(&o->actor, Geom_HeadingTo(o->pos, to) - o->rot[1], step);
}

/* NOT USED BY FILE 2: its own is in game/enemies/common_update/common_update_f2.c. */
/* Moves one enemy onto another's place and angles and starts its next step; the place is also written to its enemy
   set.

   @bug: the x coordinate is stored three times, so the set's y and z get x.

   Runs when one enemy takes over from another; you see it appear where the other stood.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in common_update_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy_CopyPoseAndAdvanceStep(DrawObjFull *src, DrawObjFull *dst) {
    EnemySet *set;

    dst->act[1]++;
    *(Vec3 *)dst->pos = *(Vec3 *)src->pos;
    *(CommonAngles *)&dst->unk90 = *(CommonAngles *)&src->unk90;
    set = &gEnemySets[dst->character];
    /* @bug: the x coordinate is stored three times; y and z never reach the set. */
    set->pos[0] = dst->pos[0];
    set->pos[1] = dst->pos[0];
    set->pos[2] = dst->pos[0];
}

/* Stores one value in a shared table of 80 one-byte values; its only caller is room script command 0x102
   (Script_SetSharedControlByte). What the stored values control in the game is not known yet: the table the code
   names here is the same memory place the online code keeps a string of letters in.

   Runs when a room script runs that command; nothing shows on its own.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void set_shared_control_byte(u8 index, u8 value) {
    D_00719F80[index] = value;
}

/* Sets an enemy set's wait timer to one of eight values, picked at random from the row for the difficulty and the
   enemy type (gSetTimerByDifficulty). The timer counts down by one every 5 seconds of play, so a value of 6 is about
   30 seconds.

   Runs in File 1 online when another machine says an enemy was killed (message 0x53); the timer decides when the
   set's enemy comes back.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void EnemySet_StartRandomTimer(u8 owner, u8 kind) {
    u8 r = random_number(1) & 7;

    gEnemySetTimer[owner] = gSetTimerByDifficulty[gGameDifficulty[0] & 3][kind][r];
}

/* Moves an actor by the distance its animation moves it this frame, turned the way it faces and stretched by its width
   and depth, times its speed factor. One move mark (mark 8) skips the stretching for a single frame; the code clears
   it each time.

   Runs every frame for enemies that walk by their animation; you see them move as their legs do.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Actor_MoveByMotionStep(DrawObjFull *o) {
    f32 v[4];
    f32 m[16];
    f32 s[16];

    flmatInit(m);
    Mtx_SetAngles(o->unk90, o->unk96, o->unk94, (Mat44 *)m);
    if (!(o->moveFlags & 8)) {
        flmatMakeScale(s, o->scale[0], 1.0f, o->scale[2]);
        flmatMul2(m, s);
    }
    o->moveFlags &= ~8;
    flvecApplyMat33(v, (f32 *)o->unk4E4, m);
    v[0] *= o->moveScale;
    v[1] *= o->moveScale;
    v[2] *= o->moveScale;
    o->pos[0] += v[0];
    o->pos[1] += v[1];
    o->pos[2] += v[2];
}

/* Makes the enemy hold on to its target (sets its "holding on" mark) and answers for how many frames: a number of
   seconds picked at random from a table of four rows of eight values, times 30, since play runs at 30 frames a second
   (the code multiplies by 60 divided by the frame step, which is 2 in play).

   Runs when the G mutant is hit (GMutant_TakeHit); you see it keep after the one who hit it.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s16 Enemy_HoldTargetForRandomFrames(Thing *t) {
    s16 a;
    s16 b;

    t->enemyFlags |= 0x20;
    a = D_006F76E0[random_number(2) & 3][random_number(0) & 7];
    b = 60 / gFrameStep;
    return a * b;
}

/* NOT USED BY FILE 2: its own is in game/enemies/common_update/common_update_f2.c. */
/* Answers the first of the enemy's four listed players who is in play, or 0 when none is.

   Called by enemy steps that need a player to aim at.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in common_update_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
u8 Enemy_FindFirstPlayerInPlay(Thing *t) {
    s16 i;

    for (i = 0; i < 4; i++) {
        u8 id = t->unkBB6[i];

        if (gPlayers[id].active != 0) {
            return id;
        }
    }
    return 0;
}

/* Answers 1 when the enemy's set belongs to another room than the one loaded now, else 0.

   Called by enemy updates to hide an enemy whose set has moved away.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Enemy_IsSetInOtherRoom(DrawObjFull *o) {
    return gOptions.room != gEnemySets[o->character].room;
}

#ifdef VERSION_F2
extern u16 D_007374B0[][8];

/* Adds a hit to the enemy's knock-down counter; Enemy_DecayKnockDown counts it down again. A thanatos (type 43) in any
   form but its first gets 200. Any other gets the hit's strength (kept with the enemy, then cleared) times the points
   a table gives for the difficulty and the kind of hit, divided by 100. Answers 1.

   Runs when an enemy is hit; enough hits close together knock it over (the limit is checked elsewhere).
   Name: worked out from what it does.

   How the games differ: File 1's copy counts only hits of more than 40 damage, and adds the table's points as they
   are.

   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy_AddKnockDown(Thing *t) {
    s16 c;

    if (t->kind == ENEMY_THANATOS && t->def != 0) {
        t->knockDown += 200;
    } else {
        c = FIELD(t, s16, 0xC52);
        if (c > 0) {
            t->knockDown = t->knockDown + (s16)(c * D_007374B0[gGame.difficulty & 3][t->unkC28] / 100);
            /* Written this way so it rebuilds the original exactly; the game plays the same. match: an integer
               address, so the store does not share the address of the read. */
            *(s16 *)((s32)t + 0xC52) = 0;
        }
    }
    return 1;
}
#else
/* Adds a hit to the enemy's knock-down counter; Enemy_DecayKnockDown counts it down again. Only hits of more than 40
   damage count. A thanatos (type 43) in any form but its first gets 200; any other gets the points a table gives for
   the difficulty and the kind of hit. Answers 1 when the hit counted, else 0.

   Runs when an enemy is hit (Enemy_ApplyHitDamage, and the queen leech's hit answer).
   Name: worked out from what it does.

   How the games differ: File 2's copy counts every hit and scales the points by the hit's strength.

   Games: File 1 only.
   Versions: Japanese. */
s32 Enemy_AddKnockDown(Thing *t) {
    if (t->damage > 0x28) {
        if (t->kind == ENEMY_THANATOS && t->def != 0) {
            t->knockDown += 200;
        } else {
            t->knockDown = t->knockDown + D_006F6EE0[gGame.difficulty & 3][t->unkC28];
        }
        return 1;
    }
    return 0;
}
#endif

/* Counts the knock-down counter down by one every other frame, to 0, so an enemy gets over the hits it took.

   Runs every frame for each enemy. Play runs at 30 frames a second and the counter drops on every other frame, so it
   loses 15 points a second.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy_DecayKnockDown(Thing *t) {
    if (t->knockDown != 0 && (gGame.playFrames & 1)) {
        t->knockDown--;
        if (t->knockDown <= 0) {
            t->knockDown = 0;
        }
    }
}

/* Sets the enemy's interest in each player and NPC from four numbers another machine sent. Each number holds three
   things squeezed together: whether it is about a player (0) or an NPC (1), how interested the enemy is (0 to 8176,
   rounded down to a step of 16; the same scale as everywhere else, where 8191 is the most), and which player or NPC
   it is (0 to 15). Everyone not in the four numbers gets 0.

   Runs online when another machine sends an enemy's interest; it keeps the enemy after the same player on every
   screen.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy_UnpackInterestRows(Thing *t, u16 *words) {
    s16 i;
    s16 k;
    s32 v;
    u16 w;
    u16 row;

    for (i = 0; i < 4; i++) {
        t->interest[0][i] = 0;
    }
    for (i = 0; i < 10; i++) {
        t->interest[1][i] = 0;
    }
    for (k = 0; k < 4; k++, words++) {
        v = *words;
        if (v != 0) {
            w = v;
            row = (u32)(u16)(w & 0xE000) >> 13;
            t->interest[row][w & 0xF] = w & 0x1FF0;
        }
    }
}

/* Answers whether an enemy may act on a message from another player's machine (1 yes, 0 no). The class is the kind of
   message: 0 brought back to life, 1 hurt by an attack, 2 killed (3 is tested but no message uses it). Only zombies
   (type 1) ever refuse: a hurt or killed message while the zombie is coming through a door (action 7) or once its set
   is marked dead, and a hurt message also while it is hidden (action 5).

   Runs in File 1 online when an enemy message arrives (Enemy_ApplyMessage); it stops a zombie from being hurt twice.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 Enemy_CanActOnMessageClass(EnemySet *set, Thing *t, u8 cls) {
    if (t == NULL) {
        return 1;
    }
    if (cls == 0) {
        return 1;
    }
    if (cls == 1) {
        if (t->kind == 1) {
            if (t->act[0] == 7) {
                return 0;
            }
            if (set->dead & 1) {
                return 0;
            }
            if (t->act[0] == 5) {
                return 0;
            }
        }
        return 1;
    }
    if (cls == 2) {
        if (t->kind == 1) {
            if (t->act[0] == 7) {
                return 0;
            }
            if (set->dead & 1) {
                return 0;
            }
        }
        return 1;
    }
    if (cls == 3) {
        if (t->kind == 1) {
            if (t->act[0] == 7) {
                return 0;
            }
            if (set->dead & 1) {
                return 0;
            }
        }
    }
    return 1;
}

/* Answers whether this enemy can slide to the pose another machine sent, by asking its type's own check
   (gEnemyPoseChecks).

   Runs online when another machine sends where an enemy is.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Enemy_CanSlideToSavedPose(Thing *t) {
    return gEnemyPoseChecks[t->kind](t);
}

/* Starts the slide to a sent pose, with its type's own function (gEnemySlideStarts).

   Runs online when another machine sends where an enemy is; you see it glide there.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy_StartSlideToSavedPose(Thing *t) {
    gEnemySlideStarts[t->kind](t);
}

/* Answers 0: the entry in the per-type table of pose checks (gEnemyPoseChecks) for types that do not slide. The game
   reaches it through Enemy_CanSlideToSavedPose online, when another machine sends where an enemy is.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Enemy_ZeroHandlerA(Thing *t) {
    return 0;
}

/* Does nothing: the entry in the per-type table of slide starts (gEnemySlideStarts) for types that do not slide. The
   game reaches it through Enemy_StartSlideToSavedPose online.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy_EmptyHandlerA(Thing *t) {
}

/* Does nothing: the entry in the per-type table of door actions (gEnemyDoorActions) for types that have none. The
   game reaches it through Enemy_RunDoorAction when an enemy reaches a door.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy_EmptyHandlerB(Thing *t) {
}

/* Starts the enemy's door action with its type's own function (gEnemyDoorActions). Only the zombie has one.

   Runs when an enemy reaches a door.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy_RunDoorAction(Thing *t) {
    gEnemyDoorActions[t->kind](t);
}

/* Answers 0: the entry in the per-type table of hit reactions (gEnemyHitReactions) for types that have none here.
   The game reaches it through Enemy_DispatchHitReaction when an enemy is hit.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Enemy_ZeroHandlerB(Thing *t) {
    return 0;
}

/* Runs the enemy's hit reaction with its type's own function (gEnemyHitReactions) and passes on its answer. Only the
   zombie has one; others answer 0.

   Runs when an enemy is hit.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Enemy_DispatchHitReaction(Thing *t) {
    return gEnemyHitReactions[t->kind](t);
}

/* Does nothing: the entry in the per-type table of scripted-death actions (gEnemyFlagActions) for types other than
   zombies. The game reaches it through Enemy_RunFlagAction.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy_EmptyHandlerC(Thing *t, s32 flag) {
}

/* Passes a number it was sent to the enemy's type's own function (gEnemyFlagActions). Only the zombie has one.

   Runs in File 1 online when another machine says an enemy was killed by a scripted event (message 0x54); the number
   comes with that message and picks how the zombie dies.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy_RunFlagAction(Thing *t, s32 flag) {
    gEnemyFlagActions[t->kind](t, flag);
}

/* Answers 1 when the enemy's target is a player and its interest in them has reached 4000 (a zombie) or 250 (any other
   type), else 0. Interest runs from 0 to 8191 (the most).

   Called by an NPC's fighting plan (run_policy_cat2_bucket1) when it decides whether an enemy is after a player.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Enemy_IsInterestedInPlayerTarget(s32 unused, Thing *t) {
    DrawObjFull *target = t->target;
    s32 limit;

    if (target == NULL) {
        return 0;
    }
    if (target->type != ACTOR_TYPE_PLAYER) {
        return 0;
    }
    if (t->kind == 1) {
        limit = 4000;
    } else {
        limit = 250;
    }
    if (t->interest[0][target->kind] < limit) {
        return 0;
    }
    return 1;
}

/* Action 5 of a player character or NPC, being held by an enemy (a zombie's or a dog's grab, a bite): runs the step
   it is in, from the table of held steps (one per kind of grab, such as held_by_zombie.c). Each frame it sets four
   status marks whose uses are not known yet. On the step's first frame it sets one more mark and, on the machine that
   plays the character, stops keeping the direction it held since the last camera cut.

   Runs every frame a character is held; you see it struggle in the enemy's grip.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Actor_RunActionFive(DrawObjFull *o) {
    o->status |= 0x20000;
    o->status |= 0x2000000;
    o->unkBD0 = 0;
    o->status |= 0x200;
    o->moveFlags |= 0x4000;
    if (o->act[2] == 0) {
        o->flags |= 0x400000;
        if (is_locally_controlled_actor(o) == 1) {
            o->keepDirection = 0;
        }
    }
    D_006DD850[o->act[1]](o);
}
