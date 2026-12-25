/* FILE 2 ONLY | game > enemies > g mutant > g_mutant_f2.c */
/* The G mutant (enemy type 29), File 2: its strike steps, its hurt action and stagger, following its target, moving by
   its animation, telling the other players' machines, and the glide test. File 1 has the same steps in g_mutant_f1.c
   and g_mutant_stagger_and_follow_f1.c.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "vu0.h"
#include "enemy_update.h"
#include "g_mutant.h"
#include "caterpillar.h"
#include "g_mutant_health.h"
#include "game_enemies_g_mutant_decls.h"
#include "enemy_splash.h"
#include "enums/act_g_mutant.h"

/* G-Mutant's own fields, and those thing.h has in another place for File 2. */
typedef struct {
    u8 thing[0xC0];
    f32 vel[3];              /* 0xC0: how far it moved this frame */
    u8 padCC[0x1E8 - 0xCC];
    f32 unk1E8;              /* 0x1E8: the length of its motion */
    u8 pad1EC[0xC60 - 0x1EC];
    f32 route[3];            /* 0xC60: enemy.h's goalPos */
    u8 padC6C[0xD32 - 0xC6C];
    u8 hitSide;              /* 0xD32: the side it was hit on */
    u8 padD33[0xD3F - 0xD33];
    u8 hurtMotion;           /* 0xD3F: which of the eight motions comes next */
    u8 padD40[0xD43 - 0xD40];
    u8 hidden;               /* 0xD43: its target was hidden last frame */
} GGMutant;

extern Thing *gGMutantAttacker;
extern Thing *gGMutantTarget; /* its target */
extern Thing *gGMutantAttacker; /* who hit it */

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
s8 Nav_NextPoint(f32 *out, f32 *to, f32 *from);
u8 Enemy_IsPlayerHidden(Thing *t, s8 kind);
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed); /* > 0: the motion has ended */

/* Hands back the number it is given. It changes nothing in the game.

   Why it is here: Enemy_MoveByMotion passes the up-and-down and forward position through it, so the rebuilt game adds
   the move in the same order as the original and matches it byte for byte. The game plays the same.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline f32 Identity_F32(f32 v) {
    return v;
}

/* Action 1, step 5: the G mutant strikes while it walks. It walks on along its route until the moment its animation
   allows a change (GMutant_GetStaggerBlendFrames), then strikes (animation 8, its body able to hurt). When the strike
   ends, it takes the next move of its pattern, or chooses its next action.

   When the game runs it: once a frame in that step; you see it lash out as it walks. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void GMutant_MoveStep5(Thing *t) {
    u32 n;

    switch (t->act[3]) {
    case 0:
        n = GMutant_GetStaggerBlendFrames(t) & 0xFF;
        if (n != 0) {
            t->act[3]++;
            t->parts[33] = 0;
            GMutant_SetMotion(t, 8, 0, 0.0f, (f32)n);
        }
        break;
    case 1:
        if (!(t->layers[0].frame < ((GGMutant *)t)->unk1E8)) {
            t->parts[33] |= 1;
            if (t->act[0] == G_MUTANT_ACT_MOVE) {
                GMutant_StartNextPatternStep(t);
                return;
            }
            GMutant_ChooseNext(t);
            return;
        }
        break;
    }
    *(s16 *)t->unkC = 0x7FFF;
    GMutant_WalkAlongRoute(t);
}

/* Action 2, step 1: the G mutant strikes at its target (animation 8, its body able to hurt), then takes the next move
   of its pattern or chooses its next action. At a fresh start (piece 0xFF) it first takes the route point towards the
   target and tells the other players' machines (message 65, 0x41); the last piece (0xFF, 255) is the fresh start.

   When the game runs it: once a frame in that step. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void GMutant_AttackStrike(Thing *t) {
    DrawObjFull *target = t->target;

    switch (t->act[2]) {
    case 0xFF:
        t->nextNode = Nav_NeighbourToward(target->pos, t->pos, t->node, 0, t->unkB9D, t->rot[1]);
        t->tellOthers = 0x41;
    /* falls through into step 0 */
    case 0:
        t->act[2] = 1;
        t->parts[33] = 0;
        GMutant_SetMotion(t, 8, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, D_0023BF20) > 0) {
            t->parts[33] |= 1;
            if (t->act[0] == G_MUTANT_ACT_MOVE) {
                GMutant_StartNextPatternStep(t);
            } else {
                GMutant_ChooseNext(t);
            }
        }
        break;
    }
}

/* Action 3, hurt: its body does not hurt, its enemy set is marked as hurt for this frame (a mark kept beside the set's
   dead mark, cleared every frame before the enemy runs), the one who hit it is kept where the G mutant's other steps
   read it (gGMutantAttacker), and the step it is in runs.

   When the game runs it: once a frame while it is hurt (action 3); you see it react to the hit. In: t, the G mutant.
   Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void GMutant_Hurt(Thing *t) {
    t->parts[33] |= 1;
    gEnemySets[t->set].dead |= 0x10;
    gGMutantAttacker = t->attacker;
    jtbl_00721290[t->act[1]](t);
}

/* Action 3, step 4: the G mutant is held back by hits. It plays one of eight stagger animations, taken in turn from the
   list for the side it was hit on, until its wait (its third timer) is over; then it recovers (animation 0x15 or 0x16,
   by the side) and chooses its next action.

   When the game runs it: once a frame in that step. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void GMutant_Stagger(Thing *t) {
    GGMutant *g = (GGMutant *)t;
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
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
        }
        if (g->hitSide == 1) {
            motion = D_0023ACE8[g->hurtMotion];
        } else {
            motion = D_0023ACF0[g->hurtMotion];
        }
        GMutant_SetMotion(t, motion, 0, 0.0f, 0.0f);
        break;
    case 1:
        D_0023BF2C = Actor_AdvanceMotionTracks(t, 1.0f);
        if (--*(s16 *)t->unk10 <= 0) {
            t->act[2]++; /* on to the next piece */
            motion = 0x16;
            if (g->hitSide == 1) {
                motion = 0x15;
            }
            GMutant_SetMotion(t, motion, 0, 0.0f, 7.0f);
        }
        break;
    default:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            GMutant_ChooseNext(t);
        }
        break;
    }
}

/* Action 5, following: where it walks to, then the step it is in. When it can see its target, it walks straight at them
   (its goal takes the target's place). While the target is hidden from it, it goes from route point to route point
   towards them: it takes the next point when within 40 game units of the last one, or after 600 frames (20 seconds).

   When the game runs it: once a frame while it follows someone (action 5); you see it come after you. In: t, the G
   mutant. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void GMutant_FollowTarget(Thing *t) {
    GGMutant *g = (GGMutant *)t;

    if (t->target != NULL) {
        if (Enemy_IsPlayerHidden(t, gGMutantTarget->kind)) {
            if (g->hidden != 0) {
                if (--*(s16 *)t->unk10 <= 0) {
                    t->targetDist = 0.0f;
                }
            } else {
                t->targetDist = 0.0f;
            }
            if (t->targetDist <= 40.0f) {
                t->node = t->nextNode;
                t->nextNode = Nav_NextPoint(g->route, gGMutantTarget->pos, t->pos);
                *(s16 *)t->unk10 = 600;
            }
            g->hidden = 1;
            D_006E0570[t->act[1]](t);
            return;
        }
        g->hidden = 0;
        g->route[0] = gGMutantTarget->pos[0];
        g->route[2] = gGMutantTarget->pos[2];
    }
    D_006E0570[t->act[1]](t);
}

/* Action 5, step 2: as GMutant_MoveStep5, while it follows its target: it chases along its route until it may change
   animation, then strikes (animation 8). When the strike has ended and its wait is over, it takes the next move of its
   follow pattern (its wait was 3 to 10 seconds).

   When the game runs it: once a frame in that step; you see it lash out as it follows you. In: t, the G mutant. Out:
   nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void GMutant_FollowStep2(Thing *t) {
    u32 n;

    switch (t->act[3]) {
    case 0xFF:
    /* falls through into step 0 */
    case 0:
        n = GMutant_GetStaggerBlendFrames(t) & 0xFF;
        if (n != 0) {
            t->act[3]++;
            t->parts[33] = 0;
            GMutant_SetMotion(t, 8, 0, 0.0f, (f32)n);
        }
        break;
    case 1:
        if (--*(s16 *)t->unkC <= 0 && !(t->layers[0].frame < ((GGMutant *)t)->unk1E8)) {
            GMutant_StartFollowPattern(t);
        }
        break;
    }
    GMutant_ChaseAlongRoute(t);
}

/* Moves an enemy by the distance its animation moves it this frame, turned the way it faces and stretched by its size
   (unless its "unscaled" move mark, mark 8, says to keep the animation's own distance), times its speed factor. In
   action 3, step 5 only its heading turns the move. The Queen Leech, Neptune and the caterpillar use it too.

   When the game runs it: once a frame, from those enemies' updates. In: t, the enemy. Out: nothing; pos changes.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_MoveByMotion(Thing *t) {
    GGMutant *g = (GGMutant *)t;
    f32 m[16];
    f32 s[16];
    f32 py;
    f32 pz;

    flmatInit(m);
    if (t->act[0] == G_MUTANT_ACT_HURT && t->act[1] == 5) {
        Mtx_SetAngles(0, t->rot[1], 0, (Mat44 *)m);
    } else {
        Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
    }
    if (!(t->moveFlags & 8)) {
        flmatMakeScale(s, t->scale[0], 1.0f, t->scale[2]);
        flmatMul33_2(m, s);
    }
    t->moveFlags &= ~8;
    flvecApplyMat33(g->vel, t->rootMove, m);
    g->vel[0] *= t->moveScale;
    g->vel[1] *= t->moveScale;
    g->vel[2] *= t->moveScale;
    t->pos[0] += g->vel[0];
    py = Identity_F32(t->pos[1]);
    t->pos[1] = py + g->vel[1];
    pz = Identity_F32(t->pos[2]);
    t->pos[2] = pz + g->vel[2];
}

/* Online, sends the message the G mutant noted this frame (the message number its steps set, such as 65 for a strike)
   to the other players' machines.

   When the game runs it: not known yet (no caller in the C code so far). In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void GMutant_SendAction(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        Enemy_SendChangedMessage(t, t->tellOthers);
    }
}

/* Tells whether the G mutant should glide to the place another machine sent: yes when the place is less than 500 game
   units away (it also notes whether the place is far, more than 200 units, which picks the glide's animation). But the
   first test, GMutant_GlideTestReturnsZero, always says no, so in File 2 it never glides and the rest never runs.

   When the game runs it: not known yet (no caller in the C code so far). In: t, the G mutant. Out: 1 glide, 0 not.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 GMutant_CanGlideToSentPose(SavedTargetThing *t) {
    f32 len;

    if (GMutant_GlideTestReturnsZero() != 0) {
        Vec3_Sub(t->toTarget, t->savedPos, t->pos);
        len = flvecCalcLength(t->toTarget);
        t->turnError = t->savedYaw - t->yaw;
        if (!(len < 500.0f)) {
            return 0;
        }
        if (len <= 200.0f) {
            t->farBand = 0;
        } else {
            t->farBand = 1;
        }
        return 1;
    }
    return 0;
}

/* The test that would let the G mutant glide to a place another machine sent. It always answers 0, so in File 2 it
   never glides that way. GMutant_CanGlideToSentPose asks it first.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 GMutant_GlideTestReturnsZero(void) {
    return 0;
}

/* Starts action 6, the glide to the place another machine sent. When the game runs it: from the list of glide starts by
   enemy type (enemy_handlers_f2.c).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void GMutant_StartGlide(Thing *t) {
    t->act[0] = G_MUTANT_ACT_GLIDE_TO_SENT_POSE;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}
