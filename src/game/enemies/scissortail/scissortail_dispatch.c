/* BOTH GAMES | game > enemies > scissortail > scissortail_dispatch.c */
/* Scissortail (type 36).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "talkcond.h"
#include "effect.h"
#include "zone.h"
#include "options.h"
#include "task.h"
#include "enemy.h"
#include "camera.h"
#include "collection_f2.h"
#include "enemy_update.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_scissortail_decls.h"
#include "regis_licker.h"
#include "motionm.h"
#include "enums/act_scissortail.h"

void Scissortail_CheckRoom12Gate(Thing *t);
void Scissortail_StartMotion(Thing *t, s32 motion);
void Scissortail_StartIdle(Thing *t);
void Scissortail_ReactToTarget(Thing *t);
void Scissortail_PlayMotion6(Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 a);
void Scissortail_ChooseAfterReaction(Thing *t);

void Enemy_ForgetTargets(Thing *t);

s32 Scissortail_FindTarget(Thing *t);
s32 Scissortail_ClingToWall(Thing *t);
void Scissortail_SetAction(Thing *t, s32 act, s32 step);
void Quat_AlignToAxis(f32 *q, f32 *v, s8 mode);

/* The direction an actor leans on its support. */
typedef struct {
    u8 pad0[VER(0xD00, 0xD18)];
    f32 lean[3];
} LeanView;

void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
s32 Grid_ShortenSegment(const f32 *from,
                                                                                           const f32 *to, f32 *hit,
                                                                                           f32 *normal, s32 mask, s32 b,
                                                                                           s32 *kind);

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

/* Updates the actor's contact, looks for a target in phases 4 to 8, shows it on its first frame, and runs the
   handler for its current phase.
   Runs every frame it is in action 1 in File 1.
   File 1: Steps: the 20 in D_006DE5E0 (step_tables_f1.c, numbered there).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_RunMoveAction(Thing *t) {
    if (t->unkC37 == 0) {
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x19);
        if (t->act[1] >= 4 && t->act[1] < 9) {
            Enemy_PickTarget(t, 0xFA);
        }
        Scissortail_CheckRoom12Gate(t);
    }
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    D_006DE5E0[t->act[1]](t);
}

/* Starts motion 7, then picks the actor's base state when the animation ends, or reacts to a target.
   Runs every frame it is in action 1 (Scissortail_RunMoveAction), step 1 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_PlayMotion7ThenIdle(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, 7);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Scissortail_StartIdle(t);
        } else if (Enemy_PickTarget(t, 0xFA) != 0) {
            Scissortail_ReactToTarget(t);
        }
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(t);
        break;
    }
}

/* On the first step shows the actor at full colour, then runs the handler for its sub-action from jtbl_006DE630.
   Where it sits: action 2 in File 1, and row 2 of D_0071F660 in File 2.
   Steps: None, listed at Scissortail_RunMoveAction above.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Scissortail_RunAttackAction(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DE630[t->act[1]](t);
}

/* NOT USED BY FILE 2: its own is in game/player/player_36_f2.c. */
/* While the actor has a target, plays attack motion 0x12 with its contact descriptor, then picks its response.
   Where it sits: action 2 (Scissortail_RunAttackAction), step 0 in File 1, and row 2 of D_0071F660, step 0 in File 2.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in player_36_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_AttackTarget(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++; /* on to the next piece */
            t->parts[33] &= 0xFE;
            Scissortail_StartMotion(t, 0x12);
            Sound_StartFromBank(t, 0x17, 1);
            break;
        case 1:
            if (Actor_AdvanceMotionTracks(t, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
                Scissortail_ReactToTarget(t);
            }
            break;
        }
    }
}

/* Sets bit 0x10 of the actor's set record, on the first step shows it at full colour, then runs the reaction handler
   for its sub-action.
   Runs every frame it is in action 3 in File 1.
   Steps: None, listed at Scissortail_RunMoveAction above.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_RunHurtAction(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DE640[t->act[1]](t);
}

/* Plays a reaction motion (0x1C + act[3]), then picks the next action by health.
   Runs every frame it is in action 3 (Scissortail_RunHurtAction), step 0 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, t->act[3] + 0x1C);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Scissortail_ChooseAfterReaction(t);
        }
        break;
    }
}

/* On the first step shows the actor at full colour and clears its alignment mode (0xBA3), then runs the recovery
   handler for its sub-action.
   Runs every frame it is in action 4 in File 1.
   Steps: None, listed at Scissortail_RunMoveAction above.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_RunDownAction(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->posture = 0;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DE660[t->act[1]](t);
}

/* Sets the actor's 0x301 flags, on the first step restores its full colour, then runs the handler for its sub-action
   from jtbl_006DE680.
   Runs every frame it is in action 5 in File 1.
   Steps: None, listed at Scissortail_RunMoveAction above.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_RunReturnAction(Thing *t) {
    t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x301;
    if (t->act[2] == 0) {
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DE680[t->act[1]](t);
}

/* Waits in motion 0x29 until the actor has a target and a surface ahead to attach to, then plays motion 0xA, tells the
   other consoles and moves to action 1, sub-action 2.
   Runs every frame it is in action 5 (Scissortail_RunReturnAction), step 0 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_WaitToPounce(Thing *t) {
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->visible = 1; /* drawn */
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, 0x29);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Scissortail_FindTarget(t) &&
            (s8)Scissortail_ClingToWall(t)) {
            t->act[2]++; /* on to the next piece */
            Enemy_ForgetTargets(t);
            t->tellOthers = 7;
        } else {
            Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        Scissortail_StartMotion(t, 0xA);
        t->unkC2B = 0;
        D_0071A05A[t->set * 0x60] = 0;
        Enemy_SendChangedMessage(t, 0x32);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->skipRootMotion = 1; /* its animation does not move it this frame */
            Scissortail_SetAction(t, 1, 2);
            t->act[2] = 1;
            Scissortail_StartMotion(t, 8);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            t->posture = 1;
            Quat_AlignToAxis(
                (f32 *)((u8 *)t + 0xD18), (f32 *)((u8 *)t + 0xD00), (s8)t->posture);
            memset(t->rootMove, 0, 0xC);
        }
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
        break;
    }
}

/* Sets the timers an enemy starts its action and step with: actions 1 and 2 by step, action 4 steps 0 and 3 (-1 when
   dead) and action 5 step 6 by the difficulty; then picks the motion variant.
   Called by Scissortail_Init, Scissortail_ReactToTarget, Scissortail_SetAction and 2 others.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 2:
        case 4:
        case 6:
        case 10:
        case 11:
            t->timer1 = (random_number(1) % 0xB4 + 0x78) / gFrameStep;
            break;
        case 3:
        case 5:
        case 7:
        case 8:
            t->timer1 = (random_number(1) % 0x3C + 0x3C) / gFrameStep;
            break;
        case 9:
            t->timer1 = (random_number(1) % 0x1E + 0x1E) / gFrameStep;
            break;
        case 17:
            t->timer1 = (random_number(1) % 0xB4 + 0x78) / gFrameStep;
            break;
        case 18:
            t->timer1 = (random_number(1) % 0x12C + 0x12C) / gFrameStep;
            break;
        }
        break;
    case SCISSORTAIL_ACT_RUN_ATTACK_ACTION:
        if (t->act[1] == 1 || t->act[1] == 2) {
            t->timer1 = (random_number(1) % 0x5A) / gFrameStep;
        }
        break;
    case 4:
        if (t->act[1] == 0 || t->act[1] == 3) {
            if (t->hp > 0) {
                t->timer1 = Enemy_RollWaitByDifficulty(
                    t, t->unkC2A);
            } else {
                t->timer1 = -1;
            }
        }
        break;
    case 5:
        if (t->act[1] == 6) {
            t->timer1 = Enemy_RollWaitByDifficulty(
                t, t->unkC2A);
        }
        break;
    }
    Scissortail_PickVariant(t);
}

/* Puts an actor on the surface under it: traces from its position along its support direction (100 game units sideways,
   1 up or down) and, when the hit surface is solid, moves the actor to the hit plus its support direction and makes
   that its previous position too.
   Called by Scissortail_FollowSurfaceEdge and Scissortail_StepSurfaceTurn.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void snap_actor_to_support(DrawObjFull *o) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    LeanView *v = (LeanView *)o;
    f32 end[3];

    end[0] = o->pos[0] - 100.0f * v->lean[0];
    end[1] = o->pos[1] - v->lean[1];
    end[2] = o->pos[2] - 100.0f * v->lean[2];
    if (Grid_ShortenSegment(
            o->pos, end, hit, normal, -1, 0, &kind) != 0) {
        if ((kind & 1) && (kind & 0x100000)) {
            Vec3_Add(o->pos, hit, v->lean);
            *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
        }
    }
}

/* Starts action 1, step 19 without saving where it starts.
   Held in row 36 of gEnemySlideStarts, which Enemy_StartSlideToSavedPose runs.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_StartAction1Step13(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x13);
}

/* Plays the sounds of the 65dcb0 actor's primary motions as their listed frames pass.
   Called by Enemy_RunMotionEvents.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x65:
        Enemy_PlaySoundAtFrame(0x46, t, 8, 2, speed);
        break;
    case 0x8C:
    case 0x96:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x50, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7A, t, 0, 2, speed);
        break;
    case 0x8D:
    case 0x97:
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        break;
    case 0x8E:
    case 0x8F:
    case 0x90:
    case 0x91:
    case 0x92:
    case 0x93:
    case 0x98:
    case 0x99:
    case 0x9A:
    case 0x9B:
    case 0x9C:
    case 0x9D:
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x66, t, 0, 2, speed);
        break;
    case 0x94:
    case 0x95:
    case 0x9E:
    case 0x9F:
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 2, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x30, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x50, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x84, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x98, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xAA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xBA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xCE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xDA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xFC, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x118, t, 0, 2, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x1E, t, 0x10, 0, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(0x48, t, 0x10, 0, speed);
        break;
    case 0xFA:
        Enemy_PlaySoundAtFrame(4, t, 0xA, 0, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(4, t, 4, 0, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x2E, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x62, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0xA0, t, 8, 2, speed);
        break;
    case 0x15F:
        Enemy_PlaySoundAtFrame(0, t, 0xE, 0, speed);
        break;
    case 0x160:
        Enemy_PlaySoundAtFrame(4, t, 2, 0, speed);
        break;
    case 0x163:
        Enemy_PlaySoundAtFrame(0x14, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0xA4, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, 0xC, 0, speed);
        break;
    }
}
