/* BOTH GAMES | game > enemies > g mutant > g_mutant.c */
/* The G mutant (enemy type 29): its stand, walk and attack steps, its stagger and death helpers, the choice of its next
   pattern, and how it lets loose the waiting type 30 enemies (probably the small creatures it brings into the fight).

   It moves by patterns of moves. act[0] is its action, act[1] the step inside it, act[2] the piece of that step (each
   step does its work over several frames, one piece at a time). A step started at piece 0xFF (255) first tells the
   other players' machines, then runs on into piece 0 in the same frame. Animations are known by number, written 0x...
   (hexadecimal, counting in sixteens) as the game stores them. Frames: play runs at 30 a second. The actions and their
   steps (the tables are in the step_tables files):
     action 1, moving     GMutant_Move: GMutant_StandStep, GMutant_WalkStep, GMutant_PlayMotion7Step,
                          GMutant_PlayMotion6Step, GMutant_MoveStep5
     action 2, attacking  GMutant_Attack: GMutant_AttackStrike
     action 3, hurt       GMutant_Hurt: GMutant_Flinch, GMutant_HurtHard, GMutant_Stagger
     action 4, dead       GMutant_Dead: GMutant_DeathSequence (File 1) or GMutant_DieBySide (File 2), GMutant_Die
     action 5, following  GMutant_FollowTarget: GMutant_FollowStep2
     action 6, gliding    GMutant_GlideToSentPose

   Games: Both games.
   Versions: Japanese. */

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

extern s32 gGMutantAttacker;

s32 Enemy_PickTarget(Thing *t, s32 range);
s32 Enemy_TickEverySecond(Thing *t);

/* The G mutant, as the look-behind test reads it (from 0xD10; File 2: 0xD28). */
typedef struct {
    u8 pad[VER(0xD10, 0xD28)];
    s16 found;          /* 0xD10: it has seen a player */
    s16 cooldown;       /* 0xD12: frames before it looks again */
    u8 padD14[VER(0xD26, 0xD3E) - VER(0xD14, 0xD2C)];
    s8 slot;            /* 0xD26: which player */
} ProbeView;

extern u8 gPlayers[];

s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);



/* Tells whether a type 30 enemy waits in the room, hidden (action 5). Type 30 is not identified yet; the file top's
   guess is the small creatures the G mutant brings into the fight.

   When the game runs it: not known yet (no caller in the C code so far). In: nothing. Out: 1 when one of the 50 enemy
   places holds a waiting type 30 enemy, 0 when not.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
s32 GMutant_IsOneWaiting(void) {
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

/* Lets loose the first waiting type 30 enemy: it gets hidden step 1 (the step of its hiding action it waits in, plus
   one), a place, a heading and a timer before it comes out.

   When the game runs it: not known yet (no caller in the C code so far). In: pos, the place; yaw, the heading;
   countdown, the frames before it comes out (30 a second). Out: 1 when there was one, 0 when not.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 GMutant_MoveWaitingOne(f32 *pos, s16 yaw, s16 countdown) {
    s32 found = 0;
    s32 i;
    Thing *t = gEnemyPool;

    for (i = 0; i < 50; i++, t = (Thing *)((u8 *)t + ENEMY_SIZE)) {
        if (t->active != 0 && t->kind == 0x1E && t->act[0] == 5) {
            found = 1;
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 1;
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
   In: t, the G mutant. Out: 1 when it was made to stand, 0 when this machine runs it.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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
   starts to follow them (pattern 0, from the follow pattern's last move); else it runs the step it is in.

   When the game runs it: once a frame while it moves about (action 1); you see it stand, walk and strike in its
   pattern until it picks someone to follow. In: t, the G mutant. Out: nothing.
   Interest runs from 0 to 8191.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GMutant_Move(Thing *t) {
    s32 r;

    t->parts[33] |= 1; /* contact mark 1 on: its body does not hurt */
    r = Enemy_PickTarget(t, 250);
    if (r != 0) {
        ((PatternView *)t)->pattern = 0;
        ((PatternView *)t)->cursor = 6;
        GMutant_StartFollowPattern(t);
    } else {
        D_006E0500[t->act[1]](t);
    }
}

/* Action 1, step 0: the G mutant stands (animation 0) to its end, then takes the next move of its pattern.

   When the game runs it: once a frame in that step; you see it stand still for a moment. In: t, the G mutant. Out:
   nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GMutant_StandStep(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x43; /* message 0x43 to the other players' machines */
    /* falls through into step 0 */
    case 0:
        /* Every animation layer back to the first animation set; start standing unless animation 0x6E already plays. */
        t->act[2] = 1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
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

/* Action 1, step 3: as GMutant_StandStep, but it walks (animation 1), played at the animation speed all enemies share
   (one value the game keeps; what sets it is not known yet).

   When the game runs it: once a frame in that step; you see it walk. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GMutant_WalkStep(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x43; /* message 0x43 to the other players' machines */
    /* falls through into step 0 */
    case 0:
        t->act[2] = 1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
        }
        /* Start walking unless animation 0x69 already plays; when it does, piece 1 runs at once. */
        if ((u16)t->layers[0].motion != 0x69) {
            GMutant_SetMotion(t, 1, 0, 0.0f, 15.0f);
            break;
        }
    case 1:
        if (Actor_AdvanceMotionTracks(t, D_0023BF20) > 0) {
            GMutant_StartNextPatternStep(t);
        }
        break;
    }
}

/* Action 1, step 4: as GMutant_WalkStep, but the animation plays at speed 1 while the shared enemy animation speed is
   1 or more, and stands still while it is below 1: the code uses the yes-or-no answer of that test (1 or 0) as the
   speed. That may be a mistake in the original game.

   When the game runs it: once a frame in that step; you see it walk. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GMutant_WalkStepFlagSpeed(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x43; /* message 0x43 to the other players' machines */
    /* falls through into step 0 */
    case 0:
        t->act[2] = 1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
        }
        if ((u16)t->layers[0].motion != 0x69) {
            GMutant_SetMotion(t, 1, 0, 0.0f, 15.0f);
            break;
        }
    case 1:
        if (Actor_AdvanceMotionTracks(t, (D_0023BF20 >= 1.0f))) {
            GMutant_StartNextPatternStep(t);
        }
        break;
    }
}

/* How many frames a change of animation may blend over, from where the G mutant is in its animation now: 10 at the open
   moments of its two long animations 0x6E and 0x73 (frames listed below; what the two show is not known yet), and
   always in the others; 0 elsewhere (the change is then at once).

   When the game runs it: from GMutant_MoveStep5 and GMutant_FollowStep2. In: t, the G mutant. Out: 10 or 0.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 GMutant_GetStaggerBlendFrames(Thing *t) {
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
   nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GMutant_Attack(Thing *t) {
    jtbl_006E0520[t->act[1]](t);
}

/* Plays animation 7, a strike (its body can hurt you while it plays), at the shared enemy animation speed, then takes
   the next move of its pattern (in action 1) or chooses its next action.

   When the game runs it: once a frame in action 1, step 6, or action 2, step 0; you see it lash out. In: t, the G
   mutant. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GMutant_PlayMotion7Step(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        t->tellOthers = 0x41; /* message 0x41 to the other players' machines */
    /* falls through into step 0 */
    case 0:
        t->act[2]++; /* on to the next piece */
        t->parts[33] = 0; /* its body can hurt now */
        GMutant_SetMotion(t, 7, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, D_0023BF20) > 0) {
            t->parts[33] |= 1; /* its body stops hurting */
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

   When the game runs it: once a frame in action 2, step 2, or action 3, step 5. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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
        if (Actor_AdvanceMotionTracks(t, D_0023BF20) > 0) {
            GMutant_ChooseNext(t);
        }
        break;
    }
}

/* Action 4, dead: nothing can hit it, its body does not hurt, players' aim and partners skip it; it runs the step it is
   in, and about once a second it tells the other players' machines how it is dying (message 89, 0x59).

   When the game runs it: once a frame while it dies (action 4); you see its death. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GMutant_Dead(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->parts[33] |= 1;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    /* the one who last hit it (its "partner"), kept for the death steps */
    gGMutantAttacker = FIELD(t, s32, 0x11C);
    D_006E0550[t->act[1]](t);
    if (Enemy_TickEverySecond(t) != 0) {
        t->tellOthers = 0x59;
    }
}

/* While a hit is waiting to be shown and it plays one of its two reaction animations, show the hit and start the next
   of eight reaction animations for the side it was hit on; then the waiting hit is cleared. You see it reel again
   from the new hit.

   When the game runs it: not known yet (no caller in the C code so far). In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GMutant_NextStaggerMotion(Thing *t) {
    if (t->unkD2C != 0 && GMutant_IsInStaggerMotion(t) != 0) {
        GMutant_RunHitEffect(t);
        t->unkD1C[0xB]++;
        t->unkD1C[0xB] &= 7;
        if (t->hitWhere == 1) {
            GMutant_SetMotion(t, gGMutantFlinchMotionsSide1[t->unkD1C[0xB]], 1, 0.0f, 0.0f);
        } else {
            GMutant_SetMotion(t, gGMutantFlinchMotionsSide2[t->unkD1C[0xB]], 1, 0.0f, 0.0f);
        }
    }
    t->unkD2C = 0;
}

/* Moves the G mutant's pattern on a move. At a fresh start (its step set to 255, the "start afresh" mark) one of four
   patterns is picked at random.

   @bug (in the original game): the test is the wrong way round, so the cursor goes back to 0 every time and the pattern
   never gets past its first move.

   When the game runs it: when it takes its next move. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GMutant_StepPatternCursor(Thing *t) {
    PatternView *v = (PatternView *)t;

    if (t->act[1] == 0xFF) {
        v->pattern = random_number(1) & 3;
        v->cursor = 0;
        t->act[1] = D_006E0710[v->pattern][0];
    }
    v->cursor++;
    /* @bug: the test is the wrong way round: a cursor below 5 goes back to 0, so it never reaches 5. */
    if (v->cursor < 5) {
        v->cursor = 0;
    }
}

/* Looks behind the G mutant for a player: it turns its heading half round for the test, looks at the four players in
   turn (a view 0x5550 wide, about 120 degrees, out to 500 units), and turns back.

   When the game runs it: not known yet (no caller in the C code so far). In: t, the G mutant. Out: the first player it
   notices (0 to 3), after which it waits 180 frames (6 seconds) before looking again; -1 when none (or while it
   waits). Distances are game units.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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
   above it skips the move).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
u8 GMutant_GetKeepChanceFromHealth(Thing *t) {
    s8 left;

    left = (u32)(t->hp * 100) / (u32)t->maxHp;
    gLoopIndex = 0;
    while (gLoopIndex < 3) {
        left -= D_0023AD10[gLoopIndex].hit;
        if (left <= 0) {
            return D_0023AD10[gLoopIndex].id;
        }
        gLoopIndex++;
    }
    return D_0023AD10[gLoopIndex].id;
}

/* Tells whether the G mutant plays one of its two reaction animations (two animation numbers kept in the game's data;
   which reactions they are is not known yet).

   When the game runs it: from GMutant_NextStaggerMotion. In: t, the G mutant. Out: 1 when it does, 0 when not.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 GMutant_IsInStaggerMotion(Thing *t) {
    u16 id = t->layers[0].motion;

    if (D_006DF5F0[0] == id) {
        return 1;
    }
    return D_006DF5F6[0] == id;
}
