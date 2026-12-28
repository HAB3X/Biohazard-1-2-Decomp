/* FILE 2 ONLY | game > player > player_28_f2.c */
/* File 2's steps of several enemies, not yet sorted into their own folders, and four small pieces of the characters: an
   item in hand, healing, and where to stand at a wall. The enemies are known by their type numbers: 13, 12, 35, 16, 32,
   the scissortail (36), 18, 46, 49 (it shares the crow's code), 41 and 44; which creature most of them are is not
   known.

   An enemy runs one action at a time (act[0]: 1 its normal moves, 2 attacking, 3 hurt, 4 down or dead), a step of that
   action (act[1]) and pieces of the step (act[2]); each enemy kind has a table of step functions for each action, and
   each opening names the table its function sits in. The usual shape of a step: piece 0 starts an animation, piece 1
   plays it on and, when it ends, starts the enemy's next step. Contact on: bit 0 of contactFlags is clear and its blows
   can touch a character. Contact off: the bit is set, and a blow under way is dropped (attacks_in_progress.c). An
   attack turns contact on as it starts and off at its end. Frames: 30 a second; a count divided by gFrameStep (2 at 30
   a second, 1 at 60) is in 60ths of a second, so it lasts the same time either way. Distances are in game units; turns
   are 0x10000 to a full turn.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "enemy_motion.h"
#include "thing.h"
#include "object.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "model.h"
#include "talkcond.h"
#include "effect.h"
#include "zone.h"
#include "options.h"
#include "vu0.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "rwork.h"
#include "savedtarget.h"
#include "caterpillar.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"
#include "thanatos.h"
#include "actor_step.h"
#include "game_player_f2_decls.h"
#include "player_28_f2_decls.h"
#include "enums/scenario.h"
#include "enums/actor_type.h"
s32 Grid_FindOccupantUnder(u8 *area, f32 *pos);

void Actor_ChangeMotionSlow(Thing *t, s32 motion, f32 start);
void Enemy32_ChooseNextAction(Thing *t);
void Actor_StartMotionIfNew(Thing *t, s32 motion);
void func_005625B0(Thing *t, s32 a, s32 b);
void func_0057A6E0(Thing *t, s32 motion);
void Actor_ChangeMotion(Thing *t, s32 motion, f32 start);
void hand_actor_over_to_target(Thing *t);

extern void (*D_00717E68[])(Thing *t);
void Enemy_StartMotionF2(Thing *t, s16 motion, f32 start, f32 blend);
void start_motion_on_all_tracks_set_two(Thing *t, s32 motion, f32 start, f32 blend);
void Enemy_TiltBone(Thing *t, s32 a);
void func_00709C60(Thing *t, s32 a, f32 x);
s8 Enemy_AdvanceTracksAndLoop(DrawObjFull *o, f32 speed);
void Actor_PlayMotionOnAllTracks(Thing *t, s32 id);
void func_0056A330(Thing *t, s32 a, s32 b);
void Effect_SpawnForEnemy();

s32 Enemy_TakeCachedTarget(Thing *t);

/* A motion bank of a thing: its second byte is how many layers it drives. */
typedef struct {
    u8 pad0;
    u8 layers;          /* 0x01 */
} MotBank;

/* One entry of a character kind's motion table, with the start frames of its layers. */
typedef struct {
    s8 bank;            /* 0x00 */
    u8 pad1[7];
    s16 frame0;         /* 0x08 */
    s16 frame1;         /* 0x0A */
} MotEntry12;

/* The same for the short table (8 bytes an entry). */
typedef struct {
    s8 bank;            /* 0x00 */
    u8 pad1[3];
    s16 frame0;         /* 0x04 */
    s16 frame1;         /* 0x06 */
} MotEntry8;

void Actor_StartMotionTrack(Thing *t, MotBank *ms, s32 frame, u16 layer, f32 start, f32 blend);
extern void (*D_007186E0[])(Thing *t);
void Char_StartMotionIfNew(Thing *t, s32 motion, f32 start);
void request_spatial_actor_sound_bank12(Thing *o, s32 a, s32 b);
void Scissortail_ReactToHit(ActorD *a);
void func_00701FE0(ActorF2 *a);
void Enemy_ResetShapesAndDecide(Thing *t);
void Enemy44_PickMotion();
s8 Enemy44_AdvanceMotions(Thing *t, f32 speed);
void Enemy44_ChooseNextStep();

void func_0058D5F0(Thing *t, s32 a, s32 b);
void reroll_actor_step(Thing *t);
s32 Enemy_CheckDeathOrHit(Thing *t);
void func_0070DE40(Thing *t, u8 a, u8 b);

void Spots_Get(s32 x, s32 y);
f32 Angle_Sin16(s16 a);
f32 Angle_Cos16(s16 a);

void Char_SendUpdate(ActorD *t, s32 a);
s8 Item_CanUse(u8 item, ActorD *a);
void request_actor_sound_or_class1_remap(ActorD *a, s32 x);

/* Action 2 (attacking) of enemy type 13 (its action table is D_00717C20): once a frame it runs the current attack step
   from jtbl_249724 (Enemy13_StepAttack is one). On a step's first frame it shows the enemy at full colour.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00561D50(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_249724[t->act[1]](t);
}

/* An attack of the same enemy (from jtbl_249724): it plays its attack animation 0xF0. At animation frame 100 the blow
   starts: contact goes on, an effect appears above it (Effect_SpawnAboveActor) and it plays sound 0xD. hasGoal, which
   this enemy does not need for a goal, notes that this is done. When the animation ends it goes back to its normal
   moves (action 1, step 0), or with no health left it dies (action 4, step 2). The player sees it swing and hears the
   hit.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy13_StepAttack(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_StartMotionIfNew(t, 0xF0);
        t->hasGoal = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                func_005625B0(t, 1, 0);
            } else {
                func_005625B0(t, 4, 2);
            }
        } else if (!(t->layers[0].frame < 100.0f) && t->hasGoal == 0) {
            t->hasGoal = 1;
            Effect_SpawnAboveActor(t);
            t->contactFlags &= 0xFE; /* contact on */
            Sound_StartFromBank(t, 0xD, 1);
        }
        break;
    }
}

/* Hurt step 1 of the same enemy (action 3, from D_00717C20): it flinches from a hit with animation 0x12F once, then
   goes back to its normal moves (action 1, step 0), or with no health left it dies (action 4, step 2). Runs once a
   frame while the step lasts.
   In: t, the enemy. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StepHitReact1(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_StartMotionIfNew(t, 0x12F);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                func_005625B0(t, 1, 0);
            } else {
                func_005625B0(t, 4, 2);
            }
        }
        break;
    }
}

/* Hurt step 2 of the same enemy: the same flinch as Enemy_StepHitReact1 with animation 0x130, then back to its normal
   moves, or it dies with no health left.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00562040(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_StartMotionIfNew(t, 0x130);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                func_005625B0(t, 1, 0);
            } else {
                func_005625B0(t, 4, 2);
            }
        }
        break;
    }
}

/* Action 4 (down) of the same enemy (D_00717C20, entry 4): once a frame it runs the current step from jtbl_00717C48:
   step 0 knocked down (Enemy13_StepKnockedDown), 1 getting up (func_00562250), 2 dying (Enemy13_StepDie).
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_005620F0(Thing *t) {
    jtbl_00717C48[t->act[1]](t);
}

/* Step 0 of the same enemy's action 4: it is knocked down and lies there for a while. Runs once a frame while the step
   lasts; the player sees it fall (animation 0x131) and stay down.
   Pieces (act[2]):
     0  start animation 0x131, forget its targets, play sound 3, and add the animation's length (in 60ths of a second,
        divided by gFrameStep) to its wait (timer1)
     1  play the animation to its end
     2  hold the last frame until the wait runs out, then get up (action 4, step 1)
     5  (set from outside) lie at frame 150 of the animation, then piece 2
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy13_StepKnockedDown(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_StartMotionIfNew(t, 0x131);
        Enemy_ForgetTargets(t);
        request_spatial_actor_sound_bank12(t, 3, 0);
        t->timer1 += (s16)((s16)t->motionTracks[0].endFrame / gFrameStep);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        if (--t->timer1 < 0) {
            func_005625B0(t, 4, 1);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 5:
        t->act[2] = 2;
        start_motion_on_all_tracks_set_two(t, 0x131, 150.0f, 0.0f);
        break;
    }
}

/* Step 1 of the same enemy's action 4 (jtbl_00717C48, entry 1): it gets up after being knocked down. It plays animation
   0x132 once, its knock-down count goes back to 0 and its group is no longer marked down (gEnemySets dead 0), then it
   goes back to its normal moves. The player sees it rise.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00562250(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_StartMotionIfNew(t, 0x132);
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            func_005625B0(t, 1, 0);
        }
        break;
    }
}

/* Starts the same enemy's animation on all its animation layers (the parts of the model that animate on their own) when
   it is set up in a room: lying down (animation 0x131 at its frame 150) when it is in action 4, else its standing
   animation 0x64.
   In: t, the enemy. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StartIdleOrDeath(Thing *t) {
    if (t->act[0] == 4) {
        start_motion_on_all_tracks_set_two(t, 0x131, 150.0f, 0.0f);
        return;
    }
    start_motion_on_all_tracks_set_two(t, 0x64, 0.0f, 0.0f);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* A step of enemy type 12's normal moves (its waits come from func_0056A380): it plays animation 0x96 or 0x97 (by the
   lowest bit of its way, act[3]), with Enemy12_ReachForHead run on it each frame (it reaches for the target's head from
   frame 100 to 4 frames past the animation's end), and part 4 of its model squashed to three quarters of its height;
   then it goes back to its normal moves (action 1, step 0).
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00569B70(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_PlayMotionOnAllTracks(t, (t->act[3] & 1) + 0x96);
        Enemy12_ReachForHead((ActorF2 *)t, 0, 100.0f, 4.0f + t->motionTracks[0].endFrame);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            func_0056A330(t, 1, 0);
        }
        Enemy12_ReachForHead((ActorF2 *)t, 1, 100.0f, 4.0f + t->motionTracks[0].endFrame);
        flmatScaleFactor33(((FlBone **)t->model->blockTable)[4]->local, 1.0f, 0.75f, 1.0f);
        break;
    }
}

/* Action 2 (attacking) of enemy type 12: once a frame it runs the current step from jtbl_249740 (two attack steps).
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00569C70(Thing *t) {
    jtbl_249740[t->act[1]](t);
}

/* The grab of enemy type 35 (action 2, step 0): it plays animation 0x15E with sound 0xF, its contact on. When the
   animation ends it goes back to its normal moves; if the grab caught someone first (grabAnswer 1) and it takes them as
   its target (Enemy_TakeCachedTarget), it marks enemyFlags 0x2000 and starts holding them (action 2, step 1). The
   player sees it lunge and, if it catches them, hold on.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00579C50(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        func_0057A6E0(t, 0x15E);
        t->grabAnswer = 0;
        t->contactFlags &= 0xFE; /* contact on */
        Sound_StartFromBank(t, 0xF, 1);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy_SetAction(t, 1, 0);
        } else if (t->grabAnswer == 1) {
            if (Enemy_TakeCachedTarget(t)) {
                t->enemyFlags |= 0x2000;
                Enemy_SetAction(t, 2, 1);
            }
        }
        break;
    }
}

/* An action of the same enemy in which nothing can hit it and players' and partners' aim skips it (enemyFlags 0x201):
   once a frame it runs the current step from D_00717E68, then tilts part 3 of its model a little toward its count
   (Enemy_TiltBone; what the tilt shows is not worked out yet).
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00579FA0(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    D_00717E68[t->act[1]](t);
    Enemy_TiltBone(t, 0);
}

/* The same enemy gets up after being knocked down: it plays animation 0x12D once, its knock-down count goes back to 0
   and its group is no longer marked down, then it goes back to its normal moves.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0057A140(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        func_0057A6E0(t, 0x12D);
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy_SetAction(t, 1, 0);
        }
        break;
    }
}

/* Starts the same enemy's animation on all its layers when it is set up in a room: lying down (animation 0x12C at its
   frame 110) in action 4, else its standing animation 0x64.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0057A730(Thing *t) {
    if (t->act[0] == 4) {
        start_motion_on_all_tracks_set_two(t, 0x12C, 110.0f, 0.0f);
        return;
    }
    start_motion_on_all_tracks_set_two(t, 0x64, 0.0f, 0.0f);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Starts animation id on every animation layer of an enemy (the parts of its model that animate on their own), each
   layer from its own start frame. Its kind's animation table (gEnemyMotionTables, 12 bytes an animation) gives which
   set of animations to use and the frames for the first two layers; layers past the second use the first's. Many
   enemies' "set animation" helpers call it.
   In: t, the enemy; id, the animation; start, its first frame; blend, the animation frames to blend over. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StartMotionLayers(Thing *t, s16 id, f32 start, f32 blend) {
    MotEntry12 *table = gEnemyMotionTables[t->kind];
    MotEntry12 *entry;
    s32 frames[2];
    s32 frame;
    s32 i;
    MotBank *bank;

    if (table != NULL) {
        i = 0;
        entry = &table[id];
        bank = t->motions[entry->bank];
        t->motion = id;
        frames[0] = entry->frame0;
        frames[1] = entry->frame1;
        for (; i < bank->layers; i++) {
            frame = i < 2 ? frames[i] : frames[0];
            Actor_StartMotionTrack(t, bank, frame, i, start, blend);
            t->layers[i].motion = frame;
        }
    }
}

/* File 2's form of Enemy_StartMotionLayers, with the shorter animation table (8 bytes an animation): a layer marked to
   keep its own animation this once (byte 0x1FF of the layer, set by a step that plays something there) is left alone
   and the mark is cleared. Many characters' and enemies' "change animation" helpers call it.
   In: t, the enemy; id, the animation; start, its first frame; blend, the animation frames to blend over. Out: nothing.
   Name: worked out from what it does (the F2 marks it as File 2's form).

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StartMotionF2(Thing *t, s16 id, f32 start, f32 blend) {
    MotEntry8 *table = (MotEntry8 *)gEnemyMotionTables[t->kind];
    MotEntry8 *entry;
    s32 frames[2];
    s32 frame;
    s32 i;
    MotBank *bank;
    u8 *layer;
    u8 *mark;

    if (table != NULL) {
        i = 0;
        entry = &table[id];
        bank = t->motions[entry->bank];
        t->motion = id;
        frames[0] = entry->frame0;
        frames[1] = entry->frame1;
        for (; i < bank->layers; i++) {
            layer = (u8 *)t + (i << 5);
            mark = layer + 0x1FF;
            if (*mark == 0) {
                frame = i < 2 ? frames[i] : frames[0];
                Actor_StartMotionTrack(t, bank, frame, i, start, blend);
                *(s16 *)(layer + 0x1F2) = frame;
            } else {
                *mark = 0;
            }
        }
    }
}

/* Action 1 (normal moves) of enemy type 16, the water enemy (its action table is D_007186C0): once a frame it counts
   how often it came near each player (Enemy_UpdatePlayerInterest), looks for a target in steps 2 to 4 (the steps in
   which it watches), and runs the current step from D_007186E0. The player sees it move in the water.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0058B9D0(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0xC);
    if (t->act[1] >= 2 && t->act[1] < 5) {
        Enemy_PickTarget(t, 0xFA);
    }
    D_007186E0[t->act[1]](t);
}

/* Step 0 of the water enemy's normal moves: it plays animation 0 once, then rests (Enemy_ResetToIdle). If it sees a
   target within its sight meanwhile (Enemy_PickTarget), Enemy16_ChooseStep picks what to do about it, and when it is
   above the water (posture 0) it cries out (sound 4 or 5).
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0058BA50(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Char_StartMotionIfNew(t, 0, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy_ResetToIdle(t);
        } else if (Enemy_PickTarget(t, 0xFA)) {
            Enemy16_ChooseStep(t);
            if (t->posture == 0) {
                request_spatial_actor_sound_bank12(t, (random_number(1) & 1) + 4, 0);
            }
        }
        break;
    }
}

/* Step 2 of the water enemy's normal moves: it plays animation 0 until its wait (timer1, frames at 30 a second) runs
   out, then Enemy16_ChooseStep picks its next move.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0058BCD0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Char_StartMotionIfNew(t, 0, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (--t->timer1 <= 0) {
            Enemy16_ChooseStep(t);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* How far below the water line type 16 is put as it starts to dive or to rise; its animation does the rest. */
#define WATER_START_DEPTH 108.0f

/* Step 5 of the water enemy's normal moves: it dives. It is put 108 game units below the water line, plays animation 8
   once with nothing able to hit it, and stays under (posture 1); then Enemy16_ChooseStep picks its next move. The
   player sees it sink out of sight.
   In: t, the enemy. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StepSubmerge(Thing *t) {
    t->noFloor = 1; /* it is not put on the floor */
    t->moveFlags |= 8; /* for this frame: it moves as far as its animation does */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->pos[1] = t->waterY - WATER_START_DEPTH;
        Char_StartMotionIfNew(t, 8, 0.0f);
        t->posture = 1;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy16_ChooseStep(t);
        }
        break;
    }
}

/* Step 6 of the water enemy's normal moves: it rises. It is put 108 game units below the water line, plays animation 7
   once with nothing able to hit it, and is above the water again (posture 0); then Enemy16_ChooseStep picks its next
   move. Enemy_StepSubmerge is its dive.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0058C310(Thing *t) {
    t->noFloor = 1; /* it is not put on the floor */
    t->moveFlags |= 8; /* for this frame: it moves as far as its animation does */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->pos[1] = t->waterY - WATER_START_DEPTH;
        Char_StartMotionIfNew(t, 7, 0.0f);
        t->posture = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy16_ChooseStep(t);
        }
        break;
    }
}

/* Action 3 (hurt) of the water enemy (D_007186C0, entry 3): once a frame it marks its group as hurt (gEnemySets flag
   0x10), once its health is gone nothing can hit it, and it runs the current hurt step from jtbl_249798
   (Enemy16_StepFlinch, func_0058D080).
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0058CFA0(Thing *t) {
    if (t->hp <= 0) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    gEnemySets[t->set].dead |= 0x10;
    jtbl_249798[t->act[1]](t);
}

/* Hurt step 0 of the water enemy: it flinches above the water (animation 0xE once, posture 0), then Enemy16_ChooseStep
   picks its next move.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy16_StepFlinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Char_StartMotionIfNew(t, 0xE, 0.0f);
        t->posture = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy16_ChooseStep(t);
        }
        break;
    }
}

/* Action 2 (attacking) of the water enemy (D_007186C0, entry 2): once a frame it runs the current attack step from
   D_00718700 (Enemy16_StepLungeAndDive and four more).
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0058C570(Thing *t) {
    ((void (**)(Thing *))D_00718700)[t->act[1]](t);
}

/* Attack step 0 of the water enemy: it lunges, then swims on under the surface. Runs once a frame while the step lasts.
   Pieces (act[2]):
     0  turn its contact on, play the lunge (animation 9) with two sounds, above the water (posture 0)
     1  when the lunge ends, its contact off
     2  put it 158 game units below the water line (deeper than its dive's 108), swimming (animation 2, posture 1), for
        60 / gFrameStep frames (one second)
     3  swim at its speed until that time runs out, then Enemy16_ChooseStep picks its next move
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy16_StepLungeAndDive(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* match: the original turns contact on twice; with one of the lines gone it is 3 instructions short. */
        t->contactFlags &= 0xFE;
        t->contactFlags &= 0xFE;
        Char_StartMotionIfNew(t, 9, 0.0f);
        Sound_StartFromBank(t, 0x39, 1);
        Sound_StartFromBank(t, 0x3A, 1);
        t->posture = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->contactFlags |= 1; /* contact off */
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        t->pos[1] = t->waterY - 158.0f;
        Char_StartMotionIfNew(t, 2, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->timer1 = 60 / gFrameStep;
        t->posture = 1;
        break;
    case 3:
        if (--t->timer1 < 0) {
            Enemy16_ChooseStep(t);
        }
        /* move the animation on at its swimming speed */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow][1]);
        break;
    }
}

/* Hurt step 1 of the water enemy: it dies. Nothing can hit it and players' and partners' aim skips it. It plays its
   death animation 0xF once, above the water, then goes to action 4 (dead), step 0.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0058D080(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    t->enemyFlags |= 0x301; /* players' aim skips it (1), partners too (0x200), and 0x100 (not known yet) */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Char_StartMotionIfNew(t, 0xF, 0.0f);
        t->posture = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            func_0058D5F0(t, 4, 0);
        }
        break;
    }
}

/* Action 4 (dead) of the water enemy (D_007186C0, entry 4): once a frame it runs the current step from jtbl_2497A0
   (Enemy16_StepLieDead).
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0058D130(Thing *t) {
    jtbl_2497A0[t->act[1]](t);
}

/* Dead step 0 of the water enemy: it lies dead. Nothing can hit it and the aim skips it. On its first frame its health
   is set to 0, it turns back 0x416B (about a quarter turn) when it comes from the death animation 0xF, plays animation
   0x10, and its group is marked dead; then the animation plays on. Piece 5 (set from outside) starts the animation
   again.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy16_StepLieDead(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    t->enemyFlags |= 0x301; /* players' aim skips it (1), partners too (0x200), and 0x100 (not known yet) */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->hp = 0; /* no health left */
        if (t->motion == 0xF) {
            t->rot[1] -= 0x416B;
        }
        Char_StartMotionIfNew(t, 0x10, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        gEnemySets[t->set].dead = 1;
        t->posture = 0;
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        t->act[2] = 1;
        Char_StartMotionIfNew(t, 0x10, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    }
}

/* Starts the water enemy's animation when it is set up in a room: lying dead (animation 0x10) in action 4, else its
   first animation (0).
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0058DA60(Thing *t) {
    if (t->act[0] == 4) {
        Enemy_StartMotionF2(t, 0x10, 0.0f, 0.0f);
    } else {
        Enemy_StartMotionF2(t, 0, 0.0f, 0.0f);
    }
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Step 15 of enemy type 32's normal moves (D_0071C400): it plays animation 0xF to its end, then goes on to action 1,
   step 5.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D6720(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_ChangeMotionSlow(t, 0xF, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Actor_SetAction(t, 1, 5);
        }
        break;
    }
}

/* Step 16 of the same enemy: it plays animation 0x10 to its end, then goes on to action 1, step 5.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D67B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_ChangeMotionSlow(t, 0x10, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Actor_SetAction(t, 1, 5);
        }
        break;
    }
}

/* An attack of the same enemy (step 1 of its attack table D_0071C450): it strikes with animation 0x11, its contact on.
   Its cry is sound 0xCD in Wild Things' room 0xC and in Showdown 1 to 3, else sound 0x2E. When the animation ends its
   contact goes off and Enemy32_ChooseNextAction picks what to do next. The player sees it lunge with a cry.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D6F60(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->contactFlags &= 0xFE; /* contact on */
        Actor_ChangeMotionSlow(t, 0x11, 0.0f);
        if ((gOptions.scenario == SCENARIO_WILD_THINGS && gOptions.room == 0xC) ||
            (gOptions.scenario >= SCENARIO_SHOWDOWN_1 && gOptions.scenario <= SCENARIO_SHOWDOWN_3)) {
            Sound_StartFromBank(t, 0xCD, 1);
        } else {
            Sound_StartFromBank(t, 0x2E, 1);
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->contactFlags |= 1; /* contact off */
            Enemy32_ChooseNextAction(t);
        }
        break;
    }
}

/* An attack of the same enemy (step 2 of D_0071C450): enemies whose unk_4 is 3 or 5 strike with animation 0x13 and
   sounds 0x31 and 0x32; the others with animation 0x12 and sounds 0x2F and 0x30. Its contact is on until the end; then
   Enemy32_ChooseNextAction picks what to do next.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D7060(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->contactFlags &= 0xFE; /* contact on */
        if (t->unk_4 == 3 || t->unk_4 == 5) {
            Actor_ChangeMotionSlow(t, 0x13, 0.0f);
            Sound_StartFromBank(t, 0x31, 1);
            Sound_StartFromBank(t, 0x32, 1);
        } else {
            Actor_ChangeMotionSlow(t, 0x12, 0.0f);
            Sound_StartFromBank(t, 0x2F, 1);
            Sound_StartFromBank(t, 0x30, 1);
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->contactFlags |= 1; /* contact off */
            Enemy32_ChooseNextAction(t);
        }
        break;
    }
}

/* An attack of the same enemy (step 7 of D_0071C450): it strikes with animation 0x14, its contact on until the end;
   then Enemy32_ChooseNextAction picks what to do next.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D7900(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->contactFlags &= 0xFE; /* contact on */
        Actor_ChangeMotionSlow(t, 0x14, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->contactFlags |= 1; /* contact off */
            Enemy32_ChooseNextAction(t);
        }
        break;
    }
}

/* The same enemy's death: nothing can hit it; its knock-down count goes back to 0, it plays its death animation 0x16
   and goes to action 4 (dead) when that ends. In room 0x1B, one second in (60 / gFrameStep frames), it raises event
   flag 0x3C as ours, unless that flag is already up (bit 0x10000000 of the event flags' word D_0048FFF4). What the flag
   starts is not worked out yet.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy32_StepDie(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->knockDown = 0;
        Actor_ChangeMotionSlow(t, 0x16, 0.0f);
        t->timer1 = 60 / gFrameStep;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Actor_SetAction(t, 4, 0);
        }
        if (t->room == 0x1B) {
            if (--t->timer1 == 0) {
                if (!(D_0048FFF4[0] & 0x10000000)) {
                    EvFlag_PutAsOurs(0x3C, 1);
                }
            }
        }
        break;
    }
}

/* Starts the same enemy's animation when it is set up in a room: lying dead (animation 0x17) in action 4, else its
   first animation (0).
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D9E40(Thing *t) {
    if (t->act[0] == 4) {
        Enemy_StartMotionF2(t, 0x17, 0.0f, 0.0f);
    } else {
        Enemy_StartMotionF2(t, 0, 0.0f, 0.0f);
    }
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Puts an enemy at the one of four fixed spots in the room (D_0071C3B0, each with its heading in D_249AC8) that is
   nearest to any shown player, counted only within 1000 game units. The player sees the enemy appear near them.
   In: a, the enemy; distOut, where to put the distance (may be left out). Out: the spot's number (0 to 3), or -1 for
   none.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 snap_actor_to_nearest_point(ActorD *a, f32 *distOut) {
    s16 i;
    s16 j;
    s16 bestIdx = -1;
    f32 *epos;
    f32 best = 1000.0f;
    f32 d;

    for (i = 0; i < gCharacterCount; i++) {
        if (gPlayers[i].active != 0 && gPlayers[i].visible != 0) {
            epos = gPlayers[i].pos;
            for (j = 0; j < 4; j++) {
                d = flvecCalcDistance(epos, (f32 *)&D_0071C3B0[j]);
                if (!(best <= d)) {
                    best = d;
                    bestIdx = j;
                }
            }
        }
    }
    if (bestIdx >= 0) {
        *(Vec3 *)a->pos = D_0071C3B0[bestIdx];
        a->rot[1] = D_249AC8[bestIdx];
        if (distOut != NULL) {
            *distOut = best;
        }
    }
    return bestIdx;
}

/* Finds the door a roaming enemy takes next and gets its spot (Spots_Get): from room 4 when unhurt (top flag byte 0) it
   is door 5; else the door toward the next room on its group's route (EnemySet_NextRouteRoom, then func_005DA960 for
   the door).
   In: a, the enemy; x, passed on to Spots_Get. Out: the door's number, or 0xFF for none.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_005DA710(ActorD *a, s32 x) {
    s32 result = -1;
    s8 type;

    if (a->unkBB8.byte[3] == 0 && a->room == 4) {
        Spots_Get(x, 5);
        return 5;
    }
    type = EnemySet_NextRouteRoom(&gEnemySets[a->set]);
    if (type > 0) {
        result = func_005DA960(a->room, type & 0xFF);
        if (result >= 0) {
            Spots_Get(x, result & 0xFF);
        }
    }
    return result & 0xFF;
}

/* The File 2 scissortail's step 0 of its moving action (D_0071F680): it stands with the animation numbered by its way
   (act[3]) for one round (or until its count of rounds runs out with animation 0), then picks a new moving step
   (reroll_actor_step). If it sees a target meanwhile it chooses what to do about it (Scissortail_ReactToTarget). Pieces
   0xA and 0xB, which another step sets, play its animation 6 to its end first (Scissortail_PlayMotion6).
   In: t, the scissortail. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0062A330(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, t->act[3]);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (t->act[3] != 0) {
            t->timer1 = 1;
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) { /* 2: gone round once */
            if (--t->timer1 <= 0) {
                reroll_actor_step(t);
            }
        } else if (Enemy_LookForTarget(t)) {
            Scissortail_ReactToTarget(t);
        }
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(t);
        break;
    }
}

/* The scissortail's step 1 of its moving action: it plays animation 7 once, then picks a new moving step; a target seen
   meanwhile is answered (Scissortail_ReactToTarget). Pieces 0xA and 0xB play its animation 6 first.
   In: t, the scissortail. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0062A430(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, 7);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            reroll_actor_step(t);
        } else if (Enemy_LookForTarget(t)) {
            Scissortail_ReactToTarget(t);
        }
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(t);
        break;
    }
}

/* Step 1 of the File 2 scissortail's action 4 (D_0071F6F0): it gets up after being struck down. It plays animation 0x28
   once; its group's timer is set to 0xFF (what it times is not worked out yet), its knock-down count goes back to 0 and
   its group is no longer marked down. Then, with health left, it answers the hit (Scissortail_ReactToHit); with none it
   goes down again (action 4, step 0).
   In: t, the scissortail. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0062D0A0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, 0x28);
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                Scissortail_ReactToHit((ActorD *)t);
            } else {
                Scissortail_SetAction(t, 4, 0);
            }
        }
        break;
    }
}

/* Starts the scissortail's animation for the move reactions.c chose (Scissortail_StepSurfaceTurn): animation 8 for
   moves 2 and 6, animation 9 for move 7, else animation 0, from the start.
   In: t, the scissortail; k, the move. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Scissortail_StartMotion8Or9(Thing *t, s8 k) {
    switch (k) {
    case 2:
    case 6:
        Scissortail_StartMotion(t, 8);
        break;
    case 7:
        Scissortail_StartMotion(t, 9);
        break;
    default:
        Scissortail_StartMotion(t, 0);
        break;
    }
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Online, for this machine's own player: once its hit count (unkFCA, set by func_00631C50 when a hit lands while it
   holds a weapon of gWeapons kind 8) is not 0, it sends the other machines update kind 6 (what it holds) and clears the
   count. The action checks, item drops and struggles call it.
   In: t, the character. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00631CE0(ActorD *t) {
    if (t->type == ACTOR_TYPE_PLAYER && t->kind == gGame.playerNo && (gWeapons[t->unkCB8][0] & 8) && t->unkFCA != 0) {
        Char_SendUpdate(t, 6); /* (online) tell the other players' machines (update kind 6) */
        t->unkFCA = 0;
    }
}

/* Uses the item a character asked to use this frame (unkC8C), once a frame for the characters in our room. It clears
   the "asked" mark (the top status bit) first. This machine's own player uses it when Char_UseHandItem
   allows. Another player with an item marked 0x40 in the room's items only plays a sound. An NPC asks Item_CanUse: 0
   only a sound, 1 use it when Char_UseHandItem allows, any other answer use it. Anyone else uses it. The player sees
   the item used (or hears it fail).
   In: a, the character. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void update_held_item(ActorD *a) {
    u8 item = a->unkC8C;

    a->unkBB8.word &= 0x7FFFFFFF;
    if (item == 0) {
        return;
    }
    if (a->type == ACTOR_TYPE_PLAYER && a->kind == gGamePlayerNo[0]) {
        if (Char_UseHandItem(a, item) != 0) {
            Char_FireHeldWeapon((DrawObjFull *)a, item);
        }
    } else {
        if (a->type == ACTOR_TYPE_PLAYER && (gRoomItems[item].flags & 0x40) != 0) {
            request_actor_sound_or_class1_remap(a, 1);
            return;
        }
        if (a->type == ACTOR_TYPE_NPC) {
            switch (Item_CanUse(item, a)) {
            case 0:
                request_actor_sound_or_class1_remap(a, 1);
                return;
            case 1:
                if (Char_UseHandItem(a, item) == 0) {
                    return;
                }
                break;
            }
        }
        Char_FireHeldWeapon((DrawObjFull *)a, item);
    }
}

/* Heals a character by mode, then tells the other players' machines (update kind 0xE, its health): 1 full health; 2
   stops bleeding; 3 cures poison; 4 and 9 all three; 5 both bleeding and poison; 6 health and bleeding; 7 health and
   poison; 8 and any other, nothing (and no message). Item_ApplyHealing (a herb or spray) and Char_TakePendingHit call
   it.
   In: a, the character; mode, what to heal. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_Heal(ActorD *a, u8 mode) {
    switch (mode) {
    case 1:
        a->hp = a->maxHp;
        break;
    case 2:
        a->unkBB8.word &= ~1;
        break;
    case 3:
        a->unkBB8.word &= ~2;
        break;
    case 4:
        a->hp = a->maxHp;
        a->unkBB8.word &= ~1;
        a->unkBB8.word &= ~2;
        break;
    case 5:
        a->unkBB8.word &= ~1;
        a->unkBB8.word &= ~2;
        break;
    case 6:
        a->hp = a->maxHp;
        a->unkBB8.word &= ~1;
        break;
    case 7:
        a->hp = a->maxHp;
        a->unkBB8.word &= ~2;
        break;
    case 8:
        return;
    case 9:
        a->hp = a->maxHp;
        a->unkBB8.word &= ~1;
        a->unkBB8.word &= ~2;
        break;
    default:
        return;
    }
    Char_SendUpdate(a, 0xE); /* (online) tell the other players' machines (update kind 0xE) */
}

/* Works out where a character stands to face a wall it touched: dist game units out from the touched point (unk524), on
   the wall's outward side (probeNormal), facing the wall; it keeps the spot and heading in standPos and standHeading.
   When range is not 0 it answers 0 (no spot) if the character faces more than range away from that heading (0x10000 a
   full turn). It reads as the start of a wall action (pushing, climbing).
   In: a, the character; range, the most it may face away; dist, how far from the wall. Out: 1 with the spot kept, else
   0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_FindStandSpot(ActorD *a, s16 range, f32 dist) {
    f32 origin[3];
    s16 ang;

    origin[0] = 0.0f;
    origin[1] = 0.0f;
    origin[2] = 0.0f;
    ang = Geom_HeadingTo(origin, a->probeNormal);
    if (range != 0) {
        if (!(flAbs((s16)(a->rot[1] - (ang + 0x7FFF + 1))) <= range)) {
            return 0;
        }
    }
    a->standPos[0] = a->unk524 + dist * Angle_Sin16(ang);
    a->standPos[2] = a->unk52C + dist * Angle_Cos16(ang);
    a->standPos[1] = a->pos[1];
    a->standHeading = ang + 0x7FFF + 1;
    return 1;
}

/* Asks Grid_FindOccupantUnder about the point 100 game units past the character's stand spot, in the way it faces (by
   the nearest quarter turn), with the room object at unkCC0. What that test answers (a free square for a box to be
   pushed into, as a guess) is not worked out yet.
   In: a, the character. Out: 1 or 0, the test's answer.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_IsAheadClear(ActorD *a) {
    f32 p[3];

    p[0] = a->standPos[0];
    p[1] = a->pos[1];
    p[2] = a->standPos[2];
    switch (((a->rot[1] + 0x2000) & 0xC000) >> 14) {
    case 0:
        p[2] += 100.0f;
        break;
    case 1:
        p[0] += 100.0f;
        break;
    case 2:
        p[2] -= 100.0f;
        break;
    case 3:
        p[0] -= 100.0f;
        break;
    }
    return Grid_FindOccupantUnder(&a->unkCC0, p) != 0;
}

/* Step 0 of enemy type 18's normal moves (f2_D_00720130, entry 0): it stands with animation 0 for its count of rounds
   (timer1), then picks its next action (Enemy_PickNextAction). If it sees a target meanwhile it goes after it
   (hand_actor_over_to_target).
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00654A80(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_ChangeMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) { /* 2: gone round once */
            if (--t->timer1 <= 0) {
                Enemy_PickNextAction(t);
            }
        } else if (Enemy_PickTarget(t, 0xFA)) {
            hand_actor_over_to_target(t);
        }
        break;
    }
}

/* Step 3 of the same enemy's action 1 (and step 2 of its action 2): it stands with animation 0 until its wait (timer1,
   frames at 30 a second) runs out, then goes after its target.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00654FD0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_ChangeMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (--t->timer1 <= 0) {
            hand_actor_over_to_target(t);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* An attack of the same enemy (action 2, step 3): animation 0x1B with sound 0xB, its contact on until the end; then it
   goes after its target again.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00656BF0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->contactFlags &= 0xFE; /* contact on */
        Actor_ChangeMotion(t, 0x1B, 0.0f);
        Sound_StartFromBank(t, 0xB, 1);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->contactFlags |= 1; /* contact off */
            hand_actor_over_to_target(t);
        }
        break;
    }
}

/* An attack of the same enemy (action 2, step 5): animation 0x1E with sounds 0xCA and 0xCB, its contact on until the
   end; then action 1, step 0xD (not worked out yet).
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00656E00(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->contactFlags &= 0xFE; /* contact on */
        Actor_ChangeMotion(t, 0x1E, 0.0f);
        Sound_StartFromBank(t, 0xCA, 1);
        Sound_StartFromBank(t, 0xCB, 1);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->contactFlags |= 1; /* contact off */
            Enemy_ChangeAction(t, 1, 0xD);
        }
        break;
    }
}

/* A hurt step of the same enemy (action 3, step 0): animation 0xE to its end, then it goes down (action 4, step 0).
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00657120(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_ChangeMotion(t, 0xE, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy_ChangeAction(t, 4, 0);
        }
        break;
    }
}

/* A hurt step of the same enemy (action 3, step 2): it flinches with animation 0xC once, then goes after its target
   again, or with no health left goes on to action 3, step 4.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00657410(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_ChangeMotion(t, 0xC, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                hand_actor_over_to_target(t);
            } else {
                Enemy_ChangeAction(t, 3, 4);
            }
        }
        break;
    }
}

/* A hurt step of the same enemy (action 3, step 3): the same flinch as func_00657410 with animation 0xD.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_006574B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_ChangeMotion(t, 0xD, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                hand_actor_over_to_target(t);
            } else {
                Enemy_ChangeAction(t, 3, 4);
            }
        }
        break;
    }
}

/* A hurt step of the same enemy (action 3, step 4): the same as func_00657120 (animation 0xE, then down, action 4, step
   0); a second copy.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void f2_func_00657550(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_ChangeMotion(t, 0xE, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy_ChangeAction(t, 4, 0);
        }
        break;
    }
}

/* A hurt step of the same enemy (action 3, step 6): it flinches with animation 0x10 once, then goes after its target
   again, or with no health left goes to action 4, step 4 (Boss_DeathUnderbelly).
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_006575E0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_ChangeMotion(t, 0x10, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                hand_actor_over_to_target(t);
            } else {
                Enemy_ChangeAction(t, 4, 4);
            }
        }
        break;
    }
}

/* Step 0 of the same enemy's action 4 (down): it falls with animation 0x11, first turned so it lies the way the last
   animation left it (0x71C7, about 0.44 of a full turn, after animation 0xE; half a turn after 0xF). When the animation
   ends it goes to action 4, step 1, or to step 2 (Enemy_DeathCollapse) with no health left.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_006577B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->motion == 0xE) {
            t->rot[1] += 0x71C7;
        } else if (t->motion == 0xF) {
            t->rot[1] += -0x8000;
        }
        Actor_ChangeMotion(t, 0x11, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                Enemy_ChangeAction(t, 4, 1);
            } else {
                Enemy_ChangeAction(t, 4, 2);
            }
        }
        break;
    }
}

/* Action 1 of enemy type 46 (jtbl_0074E9E0), which waits for the story: it stands with animation 0 until event flag
   0x55 is up (bank 6), then plays animation 1 to its end, with an effect at its start (Effect_SpawnForEnemy), then
   fades out, 8 a frame off its see-through amount, and is hidden in action 4 (Actor_Hide). What raises the flag is not
   worked out yet.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F20D0(Thing *t) {
    u8 alpha;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy_StartMotionBlended(t, 0);
        break;
    case 1:
        if (gWorldState.flagBanks[6][2] & 0x200000) { /* event flag 0x55 */
            t->act[2]++; /* on to the next piece */
            Enemy_StartMotionBlended(t, 1);
            Effect_SpawnForEnemy(t, 0);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        alpha = t->color[3];
        if (alpha <= 7) {
            t->color[3] = 0xFF;
            t->visible = 0; /* not drawn */
            t->act[0] = 4;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
        } else {
            t->color[3] = alpha - 8;
        }
        break;
    }
}

/* Step 7 of enemy type 49's normal moves (D_0074EC50). Type 49 has its own copy of the crow's code, and its functions
   were named for the crow. It plays animation 7 without moving by it, and from animation frame 20 on goes on to action
   1, step 8 (moving by its animation again).
   In: t, the crow. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F3A70(Thing *t) {
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy_SetMotion(t, 7, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 20.0f)) {
            t->skipRootMotion = 0;
            Enemy_EnterActionStep(t, 1, 8);
        }
        break;
    }
}

/* Piece 0 of type 49's take-off (func_006F4D40, func_006F5500): it levels out (no tilt), sets its climb time to 30 /
   gFrameStep frames (half a second) and its climb speed to 4 game units a frame, and starts animation 9. The player
   sees the crow begin to lift off.
   In: t, the crow. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F4DE0(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->rot[2] = 0;
    t->rot[0] = 0;
    t->timer1 = 30 / gFrameStep;
    t->accel[1] = 4.0f;
    Enemy_SetMotion(t, 9, 0.0f);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Piece 1 of type 49's take-off: it climbs by its speed each frame, without moving by its animation (those whose unk_4
   is not 0 stop 20 game units under the room's ceiling), turning toward its target by at most its turn speed. When the
   climb time runs out it starts animation 0xA and cries (sound 8). File 2's copy of the crow's Crow_AttackClimb.
   In: t, the crow. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F4E50(Thing *t) {
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    t->pos[1] += t->accel[1];
    if (t->unk_4 != 0 && D_0047092C[0] - 20.0f <= t->pos[1]) {
        t->pos[1] = D_0047092C[0] - 20.0f;
    }
    t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed2);
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 < 0) {
        t->act[2]++; /* on to the next piece */
        Enemy_SetMotion(t, 0xA, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        request_spatial_actor_sound_bank12(t, 8, 0);
    }
}

/* Step 0 of type 49's hurt action (jtbl_0074ECB0): it plays animation 0x10 to its end, then animation 7 from its frame
   20, and goes on to action 1, step 8.
   In: t, the crow. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F5A60(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy_SetMotion(t, 0x10, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy_SetMotion(t, 7, 20.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            Enemy_EnterActionStep(t, 1, 8);
        }
        break;
    }
}

/* Enemy type 49 appears (action 10, step 0; jtbl_24A410): it is shown at full colour, off the floor. Nothing can hit it
   (noHitTimer), and the aim of players and partners skips it (enemyFlags 1 and 0x200; 8 is not known yet). It plays
   animation 7 from frame 20 for 10 frames (a third of a second) for each count in its setting params[8], then goes on
   to action 1, step 8.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy49_StepAppear(Thing *t) {
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        t->timer1 = t->params[8] * 10;
        t->unkD27 = 0;
        Enemy_SetMotion(t, 7, 20.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Enemy_SetFullColour(t);
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterActionStep(t, 1, 8);
        }
        break;
    }
}

/* Enemy type 41, which walks between rooms, waits off the floor where nothing can hit it (action 11, step 1): it plays
   its animation until its wait (timer1, frames) runs out, then gets ready for its next choice (func_00701FE0).
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy41_StepWaitUntouchable(Thing *t) {
    t->moveFlags = MOVE_NO_WALLS | MOVE_KEEP_FLOOR | MOVE_UNSCALED;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->act[3] = 0;
            t->hiddenStep = 0; /* no longer hidden */
            func_00701FE0((ActorF2 *)t);
        }
        break;
    }
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
}

/* Step 2 of the same enemy's table D_0074FF80: it plays animation 0x1B (blended over 10 animation frames) with its
   contact off, then gets ready for its next choice (func_00701FE0). Started at piece 0xFF (by another machine's
   message) it first marks message 0x43 to send to the other machines, then runs on into piece 0.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_007000E0(Thing *t) {
    switch (t->act[2]) {
    default:
        return;
    case 0xFF:
        t->tellOthers = 0x43;
    case 0:
        t->act[2] = 1;
        t->contactFlags |= 1; /* contact off */
        Enemy41_StartMotion(t, 0x1B, 0, 0.0f, 10.0f);
        Actor_ClearTrackRestartMarks(t);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            func_00701FE0((ActorF2 *)t);
        }
        break;
    }
}

/* The same enemy's hurt step (all four entries of D_0074FFD0): it flinches from a hit, and nothing can hit it
   meanwhile. Started at piece 0 it first answers the hit (Enemy_RunHitReaction); started at piece 0xFF (from another
   machine) it marks message 0x3E for the others; both then run on. If it was in the animation whose number D_0071A0D4
   holds, it turns half round and the turn kept in bone 1 of its model is reset. It plays the flinch for where it was
   hit (D_24A590, by hitWhere), blended over 15 animation frames, then gets ready for its next choice.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00701AC0(Thing *t) {
    t->moveFlags = MOVE_NO_HITS;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x3E;
        }
        t->act[2] = 1;
        if (D_0071A0D4[0] == t->motionTracks[0].motion) {
            t->rot[1] += -0x8000;
            flmatInit33((f32 *)((FlBone **)t->model->blockTable)[1]->local);
        }
        Enemy41_StartMotion(t, D_24A590[t->hitWhere], 0, 0.0f, 15.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            func_00701FE0((ActorF2 *)t);
        }
        break;
    }
}

/* The second kind of type 41 (its functions end in B) waits off the floor where nothing can hit it: at piece 0 or 0xFF
   it counts its wait (timer1, frames) down, then Enemy_ResetShapesAndDecide picks its next move.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy41_StepWaitUntouchableB(Thing *t) {
    t->moveFlags = MOVE_NO_WALLS | MOVE_KEEP_FLOOR | MOVE_UNSCALED;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0xFF:
    case 0:
        if (--t->timer1 <= 0) {
            t->act[2] = 1;
            t->act[3] = 0;
            t->hiddenStep = 0; /* no longer hidden */
            Enemy_ResetShapesAndDecide(t);
        }
        break;
    }
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
}

/* Step 5 of the second kind of type 41's table D_00750170: it plays animation 0x1B (blended over 10 animation frames)
   to its end, then Enemy_ResetShapesAndDecide picks its next move. Started at piece 0xFF it first marks message 0x3C
   for the other machines and runs on into piece 0.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00705370(Thing *t) {
    switch (t->act[2]) {
    default:
        return;
    case 0xFF:
        t->tellOthers = 0x3C;
    case 0:
        Enemy41_StartMotionB(t, 0x1B, 0, 0.0f, 10.0f);
        Actor_ClearTrackRestartMarks(t);
        t->act[2] = 1;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            Enemy_ResetShapesAndDecide(t);
        }
        break;
    }
}

/* Answers 1 while an enemy's attack is at its striking frames (animation frames of its first layer): animation 0x82
   frames 0 to 28, 0xC8 frames 26 to 40, 0xC9 frames 120 to 148, 0xCA frames 134 to 150. The same test as
   Thanatos_IsInStrikeFrames, for another enemy (which one is not worked out yet).
   In: t, the enemy. Out: 1 or 0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy_AttackIsActive(Thing *t) {
    switch (t->motionTracks[0].motion) {
    case 0x82:
        if (t->layers[0].frame >= 0.0f && t->layers[0].frame <= 28.0f) {
            return 1;
        }
        break;
    case 0xC8:
        if (t->layers[0].frame >= 26.0f && t->layers[0].frame <= 40.0f) {
            return 1;
        }
        break;
    case 0xC9:
        if (t->layers[0].frame >= 120.0f && t->layers[0].frame <= 148.0f) {
            return 1;
        }
        break;
    case 0xCA:
        if (t->layers[0].frame >= 134.0f && t->layers[0].frame <= 150.0f) {
            return 1;
        }
        break;
    }
    return 0;
}

/* The second kind of type 41's hurt step (all four entries of D_007501B0): the same flinch as func_00701AC0, with its
   flinches from D_24A5C8 blended over 10 animation frames; then Enemy_ResetShapesAndDecide picks its next move.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00707F10(Thing *t) {
    t->moveFlags = MOVE_NO_HITS;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x3E;
        }
        t->act[2] = 1;
        if (D_0071A0D4[0] == t->motionTracks[0].motion) {
            t->rot[1] += -0x8000;
            flmatInit33((f32 *)((FlBone **)t->model->blockTable)[1]->local);
        }
        Enemy41_StartMotionB(t, D_24A5C8[t->hitWhere], 0, 0.0f, 10.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            Enemy_ResetShapesAndDecide(t);
        }
        break;
    }
}

/* Entry 4 of the action table D_007502E0 (a File 2 enemy not worked out yet). Here the step number (act[1]) is used as
   the piece: 0 starts animation 4 (func_00709C60) and moves to 1, which plays the animation on
   (Enemy_AdvanceTracksAndLoop).
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00709C00(Thing *t) {
    switch (t->act[1]) {
    case 0:
        t->act[1]++;
        func_00709C60(t, 4, 0.0f);
        break;
    case 1:
        Enemy_AdvanceTracksAndLoop((DrawObjFull *)t, 1.0f);
        break;
    }
}

/* Starts animation motion on every animation layer of the same enemy, each layer playing its own animation picked by
   func_00709D40, blended over 8 x gFrameStep animation frames (at once when it had none yet), and keeps it as its
   animation. Then all layers start over.
   In: t, the enemy; motion, the animation; start, its first frame. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00709C60(Thing *t, s32 motion, f32 start) {
    f32 blend = 8.0f * gFrameStep;
    s32 i;

    if (t->motion == -1) {
        blend = 0.0f;
    }
    for (i = 0; i < (u8)t->layerCount; i++) {
        Actor_StartTrackMotionSet2((DrawObjFull *)t, func_00709D40(t, motion, i), i, start, blend);
    }
    t->motion = motion;
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Which animation one layer of the same enemy plays for animation motion: 0x6A for 0 (and any other), 0x6B for 1, 0x6C
   for 3, 0x6D for 4; for 2, one of three at random from the layer's row (types 15 and 42 have their own rows,
   D_00750300 and D_00750310).
   In: t, the enemy; motion, the animation; layer, the layer. Out: the layer's animation.
   @bug: for animation 2 of an enemy of any other type the answer is left unset.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00709D40(Thing *t, s32 motion, s32 layer) {
    s32 m;

    switch (motion) {
    case 0:
        m = 0x6A;
        break;
    case 1:
        m = 0x6B;
        break;
    case 2:
        if (t->kind == 0xF) {
            m = D_00750300[layer] + (u16)random_number(1) % 3;
        } else if (t->kind == 0x2A) {
            m = D_00750310[layer] + (u16)random_number(1) % 3;
        }
        //! @bug For motion 2 of any other kind m is never set.
        break;
    case 3:
        m = 0x6C;
        break;
    case 4:
        m = 0x6D;
        break;
    default:
        m = 0x6A;
        break;
    }
    return m;
}

/* Step 0 of enemy type 44's normal moves (D_007507F0): it plays its first animation; when that ends,
   Enemy44_ChooseNextStep picks its next move; if it sees a target, or its setting params[6] is above 0,
   Enemy44_ChooseStep starts its next move at once.
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0070BA50(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy44_PickMotion(t, 0, 0);
        break;
    case 1:
        if (Enemy44_AdvanceMotions(t, 1.0f) > 0) {
            Enemy44_ChooseNextStep(t);
        } else if (Enemy_PickTarget(t, 0xFA)) {
            Enemy44_ChooseStep(t);
        } else if (t->params[6] > 0) {
            Enemy44_ChooseStep(t);
        }
        break;
    }
}

/* Step 6 of the same table D_007507F0: the enemy turns round. It plays its first animation with animation 0x29 on
   layers 4 and 5; when that ends it turns half a turn, and goes back to its normal moves at the step kept in its way
   (act[3]), unless it should die or was hit (Enemy_CheckDeathOrHit).
   In: t, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0070C2B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy44_PickMotion(t, 0, 8);
        Enemy44_StartTrackMotion((DrawObjFull *)t, 0x29, 4, 0.0f);
        Enemy44_StartTrackMotion((DrawObjFull *)t, 0x29, 5, 0.0f);
        break;
    case 1:
        if (Enemy44_AdvanceMotions(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        t->rot[1] += -0x8000;
        Enemy44_PickMotion(t, 0, 0);
        if (!(s8)Enemy_CheckDeathOrHit(t)) {
            func_0070DE40(t, 1, t->act[3]);
        }
        break;
    }
}

/* Type 35's last action, step by step: lie down, wait, die. */
void (*D_00717E68[3])(Thing *t) = {
    (void (*)(Thing *t))Enemy35_StepLieDown, (void (*)(Thing *t))func_0057A140, (void (*)(Thing *t))Enemy35_StepDie,
};
