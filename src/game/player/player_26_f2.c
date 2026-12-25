/* FILE 2 ONLY | game > player > player_26_f2.c */
/* File 2's pieces of characters and monsters, not yet sorted into their own folders: starting to aim, two-person waits
   and struggles, action 0x30's motions, the monsters' per-frame step runners, idle and approach choices, fixed spots,
   the animation events of several monsters, weapon bonus rolls, combining items, event-flag owners and the NPC pool.

   A monster or character runs one action at a time (act[0]), a step of it (act[1]) and pieces of the step (act[2]).
   Distances and places are in game units; frames at 30 a second (gFrameStep 2; 60 only in File 2's
   COLLECTION).

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "enemy_motion.h"
#include "object.h"
#include "model.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "job.h"
#include "actor_f2.h"
#include "enemy.h"
#include "enemy_splash.h"
#include "actord.h"
#include "vu0.h"
#include "motionm.h"
#include "ver.h"
#include "rwork.h"
#include "zonerec.h"
#include "sce.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "game_setup.h"
#include "hurt_terminal_step.h"
#include "rusted_rods.h"
#include "actor_step.h"
#include "game_player_types.h"
#include "game_player_f2_decls.h"
#include "game_effects_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "game_player_decls.h"
#include "player_26_f2_decls.h"
#include "enums/scenario.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"


/* One entry of a character kind's motion table (12 bytes): which motion bank, and the start frames of two layers. */
typedef struct {
    s8 bank;            /* 0x00 */
    u8 pad1[7];
    s16 frame1;         /* 0x08 */
    s16 frame0;         /* 0x0A */
} MotEntry;

s32 Actor_StartMotionTrack(Thing *t, void *ms, s32 frame, u16 layer, f32 start, f32 blend);

void func_00562600(ActorF2 *a);
extern void (*D_00717C20[])(Thing *t);

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void func_00590380(DrawObjFull *o);

extern void (*D_0071C400[])(Thing *);
extern void (*D_249738[2])(Thing *);
extern void (*D_0071F680[])(Thing *);


void route_six_byte_type_six_two_argument(u8 i, s8 v);
void Enemy16_SetStepTimer();

void Actor_VariantSoundAtFrame(s32 frame, void *t, s32 base, s32 count, f32 speed);
s32 Motion_PassesFrame(void *a, u8 layer, f32 frame, f32 speed);
void func_00595390(s32 a, s32 b, s32 c, s32 d, f32 e);

u8 roll_eight_chances(DrawObjFull *o, f32 v);

extern void (*jtbl_24A580[2])(Thing *t);
extern void (*jtbl_24A5A8[2])(Thing *t);
extern void (*jtbl_24A5B8[2])(Thing *t);
extern void (*jtbl_24A578[2])(Thing *t);
extern void (*jtbl_24A5B0[2])(Thing *t);
s32 Enemy_IsWayToPointBlockedA(ActorF2 *a, f32 range);
s32 Enemy_IsWayToPointBlockedB(ActorF2 *a, f32 range);
typedef struct {
    u8 pad[0xB54];
    s32 flags;
} FlagView;
s32 Boss_PickLineAttack(void);

typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    u8 data[0x6C];
} NetMsg;

/* Puts a character back into aiming (action 2) after a shot: for our own character, or a computer-run person, holding
   a weapon the weapons table marks as firing on while the button is held (flag 2), step 9 with the gun's height set
   again; otherwise step 1, the aiming stance. You see the character keep its aim after the shot.
   When it runs: at the end of the firing steps (Char_StepFire, Char_StepMultiShot and the other shot steps in
   aiming_and_firing.c).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void func_00557680(DrawObjFull *o) {
    if (o->kind == gGame.playerNo || o->type == ACTOR_TYPE_NPC) {
        if (!(gWeapons[(u16)o->weaponKind][0] & 2)) {
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        } else {
            Player_UpdateGunElevation(o, 1);
            o->act[0] = 2;
            o->act[1] = 9;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        }
    } else {
        o->act[0] = 2;
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
    }
}

/* Stops our own player from walking into its target: when it is the player on this machine, not steering with the
   stick (status bit 0x800000), holding forward (button 1), with a target noted (unkCDC, the enemy it aims at), and
   within 20 game units of that target across the floor, its animation's forward move for this frame is cleared. The
   player sees the character stop just short of the enemy. Nothing in the C calls it; its callers are still the
   original machine code. Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_StopAtTarget(DrawObjFull *o) {
    DrawObjFull *target;
    f32 dx;
    f32 dz;

    if (o->kind == gGame.playerNo && !(o->status & 0x800000) && (o->ctrl.cur & CTRL_FORWARD) && o->unkCDC != 0xFF) {
        target = Actor_FindByNumber(o->unkCDC);
        if (target != NULL) {
            dx = target->pos[0] - o->pos[0];
            dz = target->pos[2] - o->pos[2];
            if (Math_SafeSqrt(dx * dx + dz * dz) < 20.0f) {
                o->rootMove[2] = 0;
            }
        }
    }
}

/* Decides how a two-person wait goes on (step 0xC3 of action 1, while at its piece 2): on to piece 3 once another
   player is in step 0xC4 (the one who came to join); no change while one is in 0xC5, 0xC8 or 0xC9 (struggling or the
   moves after it); otherwise the step ends (piece 0xFF) and the character stands. Returns 1, or 0 at any other piece.
   It is the control check of step 0xC3 of action 1 (File 2's list of control checks), run once a frame in that step.
   What the player sees: a character waits for a partner to come and help, and gives up when nobody does.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_WaitForPartner(DrawObjFull *o) {
    u8 i;

    if (o->act[2] != 2) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &gPlayers[i];

        if (p->act[0] == 1) {
            switch (p->act[1]) {
            case 0xC4:
                o->act[2]++; /* on to the next piece */
                Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                return 1;
            case 0xC5:
            case 0xC8:
            case 0xC9:
                return 1;
            }
        }
    }
    o->act[2] = 0xFF;
    return 1;
}

/* A character that mashes buttons to get free (step 0xC5 of action 1): when another player waits in step 0xC3 at
   piece 2 it joins them instead (step 0xC4) and returns 1; otherwise piece 0 sets the struggle count (the presses
   still needed) to 20, then each press takes it down (Player_ReduceMashCount), and at 0 the character goes on to step
   0xC6, free. Returns 0. It is the control check of step 0xC5 of action 1 (File 2's list of control checks), run once a
   frame in that step.
   What the player sees: you mash the buttons and the character breaks free.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_StepStruggle(DrawObjFull *o) {
    u8 i;
    u8 old;

    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &gPlayers[i];

        if (p->act[0] == 1 && p->act[1] == 0xC3 && p->act[2] == 2) {
            o->act[0] = 1;
            o->act[1] = 0xC4;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return 1;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->struggle = 0x14;
        break;
    case 1:
    case 2:
        old = o->struggle;
        Player_ReduceMashCount(o);
        if ((s8)o->struggle <= 0) {
            o->act[0] = 1;
            o->act[1] = 0xC6;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        } else if ((s8)o->struggle != old) {
            o->act[2] = 1;
        }
        break;
    }
    return 0;
}

/* Plays one animation once while the character shows others it is doing move 0x30 (its motion kind, what others see
   it doing; the character is in action 1), moves the character's scripted job on one step (func_00590380), and goes
   back to standing with the standing animation 0x2050; an animation change from outside ends it early. It is step
   0xBF of action 1 in File 2's list of action 1's steps, run once a frame while the character is in that step.
   What the player sees: the character plays one scripted move, then stands.

   Games: File 2 only.
   Versions: Japanese. */
void f2_func_0055C520(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30; /* what others see it doing: number 0x30 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_00717958);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_00590380(o);
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
}

/* As f2_func_0055C520 above with another animation: plays it once while the character shows others move 0x30 (its
   motion kind; the character is in action 1), moves its scripted job on one step (func_00590380) and goes back to
   standing. It is step 0xC1 of action 1 in File 2's list of action 1's steps, run once a frame while the character is
   in that step. What the player sees: one scripted move, then standing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0055C870(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30; /* what others see it doing: number 0x30 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_00717968);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_00590380(o);
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
}

/* Starts one animation while the character shows others move 0x30 (its motion kind; the character is in action 1),
   then plays it on, one frame of animation each game frame, until something else ends the step. It is step 0xC5 of
   action 1 in File 2's list of action 1's steps, run once a frame while the character is in that step. What the player
   sees: the character holds that scripted move.

   Games: File 2 only.
   Versions: Japanese. */
void func_0055D440(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->flags |= 0x40;
    o->flags |= 0x1000000;
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30; /* what others see it doing: number 0x30 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_00717998);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* As func_0055D440 above with another animation: starts it while the character shows others move 0x30 (its motion
   kind; the character is in action 1) and plays it on until something else ends the step. It is step 0xC8 of action 1
   in File 2's list of action 1's steps, run once a frame while the character is in that step.

   Games: File 2 only.
   Versions: Japanese. */
void func_0055D830(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->flags |= 0x40;
    o->flags |= 0x1000000;
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30; /* what others see it doing: number 0x30 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_007179A8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Runs an enemy's action for the frame: lets its knock-down build-up fade (Enemy_DecayKnockDown), answers a hit that
   waits (Enemy13_TakeHit judges it; for answer 1 func_00562600, neither decompiled yet, takes the hit) and tells the
   others, marks it as one the players' aim skips while it has no health, runs the handler for its action, puts it on
   the list of things that can be hit this frame (Enemy_AddToHittableList), runs its knockbacks (Enemy_RunKnockbacks)
   and passes its news on to the other players' machines. It is row 10 of File 2's table of frame updates by enemy
   type: the update of enemy type 13 (not identified yet).
   What the player sees: that monster moving, being hit and knocked back.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_Step(Thing *t) {
    u8 req;

    t->moveFlags = 0x13;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = 0;
    t->tellOthers = 0;
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0) {
        req = Enemy13_TakeHit(t);
        if (req != 0) {
            if (req == 1) {
                func_00562600((ActorF2 *)t);
            }
            Enemy_SendChangedMessage(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    } else {
        t->enemyFlags &= ~0x201;
    }
    D_00717C20[t->act[0]](t);
    Enemy_AddToHittableList(t);
    Enemy_RunKnockbacks(t, D_00717C58, &FIELD(t, f32, 0xCF0));
    Enemy_SendChangedMessage(t, t->tellOthers);
}

/* Updates the enemy's interest in the players (how much it wants to go after each) and runs the handler for its
   current step. Nothing in the C calls it; its caller is still the original machine code. The player sees the monster
   turn towards whoever it is most interested in.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StepDispatch(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x13);
    D_249738[t->act[1]](t);
}

/* Sets up a monster's wait: in action 1, step 0 a random variant (1 to 3) and a wait of 5 to 7 seconds (300 to 419
   sixtieths of a second, divided by gFrameStep so it counts down once a frame); in step 1 a coin toss picks which
   way. Called by func_0056A330 (not decompiled yet) when the monster starts such a step. The player sees the monster
   idle a while.

   Games: File 2 only.
   Versions: Japanese. */
void func_0056A380(Thing *t) {
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 0:
            *(s16 *)t->unkC = random_number(1) % 3 + 1;
            t->timer1 = (random_number(1) % 0x78 + 0x12C) / gFrameStep;
            break;
        case 1:
            t->act[3] = random_number(1) & 1;
            break;
        }
    }
}

/* Saves the monster's action and step, starts a new action and step, starts its difficulty timer
   (Enemy_InitDifficultyTimer) and notes message 24 as the news to send the other players' machines this frame
   (tellOthers). Called by two of one monster's steps in player_28_f2.c (func_00579C50, func_0057A140). The player sees
   the monster change what it does.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_SetAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Enemy_InitDifficultyTimer(t);
    t->tellOthers = 24;
}

/* Moves a tilt count the monster keeps (a number from 0 to 10) one up (down 0) or one down (down 1), and turns bone 3
   of its model about its front-to-back line by that many steps of a fixed small angle. The player sees part of the
   monster (bone 3) tilt over a few frames and back. Called by Enemy_UpdateStepA, Enemy_UpdateStepB, func_00579FA0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_TiltBone(ActorF2 *t, s32 down) {
    FlBone *bone;

    if (down == 0) {
        if (t->unkC57 < 10) {
            t->unkC57++;
        }
        if (t->unkC57 > 10) {
            t->unkC57 = 10;
        }
    } else {
        if (t->unkC57 > 0) {
            t->unkC57--;
        }
        if (t->unkC57 == 0xFF) {
            t->unkC57 = 0;
        }
    }
    if (t->unkC57 > 0) {
        bone = ((FlBone **)((Slot1468 *)t->model)->blockTable)[3];
        flmatRotZ33(bone->local[0], D_00239D44 * (u32)t->unkC57);
    }
}

/* Starts motion idx of the thing's kind on layer `layer`: points the layer at its bank with the entry's start frame,
   from frame `start`, blending in over `blend` frames. File 2's Enemy_StartMotionOnTrack; it does nothing when the
   kind has no motion table. Called by Zombie_SetMotion, Zombie_SetMotionBlend, Zombie_SetMotionFromFrame. The player
   sees the zombie change to that animation.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StartMotionOnTrackF2(Thing *t, s16 idx, s8 layer, f32 start, f32 blend) {
    MotEntry *table = gEnemyMotionTables[t->kind];
    MotEntry *entry;
    void *bank;
    s32 frame;

    if (table != NULL) {
        entry = &table[idx];
        bank = t->motions[entry->bank];
        t->motion = idx;
        if (layer == 0) {
            frame = entry->frame0;
        } else {
            frame = entry->frame1;
        }
        Actor_StartMotionTrack(t, bank, frame, layer, start, blend);
        t->layers[layer].motion = frame;
    }
}

/* Sets the "released" value of the first enemy set (a group of monsters placed together) of group `group` with number
   `sub` to v, and tells the other players' machines. Called by the room script ops SetAreaFlag and func_00673B40. The
   player sees that group of monsters let loose (or held back) as the script says.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 2 only.
   Versions: Japanese. */
void set_first_matching_record2e(u8 group, u8 sub, s8 v) {
    s16 i;
    EnemySet *s = gEnemySets;

    for (i = 0; i < gGame.enemySetCount; i++, s++) {
        if (s->flag == group && s->groupNumber == sub) {
            s->released = v;
            route_six_byte_type_six_two_argument(i, v);
            return;
        }
    }
}

/* Saves the enemy's action and sends it to action 1, step 6 when its posture is set (posture, not 0), otherwise
   step 1, and tells the other players' machines. Called by two of one monster's steps (func_0058BA50 in
   player_28_f2.c, func_0058BB30 in player_30_f2.c). The player sees the monster settle back into its idle moves.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_ResetToIdle(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->posture) {
        t->act[1] = 6;
    } else {
        t->act[1] = 1;
    }
    Enemy16_SetStepTimer(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Puts effect 0x89 (a splash or puff on a surface) at a fixed point beside bone 12 of the monster's model, unless the
   floor a little further on from that point is higher than the monster's water level (waterY). Nothing in the C calls
   it; its caller is still the original machine code. The player sees the effect at that part of the monster.

   Games: File 2 only.
   Versions: Japanese. */
void func_0058DBF0(Thing *t) {
    Vec3 a = D_00718728;
    Vec3 b = D_00718738;
    u8 kind;

    flvecApplyMat33_2((f32 *)&a, ((FlBone **)t->model->blockTable)[12]->world[0]);
    Vec3_Add((f32 *)&a, (f32 *)&a, ((FlBone **)t->model->blockTable)[12]->world[3]);
    Vec3_Add((f32 *)&b, (f32 *)&b, (f32 *)&a);
    if (!(t->waterY < Coll_GetFloorHeight((f32 *)&b, &kind, 0xFF))) {
        spawn_surface_effect89((f32 *)&a);
    }
}

/* Updates the enemy's interest in the players, looks for a target in some steps (3 to 7, 9 and 0xB), shows it on its
   first frame, runs the handler for its current step, and, outside step 0xA, when the monster's room is no longer its
   enemy set's room (gEnemySets), hides it and puts it into the hidden action (action 5), step 6. It is action 1 of one
   monster's list of actions (which monster is not known yet), run once a frame in that action. The player sees the
   monster go about its moves, and vanish when it leaves its room.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D4E30(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0xE);
    if ((t->act[1] >= 3 && t->act[1] <= 7) || t->act[1] == 9 || t->act[1] == 0xB) {
        Enemy_PickTarget(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[3] = 0xFF;
        t->parts[33] |= 1;
    }
    D_0071C400[t->act[1]](t);
    if (t->act[1] != 0xA && t->room != gEnemySets[t->set].room) {
        t->visible = 0; /* not drawn */
        t->act[0] = 5;
        t->act[1] = 6;
        t->act[3] = 0;
        t->act[2] = 0;
    }
}

/* Keeps the enemy hidden with no motion and no movement while it waits. It is step 6 of one monster's hidden action
   (action 5), run once a frame in that step. The player does not see it.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D8BC0(Thing *t) {
    t->visible = 0; /* not drawn */
    t->noFloor = 1; /* it is not put on the floor */
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, and movement flag 0x10 (not known
       yet) */
    t->moveFlags |= 0x17;
    t->enemyFlags |= 0x301; /* players' aim skips it (1), partners too (0x200), and 0x100 (no sight lines) */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    t->params[0] = 0;
    if (t->act[2] == 0) {
        t->act[2]++; /* on to the next piece */
        t->motion = -1;
        t->rootMove[2] = 0.0f;
        t->rootMove[1] = 0.0f;
        t->rootMove[0] = 0.0f;
    }
}

/* Picks the enemy's next step by the distance to its target: within 450 game units action 1, step 2 (or 3 when it was
   already in 2); further away step 9. Which moves these steps are is not known yet; the player sees the monster act
   differently near and far.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_ChooseApproach(Thing *t) {
    if (t->targetDist < 450.0f) {
        if (t->act[0] == 1 && t->act[1] == 2) {
            Actor_SetAction(t, 1, 3);
        } else {
            Actor_SetAction(t, 1, 2);
        }
    } else {
        Actor_SetAction(t, 1, 9);
    }
}

/* Puts the actor at one of four fixed positions and facings. Called by the entrance step (func_005D7F70,
   player_20_f2.c) and hold_actor_hidden_until_scene_ready. The player sees the monster appear there.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_SetSpawnSpot(Thing *t, s32 i) {
    i &= 3;
    *(Vec3 *)t->pos = D_0071C3B0[i];
    t->rot[1] = D_249AC8[i];
}

/* Copies one of twelve fixed positions (door spots) into the output; returns 1 when the index is valid. Called by the
   step that finds the door a monster takes next (func_005DA710, player_28_f2.c), which passes the door's number. The
   player sees the monster head for that door.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Spots_Get(f32 *out, u8 i) {
    if (i >= 0 && i < 0xC) {
        *(Vec3 *)out = D_007530B4[i].v;
        return 1;
    }
    return 0;
}

/* Returns which of six fixed pairs of rooms is a (the room the monster is in) and b (the next room on its route): the
   door number for that way, or -1 when no pair fits. Called by the step that finds the door a monster takes next
   (func_005DA710, player_28_f2.c).

   Games: File 2 only.
   Versions: Japanese. */
s8 func_005DA960(u8 a, u8 b) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (a == D_007530B0[i][0] && b == D_007530B0[i][1]) {
            return i;
        }
    }
    return -1;
}

/* The Regis Licker's animation events (enemy type 20, ENEMY_REGIS_LICKER): the sounds tied to frames of each
   animation. File 2's table of motion-event lists by enemy type lists it for that type. The player hears the Regis
   Licker's sounds as it moves. In: t, the Regis Licker; speed, how fast its animation plays. Out: nothing. Called by
   Enemy_RunMotionEvents.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void RegisLicker_PlayMotionEvents(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(0x32, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, 8, 2, speed);
        break;
    case 0xFA:
    case 0xFB:
        Enemy_PlaySoundAtFrame(0x10, t, 0xC, 0, speed);
        break;
    case 0xFC:
        Enemy_PlaySoundAtFrame(0, t, 5, 0, speed);
        break;
    case 0xFD:
        Enemy_PlaySoundAtFrame(0x28, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x2E, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x44, t, 0xA, 0, speed);
        break;
    case 0xFE:
        Enemy_PlaySoundAtFrame(0xA, t, 0xA, 0, speed);
        break;
    case 0x131:
        Enemy_PlaySoundAtFrame(2, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 4, 0, speed);
        break;
    case 0x133:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(8, t, 0, 3, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 3, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0, 3, speed);
        Enemy_PlaySoundAtFrame(0x9E, t, 4, 0, speed);
        break;
    case 0x15E:
        Enemy_PlaySoundAtFrame(0x10, t, 0xC, 0, speed);
        break;
    case 0x15F:
        Enemy_PlaySoundAtFrame(0x32, t, 0xD, 0, speed);
        break;
    case 0x160:
        Enemy_PlaySoundAtFrame(0x20, t, 0xC, 0, speed);
        break;
    }
}

/* Updates the enemy's interest in the players, looks for a target in steps 4 to 8 (only while its enemy set's script
   step is 0, so a room script can hold it back), shows it in full colour on its first frame and runs the handler for
   its current step. It is action 1 of the Scissor Tail's list of actions, run once a frame in that action. The player
   sees the Scissor Tail move about and go for a target.

   Games: File 2 only.
   Versions: Japanese. */
void func_0062A270(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x19);
    if (gEnemySets[t->set].scriptStep == 0 && t->act[1] >= 4 && t->act[1] <= 8) {
        Enemy_PickTarget(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    D_0071F680[t->act[1]](t);
}

/* Whether a monster may go to the spot it saved: the same test as Zombie_CanApproachSavedSpot. For a visible monster
   with no other job set (three of its values 0, one 1) and a way of going numbered 0 to 8 (the nine "modes"), it
   answers 1 when the spot is more than 10 and less than 500 game units away, and notes whether it is near (200 or
   less) or far. It is entry 0x24 of the enemies' list of pose checks (one for each enemy type; 0x24 is the Scissor
   Tail), run when the game asks whether the monster may move on. The player sees the monster walk to its spot or not.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00630ED0(ActorD *a) {
    f32 dist;
    s32 ret = 0;

    if (a->visible == 0) {
        return 0;
    }
    if (a->unkBB8.byte[3] == 0) {
        if (a->unkCE3 == 0) {
            if (a->unkCDA == 1) {
                switch (a->unkCDB) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            Vec3_Sub(a->unkCC8, (f32 *)&a->unkCBC, a->pos);
            dist = flvecCalcLength(a->unkCC8);
            a->unkCD8 = a->unkCD6 - a->rot[1];
            if (dist <= 10.0f || dist >= 500.0f) {
                return 0;
            }
            if (dist <= 200.0f) {
                a->unkCE2 = 0;
            } else {
                a->unkCE2 = 1;
            }
            ret = 1;
            break;
        }
            }
        }
    }
    return ret;
}

/* The scissortail's animation events (enemy kind 0x24): the sounds of each motion as its listed frames pass. Motion
   0x137 plays its two sounds only while the monster's field unk540 is above 0 (what that value is, is not known yet).
   When it runs: once a frame while the Scissor Tail's animation plays (File 2's table of motion-event lists by enemy
   type, motion_events_f2.c). The player hears the Scissor Tail's sounds.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_PlayMotionSounds2(MotionActor *t, f32 speed) {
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
        Enemy_PlaySoundAtFrame(0x4E, t, 0x10, 0, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 0x10, 0, speed);
        Enemy_PlaySoundAtFrame(0x70, t, 0x10, 0, speed);
        Enemy_PlaySoundAtFrame(0x86, t, 0x10, 0, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(0x50, t, 0x10, 0, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 0x10, 0, speed);
        Enemy_PlaySoundAtFrame(0x72, t, 0x10, 0, speed);
        Enemy_PlaySoundAtFrame(0x7C, t, 0x10, 0, speed);
        Enemy_PlaySoundAtFrame(0x86, t, 0x10, 0, speed);
        break;
    case 0xFA:
        Enemy_PlaySoundAtFrame(4, t, 0xA, 0, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(4, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 8, 2, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x96, t, 0x11, 0, speed);
        break;
    case 0x137:
        if (t->unk540 > 0) {
            Enemy_PlaySoundAtFrame(0x14, t, 8, 2, speed);
            Enemy_PlaySoundAtFrame(0x22, t, 8, 2, speed);
        }
        break;
    case 0x138:
        Enemy_PlaySoundAtFrame(0x32, t, 2, 0, speed);
        break;
    case 0x15E:
        Enemy_PlaySoundAtFrame(0x20, t, 8, 2, speed);
        break;
    case 0x15F:
        Enemy_PlaySoundAtFrame(1, t, 0xE, 0, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 8, 2, speed);
        break;
    case 0x160:
        Enemy_PlaySoundAtFrame(4, t, 2, 0, speed);
        break;
    case 0x161:
    case 0x162:
        Enemy_PlaySoundAtFrame(0xA, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 8, 2, speed);
        break;
    case 0x163:
        Enemy_PlaySoundAtFrame(0x14, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x82, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0xA4, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0xAA, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, 0xC, 0, speed);
        break;
    case 0x165:
        Enemy_PlaySoundAtFrame(0x18, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x42, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0x9E, t, 0xE, 0, speed);
        break;
    }
}

/* Knocks a character down (action 1, step 0x60: it falls, lies there and gets up), with status bit 8 (dying) set in
   place of bits 0x60, and tells the others; returns 0. Nothing in the C calls it; its callers are still the original
   machine code. The player sees the character fall over.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_StartDowned(DrawObjFull *t) {
    t->status &= ~0x68;
    t->status |= 8;
    t->act[0] = 1;
    t->act[1] = 0x60;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart(t); /* remember where it stands as this begins */
    Char_SendUpdate(t, 1); /* (online) send its new step to the other players' machines */
    return 0;
}

/* Once a second (every 30 frames), sends our character's state (update kind 2) to the other players' machines when
   Char_NeedsPeriodicSync says it should. Nothing is sent while a message is on screen. Called by
   Player_Step. The player sees nothing; the others see our character where it really is.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_PeriodicSync(DrawObjFull *t) {
    if (gGame.msgPlaying == 0) {
        if (gGame.timeF % 30 == 0) {
            if (t->kind == gGame.playerNo) {
                if (Char_NeedsPeriodicSync(t) != 0) {
                    Char_SendUpdate(t, 2); /* (online) tell the other players' machines (update kind 2) */
                }
            }
        }
    }
}

/* Returns the factor on an attack's damage, 1 or 2: offline by the attack's own chance (roll_eight_chances); online by
   the next bit of a pattern of eight yes/no marks the character keeps (unkBBF), which turns round by one each time,
   so every machine gets the same answer; but online it is always 1 when the weapon's chance is below 1. A 2 shakes
   our controller. The player sees an extra-strong hit now and then.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
f32 Weapon_RollBonus(DrawObjFull *o, u8 *item) {
    f32 f;
    u8 b;
    u32 bit;

    if (get_session_mode_byte() == 1) {
        b = o->unkBBF;
        bit = b & 1;
        if (bit != 0) {
            f = 2.0f;
        } else {
            f = 1.0f;
        }
        o->unkBBF = b >> 1;
        o->unkBBF |= (u8)((bit & 0xFF) << 7);
        if (D_00726F9C[item[0xD]][0] < 1.0f) {
            f = 1.0f;
        }
    } else {
        f32 v;

        if (item[0xD] >= 100) {
            v = 0.0f;
        } else {
            v = D_00726F9C[item[0xD]][0];
        }
        f = (roll_eight_chances(o, v) & 1) ? 2.0f : 1.0f;
    }
    if (is_locally_controlled_actor(o) == 1) {
        if (!(f <= 1.0f)) {
            start_pad0_vibration(8);
        }
    }
    return f;
}

/* Combines two held items (File 1's combine_items): a recipe that applies at once is done on the spot, anything else
   starts the combine action on the actor. Returns 1 when nothing further is waiting, 0 when the action started.
   Nothing in the C calls it; its callers (the item screen's combine choice) are still the original machine code. The
   player sees the two items become one, at once or after the combining animation.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_StartCombineItems(DrawObjFull *o, u8 first, u8 second) {
    s32 kind;
    u8 pending;

    if (gRoomItems[first].active == 0) {
        return 1;
    }
    if (gRoomItems[second].active == 0) {
        return 1;
    }
    kind = Item_GetCombineKind(first, second) & 0xFF;
    switch (kind) {
    case 7:
    case 8:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
        switch (Item_Combine(first, second)) {
        case 3:
            Char_LetGoOfItem(o, second);
            break;
        }
        o->weaponKind = Char_GetHeldWeaponKind(o);
        return 1;
    }
    pending = Item_FindPairAction(o, &first, &second);
    switch (pending) {
    case 0:
    case 0xFF:
        return 1;
    }

    o->motionKind = 0x1C; /* what others see it doing: number 0x1C (not named yet) */
    o->act[0] = 1;
    o->act[1] = 0x40;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->loadItem = first;
    o->loadWith = second;
    o->act[3] = pending;
    return 0;
}

/* Tells whether the item in the character's hand is item 0x13, File 2's mine detector (ITEM_MINE_DETECTOR). Nothing
   in the C calls it; its callers are still the original machine code.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_HoldingItem13(DrawObjFull *o) {
    return gRoomItems[o->handItem].itemId == 0x13;
}

/* In scenario 0x14 (Training Ground), with a 0, gives a character status bit 0x10000000 and sets its time
   (turnTime) to 6 minutes (0x2A30 frames at 30 a second). Called by Players_Update when the scenario starts. The
   player sees the Training Ground's time limit.

   Games: File 2 only.
   Versions: Japanese. */
void func_0063E070(DrawObjFull *t, s32 a) {
    if (gOptions.scenario == SCENARIO_TRAINING_GROUND) {
        switch (a) {
        case 0:
            t->status |= 0x10000000;
            t->turnTime = gOptions.halfRate ? 0x2A30 : 0x5460;
            break;
        }
    }
}

/* Returns a bit for the side a direction points to on each axis: 1 +z, 2 +x, 4 -z, 8 -x. Called by func_0063E600
   below, when a monster is nudged off a surface.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Dir_ToBits(f32 *p) {
    s32 r = 0;

    if (p[0] > 0.0f) {
        r |= 2;
    } else if (p[0] < 0.0f) {
        r |= 8;
    }
    if (p[2] > 0.0f) {
        r |= 1;
    } else if (p[2] < 0.0f) {
        r |= 4;
    }
    return r;
}

/* Returns which of the sides a direction points to, of those the actor allows (a set of side marks it keeps, unk2B,
   with the bits of Dir_ToBits). Called by nudge_actor_by_surface_offset. The player sees the monster slide off a
   surface only towards those sides.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0063E600(ActorD *t, f32 *dir) {
    Vec3 v;

    v = *(Vec3 *)dir;
    flvecNormalize(&v.x);
    return t->unk2B & Dir_ToBits(&v.x);
}

/* Holds the wading animation 0x1011 (the walk on a kind-3 floor, water as a good guess), going straight in step 0x4D
   and turning one way in step 0x4E and the other in 0x4F; an animation change from outside sends it to step 0x4A,
   standing there. These are steps 0x4D to 0x4F of action 1 in File 2's list of action 1's steps, run once a frame in
   those steps. The player sees the character wade forward.

   Games: File 2 only.
   Versions: Japanese. */
void func_0064BDD0(DrawObjFull *o) {
    o->moveFlags |= 0x10; /* for this frame: flag 0x10 (not known yet) */
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return;
    }
    switch (o->act[1]) {
    case 0x4D:
        break;
    case 0x4E:
        o->rot[1] -= Char_GetTurnSpeed(o);
        break;
    case 0x4F:
        o->rot[1] += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
    case 1:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x22; /* what others see it doing: number 0x22 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_ClearStart(o);
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        if (o->motion != 0x1011) {
            Char_StartMotion(o, 0x1011, 0.0f, 40.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Holds animation 0x1015 (the run on a kind-3 floor), going straight in step 0x50 and turning one way in step 0x51
   and the other in 0x52; an animation change from outside sends it to step 0x4A, standing there. These are steps 0x50
   to 0x52 of action 1 in File 2's list of action 1's steps, run once a frame in those steps. The player sees the
   character run through the water.

   Games: File 2 only.
   Versions: Japanese. */
void func_0064BF20(DrawObjFull *o) {
    o->moveFlags |= 0x10; /* for this frame: flag 0x10 (not known yet) */
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return;
    }
    switch (o->act[1]) {
    case 0x50:
        break;
    case 0x51:
        o->rot[1] -= Char_GetTurnSpeed(o);
        break;
    case 0x52:
        o->rot[1] += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
    case 1:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x24; /* what others see it doing: number 0x24 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_ClearStart(o);
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        if (o->motion != 0x1015) {
            Char_StartMotion(o, 0x1015, 0.0f, 40.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Finishes a head-look request (where the character turns its head to look): when the character's "look again" flag
   (its flag 4) is set it clears it and runs Char_UpdateHeadLook again (in mode 0 when what it looks at is of kind 2,
   else in mode 4 with its look timers reset); with no look frames left it takes the head's two angles from two angles
   kept in one part of its model (turned into the game's angles, 0x10000 a full turn). Called by Players_FinishFaces
   once a frame. The player sees the character's head turn to look at things.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_UpdateHeadAim(DrawObjFull *o) {
    FlagView *v = (FlagView *)o;
    s32 flags = v->flags;
    u8 *m;

    if (flags & 4) {
        v->flags = flags & ~4;
        if (o->lookAtKind == 2) {
            Char_UpdateHeadLook(o, 0);
            return;
        }
        if (o->lookFrames == 0) {
            o->lookMode = 0;
            o->lookTime = 0;
            o->lookFrames = -1;
            Char_UpdateHeadLook(o, 4);
            return;
        }
    }
    if (o->lookFrames != 0) {
        if (o->lookFrames == -1) {
            Char_UpdateHeadLook(o, 4);
            return;
        }
        o->lookMode = 0;
        o->lookTime = 0;
        Char_UpdateHeadLook(o, 4);
        o->lookFrames = -1;
        return;
    }
    m = (u8 *)o->model;
    o->headAngle[0] = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x110) / kTwoPi;
    o->headAngle[1] = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x114) / kTwoPi;
}

/* In scenarios 0x15 to 0x17 (Showdown 1 to 3), when the event flag of bank 6 numbered by the room (gOptions.room) is
   up, hides the actor, sets its contact flag and puts it in action 1, step 0; in scenario 0xA (Underbelly), room
   0x20, it only hides the actor while one value in game memory is 3 (what that value holds is not known yet).
   Nothing in the C calls it; its callers are still the original machine code. The player sees the monster gone.

   Games: File 2 only.
   Versions: Japanese. */
void func_00653F50(ActorF2 *a) {
    s32 area = gOptions.scenario;
    u32 id;
    u32 word;

    if (area >= 0x15 && area < 0x18) {
        id = gOptions.room;
        word = gWorldState.flagBanks[6][(s32)id >> 5];
        if (word & (1 << (id & 0x1F))) {
            a->visible = 0; /* not drawn */
            a->contactFlags |= 1;
            a->act[0] = 1;
            a->act[3] = 0;
            a->act[2] = 0;
            a->act[1] = 0;
        }
    } else if (area == 0xA && gOptions.room == 0x20 && *(u8 *)0x3B31D5 == 3) {
        a->visible = 0; /* not drawn */
    }
}

/* Hides the actor and keeps its movement flags on for this frame (walls do not stop it, it keeps its floor, nothing
   can hit it, it moves as far as its animation does, and flag 0x10); its first piece also clears its animation's own
   move (rootMove). It is step 3 of one monster's hidden action (action 5), run once a frame in that step. The player
   does not see it.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StepHidden(Thing *t) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    t->moveFlags |= 0x1F;
    t->visible = 0; /* not drawn */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    if (t->act[2] == 0) {
        t->act[2]++; /* on to the next piece */
        t->rootMove[2] = 0;
        t->rootMove[1] = 0;
        t->rootMove[0] = 0;
    }
}

/* Puts the actor in action 1 with step 0 on one roll in four and step 1 otherwise. It is step 0xA of one monster's list
   of steps (which monster is not known yet), run once a frame in that step.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_PickIdleStep(Thing *t) {
    t->act[0] = 1;
    if ((random_number(1) & 3) == 0) {
        t->act[1] = 0;
    } else {
        t->act[1] = 1;
    }
}

/* Puts the actor in action 1 with step 0 on one roll in four and step 1 otherwise. It is step 0xB of one monster's list
   of steps (which monster is not known yet), run once a frame in that step.

   Games: File 2 only.
   Versions: Japanese. */
void func_00658B50(Thing *t) {
    t->act[0] = 1;
    if ((random_number(1) & 3) == 0) {
        t->act[1] = 0;
    } else {
        t->act[1] = 1;
    }
}

/* Sends the enemy to action 1, step 0xD while it is more than 50 game units short of a fixed line across the room (x
   11488, 0x2CE0 in the code, in game units), otherwise to step 0 once Boss_PickLineAttack returns 0. The player sees
   the monster come up to that line before it attacks. It is step 0xC of one monster's list of steps (which monster is
   not known yet), run once a frame in that step.

   Games: File 2 only.
   Versions: Japanese. */
void func_00658BA0(Thing *t) {
    if ((f32)0x2CE0 - t->pos[0] > 50.0f) {
        t->act[0] = 1;
        t->act[1] = 0xD;
    } else {
        if ((s8)Boss_PickLineAttack() == 0) {
            t->act[0] = 1;
            t->act[1] = 0;
        }
    }
}

/* Throws the actor up at speed v: sets that speed and the gravity (gFrameStep, so the fall takes the same time at 30
   and 60 frames a second), and the timer to the frames until it is h game units below where it started. Nothing in the
   C calls it; its callers are still the original machine code. The player sees the monster leap and come down.

   Games: File 2 only.
   Versions: Japanese. */
void func_0065A050(Thing *t, f32 h, f32 v) {
    f32 gravity = gFrameStep;

    FIELD(t, f32, 0xD1C) = v;
    t->unkD0 = gravity;
    t->timer1 = (v + Math_SafeSqrt(v * v + 2.0f * gravity * h)) / gravity;
}

/* The G mutant's animation events (enemy kind 0x1D): the sounds and attacks of each motion as its listed frames pass.
   When it runs: once a frame while a G mutant's animation plays (File 2's table of motion-event lists by enemy type,
   enemies/common/motion_events_f2.c). The player hears its sounds and is struck on the attack frames.

   Games: File 2 only.
   Versions: Japanese. */
void func_0065B730(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        if ((t->unk92 & 1) != 0) {
            Enemy_PlaySoundAtFrame(0x2C, t, 0x33, 0, speed);
            Enemy_PlaySoundAtFrame(0xC8, t, 0x34, 0, speed);
        } else {
            Enemy_PlaySoundAtFrame(0x30, t, 0x33, 0, speed);
            Enemy_PlaySoundAtFrame(0xC8, t, 0x34, 0, speed);
        }
        break;
    case 0x65:
        Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        break;
    case 0x69:
        Enemy_PlaySoundAtFrame(0x32, t, 0x33, 0, speed);
        Enemy_PlaySoundAtFrame(0xC8, t, 0x34, 0, speed);
        break;
    case 0x6E:
        Enemy_PlayEitherSoundAtFrame(0x18, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0x72, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0xB8, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0x112, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0x170, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0x1D2, t, 0, 0xF, 1, speed);
        break;
    case 0x73:
        Enemy_PlayEitherSoundAtFrame(0x5C, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0x96, t, 0, 0xF, 1, speed);
        break;
    case 0xC8:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0x33, 1, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0xA, 0, speed);
        Enemy_SetAttackAtFrame(0x2C, t, 0, 0x1D, speed);
        Enemy_SetAttackAtFrame(0x56, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 9, 0, speed);
        Enemy_SetAttackAtFrame(0x6A, t, 0, 0x1E, speed);
        Enemy_SetAttackAtFrame(0x8A, t, 2, 0, speed);
        break;
    case 0xC9:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0x33, 0, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0xA, 0, speed);
        Enemy_PlayEitherSoundAtFrame(0x50, t, 0, 0xF, 1, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 9, 0, speed);
        Enemy_PlayEitherSoundAtFrame(0x94, t, 0, 0xF, 1, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, 0xA, 0, speed);
        Enemy_PlayEitherSoundAtFrame(0xDA, t, 0, 0xF, 1, speed);
        Enemy_PlayEitherSoundAtFrame(0x116, t, 0, 0xF, 1, speed);
        Enemy_SetAttackAtFrame(0x2A, t, 0, 0x1D, speed);
        Enemy_SetAttackAtFrame(0x48, t, 2, 0, speed);
        Enemy_SetAttackAtFrame(0x68, t, 0, 0x1E, speed);
        Enemy_SetAttackAtFrame(0x80, t, 2, 0, speed);
        Enemy_SetAttackAtFrame(0xB2, t, 0, 0x1D, speed);
        Enemy_SetAttackAtFrame(0xCC, t, 2, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
    case 0x12F:
    case 0x130:
    case 0x131:
    case 0x132:
    case 0x133:
        if (t->unk148 == 2) {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x32, 0, speed);
        } else {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        }
        Enemy_PlayEitherSoundAtFrame(0x18, t, 4, 0x11, 0, speed);
        break;
    case 0x136:
        if (t->unk148 == 2) {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x32, 0, speed);
        } else {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        }
        Enemy_PlayEitherSoundAtFrame(0x50, t, 4, 0x11, 0, speed);
        break;
    case 0x13D:
        if (t->unk148 == 2) {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x32, 0, speed);
        } else {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        }
        Enemy_PlayEitherSoundAtFrame(0x52, t, 4, 0x11, 0, speed);
        break;
    case 0x137:
        if (t->unk148 == 2) {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x32, 0, speed);
        } else {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        }
        Enemy_PlayEitherSoundAtFrame(0x3C, t, 4, 0x11, 0, speed);
        Enemy_PlayEitherSoundAtFrame(0xBE, t, 4, 0x11, 0, speed);
        /* falls through: motion 0x137 also plays the sounds of motion 0x13E */
    case 0x13E:
        if (t->unk148 == 2) {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x32, 0, speed);
        } else {
            Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        }
        Enemy_PlayEitherSoundAtFrame(0x44, t, 4, 0x11, 0, speed);
        Enemy_PlayEitherSoundAtFrame(0xAA, t, 4, 0x11, 0, speed);
        break;
    }
}

/* Animation events of enemy kind 0x12 (which monster is not known yet): the sounds, attacks and effects of each motion
   as its listed frames pass. When it runs: once a frame while that monster's animation plays (File 2's table of
   motion-event lists by enemy type, row 18). The player hears its sounds and sees its effects.

   Games: File 2 only.
   Versions: Japanese. */
void func_0065BE00(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        if (t->unk5 == 2 && (random_number(1) & 1) != 0) {
            Actor_VariantSoundAtFrame(0x34, t, 8, 2, speed);
            Actor_VariantSoundAtFrame(0x5E, t, 8, 2, speed);
            Actor_VariantSoundAtFrame(0x76, t, 8, 2, speed);
        }
        break;
    case 0x65:
        if (t->unk5 == 2 && (random_number(1) & 1) != 0) {
            Actor_VariantSoundAtFrame(0x30, t, 8, 2, speed);
            Actor_VariantSoundAtFrame(0x54, t, 8, 2, speed);
            Actor_VariantSoundAtFrame(0x8C, t, 8, 2, speed);
        }
        Actor_VariantSoundAtFrame(0x10, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x16, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x1E, t, 0, 2, speed);
        break;
    case 0x96:
        Actor_VariantSoundAtFrame(0xA, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x18, t, 0, 2, speed);
        break;
    case 0x97:
        Actor_VariantSoundAtFrame(0x14, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x20, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x2A, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x36, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x40, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x50, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x5C, t, 0, 2, speed);
        break;
    case 0x9C:
    case 0x9E:
        Actor_VariantSoundAtFrame(1, t, 2, 0, speed);
        Enemy_SpawnStepDustAtFrame(1, (ActorF2 *)t, t->unkB8, speed);
        break;
    case 0x9D:
    case 0x9F:
        Actor_VariantSoundAtFrame(2, t, 3, 0, speed);
        break;
    case 0xC9:
        Actor_VariantSoundAtFrame(0x10, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x1A, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x24, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x2E, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x3C, t, 0, 2, speed);
        break;
    case 0x101:
        Actor_VariantSoundAtFrame(0xE, t, 2, 0, speed);
        break;
    case 0x102:
        Actor_VariantSoundAtFrame(0x32, t, 0xC, 0, speed);
        break;
    case 0x103:
        Actor_VariantSoundAtFrame(0x2C, t, 0xF, 0, speed);
        break;
    case 0x105:
        Actor_VariantSoundAtFrame(0x18, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x28, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x40, t, 3, 0, speed);
        Actor_VariantSoundAtFrame(0x44, t, 0xA, 0, speed);
        Actor_VariantSoundAtFrame(0x56, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x58, t, 0xA, 0, speed);
        Actor_VariantSoundAtFrame(0x66, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x74, t, 0, 2, speed);
        break;
    case 0x106:
        Actor_VariantSoundAtFrame(0x18, t, 0xE, 0, speed);
        Enemy_SetAttackAtFrame(0x32, t, 0, 0x22, speed);
        break;
    case 0x109:
        Actor_VariantSoundAtFrame(4, t, 2, 0, speed);
        Enemy_SpawnStepDustAtFrame(4, (ActorF2 *)t, t->unkB8, speed);
        break;
    case 0x136:
        Actor_VariantSoundAtFrame(4, t, 4, 0, speed);
        Actor_VariantSoundAtFrame(0x38, t, 8, 2, speed);
        break;
    case 0x137:
        Actor_VariantSoundAtFrame(0x1A, t, 2, 0, speed);
        break;
    case 0x13A:
        Actor_VariantSoundAtFrame(0xC, t, 8, 2, speed);
        Actor_VariantSoundAtFrame(0x18, t, 8, 2, speed);
        break;
    case 0x13B:
        Actor_VariantSoundAtFrame(0xA, t, 7, 0, speed);
        break;
    case 0x13C:
        Actor_VariantSoundAtFrame(0xA, t, 7, 0, speed);
        Actor_VariantSoundAtFrame(0x40, t, 4, 0, speed);
        Actor_VariantSoundAtFrame(0x4C, t, 4, 0, speed);
        Actor_VariantSoundAtFrame(0x62, t, 4, 0, speed);
        break;
    }
}

/* Animation events of a monster: the sounds, effects and camera shake of motions 0x64, 0x65, 0xAF to 0xB1, 0x107,
   0x108 and 0x147. Nothing in GAME.BIN calls it, so in the game the player never sees or hears these.

   Games: File 2 only.
   Versions: Japanese. */
void func_0065C450(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        if (t->unk5 == 2 && (random_number(1) & 1) != 0) {
            Actor_VariantSoundAtFrame(0x34, t, 8, 2, speed);
            Actor_VariantSoundAtFrame(0x5E, t, 8, 2, speed);
            Actor_VariantSoundAtFrame(0x76, t, 8, 2, speed);
        }
        break;
    case 0x65:
        if (t->unk5 == 2 && (random_number(1) & 1) != 0) {
            Actor_VariantSoundAtFrame(0x30, t, 8, 2, speed);
            Actor_VariantSoundAtFrame(0x54, t, 8, 2, speed);
            Actor_VariantSoundAtFrame(0x8C, t, 8, 2, speed);
        }
        Actor_VariantSoundAtFrame(0x10, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x16, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x1E, t, 0, 2, speed);
        break;
    case 0xAF:
        Actor_VariantSoundAtFrame(0x44, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x5E, t, 0, 2, speed);
        break;
    case 0xB0:
        Actor_VariantSoundAtFrame(0x36, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x46, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x64, t, 0, 2, speed);
        break;
    case 0xB1:
        Actor_VariantSoundAtFrame(0x14, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x28, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x38, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x4A, t, 0, 2, speed);
        break;
    case 0x107:
        Actor_VariantSoundAtFrame(0x1C, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x26, t, 8, 2, speed);
        Actor_VariantSoundAtFrame(0x36, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x48, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x60, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x70, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x78, t, 0, 2, speed);
        break;
    case 0x108:
        Actor_VariantSoundAtFrame(0x2C, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x40, t, 0xA, 0, speed);
        Actor_VariantSoundAtFrame(0x42, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x4A, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x54, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x88, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0xA0, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0xA4, t, 0xA, 0, speed);
        Actor_VariantSoundAtFrame(0xB2, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0xD2, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0xEA, t, 0, 2, speed);
        break;
    case 0x147:
        Actor_VariantSoundAtFrame(2, t, 7, 0, speed);
        Actor_VariantSoundAtFrame(0x12, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x1E, t, 2, 0, speed);
        Actor_VariantSoundAtFrame(0x38, t, 0, 2, speed);
        Actor_VariantSoundAtFrame(0x50, t, 2, 0, speed);
        Actor_VariantSoundAtFrame(0x112, t, 4, 0, speed);
        Actor_VariantSoundAtFrame(0x12C, t, 4, 0, speed);
        Actor_VariantSoundAtFrame(0x148, t, 4, 0, speed);
        if (Motion_PassesFrame(t, 0, 274.0f, speed)) {
            func_00595390(0, 0, 6, 1, 4.0f);
        }
        Actor_VariantSoundAtFrame(0x112, t, 7, 0, speed);
        Enemy_SpawnStepDustAtFrame(0x112, (ActorF2 *)t, t->unkB8, speed);
        Enemy_SpawnStepDustAtFrame(0x12C, (ActorF2 *)t, t->unkB8, speed);
        Enemy_SpawnStepDustAtFrame(0x148, (ActorF2 *)t, t->unkB8, speed);
        break;
    }
}

/* Records which player owns a scenario flag and, in a network game, tells the other players. Nothing happens while
   our own player has one of status bits 0x1B0 set (0x10 dying, 0x20 dead, 0x80 and 0x100 not known yet). Offline the
   owner is written at once; online the message goes out first, and the owner is changed only when the flag already
   has one (owner not 0xFF). Called by EvFlag_PutAsOurs, EvFlag_PutAsScenario, cancel_four_pending_commands. The
   player sees nothing; the flag's owner matters for who may use what it opens.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void EventFlagOwner_Set(s32 id, u8 on, s32 player) {
    FlagMsg m;

    if (gPlayers[gGame.playerNo].status & 0x1B0) {
        return;
    }
    if (is_session_submode_1_or_2() == 0) {
        gWorldState.flagOwner[id] = player;
        return;
    }
    m.len = 8;
    m.on = on;
    m.type = 0;
    m.id = id;
    Session_SendMessage(5, (NetMsg *)&m, 0, 4);
    if (gWorldState.flagOwner[id] != 0xFF) {
        gWorldState.flagOwner[id] = player;
    }
}

/* Empties the NPC pool (the ten places for computer-run people) and lists its ten entries as free. Called by
   Game_ClearAllSubsystems, Msg_ReleaseForNext, Npcs_ReleaseModels, when a game or a room is cleared away. The player
   sees nothing; the people come back when the next room sets them up.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void NpcPool_Clear(void) {
    u8 i;
    Npc *p;

    memset(gNpcPool, 0, sizeof(gNpcPool));
    D_0023BE00 = 0;
    D_0023BDFC = 10;
    gNpcList = 0;
    for (i = 0; i < 10; i++) {
        p = &gNpcPool[i];
        D_00386BA0[i] = p;
        p->kind = i;
    }
    memset(&D_0023BDF8, 0, 4);
}

/* Finds the record of a computer-run person (one of 64) whose two numbers (its fields unk4 and unk3, which pick the
   person) are a and b, and clears its "present" mark (bit 1 of its field unk7); returns 1 if there is one. Called by
   the room script op Script_RemoveNpc. The player sees that person gone from the scenario.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00663960(s32 a, s32 b) {
    u8 i;

    for (i = 0; i < 64; i++) {
        if (a == gNpcRecords[i].unk4 && b == gNpcRecords[i].unk3) {
            gNpcRecords[i].unk7 &= 0xFE;
            return 1;
        }
    }
    return 0;
}

/* The Queen Leech's animation events (type 19): the sounds, attacks and hit effects tied to frames of each animation.
   File 2's table of motion-event lists by enemy type lists it for its type. The player hears the Queen Leech and is
   struck on its attack frames. In: t, the Queen Leech; speed, how fast its animation plays. Out:
   nothing. Called by Enemy_RunMotionEvents.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 2 only.
   Versions: Japanese. */
void QueenLeech_PlayMotionEvents(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x66:
        if (t->unk9 == 6) {
            Enemy_SpawnFloorEffectAtFrame(0x4E, (Enemy *)t, 4, 0, 0x10, speed);
        }
        Enemy_PlayVariedSoundAtFrame(8, t, 0, 1, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 4, 0, speed);
        break;
    case 0x68:
        Enemy_PlayVariedSoundAtFrame(8, t, 0, 1, speed);
        break;
    case 0x6E:
        Enemy_PlayVariedSoundAtFrame(0x82, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0xC2, t, 0, 1, speed);
        break;
    case 0x6F:
        Enemy_PlayVariedSoundAtFrame(0x24, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x56, t, 0, 1, speed);
        break;
    case 0xC8:
        Enemy_PlayVariedSoundAtFrame(4, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x30, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x40, t, 9, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x4C, t, 0, 1, speed);
        Enemy_SpawnFloorEffectAtFrame(0x42, (Enemy *)t, 4, 0, 0x10, speed);
        Enemy_SpawnFloorEffectAtFrame(0x48, (Enemy *)t, 4, 0, 0x10, speed);
        Enemy_SpawnFloorEffectAtFrame(0x4E, (Enemy *)t, 4, 0, 0x10, speed);
        Enemy_SetAttackAtFrame(0x44, t, 0, 0x46, speed);
        Enemy_PlayVariedSoundAtFrame(0x72, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x86, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0xAC, t, 0, 1, speed);
        break;
    case 0xC9:
        Enemy_SetAttackAtFrame(0x12, t, 0, 0x8A, speed);
        Enemy_PlayVariedSoundAtFrame(0x14, t, 0, 1, speed);
        Enemy_SpawnFloorEffectAtFrame(0x14, (Enemy *)t, 1, 0, 0x11, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 2, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x54, t, 0, 1, speed);
        Enemy_SetAttackAtFrame(0x4A, t, 0, 0x47, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x32, t, 5, 0, speed);
        break;
    case 0xD2:
        if (t->unk8 == 3) {
            Enemy_PlaySoundAtFrame(0xA, t, 6, 0, speed);
        }
        Enemy_PlayVariedSoundAtFrame(0x36, t, 0, 1, speed);
        break;
    case 0xD3:
        Enemy_PlayVariedSoundAtFrame(0xC, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x3C, t, 0, 1, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 7, 0, speed);
        break;
    case 0xD4:
        Enemy_PlaySoundAtFrame(0xE, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x90, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0xDE, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 0x10, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x3E, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x78, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x9E, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0xEC, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x11C, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x152, t, 0, 1, speed);
        Enemy_PlaySoundAtFrame(0x172, t, 0xF, 0, speed);
        Enemy_SpawnFloorEffectAtFrame(0x172, (Enemy *)t, 0, 0, 0x11, speed);
        break;
    }
}

/* Clears the actor's "told the others" mark and runs the handler for its current step. It is action 0xB of one
   monster's list of actions (which monster is not known yet), run once a frame in that action. The player sees that
   monster carry on with its step.

   Games: File 2 only.
   Versions: Japanese. */
void func_006FE5E0(Thing *t) {
    t->toldOthers = 0;
    jtbl_24A580[t->act[1]](t);
}

/* Sets the actor's flag 1 (the players' aim skips it, as for 0x201 below) and runs the handler for its current step.
   It is action 4 of one monster's list of actions (which monster is not known yet), run once a frame in that action.
   The player cannot aim at that monster while it is in this action.

   Games: File 2 only.
   Versions: Japanese. */
void func_00701BC0(Thing *t) {
    t->enemyFlags |= 1;
    jtbl_24A578[t->act[1]](t);
}

/* Tells whether the way is clear 40 game units ahead of the actor (Enemy_IsWayToPointBlockedA tests it; the door-place
   step in
   player_9_f2.c uses the same test to pick between two ways of going on). Nothing in the C calls this copy; its callers
   are still the original machine code.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00702650(Thing *t) {
    return Enemy_IsWayToPointBlockedA((ActorF2 *)t, 40.0f) != 0;
}

/* Gives a computer-run person status bit 0x4000 (what it is for is not known yet) and puts it into command state 0,
   set up again. Called by func_007037C0 (player_36_f2.c). The player sees that person start its routine over.

   Games: File 2 only.
   Versions: Japanese. */
void func_00703A00(ActorF2 *n) {
    n->unkBB8 |= 0x4000;
    ActorF2_EnterState(n, 0);
}

/* Clears the actor's "told the others" mark and runs the handler for its current step. It is action 0 of the list of
   actions Npc_UpdateBrainB sits in (player_36_f2.c), run once a frame in that action. The player sees that monster
   carry on with its step.

   Games: File 2 only.
   Versions: Japanese. */
void func_00703ED0(Thing *t) {
    t->toldOthers = 0;
    jtbl_24A5A8[t->act[1]](t);
}

/* Clears the actor's "told the others" mark and runs the handler for its current step. It is action 0xB of the list
   of actions Npc_UpdateBrainB sits in (player_36_f2.c), run once a frame in that action. The player sees that monster
   carry on with its step.

   Games: File 2 only.
   Versions: Japanese. */
void func_007043D0(Thing *t) {
    t->toldOthers = 0;
    jtbl_24A5B8[t->act[1]](t);
}

/* Sets flags 0x201 on the actor (the players' aim skips it, 1, and the partners' too, 0x200) and runs the handler for
   its current step. It is action 4 of the list of actions Npc_UpdateBrainB sits in (player_36_f2.c), run once a frame
   in that action. The player cannot aim at that monster while it is in this action.

   Games: File 2 only.
   Versions: Japanese. */
void func_00708010(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    jtbl_24A5B0[t->act[1]](t);
}

/* Tells whether the way is clear 40 game units ahead of the actor, as func_00702650 above, with a second copy of the
   test (Enemy_IsWayToPointBlockedB) for another monster. Nothing in the C calls it; its callers are still the original
   machine code.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00708AF0(Thing *t) {
    return Enemy_IsWayToPointBlockedB((ActorF2 *)t, 40.0f) != 0;
}
