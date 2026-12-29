// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > g mutant > g_mutant_pattern_choice.c */
/* The G mutant (enemy type 29): starting its animations and its hit effect (File 1's copies), choosing the next move of
   its pattern, and a test of where it is in two steps. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "g_mutant.h"
#include "g_mutant_pattern.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_decls.h"
#include "game_enemies_g_mutant_decls.h"
#include "enums/act_g_mutant.h"
#ifndef VERSION_F2
#include "g_mutant_update.h"
#endif

extern void *gGMutantAttacker; /* who hit it */

void Player_ClearFrameCounterD2C(DrawObjFull *o);
void start_motion_on_unmarked_tracks(Thing *t, s16 motion, u32 blend, f32 start);
void effect_family_noop(Thing *t, s32 a, s32 b, s32 c, s32 d);

/* NOT USED BY FILE 2: its own is in game/enemies/g_mutant/g_mutant_set_motion_f2.c. */
/* Start one of the G mutant's animations on some of its animation layers. A layer marked 1 in the chosen row of a table
   keeps the animation it plays; the others change. File 2's copy also checks whether it is already playing.

   When the game runs it: as most steps begin. In: t; motion; layerRow, which layers change (0 all, 1 all but the first,
   2 only the first); start, the first frame; blend, the frames to change over. Out: nothing. */
void GMutant_SetMotion(Thing *t, s32 motion, u8 layerRow, f32 start, f32 blend) {
    for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
        t->motionTracks[gLoopIndex].keepMotion = gGMutantKeptLayers[layerRow][gLoopIndex];
    }
    start_motion_on_unmarked_tracks(t, motion, blend, start);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

#ifndef VERSION_F2 /* File 2 has its own in g_mutant_update_f2.c */
/* Sways up to two of the G mutant's parts after a hit: each leans away from where the hit came from, by as much as its
   row of gGMutantPartSways allows, and comes upright again over that row's number of frames times the frame step (6
   times 2 in normal play).

   When the game runs it: once a frame from GMutant_Update. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does (its twin in File 2 has it). */
void GMutant_SwayHitParts(GMutantUpdate *t) {
    Vec3 localDir;
    f32 inv[16];
    s8 i;
    f32 ax;
    f32 az;
    f32 *pz;

    /* match: localDir.z is reached through a pointer set before the loop; read directly, three instructions are
       missing. */
    for (i = 0, pz = &localDir.z; i < 2; i++) {
        switch (t->knocks[i].state) {
        case 0:
            return;
        case 1:
            if (--t->knocks[i].timer == 0) {
                t->knocks[i].state++;
            }
            break;
        case 2:
            flmatInvert(inv, t->thing.mtx);
            flvecApplyMat33(&localDir.x, t->thing.hitDir, inv);
            t->knocks[i].state++;
            ax = localDir.x;
            az = *pz;
            if (ax < 0.0f) {
                ax *= -1.0f;
            }
            if (az < 0.0f) {
                az *= -1.0f;
            }
            t->knocks[i].vx = gGMutantPartSways[t->knocks[i].arg].x;
            t->knocks[i].vz = gGMutantPartSways[t->knocks[i].arg].z;
            if (ax > az) {
                t->knocks[i].vx = (s16)(s32)((f32)t->knocks[i].vx * localDir.x);
                t->knocks[i].vz = (s16)(s32)((f32)t->knocks[i].vz * *pz);
            } else {
                t->knocks[i].vz = (s16)(s32)((f32)t->knocks[i].vz * localDir.x);
                t->knocks[i].vx = (s16)(s32)((f32)t->knocks[i].vx * *pz);
            }
            t->knocks[i].dx = -(t->knocks[i].vx / gGMutantPartSways[t->knocks[i].arg].frames);
            t->knocks[i].dz = -(t->knocks[i].vz / gGMutantPartSways[t->knocks[i].arg].frames);
            t->knocks[i].dx /= (s16)gFrameStep;
            t->knocks[i].dz /= (s16)gFrameStep;
            break;
        case 3:
            t->knocks[i].vx += t->knocks[i].dx;
            t->knocks[i].vz += t->knocks[i].dz;
            if (t->knocks[i].dx > 0) {
                if (t->knocks[i].vx >= 0) {
                    t->knocks[i].vx = 0;
                }
            } else {
                if (t->knocks[i].vx <= 0) {
                    t->knocks[i].vx = 0;
                }
            }
            if (t->knocks[i].dz > 0) {
                if (t->knocks[i].vz >= 0) {
                    t->knocks[i].vz = 0;
                }
            } else {
                if (t->knocks[i].vz <= 0) {
                    t->knocks[i].vz = 0;
                }
            }
            if (t->knocks[i].vx == 0 && t->knocks[i].vz == 0) {
                t->knocks[i].state = 0;
                return;
            }
            break;
        }
        Model_SetPartRotation((DrawObjFull *)t, t->knocks[i].arg, &t->knocks[i].vx);
    }
}
#endif

/* NOT USED BY FILE 2: its own is in game/enemies/g_mutant/g_mutant_hit_effect_f2.c. */
/* Runs the effect of the hit the G mutant took (from the list of hit effects; 0x1D is its enemy type, 29), calls
   effect_family_noop (which does nothing), and sets back to 0 a frame counter the attacker keeps (what it counts is not
   known yet).

   When the game runs it: when the G mutant is hit. In: t, the G mutant. Out: nothing. */
void GMutant_RunHitEffect(Thing *t) {
    ((void (*)(Thing *, u8))gHitEffects[t->hitKind])(t, 0x1D);
    effect_family_noop(t, 0, 6, 6, 0);
    Player_ClearFrameCounterD2C(gGMutantAttacker);
}

/* The G mutant takes the next move of its pattern (a table of four patterns; each row lists moves such as stand and
   walk). It gets a random wait of 6 to 20 seconds (from a table of waits) and the next point of its route towards its
   goal. Moves 5 and 6 should be taken only by chance, a chance GMutant_GetKeepChanceFromHealth gives from its health
   left. But a roll of 0 to 99 at or above it only moves the cursor on and keeps the move, so it rolls until it passes.
   GMutant_StepPatternCursor's @bug decides the moves: after GMutant_ChooseNext they run through one row, and from then
   on the move is always the row's first one (2: walk along the route). If this machine does not run its room, it stands
   instead.

   When the game runs it: when a move ends (from GMutant_ChooseNext). In: t, the G mutant. Out: nothing. */
void GMutant_StartNextPatternStep(Thing *t) {
    GMutantRecord *v = (GMutantRecord *)t;
    u16 chance;

    if (GMutant_IdleIfNotRoomOwner(t)) {
        return;
    }
    t->act[0] = G_MUTANT_ACT_MOVE;
    t->act[1] = gGMutantMovePatterns[v->pattern][v->cursor];
    t->act[2] = 0xFF; /* 0xFF: the step starts fresh */
    t->act[3] = 0;
    t->timer0 = D_0070BF30[random_number(1) & 7];
    t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, t->routeGroup, t->rot[1]);
    GMutant_StepPatternCursor(t);
    chance = GMutant_GetKeepChanceFromHealth(t);

    /* Moves 5 and 6: roll 0 to 99; at or above the chance, move the cursor on and roll again.
       match: a goto; written as a while loop it comes out one or two instructions shorter. */
checkStep:
    if (t->act[1] == 5 || t->act[1] == 6) {
        s32 roll = random_number(1) % 100;

        if (chance <= roll) {
            GMutant_StepPatternCursor(t);
            goto checkStep;
        }
    }
}

/* Tells whether the G mutant is in step 2 at piece 2 or 3, or in step 4 at piece 0 or 1, whatever its action. In the
   hurt action these are the later part of the heavy hit and the start of the stagger.

   When the game runs it: when it is hit. In: t, the G mutant. Out: 1 when it is, 0 when not. */
s32 GMutant_IsHeldByHits(Thing *t) {
    if (t->act[1] == 2 && (t->act[2] == 2 || t->act[2] == 3)) {
        return 1;
    }
    if (t->act[1] == 4 && t->act[2] <= 1) {
        return 1;
    }
    return 0;
}
