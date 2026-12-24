/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_actions_f1.c */
/* The mutant shark Neptune (enemy type 26), File 1: its frame and its actions.

   There are two kinds of shark (t->unk4). Kind 0 waits out of sight beside the pool and leaps across at a player on the
   walkway. The other kind swims a route round the pool and lunges at a player to bite. Actions (act[0]): 0 set up, 1
   move (wait or swim), 2 attack, 3 hurt, 4 die and float, 5 chase. act[1] is the step inside an action; act[2] and
   act[3] are the pieces inside a step. A piece number of 0xFF is "just started". Heights: up is positive here; the
   water's surface is at -1280 and the shark's deep position at -1380.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "neptune_shark.h"
#include "actord.h"
#include "actor_steps_f2.h"
#include "thanatos.h"
#include "game_enemies_neptune_shark_decls.h"
#include "game_enemies_neptune_shark_types.h"
#include "enemy_splash.h"
#include "gamma_hunter.h"
#include "capcom/lobby_a.h"

/* The two waits between attacks, in frames, in the shark's own part of its work area. */
typedef struct {
    u8 pad0[0xCE4];
    s16 cool0;
    s16 cool1;
} CoolView;
extern void (*D_006FC480[])(Thing *t);
extern void (*D_006FC4A0[])(Thing *t);
f32 Enemy_GetPlayerDistance(Thing *t, s8 p);
void Neptune_ForceDepth(u8 *o);
extern void (*jtbl_006FC4C0[])(Thing *t);
extern void (*jtbl_006FC4D0[])(Thing *t);
extern u8 gFrameStep;
void start_motion_and_activate_banks(f32 f, Thing *t, s32 a, s32 b, s32 c);
/* The first of those two waits again, under another name. */
typedef struct {
    u8 pad0[0xCE4];
    s16 wait;
} ActionsTimerView;
extern void (*D_0023B0A0[2])(Thing *);
extern void (*jtbl_006FC4E0[])(Thing *);

extern Vec4f **D_006F4CE8[];
void Enemy_ForgetTargets(Thing *t);

/* Runs the shark for one frame.

   What the player sees: the shark waits, swims, leaps, bites or flinches, by its action.
   When the game runs it: once a frame for each shark in the room.
   In: t, the shark. Out: nothing.

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_Update(Thing *t) {
    /* Start the frame's flags fresh. Kind 0 passes through walls and cannot be hit unless an action says otherwise. */
    t->moveFlags = 0x18;
    if (t->unk4 == 0) {
        t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    }
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->unkC37 = 0;
    t->enemyFlags &= ~0x201;
    t->noFloor = 0x63; /* 0x63: "keep me at the water's surface" (see Neptune_ForceDepth) */
    t->skipRootMotion = 0;
    /* Keep last frame's place and turn. */
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->rootMove[2] = 0;
    t->rootMove[1] = 0;
    t->rootMove[0] = 0;
    FIELD(t, s8, 0xCE8) = 0;
    /* How far its target is. */
    if ((gNeptuneTarget = t->target) != NULL) {
        t->targetDist = Enemy_GetPlayerDistance(t, gNeptuneTarget->kind);
    }
    /* keep track of which players it can see */
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0);
    /* Hit this frame: answer it. */
    if (t->parts[75] != 0) {
        Neptune_TakeHit(t);
    }
    /* Run the current action. Both kinds have a table; the two tables are the same. */
    if (t->unk4 != 0) {
        D_006FC480[t->act[0]](t);
    } else {
        D_006FC4A0[t->act[0]](t);
    }
    /* Move by what the animation says, unless the action asked not to. */
    if (t->skipRootMotion == 0) {
        GMutant_MoveByMotionStep(t);
    } else {
        memset(t->pad0C0, 0, 0xC);
    }
    Neptune_ForceDepth((u8 *)t); /* back to the surface height if nothing changed that */
    /* Count the two waits between attacks down to 0. */
    if (((CoolView *)t)->cool0 > 0) {
        FIELD(t, s16, 0xCE4) = ((CoolView *)t)->cool0 - 1;
    } else {
        FIELD(t, s16, 0xCE4) = 0;
    }
    if (((CoolView *)t)->cool1 > 0) {
        FIELD(t, s16, 0xCE6) = ((CoolView *)t)->cool1 - 1;
    } else {
        FIELD(t, s16, 0xCE6) = 0;
    }
    enqueue_work_pointer_with_tags2_7(t); /* queue it for this frame's later work */
    Neptune_SendActionOnline(t); /* (online) tell the other players if the action changed */
}

/* Action 1: move. Runs the current step (0: wait hidden; 1 to 3: swim the route).

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_Move(Thing *t) {
    jtbl_006FC4C0[t->act[1]](t);
}

/* Action 2: attack. The shark is not put on the floor and cannot be hit; then the current step runs (0: the leap; 1 and
   2: the lunge and bite).

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_Attack(Thing *t) {
    t->noFloor = 1; /* it is not put on the floor */
    t->moveFlags |= 0x4; /* for this frame: nothing can hit it */
    jtbl_006FC4D0[t->act[1]](t);
}

/* Attack, step 0: the leap of the hidden shark.

   What the player sees: the shark bursts up out of the water, flies across, turns round and sinks again.
   When the game runs it: once a frame in action 2, step 0.
   In: t, the shark. Out: nothing.

   The pieces, by the number in o->act[2]:
        0xFF, 0  appear at the deep position with the swimming animation
        1        swim until past x = 500; then the leap animation (5), at the surface
        2        play the leap to its end; then one of the two turn animations (2 or 3)
        3        when the turn ends, face the other way and swim again
        4        swim back, 1 unit a frame, until x is under 250
        5        sink 6 units a frame to the deep position; then get ready for the next attack, 2 to 3 seconds away
   At the same time act[3] runs a rise: 10 units a frame up to the surface (pieces 0 and 1).

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_LeapStep(Thing *t) {
    ActionsTimerView *tv = (ActionsTimerView *)t;

    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        t->tellOthers = 0x41; /* (online) message 0x41; no "break", so piece 0 follows */
    case 0:
        t->act[2] = 1;
        t->act[3] = 0;
        t->visible = 1; /* drawn */
        Actor_StartFollowEffect(t, 1); /* the splash that follows the shark */
        t->pos[1] = -1380.0f;
        if (D_006FC5D4[0] != (u16)t->layers[0].motion) {
            start_motion_and_activate_banks(0.0f, t, 0, 0xA, 0);
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(t->pos[0] <= 500.0f)) {
            t->act[2]++; /* on to the next piece */
            t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
            t->act[3] = 2;
            t->pos[1] = -1280.0f;
            start_motion_and_activate_banks(0.0f, t, 5, 0xA, 0);
        }
        break;
    case 2:
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            start_motion_and_activate_banks(0.0f, t, (gGamePlayFrames[0] & 1) + 2, 0xA, 0);
            Actor_ClearTrackRestartMarks(t);
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->rot[1] ^= 0x8000; /* face the other way (half a turn) */
            start_motion_and_activate_banks(0.0f, t, 0, 0, 0);
        }
        break;
    case 4:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        t->pos[0] -= 1.0f;
        if (t->pos[0] < 250.0f) {
            t->act[2]++; /* on to the next piece */
            FIELD(t, f32, 0xCDC) = -6.0f; /* speed down: 6 units a frame */
            t->unkD0 = 0.0f;
        }
        break;
    case 5:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        t->pos[1] += FIELD(t, f32, 0xCDC);
        t->vel[1] += t->unkD0;
        if (t->pos[1] <= -1380.0f) {
            Neptune_ResetForNextAttack(t);
            /* The wait before the next attack: 120 frames of game time plus 0 to 63 at random. */
            tv->wait = 0x78 / gFrameStep;
            tv->wait += (s16)(random_number(1) & 0x3F);
        }
        break;
    }
    /* The rise that runs beside the pieces above. */
    switch (t->act[3]) {
    case 0:
        t->act[3]++;
        FIELD(t, f32, 0xCDC) = 10.0f;
        t->unkD0 = 0.0f;
        break;
    case 1:
        t->pos[1] += FIELD(t, f32, 0xCDC);
        t->vel[1] += t->unkD0;
        if (!(t->pos[1] < -1280.0f)) {
            t->act[3]++;
            t->pos[1] = -1280.0f;
        }
        break;
    }
}

/* Action 5: chase. Notes where the target is as the place to swim to, then runs the current step.

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_RunChaseAction(Thing *t) {
    t->goalPosVec = *(Vec3 *)gNeptuneTarget->pos;
    D_0023B0A0[t->act[1]](t);
}

/* Action 3: hurt. Notes in the room's record of this enemy that it was hurt (bit 0x10), then runs the current step (all
   three are Neptune_Flinch).

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_Hurt(Thing *t) {

    gEnemySets[t->set].dead |= 0x10;
    jtbl_006FC4E0[t->act[1]](t);
}

/* Gets the shark ready for its next attack.

   When the game runs it: at the end of every attack, flinch and chase.
   In: t, the shark. Out: nothing; it has no targets, is back in action 1, and has its shadow, hit shapes and body
   sphere again.

   Games: File 1 only.
   Versions: Japanese. */
void Neptune_ResetForNextAttack(Thing *t) {
    Vec4f *q;

    Enemy_ForgetTargets(t);
    Neptune_StartIdleAction(t);
    t->shadowDef = *(void **)0x23B0B8; /* the shadow (read at its fixed address, 0x23B0B8: this matches the original) */
    t->hitShape = *(void **)0x23B0C0; /* the hit shapes (0x23B0C0) */
    q = D_006F4CE8[0][t->unk4]; /* the body sphere for this kind of shark */
    t->postureQuat = *q;
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
}


/* match: declared s32 so the call site tests $v0 without s8 sign-extension shifts */
