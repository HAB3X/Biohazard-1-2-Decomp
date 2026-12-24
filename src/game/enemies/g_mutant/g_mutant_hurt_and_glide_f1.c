/* FILE 1 ONLY | game > enemies > g mutant > g_mutant_hurt_and_glide_f1.c */
/* The G-Mutant, File 1 only: its hurt steps (GMutant_Flinch, GMutant_HurtHard), choosing a following step, and the
   glide to a stored pose. */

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

/* G-Mutant's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xCCA];
    u8 far;                  /* 0xCCA: the stored place is far away */
    u8 padCCB[0xD23 - 0xCCB];
    u8 pattern;              /* 0xD23 */
    u8 patternStep;          /* 0xD24 */
    u8 padD25[0xD27 - 0xD25];
    u8 hurtMotion;           /* 0xD27: which of the eight flinches comes next */
} HurtGMutant;

extern Thing *gGMutantAttacker; /* who hit it */

u8 Nav_NeighbourToward(f32 *out, f32 *pos, s8 from, s32 limit, s8 group, s16 ang);

/* Returns its argument; it exists only so the compiler reads the divisor first, as the original does.
   File 1 only. */
/* match: reads the divisor first, as the original does */
static inline s16 Identity_S16(s16 v) {
    return v;
}

/* Action 3, step 0: flinches from a hit with one of eight motions, taken in turn from the table for the side it was
   hit on, then picks the next action.
   File 1 only. */
void GMutant_Flinch(Thing *t) {
    HurtGMutant *g = (HurtGMutant *)t;
    s32 motion;

    switch (t->act[2]) {
    case 0xFF:
        g->hurtMotion++;
        g->hurtMotion &= 7;
        t->tellOthers = 0x11;
    /* falls through into step 0 */
    case 0:
        gGMutantAttacker = Enemy_FindAttacker(t);
        t->attacker = gGMutantAttacker;
        GMutant_RunHitEffect(t);
        t->act[2] = 1;
        if (t->hitWhere == 1) {
            motion = D_0023ACD8[g->hurtMotion];
        } else {
            motion = D_0023ACE0[g->hurtMotion];
        }
        GMutant_SetMotion(t, motion, 0, 0.0f, 0.0f);
        return;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            GMutant_ChooseNext(t);
        }
        break;
    }
}

/* Action 3, step 1: a harder hit: plays motion 0xF or 0x10, by the side it was hit on, then picks the next action.
   File 1 only. */
void GMutant_HurtHard(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x11;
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            GMutant_ChooseNext(t);
        }
        break;
    }
}

/* Starts action 5 at the next step of its pattern (a new random pattern after the 0xFF that ends one), with a random
   wait and the next route point in the direction it faces.
   File 1 only. */
void GMutant_StartFollowPattern(Thing *t) {
    HurtGMutant *g = (HurtGMutant *)t;

    t->act[0] = G_MUTANT_ACT_FOLLOW_TARGET;
    t->act[1] = D_006E0730[g->pattern][g->patternStep];
    t->act[2] = 0xFF;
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
    *(u16 *)t->unkC = D_0070BF30[random_number(1) & 7];
    t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, (s8)t->node, 0, (s8)t->unkB9D, t->rot[1]);
}

/* Action 6: glides over 20 frames to the pose that was stored for it (motion 3 from far away, else motion 2), then
   goes back to what it was doing.
   File 1 only. */
void GMutant_GlideToSentPose(Thing *t) {
    u8 step;
    s16 n;

    t->moveFlags = 5;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    step = t->act[2];
    switch (step) {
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
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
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
