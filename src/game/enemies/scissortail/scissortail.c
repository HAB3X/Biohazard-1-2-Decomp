/* BOTH GAMES | game > enemies > scissortail > scissortail.c */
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
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "vu0.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "gamma_hunter.h"
#include "game_enemies_scissortail_decls.h"
#include "avatar_scene_f1_decls.h"

extern u8 gFrameStep;
extern EnemySet gEnemySets[];
void Scissortail_StartMotion(Thing *t, s32 motion);
void Scissortail_SetAction(Thing *t, s32 act, s32 step);
void Scissortail_StartIdle(Thing *t);
s32 Scissortail_FindTarget(Thing *t);
void Enemy_ForgetTargets(Thing *t);
void Scissortail_PlayMotion6(Thing *t);
void Scissortail_ReactToTarget(Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 a);
/* Written this way so it rebuilds the original exactly; the game plays the same. match: no prototype, as
   tick_spin_in_place leaves the range out. */
s32 Enemy_PickTarget();
s16 S16_ClampAbs(s16 v, s16 lim);

/* The members of an actor that object.h does not name yet: its alignment mode and alignment quaternion. */
typedef struct {
    u8 pad0[0x38];
    f32 pos[3];
    u8 pad44[VER(0xBA3, 0xBBB) - 0x44];
    u8 alignMode;
    u8 padBA4[VER(0xD00, 0xD18) - VER(0xBA4, 0xBBC)];
    f32 alignQuat[4];
} HeadingView;

void Quat_FromDirections(f32 *a, f32 *b, f32 *q);
void PointToPoint(f32 *out, f32 *a, f32 *b);

/* Idles with the motion kept in act[3] for a number of loops, unless a target comes within 250.
   Runs every frame it is in action 1 (Scissortail_RunMoveAction), steps 0 and 12 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_PlayMotionLoops(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->unkC37 == 0) {
            t->visible = 1; /* drawn */
        }
        Scissortail_StartMotion(t, t->act[3]);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (t->act[3] != 0) {
            t->timer1 = 1;
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                Scissortail_StartIdle(t);
            }
        } else {
            if (Enemy_PickTarget(t, 0xFA)) {
                Scissortail_ReactToTarget(t);
            }
        }
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(t);
        break;
    }
}

/* Turns at a fixed rate to the side act[3] gives until the timer ends or a target comes within 250.
   Runs every frame it is in action 1 (Scissortail_RunMoveAction), step 3 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_TurnInPlace(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->act[3] != 0) {
            t->turnStep = gFrameStep * 0xB6;
            Scissortail_StartMotion(t, 0x11);
        } else {
            t->turnStep = gFrameStep * -0xB6;
            Scissortail_StartMotion(t, 0x10);
        }
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (--t->timer1 < 0) {
            Scissortail_StartIdle(t);
        } else {
            if (Enemy_PickTarget(t, 0xFA)) {
                Scissortail_ReactToTarget(t);
            } else {
                t->rot[1] += t->turnStep;
            }
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(t);
        break;
    }
}

/* Holds the motion kept in act[3] and reacts again when the timer ends or the target is more than a quarter turn
   off.
   Where it sits: action 1 (Scissortail_RunMoveAction), step 4 in File 1, and row 4 of D_0071F680 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Scissortail_HoldThenReact(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, t->act[3]);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (t->act[3] != 0) {
            t->act[2] = 2;
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            Scissortail_ReactToTarget(t);
        } else {
            if (t->targetAngle > 0x4000 || t->targetAngle < -0x4000) {
                Scissortail_ReactToTarget(t);
            }
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Scissortail_ReactToTarget(t);
        }
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(t);
        break;
    }
}

/* Turns on the spot (motion 0x10 or 0x11 by the side) until it nearly faces its target or the timer ends, then the
   step kept in act[3].
   Where it sits: action 1 (Scissortail_RunMoveAction), step 8 in File 1, and row 8 of D_0071F680 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Scissortail_TurnToTarget(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->targetAngle < 0) {
            Scissortail_StartMotion(t, 0x10);
        } else {
            Scissortail_StartMotion(t, 0x11);
        }
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->turnStep = gFrameStep * 0xB6;
        break;
    case 1:
        if (--t->timer1 < 0 || (t->targetAngle < 0x800 && t->targetAngle > -0x800)) {
            Scissortail_SetAction(t, 1, t->act[3]);
        } else {
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnStep);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(t);
        break;
    }
}

/* Lies down with motion 0x2F, its 600 frame timer set, then goes to action 1 step 2; from piece 2 it plays motion
   6 and starts over.
   Runs every frame it is in action 1 (Scissortail_RunMoveAction), step 13 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_GoIntoHiding(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->unkC37 = 1;
        Scissortail_StartMotion(t, 0x2F);
        t->timer3 = 600 / gFrameStep;
        Enemy_ForgetTargets(t);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Scissortail_SetAction(t, 1, 2);
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, 6);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    case 0xA:
        t->act[2] = 0;
        break;
    }
}

/* Comes up from 150 below its floor height with full health and motion 0x2E, then picks the base state.
   Runs every frame it is in action 1 (Scissortail_RunMoveAction), step 14 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_ComeOutOfHiding(Thing *t) {
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->unkC37 = 0;
        t->visible = 1; /* drawn */
        t->pos[1] = FIELD(t, f32, VER(0xD28, 0xD40)) - 150.0f;
        t->hp = t->maxHp;
        Scissortail_StartMotion(t, 0x2E);
        t->timer3 = 600 / gFrameStep;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Scissortail_StartIdle(t);
        }
        break;
    case 0xA:
        t->act[2] = 0;
        break;
    }
}

/* Falls with motion 0x25 (turned by 0xE39 after motions 0x23 and 0x24), then goes to action 4, step 2 when dead and
   step 1 otherwise.
   Runs every frame it is in action 4 (Scissortail_RunDownAction), step 0 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_LandAfterFall(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->motion == 0x23 || t->motion == 0x24) {
            t->rot[1] += 0xE39;
        }
        Scissortail_StartMotion(t, 0x25);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (t->timer1 < 0) {
            t->act[2] = 2;
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            if (t->hp <= 0) {
                Scissortail_SetAction(t, 4, 2);
            } else {
                Scissortail_SetAction(t, 4, 1);
            }
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Scissortail_SetAction(t, 4, 2);
        }
        break;
    }
}

/* Gets up with motion 0x28, its health restored if it had run out, then flinches or falls again.
   Runs every frame it is in action 4 (Scissortail_RunDownAction), step 1 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_GetUp(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, 0x28);
        gEnemySetTimer[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                Scissortail_SetAction(t, 4, 0);
            } else {
                Scissortail_MaybeHide(t);
            }
        }
        break;
    }
}

/* Falls dead with motion 0x26, then goes on to step 4 or 3 of action 4 by its enemy set.
   Runs every frame it is in action 4 (Scissortail_RunDownAction), step 2 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_FallDead(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->hp = 0; /* no health left */
        Scissortail_StartMotion(t, 0x26);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (gEnemySets[t->set].respawn == 1) {
                Scissortail_SetAction(t, 4, 4);
            } else {
                Scissortail_SetAction(t, 4, 3);
            }
        }
        break;
    }
}

/* Lies down with motion 0x27 until the timer ends; with a timer below 0 it lies dead until its gEnemySetTimer entry is
   0xFF. Both lead to action 4 step 1.
   Runs every frame it is in action 4 (Scissortail_RunDownAction), step 3 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_LieUntilRespawn(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, 0x27);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Enemy_ForgetTargets(t);
        if (t->timer1 < 0) {
            Enemy_StartReactionTimer(t);
            t->act[2] = 2;
            t->hp = 0; /* no health left */
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            Scissortail_SetAction(t, 4, 1);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        if (gEnemySetTimer[t->set] == 0xFF) {
            Scissortail_SetAction(t, 4, 1);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        t->act[2] = 2;
        Scissortail_StartMotion(t, 0x27);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    }
}

/* Waits hidden until it gets a target, then appears with motion 0x2A, tells the others and starts action 1 step
   0x10.
   Runs every frame it is in action 5 (Scissortail_RunReturnAction), step 1 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_AppearWhenTargeted(Thing *t) {
    t->noFloor = 1; /* it is not put on the floor */
    t->moveFlags |= 8; /* for this frame: it moves as far as its animation does */
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        if (Scissortail_FindTarget(t)) {
            t->act[2]++; /* on to the next piece */
            Enemy_ForgetTargets(t);
            t->tellOthers = 7;
        }
        break;
    case 1:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Scissortail_StartMotion(t, 0x2A);
        FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
        gEnemySets[t->set].hiddenStep = 0;
        Enemy_SendChangedMessage(t, 0x32);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Scissortail_SetAction(t, 1, 0x10);
        }
        break;
    }
}

/* Holds motion 0x2B until it gets a target, then gets up with motion 0x1A from frame 156 and reacts to a target or
   picks the base state.
   Runs every frame it is in action 5 (Scissortail_RunReturnAction), step 2 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_GetUpWhenTargeted(Thing *t) {
    t->noFloor = 1; /* it is not put on the floor */
    t->moveFlags |= 8; /* for this frame: it moves as far as its animation does */
    switch (t->act[2]) {
    case 0:
        t->visible = 1; /* drawn */
        Scissortail_StartMotion(t, 0x2B);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Scissortail_FindTarget(t)) {
            t->act[2]++; /* on to the next piece */
            Enemy_ForgetTargets(t);
            t->tellOthers = 7;
        } else {
            Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
        gEnemySets[t->set].hiddenStep = 0;
        Enemy_SendChangedMessage(t, 0x32);
        FIELD(t, f32, VER(0xC40, 0xC5C)) = 156.0f;
        Scissortail_StartMotion(t, 0x1A);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (Enemy_PickTarget(t, 0xFA)) {
                Scissortail_ReactToTarget(t);
            } else {
                Scissortail_StartIdle(t);
            }
        }
        break;
    }
}

/* As Scissortail_AppearWhenTargeted, from 150 below its floor height with motion 0x2D; then it reacts to a target
   within 250 or picks the base state.
   Runs every frame it is in action 5 (Scissortail_RunReturnAction), step 3 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_RiseWhenTargeted(Thing *t) {
    t->noFloor = 1; /* it is not put on the floor */
    t->moveFlags |= 8; /* for this frame: it moves as far as its animation does */
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        if (Scissortail_FindTarget(t)) {
            t->act[2]++; /* on to the next piece */
            Enemy_ForgetTargets(t);
            t->tellOthers = 7;
        }
        break;
    case 1:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        t->pos[1] = FIELD(t, f32, VER(0xD28, 0xD40)) - 150.0f;
        Scissortail_StartMotion(t, 0x2D);
        FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
        gEnemySets[t->set].hiddenStep = 0;
        Enemy_SendChangedMessage(t, 0x32);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (Enemy_PickTarget(t, 0xFA)) {
                Scissortail_ReactToTarget(t);
            } else {
                Scissortail_StartIdle(t);
            }
        }
        break;
    }
}

/* Waits hidden until it gets a target, then holds motion 8 for 300 frames and reacts to a target within 250 or picks
   the base state.
   Runs every frame it is in action 5 (Scissortail_RunReturnAction), step 5 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_WaitHiddenThenHold(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        if (Scissortail_FindTarget(t)) {
            t->act[2]++; /* on to the next piece */
            Enemy_ForgetTargets(t);
            t->tellOthers = 7;
        }
        break;
    case 1:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Scissortail_StartMotion(t, 8);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->timer1 = 300 / gFrameStep;
        FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
        gEnemySets[t->set].hiddenStep = 0;
        Enemy_SendChangedMessage(t, 0x32);
        break;
    case 2:
        if (--t->timer1 < 0) {
            if (Enemy_PickTarget(t, 0xFA)) {
                Scissortail_ReactToTarget(t);
            } else {
                Scissortail_StartIdle(t);
            }
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Starts the motion that fits the current action: 0x27 in action 4, 0x29, 0x2B or 0 in action 5, otherwise the one
   kept in act[3].
   Called by Scissortail_Init.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_StartMotionForAction(Thing *t) {
    if (t->act[0] == 4) {
        Enemy_StartMotion(t, 0x27, 0.0f, 0.0f);
    } else if (t->act[0] == 5) {
        switch (t->act[1]) {
        case 0:
            Enemy_StartMotion(t, 0x29, 0.0f, 0.0f);
            break;
        case 2:
            Enemy_StartMotion(t, 0x2B, 0.0f, 0.0f);
            break;
        default:
            Enemy_StartMotion(t, 0, 0.0f, 0.0f);
            break;
        }
    } else {
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the original
           sign-extends the byte before the call. */
        Enemy_StartMotion(t, (s16)(s32)t->act[3], 0.0f, 0.0f);
    }
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Returns the heading from the actor to a point: in the world in alignment mode 0, or in the frame turned by the
   actor's alignment in mode 1.
   Called by Scissortail_ChooseTargetAction, Scissortail_ChooseTargetActionF2, Scissortail_GoToProbePoint and 2 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s16 heading_to_target_aligned(HeadingView *v, f32 *target) {
    Vec3 rel;
    Vec3 origin = {0};
    Vec3 up = D_006DE7E0;
    f32 m[16];
    f32 q[4];
    s16 r;

    switch (v->alignMode) {
    case 0:
        r = Geom_HeadingTo(v->pos, target);
        break;
    case 1:
        Quat_FromDirections(v->alignQuat, &up.x, q);
        flQuatCnv(q, m);
        PointToPoint(&rel.x, target, v->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = Geom_HeadingTo(&origin.x, &rel.x);
        break;
    }
    return r;
}
