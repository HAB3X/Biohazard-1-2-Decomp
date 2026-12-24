/* BOTH GAMES | game > enemies > common update > common_update.c */
/* What every enemy shares: holding on to a target, the knock-down counter, moving by a motion's step, unpacking
 * messages from other machines, and the per-type handler tables.
 *
 * Taking a new target when hit, adding to the knock-down counter and counting it down, and the unpacking of the
 * interest rows are the first functions. Each enemy type has a check and a start function for sliding to a
 * saved pose. File 1 also dispatches door actions, hit reactions and action flags by enemy type. */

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
/* With a chance of the given number in 32, an enemy that this machine runs turns on whoever hit it: if that is a
   player or NPC in its room, in the game and not poisoned, it becomes the target, the set's follow flag goes up and
   the hold timers start. Returns 1 when it did.
   File 1 only. */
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

/* Turns an actor toward a point by at most the given step; returns 1 once it faces the point, else 0.
   File 1 only. */
u8 Actor_TurnTowardPoint(DrawObjFull *o, f32 *to, s16 step) {
    return Enemy_TurnBy(&o->actor, Geom_HeadingTo(o->pos, to) - o->rot[1], step);
}

/* NOT USED BY FILE 2: its own is in game/enemies/common_update/common_update_f2.c. */
/* Starts the next step of one enemy with the position and angles of another, and writes the position to its enemy set.
   File 1 only. */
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

/* Stores one byte of a table of control bytes; the only caller is a script command.
   Both games. */
void set_shared_control_byte(u8 index, u8 value) {
    D_00719F80[index] = value;
}

/* Sets the timer of an enemy set to one of eight values from the table of difficulty and enemy type, picked at random.
   File 1 only. */
void EnemySet_StartRandomTimer(u8 owner, u8 kind) {
    u8 r = random_number(1) & 7;

    gEnemySetTimer[owner] = gSetTimerByDifficulty[gGameDifficulty[0] & 3][kind][r];
}

/* Moves an actor by what its motion moves it this frame, turned by its angles, scaled along x and z unless the
   no-scale flag is set, and times its speed factor.
   Both games. */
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

/* Makes the enemy hold on to its target and returns for how many frames: one of eight numbers of seconds, picked at
   random from one of four rows.
   Both games. */
s16 Enemy_HoldTargetForRandomFrames(Thing *t) {
    s16 a;
    s16 b;

    t->enemyFlags |= 0x20;
    a = D_006F76E0[random_number(2) & 3][random_number(0) & 7];
    b = 60 / gFrameStep;
    return a * b;
}

/* NOT USED BY FILE 2: its own is in game/enemies/common_update/common_update_f2.c. */
/* Returns the first of the four players listed for the enemy that is in play, or 0 if there is none.
   File 1 only. */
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

/* Tells whether the enemy's set is in another room than the one now loaded.
   Both games. */
s32 Enemy_IsSetInOtherRoom(DrawObjFull *o) {
    return gOptions.room != gEnemySets[o->character].room;
}

#ifdef VERSION_F2
extern u16 D_007374B0[][8];

/* Adds a hit to the enemy's knock-down counter: 200 for enemy type 43 in any variant but its first, otherwise the
   table's points for the difficulty and the kind of hit (File 2 also scales them by the hit's strength).
   Enemy_DecayKnockDown counts it down.
   File 2 only. */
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
/* Adds a hit to the enemy's knock-down counter: 200 for enemy type 43 in any variant but its first, otherwise the
   table's points for the difficulty and the kind of hit (File 2 also scales them by the hit's strength).
   Enemy_DecayKnockDown counts it down.
   File 1 only. */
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

/* Counts the knock-down counter down to 0, one point every other frame.
   Both games. */
void Enemy_DecayKnockDown(Thing *t) {
    if (t->knockDown != 0 && (gGame.playFrames & 1)) {
        t->knockDown--;
        if (t->knockDown <= 0) {
            t->knockDown = 0;
        }
    }
}

/* Rebuilds the enemy's interest in each player and NPC from the four packed words of a message: the table row in the
   top 3 bits, the value in the middle and the column in the low 4 bits. Everything else becomes 0.
   Both games. */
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

/* Says whether an enemy may act on a message of the given class. Only enemy type 1 ever refuses: classes 1 to 3 in
   action 7 or once its set is marked dead, and class 1 in action 5 too. Nothing calls it, so the name is a guess.
   File 1 only. */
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

/* Checks whether this enemy can slide to the pose the other machine sent.
   Both games. */
s32 Enemy_CanSlideToSavedPose(Thing *t) {
    return gEnemyPoseChecks[t->kind](t);
}

/* Starts the slide selected for this enemy type.
   Both games. */
void Enemy_StartSlideToSavedPose(Thing *t) {
    gEnemySlideStarts[t->kind](t);
}

/* Reject a saved pose for types that do not slide.
   File 1 only. */
s32 Enemy_ZeroHandlerA(Thing *t) {
    return 0;
}

/* Do nothing for types without a slide.
   File 1 only. */
void Enemy_EmptyHandlerA(Thing *t) {
}

/* Do nothing for types without a door action.
   File 1 only. */
void Enemy_EmptyHandlerB(Thing *t) {
}

/* Starts the door action for a zombie. Other types do nothing.
   File 1 only. */
void Enemy_RunDoorAction(Thing *t) {
    gEnemyDoorActions[t->kind](t);
}

/* Return zero for types without a hit reaction here.
   File 1 only. */
s32 Enemy_ZeroHandlerB(Thing *t) {
    return 0;
}

/* Runs the hit reaction for a zombie. Other types return zero.
   File 1 only. */
s32 Enemy_DispatchHitReaction(Thing *t) {
    return gEnemyHitReactions[t->kind](t);
}

/* Ignore the action flag for types other than zombies.
   File 1 only. */
void Enemy_EmptyHandlerC(Thing *t, s32 flag) {
}

/* Passes the received flag to the zombie action. Other types ignore it.
   File 1 only. */
void Enemy_RunFlagAction(Thing *t, s32 flag) {
    gEnemyFlagActions[t->kind](t, flag);
}

/* Tells whether the enemy's interest in its target, a player, has reached 4000 (enemy type 1) or 250 (the others).
   Both games. */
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

/* Action 5 of a character or NPC: sets its status flags, on the first frame lets go of the direction it kept since the
   camera cut when this machine plays it, and runs the step from the table.
   File 1 only. */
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
