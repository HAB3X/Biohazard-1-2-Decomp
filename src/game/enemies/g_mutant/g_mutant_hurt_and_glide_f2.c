/* FILE 2 ONLY | game > enemies > g mutant > g_mutant_hurt_and_glide_f2.c */
/* The G mutant (enemy type 29), File 2: its hurt steps, its two deaths, starting its follow pattern, and the glide to a
   place another machine sent. File 1 has the same steps in g_mutant_hurt_and_glide_f1.c, actions_f1.c and
   g_mutant_stagger_and_follow_f1.c.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "gamedecl.h"
#include "g_mutant.h"
#include "thanatos.h"
#include "game_enemies_g_mutant_decls.h"
#include "hit_shapes_decls.h"
#include "enums/act_g_mutant.h"

/* G-Mutant's own fields, and those thing.h does not have for File 2 or has in another place. */
typedef struct {
    u8 thing[0xB37];
    u8 hitSide;              /* 0xB37: the side it was hit on (File 1's unkB1F) */
    u8 padB38[0xC60 - 0xB38];
    u8 route[0xCBC - 0xC60]; /* 0xC60: enemy.h's goalPos */
    f32 goal[3];             /* 0xCBC: the stored place it glides to */
    f32 glide[3];            /* 0xCC8: how far it glides a frame */
    s16 glideFrames;         /* 0xCD4 */
    s16 goalYaw;             /* 0xCD6 */
    s16 glideYaw;            /* 0xCD8: how far it turns a frame */
    u8 goalAct[4];           /* 0xCDA: what it goes back to doing */
    s16 goalC;               /* 0xCDE */
    s16 goalE;               /* 0xCE0 */
    u8 far;                  /* 0xCE2: the stored place is far away */
    u8 padCE3[0xD32 - 0xCE3];
    u8 deathSide;            /* 0xD32: hitSide when it died */
    u8 padD33[0xD3B - 0xD33];
    u8 pattern;              /* 0xD3B */
    u8 patternStep;          /* 0xD3C */
    u8 padD3D[0xD3F - 0xD3D];
    u8 hurtMotion;           /* 0xD3F: which of the eight flinches comes next */
} HurtGlideGMutant;

extern Thing *gGMutantAttacker; /* who hit it */
extern EnemySet gEnemySets[];

void Actor_SetTrackRestartMarks(Thing *t);
u8 Nav_NeighbourToward(u8 *out, f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
void Player_CountHit(Thing *t);
s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed); /* > 0: the motion has ended */

/* Hands back the number it is given. It changes nothing in the game.

   Why it is here: GMutant_GlideToSentPose divides the turn by the glide's length through it, so the rebuilt game reads
   the two numbers in the same order as the original and matches it byte for byte. The game plays the same.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s16 Identity_S16(s16 v) {
    return v;
}

/* Action 3, step 0: the G mutant flinches from a hit with one of eight animations, taken in turn from the list for the
   side it was hit on, then chooses its next action.

   When the game runs it: once a frame in that step; you see it flinch. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void GMutant_Flinch(Thing *t) {
    HurtGlideGMutant *g = (HurtGlideGMutant *)t;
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
        if (g->hitSide == 1) {
            motion = gGMutantFlinchMotionsSide1[g->hurtMotion];
        } else {
            motion = gGMutantFlinchMotionsSide2[g->hurtMotion];
        }
        GMutant_SetMotion(t, motion, 0, 0.0f, 0.0f);
        Actor_ClearTrackRestartMarks(t);
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            GMutant_ChooseNext(t);
        }
        break;
    }
}

/* Action 3, step 1: a harder hit. The G mutant plays one of its two harder-hit animations (0xF or 0x10), by the side
   it was hit on, then chooses its next action. You see it reel.

   When the game runs it: once a frame in that step. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void GMutant_HurtHard(Thing *t) {
    HurtGlideGMutant *g = (HurtGlideGMutant *)t;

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
        if (g->hitSide == 1) {
            GMutant_SetMotion(t, 0xF, 0, 0.0f, 0.0f);
        } else {
            GMutant_SetMotion(t, 0x10, 0, 0.0f, 0.0f);
        }
        Actor_ClearTrackRestartMarks(t);
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            GMutant_ChooseNext(t);
        }
        break;
    }
}

/* Action 4, every step but 1: the G mutant dies. The player who killed it gets the kill counted, its health goes (here
   and in its enemy set), and it falls with one of its two death falls (animation 0x20 or 0x21), by the side it was hit
   on; then it lies there. You see it collapse.

   When the game runs it: once a frame while it is dying. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void GMutant_DieBySide(Thing *t) {
    HurtGlideGMutant *g = (HurtGlideGMutant *)t;

    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x46;
    /* falls through into step 0 */
    case 0:
        GMutant_RunHitEffect(t);
        Player_CountHit(gGMutantAttacker);
        t->act[2] = 1;
        t->hasGoal = 0;
        t->hp = -1;
        gEnemySets[t->set].hp = -1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
        }
        g->deathSide = g->hitSide;
        if (g->hitSide == 1) {
            GMutant_SetMotion(t, 0x20, 0, 0.0f, 0.0f);
        } else {
            GMutant_SetMotion(t, 0x21, 0, 0.0f, 0.0f);
        }
        Actor_ClearTrackRestartMarks(t);
        break;
    case 1:
        t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 4, step 1: the G mutant dies. As GMutant_DieBySide, but with the one death animation 0x13 whichever side it
   was hit on. You see it collapse.

   When the game runs it: once a frame in that step. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void GMutant_Die(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x46;
    /* falls through into step 0 */
    case 0:
        GMutant_RunHitEffect(t);
        Player_CountHit(gGMutantAttacker);
        t->act[2] = 1;
        t->hasGoal = 0;
        t->hp = -1;
        gEnemySets[t->set].hp = -1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
        }
        GMutant_SetMotion(t, 0x13, 0, 0.0f, 7.0f);
        break;
    default:
        t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Starts action 5, following its target, at the next move of its follow pattern (four patterns of moves in a table).
   At the end of a pattern (the move number 0xFF, 255) one of the four is picked at random. It also gets a random wait
   of 3 to 10 seconds (picked from a table of waits) and the next route point the way it faces.

   @bug (in the original game): the test is the wrong way round, so the pattern goes back to its first move every time.

   When the game runs it: when it sees a target, and when a follow move ends. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void GMutant_StartFollowPattern(Thing *t) {
    HurtGlideGMutant *g = (HurtGlideGMutant *)t;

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
    t->nextNode = Nav_NeighbourToward(g->route, t->pos, (s8)t->node, 0, (s8)t->unkB9D, t->rot[1]);
}

/* Action 6: the G mutant glides for 20 frames (two thirds of a second) to the place and heading another player's
   machine sent (animation 3 when it is far, else animation 2), then goes back to the step and timers it had.

   When the game runs it: online, once a frame while it glides (action 6); you see it slide into place. In: t, the G
   mutant. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void GMutant_GlideToSentPose(Thing *t) {
    HurtGlideGMutant *g = (HurtGlideGMutant *)t;
    s16 n;

    t->moveFlags = 5;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        g->glideFrames = 20;
        g->glide[0] = g->glide[0] / (f32)g->glideFrames;
        g->glide[1] = g->glide[1] / (f32)g->glideFrames;
        g->glide[2] = g->glide[2] / (f32)g->glideFrames;
        g->glideYaw = g->glideYaw / Identity_S16(g->glideFrames);
        if (g->far != 0) {
            GMutant_SetMotion(t, 3, 0, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        } else {
            GMutant_SetMotion(t, 2, 0, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, g->glide, t->pos);
        t->rot[1] = t->rot[1] + g->glideYaw;
        n = g->glideFrames - 1;
        g->glideFrames = n;
        if (n <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)g->goal;
            t->rot[1] = g->goalYaw;
            t->act[0] = g->goalAct[0];
            t->act[1] = g->goalAct[1];
            t->act[2] = g->goalAct[2];
            t->act[3] = g->goalAct[3];
            *(s16 *)t->unkC = g->goalC;
            t->timer1 = g->goalE;
        }
        break;
    }
}
