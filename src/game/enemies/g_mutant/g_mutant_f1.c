/* FILE 1 ONLY | game > enemies > g mutant > g_mutant_f1.c */
/* The G mutant (enemy type 29), File 1: its strike steps, its hurt action, moving by its animation, telling the other
   players' machines, and the start of its glide.

   Its actions: 1 moving (by patterns of moves), 2 attacking, 3 hurt, 4 dead, 5 following its target along the route, 6
   gliding to the place another machine sent.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_update.h"
#include "g_mutant.h"
#include "caterpillar.h"
#include "game_enemies_g_mutant_decls.h"
#include "room_variant_step.h"
#include "enums/act_g_mutant.h"

/* The G mutant as this file reads it: two fields the shared types do not name yet. */
typedef struct {
    u8 thing[0xC0];
    f32 vel[3];              /* 0xC0: how far it moved this frame */
    u8 padCC[0x1E8 - 0xCC];
    f32 unk1E8;              /* 0x1E8: the length of its motion */
} GMutant;

/* Data and functions from other files. */
extern Thing *gGMutantAttacker; /* who hit it */

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed); /* > 0: the motion has ended */

/* Hands back the number it is given. It changes nothing in the game.

   Why it is here: Enemy_MoveByMotion passes the up-and-down and forward position through it, so the rebuilt game adds
   the move in the same order as the original and matches it byte for byte. The game plays the same.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
static inline f32 Identity_F32(f32 v) {
    return v;
}

/* Action 1, step 5: the G mutant strikes while it walks. It walks on along its route until the moment its animation
   allows a change (GMutant_GetStaggerBlendFrames), then strikes (animation 8, its body able to hurt). When the strike
   ends, it takes the next move of its pattern, or chooses its next action.

   When the game runs it: once a frame in that step; you see it lash out as it walks. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void GMutant_MoveStep5(Thing *t) {
    u32 n;

    /* act[3] holds this step's own piece: 0 wait for the moment to strike, 1 strike. */
    switch (t->act[3]) {
    case 0:
        n = GMutant_GetStaggerBlendFrames(t) & 0xFF;
        if (n != 0) {
            t->act[3]++;
            t->parts[33] = 0; /* its body can hurt now */
            GMutant_SetMotion(t, 8, 0, 0.0f, (f32)n);
        }
        break;
    case 1:
        if (!(t->layers[0].frame < ((GMutant *)t)->unk1E8)) {
            t->parts[33] |= 1; /* its body stops hurting */
            if (t->act[0] == G_MUTANT_ACT_MOVE) {
                GMutant_StartNextPatternStep(t);
                return;
            }
            GMutant_ChooseNext(t);
            return;
        }
        break;
    }
    *(s16 *)t->unkC = 0x7FFF; /* its pattern wait to the most (32767) every frame, so the walk never ends the move */
    GMutant_WalkAlongRoute(t); /* it walks on along its route all the while */
}

/* Action 2, step 1: the G mutant strikes at its target (animation 8, its body able to hurt), then takes the next move
   of its pattern or chooses its next action. At a fresh start (piece 0xFF) it first takes the route point towards the
   target and tells the other players' machines (message 65, 0x41); the last piece (0xFF, 255) is the fresh start.

   When the game runs it: once a frame in that step. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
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

   Games: File 1 only.
   Versions: Japanese. */
void GMutant_Hurt(Thing *t) {
    t->parts[33] |= 1;
    gEnemySets[t->set].dead |= 0x10;
    gGMutantAttacker = t->attacker;
    jtbl_006E0530[t->act[1]](t);
}

/* Action 5, step 2: as GMutant_MoveStep5, while it follows its target: it chases along its route until it may change
   animation, then strikes (animation 8). When the strike has ended and its wait is over, it takes the next move of its
   follow pattern (its wait was 3 to 10 seconds).

   When the game runs it: once a frame in that step; you see it lash out as it follows you. In: t, the G mutant. Out:
   nothing.
   Name: worked out from what it does.

   Games: File 1 only.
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
        if (--*(s16 *)t->unkC <= 0 && !(t->layers[0].frame < ((GMutant *)t)->unk1E8)) {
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

   Games: File 1 only.
   Versions: Japanese. */
void Enemy_MoveByMotion(Thing *t) {
    GMutant *g = (GMutant *)t;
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

   Games: File 1 only.
   Versions: Japanese. */
void GMutant_SendAction(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        Enemy_SendChangedMessage(t, t->tellOthers);
    }
}

/* The test that would let the G mutant glide to a place another machine sent. It always answers 0, so in File 1 it
   never glides that way. GMutant_CanGlideToSentPose asks it first.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 GMutant_GlideTestReturnsZero(void) {
    return 0;
}

/* Starts action 6, the glide to the place another machine sent. When the game runs it: from the list of glide starts by
   enemy type (enemy_handlers_f1.c).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void GMutant_StartGlide(Thing *t) {
    t->act[0] = G_MUTANT_ACT_GLIDE_TO_SENT_POSE;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}
