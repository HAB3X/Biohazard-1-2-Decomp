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

/* One of the scissortail's idle steps: you see it stand and play an idle animation (the motion number the step was
   started with, kept in act[3]: its variant), once when act[3] is not 0, else for the number of plays its step timer
   (timer1) gives; then it picks another idle. When someone holds at least 250 interest (a score that builds while it
   senses them; 4000 is strong) it reacts to them. A hidden scissortail (unkC37 set) stays undrawn. Pieces 10 and 11
   first play its getting-ready motion (6, Scissortail_PlayMotion6).
   Runs every frame it is in action 1 (Scissortail_RunMoveAction), steps 0 and 12 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_PlayMotionLoops(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->unkC37 == 0) { /* unkC37: 1 while it hides */
            t->visible = 1; /* drawn */
        }
        Scissortail_StartMotion(t, t->act[3]);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (t->act[3] != 0) {
            t->timer1 = 1;
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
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

/* One of the scissortail's idle steps: you see it turn on the spot (act[3], the step's variant, set: motion 0x11 and
   one way; else motion 0x10 and the other way) at 0xB6 a 60th of a second (0x10000 is a full turn: about 1 degree),
   times gFrameStep, until its time (timer1) runs out; then it picks another idle. Someone with at least 250 interest
   makes it react to them.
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(t);
        break;
    }
}

/* The scissortail holds still facing its target, playing the motion kept in act[3] (the step's variant). With no such
   motion (0) it holds until its time (timer1) runs out or the target is more than a quarter turn (0x4000, 90
   degrees) off to the side; with one, it plays that motion once (piece 2). Then it reacts to its target again.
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Scissortail_ReactToTarget(t);
        }
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(t);
        break;
    }
}

/* The scissortail turns on the spot toward its target (motion 0x10 to one side, 0x11 to the other), at most 0xB6 a 60th
   of a second (about 1 degree), times gFrameStep, until the target is within 0x800 (about 11 degrees) of straight
   ahead or its time runs out; then it starts the step kept in act[3] (the move it turned for).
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(t);
        break;
    }
}

/* The scissortail goes into hiding: you see it sink out of sight (motion 0x2F) and nothing can hit it. Its hiding mark
   (unkC37) goes on, it forgets its targets, and timer3 is set to 600 60ths of a second (10 seconds): the time before
   it may come out (Scissortail_MaybeHide reads it). When the motion ends it walks its route (action 1, step 2) while
   hidden. Piece 2 plays its getting-ready motion (6) and piece 3 starts the step again.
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
        t->unkC37 = 1; /* hiding */
        Scissortail_StartMotion(t, 0x2F);
        t->timer3 = 600 / gFrameStep; /* 10 seconds */
        Enemy_ForgetTargets(t);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Scissortail_SetAction(t, 1, 2);
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, 6);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    case 0xA:
        t->act[2] = 0;
        break;
    }
}

/* The scissortail comes out of hiding: you see it rise (motion 0x2E) from 150 game units below the height of its floor
   (kept at 0xD28; File 2 0xD40), with its health full again. Its hiding mark (unkC37) goes off and timer3 is set to 10
   seconds again (600 60ths). When the motion ends it starts an idle step.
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
        t->unkC37 = 0; /* not hiding */
        t->visible = 1; /* drawn */
        t->pos[1] = FIELD(t, f32, VER(0xD28, 0xD40)) - 150.0f;
        t->hp = t->maxHp;
        Scissortail_StartMotion(t, 0x2E);
        t->timer3 = 600 / gFrameStep;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Scissortail_StartIdle(t);
        }
        break;
    case 0xA:
        t->act[2] = 0;
        break;
    }
}

/* The scissortail hits the ground after a fall: you see it land (motion 0x25). After the knock-off motions (0x23 and
   0x24) it is first turned by 0xE39 (about 20 degrees) the way it fell. It lies for its time (timer1), then gets up
   (step 1), or falls dead (step 2) with no health left. When its time is already below 0 as it lands, it falls dead
   (step 2) as soon as the motion ends, whatever its health.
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Scissortail_SetAction(t, 4, 2);
        }
        break;
    }
}

/* The scissortail gets back up (motion 0x28): its health is made full again if it had run out, its knock-down count
   goes back to 0, its enemy set's get-up timer stops (0xFF) and the set is no longer marked dead. When the motion
   ends: with no health it lands again (step 0); otherwise Scissortail_MaybeHide sends it into hiding (action 1, step
   13) or has it react to its target.
   Runs every frame it is in action 4 (Scissortail_RunDownAction), step 1 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_GetUp(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, 0x28);
        gEnemySetTimer[t->set] = 0xFF; /* its set's get-up timer off */
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp <= 0) {
                Scissortail_SetAction(t, 4, 0);
            } else {
                Scissortail_MaybeHide(t);
            }
        }
        break;
    }
}

/* The scissortail falls dead: you see it collapse (motion 0x26); nothing can hit or aim at it. Then a scissortail
   whose enemy set comes back elsewhere later (the set's respawn mark 1) fades away (step 4); any other lies there
   until it may get up (step 3).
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (gEnemySets[t->set].respawn == 1) {
                Scissortail_SetAction(t, 4, 4);
            } else {
                Scissortail_SetAction(t, 4, 3);
            }
        }
        break;
    }
}

/* The scissortail lies on the ground (motion 0x27), forgetting its targets; nothing can hit or aim at it. It lies for
   its time (timer1) and gets up (step 1). With a time below 0 it is dead: its enemy set's get-up timer is started
   (Enemy_StartReactionTimer) and it lies until that timer has run out (gEnemySetTimer back to 0xFF, "off"), then gets
   up. Piece 5 starts it lying dead without the first piece.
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        if (gEnemySetTimer[t->set] == 0xFF) {
            Scissortail_SetAction(t, 4, 1);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        t->act[2] = 2;
        Scissortail_StartMotion(t, 0x27);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    }
}

/* Action 5 (coming back), step 1: the scissortail waits unseen until it finds a target (Scissortail_FindTarget). Then
   you see it appear (motion 0x2A); it is no longer hidden (hidden step 0), and it snaps onto its surface (action 1,
   step 16, Scissortail_SnapToSurfaceAndPlayMotion8). Online, message 7 (its actions, timers, place and wall) and
   message 0x32 (its hidden step) tell the other players.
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
        /* No longer hidden: hidden step 0 in its own byte (0xC2B; File 2 0xC48) and in its enemy set. */
        FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
        gEnemySets[t->set].hiddenStep = 0;
        Enemy_SendChangedMessage(t, 0x32);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Scissortail_SetAction(t, 1, 0x10);
        }
        break;
    }
}

/* Action 5 (coming back), step 2: the scissortail lies in wait (motion 0x2B) until it finds a target, then gets up
   (motion 0x1A, from its animation frame 156: Scissortail_StartMotion starts motion 0x1A at the frame kept in
   unkC40) and reacts to someone with at least 250 interest, or starts an idle step.
   Pieces: 0 shows it and starts motion 0x2B again every frame; it does not move on by itself (what puts this step at
   piece 1 is not found in this file); 1 waits for a target, playing the motion; 2 no longer hidden (message 0x32
   online), the getting-up motion; 3 when it ends, react or idle.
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
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (Enemy_PickTarget(t, 0xFA)) {
                Scissortail_ReactToTarget(t);
            } else {
                Scissortail_StartIdle(t);
            }
        }
        break;
    }
}

/* Action 5 (coming back), step 3: the scissortail waits unseen until it finds a target, then you see it rise (motion
   0x2D) from 150 game units below its floor's height (kept at 0xD28; File 2 0xD40), no longer hidden. When the motion
   ends it reacts to someone with at least 250 interest, or starts an idle step.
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (Enemy_PickTarget(t, 0xFA)) {
                Scissortail_ReactToTarget(t);
            } else {
                Scissortail_StartIdle(t);
            }
        }
        break;
    }
}

/* Action 5 (coming back), step 5: the scissortail waits unseen until it finds a target, then you see it appear and
   crawl (its walking motion, 8) for 300 60ths of a second (5 seconds), no longer hidden. Then it reacts to someone
   with at least 250 interest, or starts an idle step.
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
        t->timer1 = 300 / gFrameStep; /* 5 seconds */
        /* No longer hidden (hidden step 0, its own byte and its set); online, message 0x32 sends it. */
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Starts the first animation of a scissortail the room has just placed, so you see it in the right pose: lying (0x27)
   when it starts down (action 4); waiting to pounce (0x29, step 0) or lying in wait (0x2B, step 2) when it starts
   coming back (action 5), else standing (0); otherwise the motion its starting step names in act[3].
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
        /* Code note: the byte is widened as a signed number first, as the original does, so the rebuilt code is the
           same (match: the original sign-extends the byte before the call). */
        Enemy_StartMotion(t, (s16)(s32)t->act[3], 0.0f, 0.0f);
    }
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Returns the direction (0x10000 a full turn) from the scissortail to a point, so it can turn toward a target or a
   point it walks to. On the floor (alignMode 0, its posture) it is the plain direction; on a wall (alignMode 1) the
   game first turns the point round as if the wall were the floor (by the turn from the wall's out direction, at
   0xD00, to straight up, D_006DE7E0: 0, 1, 0), so "ahead" follows the wall.
   Called by Scissortail_ChooseTargetAction, Scissortail_ChooseTargetActionF2, Scissortail_GoToProbePoint and 2 others.
   Name: worked out from what it does (an early name, still in lower case).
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
