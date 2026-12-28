/* FILE 1 ONLY | game > enemies > g mutant > g_mutant_hurt_and_glide_f1.c */
/* The G mutant (enemy type 29), File 1: two of its hurt steps, starting its follow pattern, and the glide to a place
   another machine sent.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "ver.h"
#include "g_mutant.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_g_mutant_decls.h"
#include "hit_shapes_decls.h"
#include "thanatos.h"
#include "enums/act_g_mutant.h"

/* The G mutant as this file reads it: four bytes the shared types do not name yet. */
typedef struct {
    u8 thing[0xCCA];
    u8 far;                  /* 0xCCA: the stored place is far away */
    u8 padCCB[0xD23 - 0xCCB];
    u8 pattern;              /* 0xD23 */
    u8 patternStep;          /* 0xD24 */
    u8 padD25[0xD27 - 0xD25];
    u8 hurtMotion;           /* 0xD27: which of the eight flinches comes next */
} HurtGMutant;

/* Data and functions from other files. */
extern Thing *gGMutantAttacker; /* who hit it */

u8 Nav_NeighbourToward(f32 *out, f32 *pos, s8 from, s32 limit, s8 group, s16 ang);

/* Hands back the number it is given. It changes nothing in the game.

   Why it is here: GMutant_GlideToSentPose divides the turn by the glide's length through it, so the rebuilt game reads
   the two numbers in the same order as the original and matches it byte for byte. The game plays the same.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
static inline s16 Identity_S16(s16 v) {
    return v;
}

/* Action 3, step 0: the G mutant flinches from a hit with one of eight animations, taken in turn from the list for the
   side it was hit on, then chooses its next action.

   When the game runs it: once a frame in that step; you see it flinch. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void GMutant_Flinch(Thing *t) {
    HurtGMutant *g = (HurtGMutant *)t;
    s32 motion;

    switch (t->act[2]) {
    case 0xFF:
        g->hurtMotion++;
        g->hurtMotion &= 7;
        t->tellOthers = 0x11; /* message 0x11 to the other players' machines */
    /* falls through into step 0 */
    case 0:
        /* Piece 0: who hit it, the hit's effect, and the flinch for the side (hitWhere 1 one side, else the other). */
        gGMutantAttacker = Enemy_FindAttacker(t);
        t->attacker = gGMutantAttacker;
        GMutant_RunHitEffect(t);
        t->act[2] = 1;
        if (t->hitWhere == 1) {
            motion = gGMutantFlinchMotionsSide1[g->hurtMotion];
        } else {
            motion = gGMutantFlinchMotionsSide2[g->hurtMotion];
        }
        GMutant_SetMotion(t, motion, 0, 0.0f, 0.0f);
        return;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GMutant_ChooseNext(t);
        }
        break;
    }
}

/* Action 3, step 1: a harder hit. The G mutant plays one of its two harder-hit animations (0xF or 0x10), by the side
   it was hit on, then chooses its next action. You see it reel.

   When the game runs it: once a frame in that step. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void GMutant_HurtHard(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x11; /* message 0x11 to the other players' machines */
    /* falls through into step 0 */
    case 0:
        gGMutantAttacker = Enemy_FindAttacker(t);
        t->attacker = gGMutantAttacker;
        GMutant_RunHitEffect(t);
        t->act[2] = 1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
        }
        if (t->hitWhere == 1) {
            GMutant_SetMotion(t, 0xF, 0, 0.0f, 0.0f);
        } else {
            GMutant_SetMotion(t, 0x10, 0, 0.0f, 0.0f);
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GMutant_ChooseNext(t);
        }
        break;
    }
}

/* Starts action 5, following its target, at the next move of its follow pattern (four patterns of moves in a table).
   At the end of a pattern (the move number 0xFF, 255) one of the four is picked at random. It also gets a random wait
   of 3 to 10 seconds (picked from a table of waits) and the next route point the way it faces.

   @bug (in the original game): the test is the wrong way round, so the pattern goes back to its first move every time.

   When the game runs it: when it sees a target, and when a follow move ends. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void GMutant_StartFollowPattern(Thing *t) {
    HurtGMutant *g = (HurtGMutant *)t;

    t->act[0] = G_MUTANT_ACT_FOLLOW_TARGET;
    t->act[1] = D_006E0730[g->pattern][g->patternStep];
    t->act[2] = 0xFF; /* 0xFF: the step starts fresh */
    t->act[3] = 0;
    if (t->act[1] == 0xFF) {
        g->pattern = random_number(1) & 3;
        g->patternStep = 0;
        t->act[1] = D_006E0730[g->pattern][0];
    }
    g->patternStep++;
    /* @bug: the test is the wrong way round: a step below 6 goes back to 0, so a pattern is not played through. */
    if (g->patternStep < 6) {
        g->patternStep = 0;
    }
    *(u16 *)t->unkC = D_0070BF30[random_number(1) & 7]; /* the wait, in its second timer */
    t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, (s8)t->node, 0, (s8)t->unkB9D, t->rot[1]);
}

/* Action 6: the G mutant glides for 20 frames (two thirds of a second) to the place and heading another player's
   machine sent (animation 3 when it is far, else animation 2), then goes back to the step and timers it had.

   When the game runs it: online, once a frame while it glides (action 6); you see it slide into place. In: t, the G
   mutant. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void GMutant_GlideToSentPose(Thing *t) {
    u8 step;
    s16 n;

    t->moveFlags = 5; /* for this frame: walls do not stop it (1) and nothing can hit it (4) */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    step = t->act[2];
    switch (step) {
    /* Piece 0: split the move and the turn into 20 equal parts, and start the animation. */
    case 0:
        t->act[2] = step + 1;
        t->slideTime = 20;
        t->slideStep[0] = t->slideStep[0] / (f32)t->slideTime;
        t->slideStep[1] = t->slideStep[1] / (f32)t->slideTime;
        t->slideStep[2] = t->slideStep[2] / (f32)t->slideTime;
        t->slideTurn = t->slideTurn / Identity_S16(t->slideTime);
        if (((HurtGMutant *)t)->far != 0) {
            GMutant_SetMotion(t, 3, 0, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        } else {
            GMutant_SetMotion(t, 2, 0, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
        break;
    /* Piece 1: one part of the move and the turn each frame; on the last frame, stand exactly on the sent place and go
       back to the saved step and timers. */
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->slideStep, t->pos);
        t->rot[1] = t->rot[1] + t->slideTurn;
        n = t->slideTime - 1;
        t->slideTime = n;
        if (n <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            *(s16 *)t->unkC = t->slideTimer0;
            t->timer1 = t->slideTimer1;
        }
        break;
    }
}
