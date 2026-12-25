/* FILE 2 ONLY | game > player > player_28_f2.c */
/* File 2's steps of several monsters, not yet sorted into their own folders (most of the monsters are not identified
   yet), and four small pieces of the characters: an item in hand, healing, and where to stand at a wall.

   A monster runs one action at a time (act[0]: 1 its normal moves, 2 attacking, 3 hurt, 4 dead), a step of it (act[1])
   and a piece of the step (act[2]); each monster kind has a table of step functions per action. Each opening names the
   table its function sits in. The usual shape of a step: piece 0 starts an animation, piece 1 plays it on and, when it
   ends, starts the monster's next step. Frames: gFrameStep is 1 at 60 frames a second and 2 at 30, so a count divided
   by it lasts the same time either way.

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
void func_0070D990(Thing *t);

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

/* A monster's step (table D_00717C20, entry 2; which monster is not known yet): on piece 0 it is shown in full colour,
   then the step runs from the table jtbl_249724 (func_00561D90).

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

/* A monster's step (from jtbl_249724): it plays motion 0xF0. At frame 100 it lands its blow once
   (Effect_SpawnAboveActor, noted in hasGoal), can touch others again and plays sound 0xD. When the motion ends it goes
   back to its normal moves (action 1), or with no health left to action 4, step 2.

   Games: File 2 only.
   Versions: Japanese. */
void func_00561D90(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_StartMotionIfNew(t, 0xF0);
        t->hasGoal = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp > 0) {
                func_005625B0(t, 1, 0);
            } else {
                func_005625B0(t, 4, 2);
            }
        } else if (!(t->layers[0].frame < 100.0f) && t->hasGoal == 0) {
            t->hasGoal = 1;
            Effect_SpawnAboveActor(t);
            t->contactFlags &= 0xFE;
            Sound_StartFromBank(t, 0xD, 1);
        }
        break;
    }
}

/* A monster's step (table D_00717C20, entry 7): it plays motion 0x12F once, then goes back to its normal moves, or
   with no health left to action 4, step 2. Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StepHitReact1(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_StartMotionIfNew(t, 0x12F);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp > 0) {
                func_005625B0(t, 1, 0);
            } else {
                func_005625B0(t, 4, 2);
            }
        }
        break;
    }
}

/* A monster's step (table D_00717C20, entry 8): as Enemy_StepHitReact1 with motion 0x130.

   Games: File 2 only.
   Versions: Japanese. */
void func_00562040(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_StartMotionIfNew(t, 0x130);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp > 0) {
                func_005625B0(t, 1, 0);
            } else {
                func_005625B0(t, 4, 2);
            }
        }
        break;
    }
}

/* A monster's action 4 (table D_00717C20, entry 4): runs its step from jtbl_00717C48 (func_00562110, func_00562250,
   Enemy13_StepDie).

   Games: File 2 only.
   Versions: Japanese. */
void func_005620F0(Thing *t) {
    jtbl_00717C48[t->act[1]](t);
}

/* A monster's dying step (action 4, step 0, from jtbl_00717C48): piece 0 starts motion 0x131, forgets its targets,
   plays sound 3 and adds the motion's length in frames to its wait (timer1); piece 1 plays the motion out; piece 2
   holds the last frame until the wait runs out, then goes to action 4, step 1. Piece 5 restarts motion 0x131 at frame
   150 and goes back to piece 2.

   Games: File 2 only.
   Versions: Japanese. */
void func_00562110(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_StartMotionIfNew(t, 0x131);
        Enemy_ForgetTargets(t);
        request_spatial_actor_sound_bank12(t, 3, 0);
        t->timer1 += (s16)((s16)((MotionTrack *)&t->layers[0])->endFrame / gFrameStep);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        if (--t->timer1 < 0) {
            func_005625B0(t, 4, 1);
        }
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 5:
        t->act[2] = 2;
        start_motion_on_all_tracks_set_two(t, 0x131, 150.0f, 0.0f);
        break;
    }
}

/* A monster's step (table D_00717C20, entry 0xB): it plays motion 0x132 once, its knock-down count and its set's dead
   mark cleared (it gets up), then goes back to its normal moves.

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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            func_005625B0(t, 1, 0);
        }
        break;
    }
}

/* Starts a monster's animation on all layers when it is set up: in action 4 (dead) motion 0x131 at frame 150 (lying
   still), otherwise motion 0x64. Name: worked out from what it does.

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

/* A monster's step: it plays motion 0x96 or 0x97 (by bit 1 of piece 3), with bone 4 of its model squashed to three
   quarters of its height, then goes back to its normal moves.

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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            func_0056A330(t, 1, 0);
        }
        Enemy12_ReachForHead((ActorF2 *)t, 1, 100.0f, 4.0f + t->motionTracks[0].endFrame);
        flmatScaleFactor33(((FlBone **)t->model->blockTable)[4]->local, 1.0f, 0.75f, 1.0f);
        break;
    }
}

/* A monster's action 2 (attacking): runs its step from jtbl_249740 (two steps).

   Games: File 2 only.
   Versions: Japanese. */
void func_00569C70(Thing *t) {
    jtbl_249740[t->act[1]](t);
}

/* A monster's grab: it plays motion 0x15E (sound 0xF) with its hit part turned off. When the motion ends it goes back
   to its normal moves; if the grab caught someone first (grabAnswer 1, Enemy_TakeCachedTarget) it marks 0x2000 and
   goes to action 2, step 1.

   Games: File 2 only.
   Versions: Japanese. */
void func_00579C50(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        func_0057A6E0(t, 0x15E);
        t->grabAnswer = 0;
        t->parts[33] &= 0xFE;
        Sound_StartFromBank(t, 0xF, 1);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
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

/* A monster's action that nothing can hit and players and partners do not aim at (flags 0x201): runs its step from
   D_00717E68, then tilts its bone (Enemy_TiltBone).

   Games: File 2 only.
   Versions: Japanese. */
void func_00579FA0(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    D_00717E68[t->act[1]](t);
    Enemy_TiltBone(t, 0);
}

/* A monster gets up: it plays motion 0x12D once, its knock-down count and its set's dead mark cleared, then goes back
   to its normal moves.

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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy_SetAction(t, 1, 0);
        }
        break;
    }
}

/* Starts a monster's animation on all layers when it is set up: in action 4 (dead) motion 0x12C at frame 110,
   otherwise motion 0x64.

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

/* Starts motion id of a monster's kind on every layer of its animation bank, each layer at its own start frame (from
   the kind's motion table, 12 bytes an entry; layers past the second use the first's). Many monsters' "set motion"
   functions call it. Name: worked out from what it does.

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

/* As Enemy_StartMotionLayers with the short motion table (8 bytes an entry), but a layer marked to keep its animation
   (byte 0x1FF of the layer) is left alone this once and unmarked. Many characters' and monsters' "change motion"
   functions call it. Name: worked out from what it does.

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

/* A water monster's action 1 (table D_007186C0, entry 1; which monster is not known yet): it watches the players
   (Enemy_UpdatePlayerInterest), picks a target in steps 2 to 4, and runs its step from D_007186E0.

   Games: File 2 only.
   Versions: Japanese. */
void func_0058B9D0(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0xC);
    if (t->act[1] >= 2 && t->act[1] < 5) {
        Enemy_PickTarget(t, 0xFA);
    }
    D_007186E0[t->act[1]](t);
}

/* The water monster's step 0 (table D_007186E0): it plays motion 0 once, then rests (Enemy_ResetToIdle). A target seen
   meanwhile (within 250, game units) starts the chase (Enemy16_ChooseStep), with a cry when it is up (posture 0).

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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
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

/* The water monster's step 2 (table D_007186E0): it plays motion 0 until its wait (timer1, in frames) runs out, then
   goes on (Enemy16_ChooseStep).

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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* The water monster's step 5 (table D_007186E0): it goes under, 108 game units below the water line (waterY), with
   motion 8, and goes on (Enemy16_ChooseStep) when the motion ends. Nothing can hit it meanwhile. Name: worked out from
   what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StepSubmerge(Thing *t) {
    t->noFloor = 1; /* it is not put on the floor */
    t->moveFlags |= 8; /* for this frame: it moves as far as its animation does */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->pos[1] = t->waterY - 108.0f;
        Char_StartMotionIfNew(t, 8, 0.0f);
        t->posture = 1;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy16_ChooseStep(t);
        }
        break;
    }
}

/* The water monster's step 6 (table D_007186E0): as Enemy_StepSubmerge with motion 7, ending up (posture 0).

   Games: File 2 only.
   Versions: Japanese. */
void func_0058C310(Thing *t) {
    t->noFloor = 1; /* it is not put on the floor */
    t->moveFlags |= 8; /* for this frame: it moves as far as its animation does */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->pos[1] = t->waterY - 108.0f;
        Char_StartMotionIfNew(t, 7, 0.0f);
        t->posture = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy16_ChooseStep(t);
        }
        break;
    }
}

/* The water monster's action 3, hurt (table D_007186C0, entry 3): nothing can hit it once its health is gone; it marks
   its set hurt (0x10) and runs its step from jtbl_249798 (func_0058D000, func_0058D080).

   Games: File 2 only.
   Versions: Japanese. */
void func_0058CFA0(Thing *t) {
    if (t->hp <= 0) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    gEnemySets[t->set].dead |= 0x10;
    jtbl_249798[t->act[1]](t);
}

/* The water monster's hurt step 0: it plays motion 0xE once, up, then goes on (Enemy16_ChooseStep).

   Games: File 2 only.
   Versions: Japanese. */
void func_0058D000(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Char_StartMotionIfNew(t, 0xE, 0.0f);
        t->posture = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy16_ChooseStep(t);
        }
        break;
    }
}

/* The water monster's action 2, attacking (table D_007186C0, entry 2): runs its step from D_00718700 (func_0058C590,
   Enemy16_StepWaitForGrab, Enemy16_StepHoldTarget, Enemy16_StepLungeToBank, Enemy16_StepBiteHeldTarget).

   Games: File 2 only.
   Versions: Japanese. */
void func_0058C570(Thing *t) {
    ((void (**)(Thing *))D_00718700)[t->act[1]](t);
}

/* The water monster's attack step 0: it plays motion 9 with two sounds and part 0 hidden, then comes up out of the
   water (158 game units below the water line) with motion 2, stays up for a second (60 sixtieths over gFrameStep:
   30 frames at the game's 30 a second), and
   swims on at its speed until its next step.

   Games: File 2 only.
   Versions: Japanese. */
void func_0058C590(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->parts[33] &= 0xFE;
        t->parts[33] &= 0xFE;
        Char_StartMotionIfNew(t, 9, 0.0f);
        Sound_StartFromBank(t, 0x39, 1);
        Sound_StartFromBank(t, 0x3A, 1);
        t->posture = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->parts[33] |= 1;
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        t->pos[1] = t->waterY - 158.0f;
        Char_StartMotionIfNew(t, 2, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->timer1 = 0x3C / gFrameStep;
        t->posture = 1;
        break;
    case 3:
        if (--t->timer1 < 0) {
            Enemy16_ChooseStep(t);
        }
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][1]); /* move the animation on by one frame */
        break;
    }
}

/* The water monster's hurt step 1: it plays motion 0xF once, nothing can hit it and no one aims at it (flags 0x301),
   then goes to action 4 (dead).

   Games: File 2 only.
   Versions: Japanese. */
void func_0058D080(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    t->enemyFlags |= 0x301;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Char_StartMotionIfNew(t, 0xF, 0.0f);
        t->posture = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            func_0058D5F0(t, 4, 0);
        }
        break;
    }
}

/* The water monster's action 4, dead (table D_007186C0, entry 4): runs its step from jtbl_2497A0 (func_0058D150).

   Games: File 2 only.
   Versions: Japanese. */
void func_0058D130(Thing *t) {
    jtbl_2497A0[t->act[1]](t);
}

/* The water monster's dead step 0: nothing can hit it and no one aims at it. With no health left it plays motion 0x10
   (turned back by 0x416B, about a quarter turn, after motion 0xF), marks its set dead and lies there. Piece 5 starts
   the motion again.

   Games: File 2 only.
   Versions: Japanese. */
void func_0058D150(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    t->enemyFlags |= 0x301;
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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        t->act[2] = 1;
        Char_StartMotionIfNew(t, 0x10, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    }
}

/* Starts the water monster's animation when it is set up: in action 4 (dead) motion 0x10, otherwise motion 0.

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

/* A monster's step (table D_0071C400, entry 0xF; which monster is not known yet): it plays motion 0xF to its end, then
   goes to action 1, step 5.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D6720(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_ChangeMotionSlow(t, 0xF, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Actor_SetAction(t, 1, 5);
        }
        break;
    }
}

/* The same monster's step (table D_0071C400, entry 0x10): it plays motion 0x10 to its end, then goes to action 1, step
   5.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D67B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_ChangeMotionSlow(t, 0x10, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Actor_SetAction(t, 1, 5);
        }
        break;
    }
}

/* The same monster's attack (table D_0071C450, entry 1): motion 0x11 with its hit part turned off; its sound is 0xCD
   in Wild Things' room 0xC and in Showdown 1 to 3, else 0x2E. When the motion ends its hit part is back on and it goes
   on (Enemy32_ChooseNextAction).

   Games: File 2 only.
   Versions: Japanese. */
void func_005D6F60(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->parts[33] &= 0xFE;
        Actor_ChangeMotionSlow(t, 0x11, 0.0f);
        if ((gOptions.scenario == SCENARIO_WILD_THINGS && gOptions.room == 0xC) ||
            (gOptions.scenario >= SCENARIO_SHOWDOWN_1 && gOptions.scenario < 0x18)) {
            Sound_StartFromBank(t, 0xCD, 1);
        } else {
            Sound_StartFromBank(t, 0x2E, 1);
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            Enemy32_ChooseNextAction(t);
        }
        break;
    }
}

/* The same monster's attack (table D_0071C450, entry 2): motion 0x13 for variants 3 and 5 (sounds 0x31 and 0x32), else
   motion 0x12 (sounds 0x2F and 0x30); then it goes on (Enemy32_ChooseNextAction).

   Games: File 2 only.
   Versions: Japanese. */
void func_005D7060(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->parts[33] &= 0xFE;
        if (t->unk4 == 3 || t->unk4 == 5) {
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            Enemy32_ChooseNextAction(t);
        }
        break;
    }
}

/* The same monster's attack (table D_0071C450, entry 7): motion 0x14, then it goes on (Enemy32_ChooseNextAction).

   Games: File 2 only.
   Versions: Japanese. */
void func_005D7900(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->parts[33] &= 0xFE;
        Actor_ChangeMotionSlow(t, 0x14, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            Enemy32_ChooseNextAction(t);
        }
        break;
    }
}

/* The same monster's death: nothing can hit it; it plays motion 0x16 and goes to action 4 when it ends. In room 0x1B,
   60 frames (one second) in, it sets event flag 0x3C (once, unless flag bit 0x10000000 of D_0048FFF4 is set).

   Games: File 2 only.
   Versions: Japanese. */
void func_005D7B00(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->knockDown = 0;
        Actor_ChangeMotionSlow(t, 0x16, 0.0f);
        t->timer1 = 0x3C / gFrameStep;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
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

/* Starts the same monster's animation when it is set up: in action 4 (dead) motion 0x17, otherwise motion 0.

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

/* Puts a monster at whichever of four fixed points (D_0071C3B0, with headings D_249AC8) is nearest to a shown player,
   within 1000 game units. Gives the distance in distOut (when not NULL) and answers the point's number, or -1 when
   none is near enough. Name: worked out from what it does.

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

/* Finds the door a monster takes next: in room 4 with byte 0xBBB clear it is door 5, otherwise the one towards the
   next room on its set's route (EnemySet_NextRouteRoom, func_005DA960). It passes the door to Spots_Get and answers
   it, or 0xFF when there is none.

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

/* The scissortail's step 0 (table D_0071F680): it loops the motion in piece 3 for its count of loops (once unless it
   is motion 0), then picks another step (reroll_actor_step). A target seen meanwhile is answered
   (Scissortail_ReactToTarget). Pieces 0xA and 0xB play motion 6.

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
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 2) {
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

/* The scissortail's step 1 (table D_0071F680): motion 7 once, then another step; a target seen meanwhile is answered.
   Pieces 0xA and 0xB play motion 6.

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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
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

/* The scissortail's hurt step 1 (table D_0071F6F0): motion 0x28 once, its set's timer set to 0xFF and its knock-down
   count and dead mark cleared; then it answers the hit, or with no health left goes to action 4.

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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp > 0) {
                Scissortail_ReactToHit((ActorD *)t);
            } else {
                Scissortail_SetAction(t, 4, 0);
            }
        }
        break;
    }
}

/* Starts the scissortail's motion for answer k: motion 8 for 2 or 6, motion 9 for 7, else motion 0.
   Scissortail_StepSurfaceTurn calls it. Name: worked out from what it does.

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

/* Online, for our own player: once flag unkFCA is set and the weapon held has bit 8 in gWeapons, tells the other
   players' machines (update kind 6) and clears the flag. Called from the action checks, item drops and struggles.

   Games: File 2 only.
   Versions: Japanese. */
void func_00631CE0(ActorD *t) {
    if (t->type == ACTOR_TYPE_PLAYER && t->kind == gGame.playerNo && (gWeapons[t->unkCB8][0] & 8) && t->unkFCA != 0) {
        Char_SendUpdate(t, 6); /* (online) tell the other players' machines (update kind 6) */
        t->unkFCA = 0;
    }
}

/* Uses the item a character asked to use this frame (unkC8C; top status bit cleared). Our own player uses it when
   Char_UseHandItem allows. Another player with an item flagged 0x40 makes a sound instead. A person who is not a player
   asks Item_CanUse: 0 a sound, 1 use it if Char_UseHandItem allows. Runs once a frame for the characters in our room.
   Name: worked out from what it does.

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
            func_00631EE0(a, item);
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
        func_00631EE0(a, item);
    }
}

/* Heals a character by mode, then tells the other players' machines (update kind 0xE): 1 full health; 2 stops bleeding
   (status bit 1); 3 cures poison (bit 2); 4 and 9 all three; 5 both ailments; 6 health and bleeding; 7 health and
   poison; 8 and others nothing. Item_ApplyHealing and Char_TakePendingHit call it. Name: worked out from what it does.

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

/* Works out where a character stands to face a wall it touched: dist game units out from the touched point (0x524), on
   the wall's outward side (probeNormal), facing the wall; keeps the spot and heading in standPos and standHeading.
   Answers 0 when range is not 0 and the character faces further than range from that heading (0x10000 is a full turn),
   else 1. Name: worked out from what it does.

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

/* Asks Grid_FindOccupantUnder about a point 100 game units past the stand spot (standPos), in the quarter turn the
   character faces, for the room object record at 0xCC0; answers 1 when it says yes. Name: worked out from what it does.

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

/* A monster's step (table f2_D_00720130, entry 0; which monster is not known yet): motion 0 looped; after its count of
   loops (timer1) it picks its next action; a target seen (within 250 game units) is handed over
   (hand_actor_over_to_target).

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
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                Enemy_PickNextAction(t);
            }
        } else if (Enemy_PickTarget(t, 0xFA)) {
            hand_actor_over_to_target(t);
        }
        break;
    }
}

/* The same monster's step (f2_D_00720130 entry 3, D_00720170 entry 2): motion 0 until its wait (timer1, in frames)
   runs out, then it goes after its target.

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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* The same monster's attack (D_00720170, entry 3): motion 0x1B (sound 0xB) with its hit part turned off, then after
   its target again.

   Games: File 2 only.
   Versions: Japanese. */
void func_00656BF0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->parts[33] &= 0xFE;
        Actor_ChangeMotion(t, 0x1B, 0.0f);
        Sound_StartFromBank(t, 0xB, 1);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            hand_actor_over_to_target(t);
        }
        break;
    }
}

/* The same monster's attack (D_00720170, entry 5): motion 0x1E (sounds 0xCA and 0xCB) with its hit part turned off,
   then action 1, step 0xD.

   Games: File 2 only.
   Versions: Japanese. */
void func_00656E00(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->parts[33] &= 0xFE;
        Actor_ChangeMotion(t, 0x1E, 0.0f);
        Sound_StartFromBank(t, 0xCA, 1);
        Sound_StartFromBank(t, 0xCB, 1);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            Enemy_ChangeAction(t, 1, 0xD);
        }
        break;
    }
}

/* The same monster's hurt step (D_00720190, entry 0): motion 0xE to its end, then action 4 (dead).

   Games: File 2 only.
   Versions: Japanese. */
void func_00657120(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_ChangeMotion(t, 0xE, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy_ChangeAction(t, 4, 0);
        }
        break;
    }
}

/* The same monster's hurt step (D_00720190, entry 2): motion 0xC once, then after its target again, or with no health
   left action 3, step 4.

   Games: File 2 only.
   Versions: Japanese. */
void func_00657410(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_ChangeMotion(t, 0xC, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp > 0) {
                hand_actor_over_to_target(t);
            } else {
                Enemy_ChangeAction(t, 3, 4);
            }
        }
        break;
    }
}

/* The same monster's hurt step (D_00720190, entry 3): as func_00657410 with motion 0xD.

   Games: File 2 only.
   Versions: Japanese. */
void func_006574B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_ChangeMotion(t, 0xD, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp > 0) {
                hand_actor_over_to_target(t);
            } else {
                Enemy_ChangeAction(t, 3, 4);
            }
        }
        break;
    }
}

/* The same monster's hurt step (D_00720190, entry 4): motion 0xE to its end, then action 4 (dead).

   Games: File 2 only.
   Versions: Japanese. */
void f2_func_00657550(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_ChangeMotion(t, 0xE, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy_ChangeAction(t, 4, 0);
        }
        break;
    }
}

/* The same monster's hurt step (D_00720190, entry 6): motion 0x10 once, then after its target again, or with no health
   left action 4, step 4.

   Games: File 2 only.
   Versions: Japanese. */
void func_006575E0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_ChangeMotion(t, 0x10, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp > 0) {
                hand_actor_over_to_target(t);
            } else {
                Enemy_ChangeAction(t, 4, 4);
            }
        }
        break;
    }
}

/* The same monster's dead step (D_007201B0, entry 0): it turns to match the motion before (0x71C7, about 0.44 of a
   turn, after motion 0xE; half a turn after 0xF), plays motion 0x11, then goes to action 4 step 1, or step 2 with no
   health left.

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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp > 0) {
                Enemy_ChangeAction(t, 4, 1);
            } else {
                Enemy_ChangeAction(t, 4, 2);
            }
        }
        break;
    }
}

/* A monster that waits for an event: motion 0 until event flag 0x55 is set (bank 6, bit 0x200000), then motion 1 to
   its end; then it fades out by 8 a frame (from 255) and goes to action 4, hidden.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F20D0(Thing *t) {
    u8 v;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy_StartMotionBlended(t, 0);
        break;
    case 1:
        if (gWorldState.flagBanks[6][2] & 0x200000) {
            t->act[2]++; /* on to the next piece */
            Enemy_StartMotionBlended(t, 1);
            Effect_SpawnForEnemy(t, 0);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        v = t->color[3];
        if (v <= 7) {
            t->color[3] = 0xFF;
            t->visible = 0; /* not drawn */
            t->act[0] = 4;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
        } else {
            t->color[3] = v - 8;
        }
        break;
    }
}

/* The crow's step 7 (table D_0074EC50): motion 7, its animation not moving it; from frame 20 on, action 1 step 8.
   Code note: the first store goes through a whole-number address so the later byte stores do not share its register
   (match).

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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 20.0f)) {
            t->skipRootMotion = 0;
            Enemy_EnterActionStep(t, 1, 8);
        }
        break;
    }
}

/* A crow's take-off begins: the next piece; level again (no tilt), a wait of 30 frames (half a second), a climb speed
   of 4 game units a frame, motion 9. func_006F4D40 and func_006F5500 call it.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F4DE0(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->rot[2] = 0;
    t->rot[0] = 0;
    t->timer1 = 30 / gFrameStep;
    t->unkD0 = 4.0f;
    Enemy_SetMotion(t, 9, 0.0f);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* A crow climbs: up by its speed each frame (kept 20 game units under the room's ceiling for variants other than 0),
   turning towards its target; when the wait runs out, motion 0xA and a cry. The same as the crow's func_005B7A30
   through its own copy of Crow_SetMotion. func_006F4D40 and func_006F5500 call it.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F4E50(Thing *t) {
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    t->pos[1] += t->unkD0;
    if (t->unk_4 != 0 && D_0047092C[0] - 20.0f <= t->pos[1]) {
        t->pos[1] = D_0047092C[0] - 20.0f;
    }
    t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed2);
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 < 0) {
        t->act[2]++; /* on to the next piece */
        Enemy_SetMotion(t, 0xA, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        request_spatial_actor_sound_bank12(t, 8, 0);
    }
}

/* The crow's step (table D_0074ECB0, entry 0): motion 0x10 to its end, then motion 7 from frame 20 and action 1 step
   8.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F5A60(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy_SetMotion(t, 0x10, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy_SetMotion(t, 7, 20.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            Enemy_EnterActionStep(t, 1, 8);
        }
        break;
    }
}

/* A monster appears: it is shown in full colour off the floor, nothing can hit it (flags 0x209), it waits 10 frames
   for each count in params[8] with motion 7 from frame 20, then goes to action 1 step 8.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F6C00(Thing *t) {
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        t->timer1 = t->params[8] * 10;
        FIELD(t, u8, 0xD3F) = 0;
        Enemy_SetMotion(t, 7, 20.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Enemy_SetFullColour(t);
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterActionStep(t, 1, 8);
        }
        break;
    }
}

/* A monster waits: off the floor, nothing can hit it; it plays its motion until its wait (timer1) runs out, then goes
   on (func_00701FE0).

   Games: File 2 only.
   Versions: Japanese. */
void func_006FE7E0(Thing *t) {
    t->moveFlags = 0xB;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->act[3] = 0;
            FIELD(t, u8, 0xC48) = 0;
            func_00701FE0((ActorF2 *)t);
        }
        break;
    }
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
}

/* A monster's step (table D_0074FF80, entry 2): piece 0xFF tells the others (0x43), turns its hit part on and starts
   motion 0x1B blended over 10 frames; then it plays to the end and goes on (func_00701FE0).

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
        t->parts[33] |= 1;
        func_00701F10(t, 0x1B, 0, 0.0f, 10.0f);
        Actor_ClearTrackRestartMarks(t);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            func_00701FE0((ActorF2 *)t);
        }
        break;
    }
}

/* The same monster's hurt step (table D_0074FFD0, all four entries): nothing can hit it; it plays the hurt motion that
   D_24A590 gives for where it was hit (hitWhere), blended over 15 frames, first turned half round if it was playing
   motion D_0071A0D4; then it goes on (func_00701FE0). Piece 0 runs Enemy_RunHitReaction first; piece 0xFF tells the
   others (0x3E).

   Games: File 2 only.
   Versions: Japanese. */
void func_00701AC0(Thing *t) {
    t->moveFlags = 4;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x3E;
        }
        t->act[2] = 1;
        if (D_0071A0D4[0] == (u16)t->layers[0].motion) {
            t->rot[1] += -0x8000;
            flmatInit33((f32 *)(FIELD(t->model, u8 *, 0x824) + 0x40));
        }
        func_00701F10(t, D_24A590[t->hitWhere], 0, 0.0f, 15.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            func_00701FE0((ActorF2 *)t);
        }
        break;
    }
}

/* A monster waits: off the floor, nothing can hit it; at piece 0xFF it counts its wait down, then goes on
   (Enemy_ResetShapesAndDecide).

   Games: File 2 only.
   Versions: Japanese. */
void func_00704610(Thing *t) {
    t->moveFlags = 0xB;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0xFF:
    case 0:
        if (--t->timer1 <= 0) {
            t->act[2] = 1;
            t->act[3] = 0;
            FIELD(t, u8, 0xC48) = 0;
            Enemy_ResetShapesAndDecide(t);
        }
        break;
    }
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
}

/* A monster's step (table D_00750170, entry 5): piece 0xFF tells the others (0x3C) and starts motion 0x1B blended over
   10 frames; it plays to the end and goes on (Enemy_ResetShapesAndDecide).

   Games: File 2 only.
   Versions: Japanese. */
void func_00705370(Thing *t) {
    switch (t->act[2]) {
    default:
        return;
    case 0xFF:
        t->tellOthers = 0x3C;
    case 0:
        func_00708360(t, 0x1B, 0, 0.0f, 10.0f);
        Actor_ClearTrackRestartMarks(t);
        t->act[2] = 1;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            Enemy_ResetShapesAndDecide(t);
        }
        break;
    }
}

/* Answers 1 while a monster's first animation layer is in the striking frames of one of its attacks: motion 0x82
   frames 0 to 28, 0xC8 frames 26 to 40, 0xC9 frames 120 to 148, 0xCA frames 134 to 150. As Thanatos_IsInStrikeFrames,
   with this monster's own motions. Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy_AttackIsActive(Thing *t) {
    switch ((u16)t->layers[0].motion) {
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

/* The same monster's hurt step (table D_007501B0, all four entries): as func_00701AC0 with D_24A5C8's motions, blended
   over 10 frames; then it goes on (Enemy_ResetShapesAndDecide).

   Games: File 2 only.
   Versions: Japanese. */
void func_00707F10(Thing *t) {
    t->moveFlags = 4;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x3E;
        }
        t->act[2] = 1;
        if (D_0071A0D4[0] == (u16)t->layers[0].motion) {
            t->rot[1] += -0x8000;
            flmatInit33((f32 *)(FIELD(t->model, u8 *, 0x824) + 0x40));
        }
        func_00708360(t, D_24A5C8[t->hitWhere], 0, 0.0f, 10.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            Enemy_ResetShapesAndDecide(t);
        }
        break;
    }
}

/* A monster's step (table D_007502E0, entry 4): step 0 starts motion 4 (func_00709C60) and moves to step 1, which
   plays the animation on.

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

/* Starts motion on every layer of a monster, each layer's own motion picked by func_00709D40, blended over 8 frames
   (at once when nothing played yet), and keeps it as its motion.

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

/* Which animation layer `layer` plays for motion: 0x6A for 0 and others, 0x6B for 1, 0x6C for 3, 0x6D for 4; for 2 one
   of three at random from the kind's row (kind 0xF D_00750300, kind 0x2A D_00750310).
   Code note: for motion 2 of any other kind m is never set (a bug in the original).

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

/* A monster's step (table D_007507F0, entry 0): it plays its motion; at the end it goes on (func_0070D990). A target
   seen (within 250 game units), or params[6] above 0, starts Enemy44_ChooseStep.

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
            func_0070D990(t);
        } else if (Enemy_PickTarget(t, 0xFA)) {
            Enemy44_ChooseStep(t);
        } else if (t->params[6] > 0) {
            Enemy44_ChooseStep(t);
        }
        break;
    }
}

/* A monster's turn round (table D_007507F0, entry 6): motion 0 with motion 0x29 on layers 4 and 5, then it turns half
   a turn and goes back to action 1 at the step kept in piece 3, unless Enemy_CheckDeathOrHit takes over.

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
