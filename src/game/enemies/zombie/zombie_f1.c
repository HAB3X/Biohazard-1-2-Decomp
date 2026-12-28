/* FILE 1 ONLY | game > enemies > zombie > zombie_f1.c */
/* Zombie (enemy type 1), File 1 only: the "switchboards" of the zombie's actions. Most functions here are one line:
   they look up the zombie's current step or piece in a table and run that function. A few start or end a step
   themselves.

   How to read it: every enemy keeps what it is doing in act[0..3] (docs/GLOSSARY.md, "action"). act[0] is its action,
   act[1] the step of that action, act[2] the piece of that step (where it is inside it). The tables live in
   step_tables_f1.c (actions and steps) and substeps_f1.c (pieces). The zombie's actions:
     0  set up                   6, 8, 9, 11  play a looping motion
     1  moving about             7  using a door
     2  grabbing or attacking    10 coming back into the room
     3  reacting to a hit
     4  down, getting up, or fading out to come back elsewhere
     5  waiting hidden to come in

   A zombie's kind (unk4, from its enemy set) picks how it moves in action 1 (gZombieMoveByKind) and how it picks its
   next move (the three gZombieChoosers... tables): 0 ordinary, 1 follows a script, 2 and 5 watch room zones, 3 and 4
   are not kept on the floor, 6 hops to its set's place, 7 keeps near its home spot, 8 patrols, 9 lies in wait, 10
   looks ahead for obstacles before it picks a move (Zombie_ChooseStartStep). Kinds 8 and 10 move as kind 0 does.

   The "Runs every frame it is in" lines give each function's place in the enemy's tables: act[0] is the action,
   act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"; docs/enemies/zombie.md
   lists them in words). Steps and pieces are numbered from 0. A motion is one of its animations, by number: 5 its
   chase walk, 8 its walk, 0xB and 0xD its uphill and downhill walks, 0x32 and 0x33 its two lying poses.
   Times: a count set as N / gFrameStep is N 60ths of a second (gFrameStep is 2 in normal play, which runs 30 frames
   a second); a plain count lowered by 1 a frame counts 30 a second (30 is one second). Distances are game units.
   Angles: 0x10000 is a full turn. moveFlags: 1 walls do not stop it, 2 it keeps to its floor, 4 nothing can hit it,
   8 (MOVE_UNSCALED) its motion moves it by the motion's own distance, not scaled to its size, so its feet match the
   slope or door it walks.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "zombie_script_f1.h"
#include "thing.h"
#include "gamedecl.h"
#include "object.h"
#include "gamma_hunter_f1.h"
#include "actor_step.h"
#include "game_enemies_zombie_decls.h"
#include "enums/act_zombie.h"
#include "zombie_player_interest.h"

typedef struct {
    f32 speed;
    u8 unk4[8];
} ActorSpeed;

/* The parts of a zombie that its chase changes. */
typedef struct {
    u8 pad0[ENM(0xC40)];
    f32 rate;           /* 0xC40: how fast its motion plays */
    f32 next[3];        /* 0xC44: the next point of its route */
    u8 pad1[0xD62 - 0xC50];
    s16 motion;         /* 0xD62: the motion it chases with */
} MotionView;

extern void (*gZombieMoveSteps[])(Thing *);
extern u8 gFrameStep;
extern EnemySet gEnemySets[];
extern ActorSpeed gEnemySpeeds[];
extern f32 gEnemySpeedsColumn1[];
extern f32 gPushLimitShare;

s32 Enemy_PickTarget(Thing *t, s32 range);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void Enemy_ForgetTargets(Thing *t);
s32 Enemy_PickIdleMotion(Thing *t);
void Zombie_RunScriptCommand(Thing *t);
void Zombie_ReadScriptCommand();
s32 Coll_DoorLockAhead(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
void Enemy_EnterAction(Thing *t, s32 act,
                                                                                                  s32 step);
void Zombie_SetWait();
void Enemy_SetEventCode(Thing *t, s32 a);
void Zombie_PickFlinchMotion(Thing *t);
void Zombie_PickStagger(Thing *t);
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
void Enemy_SaveOldActionAndEnd(Thing *t);
void Zombie_StartWander(Thing *t);
u8 *Zone_FindContainingPoint(s32 type, f32 *pos);
void Enemy_EndAction(Thing *t);
void Enemy_UpdateChaseGoal(Thing *t, s32 restart);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 a);
s32 Zombie_CanChaseTarget(Thing *t);
s32 Zombie_ChooseActionByTargetHeight(Thing *t);
s32 Enemy_TurnYawLimited(Actor *t, s16 turn, s16 step);

/* Whether switch number `bit` (0 to 31) of a 32-bit flag word is on (a flag word holds 32 on/off switches).
   Zombie_MoveKind2 uses it to test one of the room's event flags. Code note: the word is passed in as a parameter so
   the original rebuilds exactly.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 IsBitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

/* Action 1, moving about. Each frame it updates how interested the zombie is in each player (by sight range and
   angle), picks a target within 4,000 game units, then runs the move function for its kind (gZombieMoveByKind).

   A scripted zombie (scripted = 1) skips the interest update: its script decides where it goes. unkBD0 is its
   second sight range (from its set's byte 0x4B) and unkD55 its notice setting, both passed on as they are.
   Runs every frame it is in action 1; you see it notice you and come your way.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_Move(Thing *t) {
    if (t->scripted != 1) {
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, t->unkD55);
    }
    Enemy_PickTarget(t, 0xFA0);
    gZombieMoveByKind[t->unk4](t);
}

/* Action 1 for an ordinary zombie (kind 0): runs its current step (gZombieMoveSteps): idling, walking its route,
   chasing you and so on.

   Runs every frame it is in action 1.
   Steps: the 38 in gZombieMoveSteps (step_tables_f1.c, numbered there).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_MoveKind0(Thing *t) {
    gZombieMoveSteps[t->act[1]](t);
}

/* Action 1 for a scripted zombie (kind 1), one that walks a set path and waits at set marks as the room's script
   says: runs the current stage of its script (gZombieScriptStages; unkD58 is the stage number), then its current
   step.

   Runs every frame it is in action 1.
   Steps: gZombieMoveSteps, listed at Zombie_MoveKind0 above.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_MoveScripted(Thing *t) {
    gZombieScriptStages[t->unkD58](t);
    gZombieMoveSteps[t->act[1]](t);
}

/* Starts the next stage of a scripted zombie's script. Runs when a stage begins.

   Each room has a script pattern for this zombie (gZombieScriptPatterns); the pattern picks a list of commands, one
   list for playing offline and one for online. A command tells it to walk to a mark, turn, wait for a time or for a
   flag, and so on (Zombie_RunScriptOp). If the enemy set says some commands were already done (scriptStep, for a
   zombie coming back into the room), it skips that many, then runs the next command.
   Called by Zombie_RunScriptOp and the script stages when a stage begins.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Zombie_StartScript(Thing *t) {
    ZombieStreamView *v = (ZombieStreamView *)t;
    u8 pattern;
    u8 count;
    s8 i;

    t->unkD58++; /* the next stage of its script */
    /* The room's script pattern for this zombie picks its command list: one for offline play, one for online. */
    pattern = gZombieScriptPatterns[t->params[3]][t->room];
    if (is_session_offline() == 1) {
        v->cursor = gZombieScriptsOffline[pattern];
    } else {
        v->cursor = gZombieScriptsOnline[pattern];
    }
    /* Skip the commands its enemy set says were already done, then run the next one. */
    count = gEnemySets[t->set].scriptStep;
    for (i = 0; i < count; i++) {
        Zombie_ReadScriptCommand(t);
    }
    t->unkD7B = count - 1; /* its count of commands read; Zombie_RunScriptCommand adds one as it reads the next */
    Zombie_RunScriptCommand(t);
}

/* Action 1 for kind 2, a zombie that reacts to room zones (areas of the floor the room lists). Before running its
   current step it finds which of its zones (params[4] of them) it stands in and notes the zone's number in unkD58.
   unkD5B becomes 1 once that zone's event flag is set (an event flag is a switch the game keeps for the story; these
   are in bank 6), and stays 1 while it is in a zone; outside every zone it goes back to 0. Its steps read the two
   notes.

   Runs every frame it is in action 1.
   Steps: gZombieMoveSteps, listed at Zombie_MoveKind0 above.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_MoveKind2(Thing *t) {
    s8 i;
    s32 *ev;

    /* Find the first of its zones it stands in; the zone's record starts with its event flag number. */
    for (i = 0; i < t->params[4]; i++) {
        ev = (s32 *)Zone_FindContainingPoint(i, t->pos);
        if (ev != NULL) {
            break;
        }
    }
    if (i >= t->params[4]) {
        t->unkD5B = 0; /* in none of them */
    } else {
        t->unkD58 = i; /* note the zone; unkD5B stays 1 once the zone's event flag is set */
        /* the flag's word is its number / 32 (>> 5), its switch in that word the number % 32 (& 0x1F) */
        if (t->unkD5B != 0 || IsBitSet(gWorldState.flagBanks[6][*ev >> 5], *ev & 0x1F)) {
            t->unkD5B = 1;
        } else {
            t->unkD5B = 0;
        }
    }
    gZombieMoveSteps[t->act[1]](t);
}

/* Action 1 for kind 3: runs its current step, then sets noFloor so the game does not put it down on the floor below it
   this frame (the code does not say why kind 3 is kept off the floor).

   Runs every frame it is in action 1.
   Steps: gZombieMoveSteps, listed at Zombie_MoveKind0 above.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_MoveKind3(Thing *t) {
    gZombieMoveSteps[t->act[1]](t);
    t->noFloor = 1; /* it is not put on the floor */
}

/* Action 1 for kind 4: the same as kind 3 (runs its current step, then sets noFloor so it is not put on the floor).

   Runs every frame it is in action 1.
   Steps: gZombieMoveSteps, listed at Zombie_MoveKind0 above.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_MoveKind4(Thing *t) {
    gZombieMoveSteps[t->act[1]](t);
    t->noFloor = 1; /* it is not put on the floor */
}

/* Action 1 for kind 5: notes in its in-zone word (kept at 0xD60) whether it stands in the zone its set names
   (params[3]): 1 inside, 0 outside; then runs its current step, which reads the note.

   Runs every frame it is in action 1.
   Steps: gZombieMoveSteps, listed at Zombie_MoveKind0 above.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_MoveKind5(Thing *t) {
    if (Zone_FindContainingPoint(t->params[3],
                                                                                            t->pos) != 0) {
        FIELD(t, s16, 0xD60) = 1;
    } else {
        FIELD(t, s16, 0xD60) = 0;
    }
    gZombieMoveSteps[t->act[1]](t);
}

/* Action 1 for kind 8 (a zombie that patrols; Zombie_ChoosePatrolStepBySlope picks its moves): runs its current
   step, as kind 0 does.

   Runs every frame it is in action 1.
   Steps: gZombieMoveSteps, listed at Zombie_MoveKind0 above.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_MoveKind8(Thing *t) {
    gZombieMoveSteps[t->act[1]](t);
}

/* Action 1 for kind 9 (a zombie that lies in wait): runs its current step, as kind 0 does.

   Runs every frame it is in action 1.
   Steps: gZombieMoveSteps, listed at Zombie_MoveKind0 above.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_MoveKind9(Thing *t) {
    gZombieMoveSteps[t->act[1]](t);
}

/* Action 1 for kind 10 (a zombie that looks ahead for obstacles before it picks a move, Zombie_ChooseStartStep):
   runs its current step, as kind 0 does.

   Runs every frame it is in action 1.
   Steps: gZombieMoveSteps, listed at Zombie_MoveKind0 above.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_MoveKind10(Thing *t) {
    gZombieMoveSteps[t->act[1]](t);
}

/* Action 1, step 0, idling: runs its current piece (gZombieIdlePieces: 0 start, 1 idle, 2 wait then react). You see
   it stand and sway on the spot.

   Runs every frame it is in action 1 (Zombie_Move), step 0.
   Pieces (gZombieIdlePieces): 0 Zombie_IdleStart, 1 Zombie_IdleLoop, 2 Zombie_WaitThenReact.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_Idle(Thing *t) {
    gZombieIdlePieces[t->act[2]](t);
}

/* Step 0, piece 0: the zombie starts its idle motion, then goes on to piece 1.

   It picks a new idle motion unless it comes straight from idling (step 0) or pausing (step 6), so it does not change
   motion for no reason. The motion is kept in its byte at 0xB8 (named pickup; for a zombie it holds the idle motion).

   Runs every frame it is in action 1 (Zombie_Move), step 0 (Zombie_Idle), piece 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_IdleStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    if (t->prevAct[0] != 1 || (t->prevAct[1] != 0 && t->prevAct[1] != 6)) {
        t->pickup = Enemy_PickIdleMotion(t);
    }
    Zombie_SetMotionBlend(t, t->pickup, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->unkC37 = 0; /* not walking */
}

/* Step 1 (walking its route), piece 2: the zombie walks on until timer0 runs out (a wait rolled from its set's wait
   row by Zombie_WalkRouteTurnTimer, 30 a second). Then, if it has a target (enemyFlags 0x800), it picks its next
   move (Zombie_StartWander); if not, it goes back to piece 1 and walks on.

   Runs every frame it is in action 1 (Zombie_Move), step 1 (Zombie_WalkRoute), piece 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WalkRouteRecheck(Thing *t) {
    if (--t->timer0 < 0) {
        if (t->enemyFlags & 0x800) {
            Zombie_StartWander(t);
        } else {
            t->act[2] = 1;
        }
    }
    /* move the animation on by one frame */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
}

/* Action 1, step 2, walking up a slope (its slope note unkD45 is 1 uphill, -1 downhill, 0 flat). Its walk moves it
   by the motion's own distance (moveFlags 8), so its feet keep to the slope, and it runs its current piece
   (gZombieWalkSlopePlusPieces).

   Runs every frame it is in action 1 (Zombie_Move), step 2.
   Pieces (gZombieWalkSlopePlusPieces): 0 Zombie_WalkSlopePlusStart, 1 Zombie_WalkSlopePlusLoop, 2
   Zombie_WalkSlopePlusRecheck.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WalkSlopePlus(Thing *t) {
    t->moveFlags = 8;
    gZombieWalkSlopePlusPieces[t->act[2]](t);
}

/* Step 2, piece 0: starts the uphill walk (motion 0xB) and goes on to piece 1.

   Runs every frame it is in action 1 (Zombie_Move), step 2 (Zombie_WalkSlopePlus), piece 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WalkSlopePlusStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 0xB, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->unkC37 = 0; /* not in its flat walk */
}

/* Step 2, piece 2: the same check as Zombie_WalkRouteRecheck on the uphill walk: when timer0 runs out (a rolled
   wait, 30 a second) it picks its next move if it has a target, else goes back to piece 1.

   Runs every frame it is in action 1 (Zombie_Move), step 2 (Zombie_WalkSlopePlus), piece 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WalkSlopePlusRecheck(Thing *t) {
    if (--t->timer0 < 0) {
        if (t->enemyFlags & 0x800) {
            Zombie_StartWander(t);
        } else {
            t->act[2] = 1;
        }
    }
    /* move the animation on by one frame */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
}

/* Action 1, step 3, walking down a slope (its slope note unkD45 is -1). Its walk moves it by the motion's own
   distance (moveFlags 8), so its feet keep to the slope, and it runs its current piece (gZombieWalkSlopeMinusPieces).

   Runs every frame it is in action 1 (Zombie_Move), step 3.
   Pieces (gZombieWalkSlopeMinusPieces): 0 Zombie_WalkSlopeMinusStart, 1 Zombie_WalkSlopeMinusLoop, 2
   Zombie_WalkSlopeMinusRecheck.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WalkSlopeMinus(Thing *t) {
    t->moveFlags = 8;
    gZombieWalkSlopeMinusPieces[t->act[2]](t);
}

/* Step 3, piece 0: starts the downhill walk (motion 0xD) and goes on to piece 1.

   Runs every frame it is in action 1 (Zombie_Move), step 3 (Zombie_WalkSlopeMinus), piece 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WalkSlopeMinusStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 0xD, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->unkC37 = 0; /* not in its flat walk */
}

/* Step 3, piece 2: the same check as Zombie_WalkRouteRecheck on the downhill walk: when timer0 runs out (a rolled
   wait, 30 a second) it picks its next move if it has a target, else goes back to piece 1.

   Runs every frame it is in action 1 (Zombie_Move), step 3 (Zombie_WalkSlopeMinus), piece 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WalkSlopeMinusRecheck(Thing *t) {
    if (--t->timer0 < 0) {
        if (t->enemyFlags & 0x800) {
            Zombie_StartWander(t);
        } else {
            t->act[2] = 1;
        }
    }
    /* move the animation on by one frame */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
}

/* Action 1, step 4, chasing its target: runs its current piece (gZombieChasePieces: 0 start, 1 first strides, 2
   chase). You see it walk after you.

   Runs every frame it is in action 1 (Zombie_Move), step 4.
   Pieces (gZombieChasePieces): 0 Zombie_ChaseStart, 1 Zombie_ChaseEntryLoop, 2 Zombie_ChaseLoopTimeout.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_Chase(Thing *t) {
    gZombieChasePieces[t->act[2]](t);
}

/* Step 4, piece 0: the zombie starts after its target.

   If it was already chasing (its last step was 4 too), it carries straight on at piece 2 at 1.5 times its speed and
   turns toward the next point of its route to the target. Otherwise it takes a motion from gZombieChaseMotions (a
   table of chase walks: the row is its chase style, from its set's params[0], the column a random 0 to 7 that
   Zombie_SetWait put in timer0): motion 5 starts the chase at once (piece 2); any other starts with the walk motion
   8 first (piece 1). The motion speed it plays at is its set's speed row (gEnemySpeedsColumn1, three numbers a row:
   the first is the walk speed).

   Runs every frame it is in action 1 (Zombie_Move), step 4 (Zombie_Chase), piece 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChaseStart(Thing *t) {
    /* Code note: the chase's own fields are reached through a second name for the zombie (MotionView), so the
       original rebuilds exactly. */
    MotionView *m = (MotionView *)t;
    s8 v;
    u8 k;

    m->rate = 1.5f;
    /* Already chasing: carry straight on at piece 2, at 1.5 times its speed, turning to its route's next point. */
    if (t->prevAct[0] == 1 && t->prevAct[1] == 4) {
        t->act[2] = 2;
        k = t->speedRow;
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, m->rate * gEnemySpeedsColumn1[k * 3]);
        t->lookTimer = 0;
        Enemy_UpdateChaseGoal(t, 1);
        Enemy_TurnTowardPoint(t, m->next, t->turnSpeed);
        return;
    }
    /* A new chase: take its chase motion from the table (row: its set's chase style, column: timer0). */
    v = gZombieChaseMotions[t->params[0] * 8 + t->timer0];
    m->motion = v;
    if (v == 5) {
        /* Motion 5 starts the chase at once. */
        t->act[2] = 2;
        Zombie_SetMotionBlend(t, m->motion, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->unkC37 = 0; /* not in its walk 8 */
    } else {
        /* Any other first plays the walk motion 8 (piece 1). */
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 8, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->unkC37 = 1; /* in its walk 8 */
    }
    Enemy_UpdateChaseGoal(t, 0); /* work out the route to its target */
}

/* Action 1, step 5, piece 1: the zombie rushes forward and slows down. Its motion speed (unkC40, set higher by the
   piece before) drops by 0.02 (D_00239E78) every frame until it is back to normal (1). It stops
   rushing and picks its next move when it has played the motion timer1 times (a count the piece before sets), or at
   once when it walks onto a slope. You see it lunge forward, then slow to a walk.
   Runs every frame it is in action 1 (Zombie_Move), step 5 (Zombie_Rush), piece 1.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Zombie_RushLoop(Thing *t) {

    /* Slow the rush a little each frame, down to normal speed. */
    t->unkC40 -= D_00239E78;
    if (t->unkC40 <= 1.0f) {
        t->unkC40 = 1.0f;
    }
    /* 2: the motion came round to its start again; count the loops. A slope under it ends the rush at once. */
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, t->unkC40) == 2) {
        if (--t->timer1 <= 0) {
            Enemy_SaveOldActionAndEnd(t);
        }
    } else if (t->unkD45 != 0) {
        Enemy_SaveOldActionAndEnd(t);
    }
}

/* Action 1, step 6, piece 1: the zombie stands and waits for timer1 (2 to 5 seconds, set by Zombie_SetWait), then
   picks its next move. timer0 (one second) is a hold before it may attack. Once that is over, at the end of each
   loop of its motion it checks whether it may go for its target (Zombie_CanChaseTarget); if so it grabs or attacks
   at once, when the target is close (Zombie_ChooseActionByTargetHeight). You see it pause, then lunge at you.
   Runs every frame it is in action 1 (Zombie_Move), step 6 (Zombie_Pause), piece 1.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Zombie_PauseLoop(Thing *t) {
    if (--t->timer0 <= 0) {
        t->timer0 = 0;
    }
    if (--t->timer1 < 0) {
        Enemy_EndAction(t);
    } else {
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2 && t->timer0 <= 0) {
            if (Zombie_CanChaseTarget(t) != 0) {
                Zombie_ChooseActionByTargetHeight(t);
            }
        }
    }
}

/* Action 1, step 7, chasing you up a slope: its walk moves it by the motion's own distance (moveFlags 8), so its
   feet keep to the slope, and it runs its current piece (gZombieChaseSlopePlusPieces).

   Runs every frame it is in action 1 (Zombie_Move), step 7.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChaseSlopePlus(Thing *t) {
    t->moveFlags = 8;
    gZombieChaseSlopePlusPieces[t->act[2]](t);
}

/* Action 1, step 8, chasing you down a slope: its walk moves it by the motion's own distance (moveFlags 8), so its
   feet keep to the slope, and it runs its current piece (gZombieChaseSlopeMinusPieces).

   Runs every frame it is in action 1 (Zombie_Move), step 8.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChaseSlopeMinus(Thing *t) {
    t->moveFlags = 8;
    gZombieChaseSlopeMinusPieces[t->act[2]](t);
}

/* Action 1, step 10, patrolling: it walks the route its enemy set gives it, point to point, until it has a target;
   runs its current piece (gZombiePatrolPieces).

   Runs every frame it is in action 1 (Zombie_Move), step 10.
   Pieces (gZombiePatrolPieces): 0 Zombie_PatrolStart, 1 Zombie_PatrolEntry, 2 Zombie_PatrolLoop, 3
   Zombie_PatrolRecheck.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_Patrol(Thing *t) {
    gZombiePatrolPieces[t->act[2]](t);
}

/* Action 1, step 13 (going round something to reach its target), piece 1: the zombie turns on the spot to the heading
   the piece before stored (in the word at 0x10) without moving.
   If it was walking (unkC37 is 1) it turns three times as fast and plays its motion at the speed in gPushLimitShare
   (a shared number, 1.8). When it faces the heading it goes on to piece 2: on a slope it switches to the slope chase
   (step 7 up, step 8 down); if it was standing it starts the walk motion 8. You see it turn toward you round a
   corner.

   Runs every frame it is in action 1 (Zombie_Move), step 13 (Zombie_ChaseAround), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChaseAroundTurn(Thing *t) {
    s16 step;

    t->skipRootMotion = 1; /* its animation does not move it this frame */
    if (t->unkC37 != 0) {
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gPushLimitShare); /* move the animation on by one frame */
        step = t->turnSpeed * 3;
    } else {
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        step = t->turnSpeed;
    }
    if (Enemy_TurnYawLimited(&t->actor, *(s16 *)t->unk10 - t->rot[1], step) != 0) {
        t->act[2]++; /* on to the next piece */
        if (t->unkD45 == 1) {
            Enemy_EnterAction(t, 1, 7); /* to Zombie_ChaseSlopePlus */
        } else if (t->unkD45 == -1) {
            Enemy_EnterAction(t, 1, 8); /* to Zombie_ChaseSlopeMinus */
        } else if (t->unkC37 == 0) {
            Zombie_SetMotionBlend(t, 8, 0);
        }
        t->unkC37 = 1;
    }
}

/* Action 1, step 15, going uphill to the point its chase round an obstacle picked (Zombie_ChaseAround): its walk
   moves it by the motion's own distance (moveFlags 8), so its feet keep to the slope, and it runs its current piece
   (gZombieGoSlopePlusPieces).

   Runs every frame it is in action 1 (Zombie_Move), step 15.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GoSlopePlus(Thing *t) {
    t->moveFlags = 8;
    gZombieGoSlopePlusPieces[t->act[2]](t);
}

/* Action 1, step 16, going downhill to the point its chase round an obstacle picked: its walk moves it by the
   motion's own distance (moveFlags 8), so its feet keep to the slope, and it runs its current piece
   (gZombieGoSlopeMinusPieces).

   Runs every frame it is in action 1 (Zombie_Move), step 16.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GoSlopeMinus(Thing *t) {
    t->moveFlags = 8;
    gZombieGoSlopeMinusPieces[t->act[2]](t);
}

/* Action 1, step 19, walking straight at its target: runs its current piece (gZombieChaseDirectPieces). You see it
   come straight at you.

   Runs every frame it is in action 1 (Zombie_Move), step 19.
   Pieces (gZombieChaseDirectPieces): 0 Zombie_ChaseDirectStart, 1 Zombie_ChaseDirectLoop, 2 Zombie_ChaseInHomeCircle.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChaseDirect(Thing *t) {
    gZombieChaseDirectPieces[t->act[2]](t);
}

/* Step 19, piece 0: as Zombie_ChaseStart, but the zombie heads for the spot where its target stands, not along a
   route.

   If it was already doing this (its last step was 19) it carries straight on at piece 2 at 1.5 times its speed,
   turning toward its target. Otherwise it picks its start motion from gZombieChaseMotions: motion 5 starts at once
   (piece 2), any other starts with the walk motion 8 (piece 1).

   Runs every frame it is in action 1 (Zombie_Move), step 19 (Zombie_ChaseDirect), piece 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChaseDirectStart(Thing *t) {
    /* Code note: the chase's own fields are reached through a second name for the zombie (MotionView), so the
       original rebuilds exactly. */
    MotionView *m = (MotionView *)t;
    s8 v;
    u8 k;
    DrawObjFull *p;

    m->rate = 1.5f;
    /* Already doing this: carry straight on at piece 2, at 1.5 times its speed, turning to where its target is. */
    if (t->prevAct[0] == 1 && t->prevAct[1] == 0x13) {
        t->act[2] = 2;
        k = t->speedRow;
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, m->rate * gEnemySpeedsColumn1[k * 3]);
        p = t->target;
        *(Vec3 *)m->next = *(Vec3 *)p->pos;
        Enemy_TurnTowardPoint(t, m->next, t->turnSpeed);
        return;
    }
    /* A new chase: as Zombie_ChaseStart, motion 5 starts at once, any other walks in first. */
    v = gZombieChaseMotions[t->params[0] * 8 + t->timer0];
    m->motion = v;
    if (v == 5) {
        t->act[2] = 2;
        Zombie_SetMotionBlend(t, m->motion, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->unkC37 = 0; /* not in its walk 8 */
    } else {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 8, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->unkC37 = 1; /* in its walk 8 */
    }
    Enemy_UpdateChaseGoal(t, 0); /* work out the way to its target */
}

/* Action 1, step 21, walking to its mark (a spot its script names): runs its current piece (gZombieWalkToMarkPieces).
   You see a scripted zombie walk to a set place.

   Runs every frame it is in action 1 (Zombie_Move), step 21.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WalkToMark(Thing *t) {
    gZombieWalkToMarkPieces[t->act[2]](t);
}

/* Action 1, step 22, at its mark: it turns to the heading its script's mark gives and stays there for the mark's
   wait, playing motion 5, then gets up and goes on (Zombie_ActAtMarkDone). While it does this nothing can hit it and
   walls do not stop it (moveFlags 5). It runs its current piece (gZombieActAtMarkPieces).

   Runs every frame it is in action 1 (Zombie_Move), step 22.
   Pieces (gZombieActAtMarkPieces): 0 Zombie_ActAtMarkStart, 1 Zombie_ActAtMarkTurn, 2 Zombie_ActAtMarkNext, 3
   Zombie_ActAtMarkCycles, 4 Zombie_ActAtMarkDone.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ActAtMark(Thing *t) {
    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    gZombieActAtMarkPieces[t->act[2]](t);
}

/* Step 22, piece 0: reads this script stage's mark (gZombieMarks; unkD58 is the stage number) for the heading to turn
   to and how long to wait there (in frames, 30 a second), then starts motion 5 and goes on to piece 1. With no
   stage (unkD58 below 0) it picks its next move instead.

   Runs every frame it is in action 1 (Zombie_Move), step 22 (Zombie_ActAtMark), piece 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ActAtMarkStart(Thing *t) {
    ZombieMark *r;
    s8 slot;

    t->act[2]++; /* on to the next piece */
    slot = t->unkD58;
    if (slot < 0) {
        Enemy_EndAction(t);
        return;
    }
    r = gZombieMarks[slot];
    *(s16 *)t->unk10 = r[t->params[3]].heading; /* kept in its word at 0x10 for the turn piece */
    t->timer1 = r[t->params[3]].wait;
    Zombie_SetMotionBlend(t, 5, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Action 1, step 28, on the floor after a grab: runs its current piece (gZombieLieAfterGrabPieces). You see it lie
   where it fell after letting go of you, then get up.

   Runs every frame it is in action 1 (Zombie_Move), step 28.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_LieAfterGrab(Thing *t) {
    gZombieLieAfterGrabPieces[t->act[2]](t);
}

/* Step 28, piece 1: the same wait as Zombie_PauseLoop, on the floor. After timer1 (4 to 8 seconds, from
   Zombie_SetWait) it picks its next move. timer0 (3 seconds) is a hold: once it is over, at the end of each loop of
   its motion it checks whether it may go for its target, and if so grabs or attacks at once when the target is
   close, without waiting out timer1.
   Runs every frame it is in action 1 (Zombie_Move), step 28 (Zombie_LieAfterGrab), piece 1.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Zombie_LieAfterGrabWait(Thing *t) {
    if (--t->timer0 <= 0) {
        t->timer0 = 0;
    }
    if (--t->timer1 <= 0) {
        Enemy_EndAction(t);
    } else {
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2 && t->timer0 <= 0) {
            if (Zombie_CanChaseTarget(t) != 0) {
                Zombie_ChooseActionByTargetHeight(t);
            }
        }
    }
}

/* Action 1, step 29 (going to the route point beside its target), piece 1: the zombie steps up to 10 units a frame
   toward the point (goalPos) and turns, at most 0x400 (1/64 of a turn) a frame, to its stored heading (turnStep).
   When it faces it, it starts motion 0x57 and goes on to piece 2. It gives up and picks its next move when it has
   no target or its target's status bit 0x20000000 is off (that bit marks a character that has left the room, so the
   zombie follows it to the door).

   Runs every frame it is in action 1 (Zombie_Move), step 29 (Zombie_GoToTargetNode), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_GoToTargetNodeTurn(Thing *t) {
    DrawObjFull *p = t->target;

    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (p == NULL) {
        Enemy_EndAction(t);
        return;
    }
    if (!(p->status & 0x20000000)) {
        Enemy_EndAction(t);
        return;
    }
    Zombie_StepTowardPoint(t, t->goalPos, 10.0f);
    if (Enemy_TurnYawLimited(&t->actor, (s16)(t->turnStep - t->rot[1]), 0x400) != 0) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x57, 0);
    }
}

/* Action 1, step 36, lying still for a while (2 seconds, set by Zombie_SetWait): runs its current piece
   (gZombieLieForAWhilePieces).

   Runs every frame it is in action 1 (Zombie_Move), step 36.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_LieForAWhile(Thing *t) {
    gZombieLieForAWhilePieces[t->act[2]](t);
}

/* Action 2, step 4, a lunge at its target: runs its current piece (gZombieLungePieces). You see it throw itself at
   you.

   Runs every frame it is in action 2 (Zombie_RunGrab), step 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_Lunge(Thing *t) {
    gZombieLungePieces[t->act[2]](t);
}

/* Action 2, step 7: the zombie hops to its enemy set's place before it attacks (kind 6 zombies start here); you see
   it jump across to its spot. Walls do not stop it, nothing hits it, its motion moves it by its own distance
   (moveFlags 13 = 1 + 4 + 8) and its animation does not move it on its own. It runs its current piece
   (gZombieHopToSetPlacePieces).

   Runs every frame it is in action 2 (Zombie_RunGrab), step 7.
   Pieces (gZombieHopToSetPlacePieces): 0 Zombie_HopToSetPlaceStart, 1 Zombie_HopToSetPlaceLoop, 2 Zombie_HoldSetOffset.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HopToSetPlace(Thing *t) {
    t->moveFlags = 13;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    gZombieHopToSetPlacePieces[t->act[2]](t);
}

/* Action 2, step 9, turning round to attack: runs its current piece (gZombieTurnAttackPieces). You see it swing round
   and strike at you.

   Runs every frame it is in action 2 (Zombie_RunGrab), step 9.
   Pieces (gZombieTurnAttackPieces): 0 Zombie_TurnAttackStart, 1 Zombie_TurnAttackTurn, 2 Zombie_TurnAttackStrike, 3
   Zombie_TurnAttackFace, 4 Zombie_TurnAttackFinish.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_TurnAttack(Thing *t) {
    gZombieTurnAttackPieces[t->act[2]](t);
}

/* Step 9, piece 0: the zombie stores the heading to its target and turns to attack.

   When the target is well behind it (more than about 112 degrees to either side) it first plays its half-turn (motion
   0x71, piece 1). Otherwise it goes straight to the attack motion 0x6D (piece 3). Either way its contact goes on
   (the bit worth 1 of contactFlags is cleared), so its blow can touch you, and it clears enemyFlags 0x20 (turned on
   someone who hit it).

   Runs every frame it is in action 2 (Zombie_RunGrab), step 9 (Zombie_TurnAttack), piece 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_TurnAttackStart(Thing *t) {
    s16 yaw;

    /* Keep the heading to its target (in the word at 0x10) for the turn. */
    *(s16 *)t->unk10 = t->targetAngle + t->rot[1];
    yaw = t->targetAngle;
    /* 0x5000 is about 112 degrees: a target further round than that gets the half-turn first. */
    if (yaw >= 0x5000 || yaw < -0x4FFF) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x71, 0);
    } else {
        t->act[2] += 3;
        Zombie_SetMotionBlend(t, 0x6D, 0);
    }
    /* Contact on, and forget it was turning on whoever hit it. */
    t->contactFlags &= 0xFE;
    t->enemyFlags &= ~0x20;
}

/* Action 2, step 12, turning round to swipe: runs its current piece (gZombieTurnSwipePieces). You see it swing round
   and swipe at you.

   Runs every frame it is in action 2 (Zombie_RunGrab), step 12.
   Pieces (gZombieTurnSwipePieces): 0 Zombie_TurnSwipeStart, 1 Zombie_TurnSwipeTurn, 2 Zombie_TurnSwipeStrike, 3
   Zombie_TurnSwipeFace, 4 Zombie_SwipeFinish.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_TurnSwipe(Thing *t) {
    gZombieTurnSwipePieces[t->act[2]](t);
}

/* Step 12, piece 0: as Zombie_TurnAttackStart, with the swipe motion 0x73 in place of the attack 0x6D. A target well
   behind it gets the half-turn (motion 0x71) first.

   Runs every frame it is in action 2 (Zombie_RunGrab), step 12 (Zombie_TurnSwipe), piece 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_TurnSwipeStart(Thing *t) {
    s16 yaw;

    /* Keep the heading to its target (in the word at 0x10) for the turn. */
    *(s16 *)t->unk10 = t->targetAngle + t->rot[1];
    yaw = t->targetAngle;
    /* 0x5000 is about 112 degrees: a target further round than that gets the half-turn first. */
    if (yaw >= 0x5000 || yaw < -0x4FFF) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x71, 0);
    } else {
        t->act[2] += 3;
        Zombie_SetMotionBlend(t, 0x73, 0);
    }
    /* Contact on, and forget it was turning on whoever hit it. */
    t->contactFlags &= 0xFE;
    t->enemyFlags &= ~0x20;
}

/* Action 4, down: runs its current step (gZombieDownSteps: lying, the ways of getting up, shrinking away, fading out
   and coming back). You see it on the floor, then rising, or fading away.

   Runs every frame it is in action 4.
   Steps: the 13 in gZombieDownSteps (substeps_f1.c, numbered there).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_Downed(Thing *t) {
    gZombieDownSteps[t->act[1]](t);
}

/* Action 4, step 10: a dead zombie that will come back (its set says respawn 1) fades out of play to reappear
   elsewhere. Players and partners do not aim at it, nothing hits it (moveFlags 4) and it carries enemy flag 8 (not
   known yet). Bit 8 of its set's dead byte is cleared, so a hit on it later tints its model again
   (Zombie_ReactToHit sets that bit after the tint). It runs its current piece (gZombieRelocatePieces: lie, wait, fade,
   move to a room point, lie again, hide). You see the body fade away.

   Runs every frame it is in action 4 (Zombie_Downed), step 10.
   Pieces (gZombieRelocatePieces): 0 Zombie_RelocateStart, 1 Zombie_FadeWait, 2 Zombie_FadeOut, 3
   Zombie_RespawnAtRoomPoint, 4 Zombie_RelocateStart, 5 Zombie_HideAndPlayWaitMotion.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_Relocate(Thing *t) {

    t->moveFlags = 4;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 8;
    gEnemySets[t->set].dead &= 0xF7;
    gZombieRelocatePieces[t->act[2]](t);
}

/* Step 10, pieces 0 and 4: the zombie forgets every target and lies in motion 0x32 for 20 frames (two thirds of a
   second). When act[3] is set (it went down while getting up, Zombie_ReactToHit) it blends into the motion;
   otherwise it cuts straight to it.

   Runs every frame it is in action 4 (Zombie_Downed), step 10 (Zombie_Relocate), pieces 0 and 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_RelocateStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->timer1 = 0x14;
    Enemy_ForgetTargets(t);
    if (t->act[3] != 0) {
        Zombie_SetMotionBlend(t, 0x32, 0);
    } else {
        Zombie_SetMotion(t, 0x32, 0);
    }
}

/* Action 4, step 11: as step 10 (Zombie_Relocate), for a zombie that fell the other way (its fall pose unkBA3 is 1;
   it lies in motion 0x33 instead of 0x32), with the same flags. Runs its current piece
   (gZombieRelocateOtherPosePieces).

   Runs every frame it is in action 4 (Zombie_Downed), step 11.
   Pieces (gZombieRelocateOtherPosePieces): 0 Zombie_RelocateStartOtherPose, 1 Zombie_FadeWait, 2 Zombie_FadeOut, 3
   Zombie_RespawnAtRoomPoint, 4 Zombie_RelocateStartOtherPose, 5 Zombie_HideAndPlayWaitMotion.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_RelocateOtherPose(Thing *t) {

    t->moveFlags = 4;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 8;
    gEnemySets[t->set].dead &= 0xF7;
    gZombieRelocateOtherPosePieces[t->act[2]](t);
}

/* Step 11, pieces 0 and 4: as Zombie_RelocateStart, with the other lying motion 0x33 (it fell the other way), for 20
   frames (two thirds of a second).

   Runs every frame it is in action 4 (Zombie_Downed), step 11 (Zombie_RelocateOtherPose), pieces 0 and 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_RelocateStartOtherPose(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->timer1 = 0x14;
    Enemy_ForgetTargets(t);
    if (t->act[3] != 0) {
        Zombie_SetMotionBlend(t, 0x33, 0);
    } else {
        Zombie_SetMotion(t, 0x33, 0);
    }
}

/* Action 5, step 29: a hidden zombie that walks into view later. While it waits nothing hits it and nobody aims at it.

   Pieces:
     0  hidden, not drawn, until its enemy set is released; then it waits the set's startDelay seconds, and the other
        players are told it is coming (Enemy_ClearAndSendEvent)
     1  when that wait is over it appears and starts walking (motion 0xA) for as many seconds as its set's params[5]
     2  walks until that time is up, then picks its next move

   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 29.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitThenSlowWalkIn(Thing *t) {
    s16 delay;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (t->act[2]) {
    case 0: /* hidden until its set is released, then start the set's delay (seconds into frames) */
        t->visible = 0; /* not drawn */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 1: /* the delay is over: appear and walk for params[5] seconds */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = t->params[5] * 0x3C / gFrameStep;
            t->visible = 1; /* drawn */
            Zombie_SetMotionBlend(t, 0xA, 0);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
        break;
    case 2: /* walk in until the time is up, then pick the next move */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_SaveOldActionAndEnd(t);
        }
        break;
    }
}

/* Action 7 (doors), step 1, opening a door: its motion moves it by the motion's own distance (moveFlags 8), so it
   lines up with the door, and it runs its current piece (gZombieOpenDoorPieces). You see it push the door open.

   Runs every frame it is in action 7 (Zombie_UseDoor), step 1.
   Pieces (gZombieOpenDoorPieces): 0 Zombie_OpenDoorStart, 1 Zombie_TurnToDoorFacing, 2 Zombie_ProbeZoneAhead, 3
   Zombie_WaitSlopeAndCrossDoor.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_OpenDoor(Thing *t) {
    t->moveFlags = 8;
    gZombieOpenDoorPieces[t->act[2]](t);
}

/* Step 1, piece 0: starts the door-opening motion (motion 4) and goes on to piece 1.

   Runs every frame it is in action 7 (Zombie_UseDoor), step 1 (Zombie_OpenDoor), piece 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_OpenDoorStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 4, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->unkC37 = 1; /* marks it as walking, so a walk started next picks up mid-stride */
}

/* Action 7, step 3, clearing the doorway: once through a door it steps on out of the door frame; runs its current
   piece (gZombieClearDoorwayPieces).

   Runs every frame it is in action 7 (Zombie_UseDoor), step 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ClearDoorway(Thing *t) {
    gZombieClearDoorwayPieces[t->act[2]](t);
}

/* Action 7, step 4, coming in by a door. While it comes in walls do not stop it, it stays on its floor, nothing hits
   it, its motion moves it by its own distance (moveFlags 0xF = 1 + 2 + 4 + 8), and nobody aims at it. It runs its
   current piece (gZombieComeInDoorPieces). You see a zombie come through a door into your room.

   Runs every frame it is in action 7 (Zombie_UseDoor), step 4.
   Pieces (gZombieComeInDoorPieces): 0 Zombie_ComeInDoorStart, 1 Zombie_WaitThenFollowRoute, 2
   Zombie_EnterDoorStepByStatus, 3 Zombie_WaitThenWalkOn, 4 Zombie_StartTimedMotion, 5 Zombie_WaitInDoorway, 6
   Zombie_NextPhaseWhenDone, 7 Zombie_WaitForDoorSwitch.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ComeInDoor(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gZombieComeInDoorPieces[t->act[2]](t);
}

/* Action 7, step 5, walking out by a door: the same protection as Zombie_ComeInDoor, then its current piece
   (gZombieWalkOutOfDoorPieces). You see it walk out of the doorway into the room.

   Runs every frame it is in action 7 (Zombie_UseDoor), step 5.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WalkOutOfDoor(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gZombieWalkOutOfDoorPieces[t->act[2]](t);
}

/* Action 7, step 6, coming in by a door linked to another room: the same as Zombie_ComeInDoor, except that its first
   piece (Zombie_ComeInLinkedDoorStart) finds the door through the room's link to the next room; the later pieces are
   the same. It runs its current piece (gZombieComeInLinkedDoorPieces).

   Runs every frame it is in action 7 (Zombie_UseDoor), step 6.
   Pieces (gZombieComeInLinkedDoorPieces): 0 Zombie_ComeInLinkedDoorStart, 1 Zombie_WaitThenFollowRoute, 2
   Zombie_EnterDoorStepByStatus, 3 Zombie_WaitThenWalkOn, 4 Zombie_StartTimedMotion, 5 Zombie_WaitInDoorway, 6
   Zombie_NextPhaseWhenDone, 7 Zombie_WaitForDoorSwitch.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ComeInLinkedDoor(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gZombieComeInLinkedDoorPieces[t->act[2]](t);
}

/* Action 10, coming back into the room: runs its current step (gZombieReenterSteps). You see a zombie that left come
   back in.

   Runs every frame it is in action 10.
   Steps (gZombieReenterSteps): 0 Zombie_ReturnToRoomStart, 1 Zombie_WaitInitialIncline, 2 Zombie_AppearSequence, 3
   Zombie_AppearTimedOrSkip, 4 Zombie_ComeInFourCycles.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ReenterRoom(Thing *t) {
    gZombieReenterSteps[t->act[1]](t);
}

/* Picks what a kind 10 zombie does next, when its last move ends (gZombieChoosersAfterMove, row 10).
   It looks 120 game units ahead, at 110 game units up, for a door (Coll_DoorLockAhead, which answers the door's lock
   state). A door in lock state 1 sends it to step 18 (approach the obstacle). Otherwise it tosses a coin:
   - a zombie whose set places it in every scenario (always) idles (step 0) or walks its route to the next door
     (step 32);
   - any other idles (step 0) or walks its route (step 1; step 2 or 3 on a slope).
   Then it sets the step's wait and tells the other players (event code 0).

   Held in row 10 of gZombieChoosersAfterMove, which Enemy_SaveOldActionAndEnd runs.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChooseStartStep(Thing *t) {
    f32 hit[4];
    f32 normal[4];
    f32 probe[4];
    s8 incline;

    /* Look 120 game units ahead, 110 up: a door in lock state 1 there sends it to approach it (step 18). */
    probe[1] = 110.0f;
    probe[0] = 0.0f;
    probe[2] = 120.0f;
    if (Coll_DoorLockAhead(t, probe, t->rot[1], hit, normal) == 1) {
        Enemy_EnterAction(t, 1, 0x12);
        return;
    }
    /* A coin toss picks the step: idle, or (for one placed whatever the room's owner) the walk to the next door,
       or for others the walk along its route (the slope walks on a slope). */
    if (t->always != 0) {
        if (random_number(1) & 1) {
            t->nextStep = 0;
        } else {
            t->nextStep = 0x20;
        }
    } else if (random_number(1) & 1) {
        incline = t->unkD45;
        if (incline == 1) {
            t->nextStep = 2;
        } else if (incline == -1) {
            t->nextStep = 3;
        } else {
            t->nextStep = 1;
        }
    } else {
        t->nextStep = 0;
    }
    /* Start that step of action 1. */
    t->act[0] = ZOMBIE_ACT_MOVE;
    t->act[1] = t->nextStep;
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}

/* Starts action 3 (reacting to a hit) at the step that suits the zombie and the hit. Runs when a hit lands.

   Kind 6 zombies take step 5 and kind 9 step 7. The others go by how hard the hit was (hitStrength):
   - 0, light: a flinch (Zombie_PickFlinchMotion). A zombie standing or walking (motion 5, 8, 0x66 or 0x67) also gets
     act[3] bit 0x10, 79 times in 100.
   - 1: step 1.
   - 2, hard: a stagger (Zombie_PickStagger), posture 1 or 2 by the stagger picked.

   Returns 1 for a hard hit (2), else 0.

   Called by Zombie_ReactToHit.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Zombie_EnterHitReactionByKind(Thing *t) {
    s32 handled = 0;

    /* Action 3 from its start; the step comes below. */
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unk4 == 6) {
        t->act[1] = 5;
    } else if (t->unk4 == 9) {
        t->act[1] = 7;
    } else {
        switch (t->hitStrength) {
        case 0: /* a light hit: flinch */
            Zombie_PickFlinchMotion(t);
            if (t->motion == 5 || t->motion == 8 || t->motion == 0x66 || t->motion == 0x67) {
                if (random_number(1) % 100 > 0x14) {
                    t->act[3] |= 0x10;
                }
            }
            break;
        case 1:
            t->act[1] = 1;
            break;
        case 2: /* a hard hit: stagger */
            Zombie_PickStagger(t);
            if (t->act[3] != 0) {
                t->posture = 1;
            } else {
                t->posture = 2;
            }
            handled = 1;
            break;
        }
    }
    return handled;
}
