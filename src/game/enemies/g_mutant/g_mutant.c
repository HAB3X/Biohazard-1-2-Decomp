/* BOTH GAMES | game > enemies > g mutant > g_mutant.c */
/* The G mutant (enemy type 29): its stand, walk and attack steps, its stagger and death helpers, the choice of its next
   pattern, and how it lets loose the G-Larva that wait in the room (enemy type 30).

   It moves by patterns of moves. act[0] is its action, act[1] the step inside it, act[2] the piece of that step (each
   step does its work over several frames, one piece at a time). A step started at piece 0xFF (255) first tells the
   other players' machines, then runs on into piece 0 in the same frame. Animations are known by number, written 0x...
   (hexadecimal, counting in sixteens) as the game stores them. Frames: play runs at 30 a second. The actions and their
   steps (the tables are in the step_tables files):
     action 1, moving     GMutant_Move: GMutant_StandStep, GMutant_WalkStep, GMutant_LashOutStep,
                          GMutant_PlayMotion6Step, GMutant_WalkAndStrikeStep
     action 2, attacking  GMutant_Attack: GMutant_AttackStrike
     action 3, hurt       GMutant_Hurt: GMutant_Flinch, GMutant_HurtHard, GMutant_Stagger
     action 4, dead       GMutant_Dead: GMutant_DeathSequence (File 1) or GMutant_DieBySide (File 2), GMutant_Die
     action 5, following  GMutant_FollowTarget: GMutant_ChaseAndStrikeStep
     action 6, gliding    GMutant_GlideToSentPose */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
#include "gamedecl.h"
#include "job.h"
#include "savedtarget.h"
#include "zonerec.h"
#include "enemy_update.h"
#include "g_mutant_health.h"
#include "g_mutant.h"
#include "g_mutant_pattern.h"
#include "game_enemies_g_mutant_decls.h"
#include "keeping_players_in_step_decls.h"
#include "enums/act_g_mutant.h"

/* Functions and data from other files. */
s32 Enemy_IsRunByThisMachine(Thing *t);

extern Thing *gGMutantAttacker;

s32 Enemy_PickTarget(Thing *t, s32 range);
s32 Enemy_TickEverySecond(Thing *t);

/* The G mutant, as the look-behind test reads it (from 0xD10; File 2: 0xD28). */
typedef struct {
    u8 pad[ENM_VER(0xD10, 0xD28)];
    s16 found;          /* 0xD10: it has seen a player */
    s16 cooldown;       /* 0xD12: frames before it looks again */
    u8 padD14[VER(0xD26, 0xD3E) - VER(0xD14, 0xD2C)];
    s8 slot;            /* 0xD26: which player */
} ProbeView;

extern u8 gPlayers[];

s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);



/* Tells whether a G-Larva (enemy type 30) waits in the room, hidden (action 5), for the G mutant to throw.

   When the game runs it: when the G mutant's throw timer runs out (GMutant_Update). In: nothing. Out: 1 when one of the
   50 enemy places holds a waiting type 30 enemy, 0 when not.
   Name: from a fan's label list. */
s32 GMutant_IsLarvaWaiting(void) {
    s32 found = 0;
    s32 i;
    Thing *t = gEnemyPool;

    for (i = 0; i < 50; i++, t = (Thing *)((u8 *)t + ENEMY_SIZE)) {
        if (t->active != 0 && t->kind == 0x1E && t->act[0] == 5) {
            found = 1;
            break;
        }
    }
    return found;
}

/* Lets loose the first waiting G-Larva (enemy type 30): it gets hidden step 1 (the step of its hiding action it waits
   in, plus one), a place, a heading and a timer before it comes out.

   When the game runs it: when the G mutant's wait before the throw is over (GMutant_Update). In: pos, the place; yaw,
   the heading; countdown, the frames before it comes out (30 a second). Out: 1 when there was one, 0 when not. */
s32 GMutant_ReleaseLarva(f32 *pos, s16 yaw, s16 countdown) {
    s32 found = 0;
    s32 i;
    Thing *t = gEnemyPool;

    for (i = 0; i < 50; i++, t = (Thing *)((u8 *)t + ENEMY_SIZE)) {
        if (t->active != 0 && t->kind == 0x1E && t->act[0] == 5) {
            found = 1;
            t->hiddenStep = 1;
            *(Vec3 *)t->pos = *(Vec3 *)pos;
            t->rot[1] = yaw;
            t->timer1 = countdown;
            break;
        }
    }
    return found;
}

/* When this machine does not run the G mutant's room, it just stands (action 1, step 0); the machine that runs the
   room picks its moves and sends them.

   When the game runs it: each time the G mutant takes its next move (GMutant_StartNextPatternStep).
   In: t, the G mutant. Out: 1 when it was made to stand, 0 when this machine runs it. */
s32 GMutant_IdleIfNotRoomOwner(Thing *t) {
    if ((u8)Enemy_IsRunByThisMachine(t) == 0) {
        t->act[0] = G_MUTANT_ACT_MOVE;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        return 1;
    }
    return 0;
}

/* Action 1, moving: its attack does not hurt. When a player it is 250 or more interested in becomes its target, it
   starts to follow them; else it runs the step it is in. The follow pattern starts at pattern 0, place 6: one past the
   end of a six-number row, so the game reads the first move of the next row.

   When the game runs it: once a frame while it moves about (action 1); you see it stand, walk and strike in its
   pattern until it picks someone to follow. In: t, the G mutant. Out: nothing.
   Interest runs from 0 to 8191. */
void GMutant_Move(Thing *t) {
    s32 r;

    t->contactFlags |= 1; /* contact mark 1 on: its body does not hurt */
    r = Enemy_PickTarget(t, 250);
    if (r != 0) {
        ((GMutantRecord *)t)->pattern = 0;
        ((GMutantRecord *)t)->cursor = 6;
        GMutant_StartFollowPattern(t);
    } else {
        gGMutantMoveSteps[t->act[1]](t);
    }
}

/* Action 1, step 0: the G mutant stands (animation 0) to its end, then takes the next move of its pattern.

   When the game runs it: once a frame in that step; you see it stand still for a moment. In: t, the G mutant. Out:
   nothing. */
void GMutant_StandStep(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x43; /* message 0x43 to the other players' machines */
    /* falls through into step 0 */
    case 0:
        /* Every animation layer may take a new animation again; start standing unless animation 0x6E already plays. */
        t->act[2] = 1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->motionTracks[gLoopIndex].keepMotion = 0;
        }
        if ((u16)t->layers[0].motion != 0x6E) {
            GMutant_SetMotion(t, 0, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            GMutant_StartNextPatternStep(t);
        }
        break;
    }
}

/* Action 1, step 3: as GMutant_StandStep, but it walks (animation 1), played at the G mutant's own animation speed:
   1.5 times while it holds on to a target, else 1 (GMutant_Update sets it).

   When the game runs it: once a frame in that step; you see it walk. In: t, the G mutant. Out: nothing. */
void GMutant_WalkStep(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x43; /* message 0x43 to the other players' machines */
    /* falls through into step 0 */
    case 0:
        t->act[2] = 1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->motionTracks[gLoopIndex].keepMotion = 0;
        }
        /* Start walking unless animation 0x69 already plays; when it does, piece 1 runs at once. */
        if ((u16)t->layers[0].motion != 0x69) {
            GMutant_SetMotion(t, 1, 0, 0.0f, 15.0f);
            break;
        }
    case 1:
        if (Actor_AdvanceMotionTracks(t, gGMutantAnimSpeed) > 0) {
            GMutant_StartNextPatternStep(t);
        }
        break;
    }
}

/* Action 1, step 4: as GMutant_WalkStep, but the animation plays at speed 1 while the shared enemy animation speed is
   1 or more, and stands still while it is below 1: the code uses the yes-or-no answer of that test (1 or 0) as the
   speed. That may be a mistake in the original game.

   When the game runs it: once a frame in that step; you see it walk. In: t, the G mutant. Out: nothing. */
void GMutant_WalkStepFlagSpeed(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x43; /* message 0x43 to the other players' machines */
    /* falls through into step 0 */
    case 0:
        t->act[2] = 1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->motionTracks[gLoopIndex].keepMotion = 0;
        }
        if ((u16)t->layers[0].motion != 0x69) {
            GMutant_SetMotion(t, 1, 0, 0.0f, 15.0f);
            break;
        }
    case 1:
        if (Actor_AdvanceMotionTracks(t, (gGMutantAnimSpeed >= 1.0f))) {
            GMutant_StartNextPatternStep(t);
        }
        break;
    }
}

/* How many frames a change of animation may blend over, from where the G mutant is in its animation now: 10 at the open
   moments of its two long animations 0x6E and 0x73 (frames listed below; what the two show is not known yet), and
   always in the others; 0 elsewhere (the change is then at once).

   When the game runs it: from GMutant_WalkAndStrikeStep and GMutant_ChaseAndStrikeStep. In: t, the G mutant. Out: 10 or
   0. */
s32 GMutant_GetStrikeBlendFrames(Thing *t) {
    f32 f;

    switch ((u16)t->layers[0].motion) {
    case 0x6E:
        f = t->layers[0].frame;
        if (f == 0.0f) {
            return 0xA;
        }
        if (f >= 112.0f && f <= 130.0f) {
            return 0xA;
        }
        if (f >= 190.0f && f <= 212.0f) {
            return 0xA;
        }
        if (f >= 368.0f && f <= 426.0f) {
            return 0xA;
        }
        return 0;
    case 0x73:
        f = t->layers[0].frame;
        if (f >= 0.0f && f <= 14.0f) {
            return 0xA;
        }
        if (f >= 142.0f && f <= 196.0f) {
            return 0xA;
        }
        return 0;
    default:
        return 0xA;
    }
}

/* Action 2, attacking: runs the step it is in, from its list of attack steps.

   When the game runs it: once a frame while it attacks (action 2); you see it strike. In: t, the G mutant. Out:
   nothing. */
void GMutant_Attack(Thing *t) {
    gGMutantAttackSteps[t->act[1]](t);
}

/* Plays animation 7, a strike (its body can hurt you while it plays), at the shared enemy animation speed, then takes
   the next move of its pattern (in action 1) or chooses its next action.

   When the game runs it: once a frame in action 1, step 6, or action 2, step 0; you see it lash out. In: t, the G
   mutant. Out: nothing. */
void GMutant_LashOutStep(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        t->tellOthers = 0x41; /* message 0x41 to the other players' machines */
    /* falls through into step 0 */
    case 0:
        t->act[2]++; /* on to the next piece */
        t->contactFlags = 0; /* its body can hurt now */
        GMutant_SetMotion(t, 7, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, gGMutantAnimSpeed) > 0) {
            t->contactFlags |= 1; /* its body stops hurting */
            if (t->act[0] == G_MUTANT_ACT_MOVE) {
                GMutant_StartNextPatternStep(t);
                return;
            }
            GMutant_ChooseNext(t);
        }
        break;
    }
}

/* Plays animation 6 at the shared enemy animation speed, then chooses its next action. What animation 6 shows is not
   known yet; its body does not hurt during it.

   When the game runs it: once a frame in action 2, step 2, or action 3, step 5. In: t, the G mutant. Out: nothing. */
void GMutant_PlayMotion6Step(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x41; /* message 0x41 to the other players' machines */
    /* falls through into step 0 */
    case 0:
        t->act[2] = 1;
        GMutant_SetMotion(t, 6, 0, 0.0f, 7.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, gGMutantAnimSpeed) > 0) {
            GMutant_ChooseNext(t);
        }
        break;
    }
}

/* Action 4, dead: nothing can hit it, its body does not hurt, players' aim and partners skip it; it runs the step it is
   in, and about once a second it tells the other players' machines how it is dying (message 89, 0x59).

   When the game runs it: once a frame while it dies (action 4); you see its death. In: t, the G mutant. Out:
   nothing. */
void GMutant_Dead(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->contactFlags |= 1;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    /* the one who last hit it (its "partner"), kept for the death steps */
    gGMutantAttacker = t->attacker;
    gGMutantDeadSteps[t->act[1]](t);
    if (Enemy_TickEverySecond(t) != 0) {
        t->tellOthers = 0x59;
    }
}

/* While a hit is waiting to be shown and it plays one of its two reaction animations, show the hit and start the next
   of eight reaction animations for the side it was hit on; then the waiting hit is cleared. You see it reel again
   from the new hit.

   When the game runs it: every frame, from GMutant_Update. In: t, the G mutant. Out: nothing. */
void GMutant_NextStaggerMotion(Thing *t) {
    GMutantRecord *g = (GMutantRecord *)t;

    if (g->hitToShow != 0 && GMutant_IsInStaggerMotion(t) != 0) {
        GMutant_RunHitEffect(t);
        g->hurtMotion++;
        g->hurtMotion &= 7;
        if (t->hitWhere == 1) {
            GMutant_SetMotion(t, gGMutantFlinchMotionsSide1[g->hurtMotion], 1, 0.0f, 0.0f);
        } else {
            GMutant_SetMotion(t, gGMutantFlinchMotionsSide2[g->hurtMotion], 1, 0.0f, 0.0f);
        }
    }
    g->hitToShow = 0;
}

/* Moves the G mutant's pattern on a move. At a fresh start (its step set to 255, the "start afresh" mark) one of four
   patterns is picked at random.

   @bug (in the original game): the test is the wrong way round. A cursor below 5 goes back to 0, so a freshly picked
   pattern stays at its first move. Only from the 6 that GMutant_ChooseNext sets does the cursor count on, through the
   next row's moves, until it meets that row's 0xFF.

   When the game runs it: when it takes its next move. In: t, the G mutant. Out: nothing. */
void GMutant_StepPatternCursor(Thing *t) {
    GMutantRecord *v = (GMutantRecord *)t;

    if (t->act[1] == 0xFF) {
        v->pattern = random_number(1) & 3;
        v->cursor = 0;
        t->act[1] = gGMutantMovePatterns[v->pattern][0];
    }
    v->cursor++;
    /* @bug: the test is the wrong way round: a cursor below 5 goes back to 0, so it never counts up from there. */
    if (v->cursor < 5) {
        v->cursor = 0;
    }
}

/* Looks behind the G mutant for a player: it turns its heading half round for the test, looks at the four players in
   turn (a view 0x5550 wide, about 120 degrees, out to 500 units), and turns back.

   When the game runs it: from GMutant_Update, each frame it may act. In: t, the G mutant. Out: the first player it
   notices (0 to 3), after which it waits 180 frames (6 seconds) before looking again; -1 when none (or while it
   waits). Distances are game units. */
s8 GMutant_LookBehind(Thing *t) {
    ProbeView *v = (ProbeView *)t;
    u8 *p;

    if (v->cooldown > 0) {
        v->cooldown--;
        return -1;
    }
    p = gPlayers;
    t->rot[1] ^= -0x8000;
    for (gLoopIndex = 0; gLoopIndex < 4; gLoopIndex++) {
        if (Enemy_NoticesIfRunHere(t, p, 0x5550, 0x35, 500.0f)) {
            v->found = 1;
            v->cooldown = 180;
            v->slot = gLoopIndex;
            t->rot[1] ^= -0x8000;
            return gLoopIndex;
        }
        p += CHARACTER_SIZE;
    }
    t->rot[1] ^= -0x8000;
    return -1;
}

/* The chance, in percent, that a pattern keeps move 5 or 6, from the G mutant's share of health left: its health (as
   a percentage) is counted down through a table of three rows, each with a share of health and a chance, and the row
   where it runs out gives the chance.

   When the game runs it: when it takes its next move. In: t, the G mutant. Out: the chance (a roll of 0 to 99 at or
   above it skips the move). */
u8 GMutant_GetKeepChanceFromHealth(Thing *t) {
    s8 left;

    left = (u32)(t->hp * 100) / (u32)t->maxHp;
    gLoopIndex = 0;
    while (gLoopIndex < 3) {
        left -= gGMutantKeepChances[gLoopIndex].healthShare;
        if (left <= 0) {
            return gGMutantKeepChances[gLoopIndex].chance;
        }
        gLoopIndex++;
    }
    return gGMutantKeepChances[gLoopIndex].chance;
}

/* Tells whether the G mutant plays one of its two reaction animations (two animation numbers kept in the game's data;
   which reactions they are is not known yet).

   When the game runs it: from GMutant_NextStaggerMotion. In: t, the G mutant. Out: 1 when it does, 0 when not. */
s32 GMutant_IsInStaggerMotion(Thing *t) {
    u16 id = t->layers[0].motion;

    if (D_006DF5F0[0] == id) {
        return 1;
    }
    return D_006DF5F6[0] == id;
}
