/* BOTH GAMES | game > enemies > common > motion_events.c */
/* Animation events: what enemies do on certain frames of their animations (a footstep sound, a splash, a shot).

   An animation event is an action tied to one frame of an animation: when the zombie's foot lands on frame 20, its
   step sound plays. Each enemy type has its own list of events, one function per type ("..._PlayMotionEvents").
   Enemy_RunMotionEvents picks the list for the enemy's type. The other functions here are the things such a list can
   ask for; each one acts only on the frame the animation passes a given frame number.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy_splash.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "crow_actions.h"
#include "game_enemies_scissortail_decls.h"
#include "game_enemies_common_decls.h"
#include "enums/enemy_type.h"

/* Sixteen numbers: an enemy's place and turn as the drawing code keeps them (a matrix). */
typedef struct {
    f32 m[16];
} ActorMat;

/* Where an enemy's shot starts, measured from the enemy: 100 up and 90 forward. */
f32 D_006F4D80[3] = { 0.0f, 100.0f, 90.0f };

void Licker_PlayMotionEvents(Actor *t, f32 speed);
void Dog_PlayMotionEvents(Actor *t, f32 speed);
void Rat_PlayMotionEvents(Thing *t, f32 speed);
void Crow_PlayMotionEvents(Thing *t, f32 speed);
void GiantSpider_PlayMotionEvents(Thing *t, f32 speed);
void GiantMoth_PlayMotionEvents(Actor *t, f32 speed);
void Enemy18_PlayMotionEvents(Thing *t, f32 speed);
void QueenLeech_PlayMotionEvents(Thing *t, f32 speed);
void RegisLicker_PlayMotionEvents(Thing *t, f32 speed);
void Enemy30_PlayMotionEvents(Thing *t, f32 speed);
void Enemy41_PlayMotionEvents(Thing *t, f32 speed);
void Thanatos_PlayMotionEvents(Thing *t, f32 speed);
void TentacleTip_PlayMotionEvents(DrawObjFull *o, f32 frame);
void SeveredArms_PlayMotionEvents(Thing *t, f32 speed);

/* Returns 1 when moving the animation on by "speed" takes it past frame number "frame" this frame of play (layer: which
   of its animations playing together to look at; 0 is the main one). */
s32 Motion_PassesFrame(Thing *t, s32 layer, f32 frame, f32 speed);

void Shot_Create();
void Sound_StartFromBank(Thing *t, u8 sound, s32 a);
void spawn_surface_effect89(u8 *at);
void Effect_SpawnSurfaceEffectOnFloor(u8 *at, f32 *size, s32 a);
void Effect_SpawnSurfaceEffectAtBone(Actor *t, s32 part, s32 a, f32 *size, s32 b, s32 c);
s32 test_actor_sound_selector_not_one(Actor *t);

/* NOT USED BY FILE 2: its own is in game/enemies/common/common_f2.c. */
/* Runs the animation events of one enemy, by its type.

   When the game runs it: once a frame for each enemy.
   In: t, the enemy; speed, how fast its animation is playing. Out: nothing. An enemy that is not drawn is skipped, and
   a type not listed below has no events. Each line below hands the enemy to its own type's list.

   How the games differ: File 2's copy (common_f2.c) uses a table of functions in place of this list.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Enemy_RunMotionEvents(Thing *t, f32 speed) {
    if (t->visible != 0) {
        switch (t->kind) {
        case ENEMY_LICKER:
            Licker_PlayMotionEvents(&t->actor, speed);
            break;
        case ENEMY_ZOMBIE:
            Zombie_PlayMotionEvents(t, speed);
            break;
        case ENEMY_DOG:
            Dog_PlayMotionEvents(&t->actor, speed);
            break;
        case ENEMY_RAT:
            Rat_PlayMotionEvents(t, speed);
            break;
        case ENEMY_CROW:
            Crow_PlayMotionEvents(t, speed);
            break;
        case ENEMY_GIANT_BEE:
            GiantBee_PlayMotionEvents(t, speed);
            break;
        case ENEMY_GIANT_SPIDER:
            GiantSpider_PlayMotionEvents(t, speed);
            break;
        case ENEMY_GIANT_MOTH:
            GiantMoth_PlayMotionEvents(&t->actor, speed);
            break;
        case ENEMY_CATERPILLAR:
            Caterpillar_PlayMotionEvents(t, speed);
            break;
        case 0x12: /* type 18, not identified yet */
            Enemy18_PlayMotionEvents(t, speed);
            break;
        case ENEMY_QUEEN_LEECH:
            QueenLeech_PlayMotionEvents(t, speed);
            break;
        case ENEMY_REGIS_LICKER:
            RegisLicker_PlayMotionEvents(t, speed);
            break;
        case ENEMY_ALPHA_HUNTER:
            AlphaHunter_PlayMotionEvents(t, speed);
            break;
        case ENEMY_GAMMA_HUNTER:
            GammaHunter_PlayMotionEvents(t, speed);
            break;
        case ENEMY_NEPTUNE:
            Neptune_PlayMotionEvents(t, speed);
            break;
        case ENEMY_LEECHMAN:
            Leechman_PlayMotionEvents(t, speed);
            break;
        case ENEMY_G_MUTANT:
            GMutant_PlayMotionEvents(t, speed);
            break;
        case 0x1E: /* type 30, not identified yet (src/game/enemies/type_30) */
            Enemy30_PlayMotionEvents(t, speed);
            break;
        case ENEMY_SCISSORTAIL:
            Scissortail_PlayMotionEvents(t, speed);
            break;
        case 0x29: /* type 41: a fan's notes call it the tyrant; not checked */
            Enemy41_PlayMotionEvents(t, speed);
            break;
        case ENEMY_THANATOS:
            Thanatos_PlayMotionEvents(t, speed);
            break;
        case ENEMY_TENTACLE_TIP:
            TentacleTip_PlayMotionEvents((DrawObjFull *)t, speed);
            break;
        case ENEMY_SEVERED_ARMS:
            SeveredArms_PlayMotionEvents(t, speed);
            break;
        }
    }
}

/* Plays a sound from the enemy when its animation passes a frame (a footstep, a growl).

   In: frame; t, the enemy; sound, the sound's number; range, how many sounds to pick from: 0 or 1 always plays
   "sound", 3 plays one of "sound", "sound" + 1 and "sound" + 2 at random; speed, the animation's speed. Out: nothing.
   The event lists of many enemy types call it (types 13, 35 and 41 in File 2, and others).

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_PlaySoundAtFrame(s32 frame, Thing *t, s32 sound, s32 range,
    f32 speed) {
    if (Motion_PassesFrame(t, 0, frame, speed)) {
        if (range > 1) {
            sound += (random_number(1) & 0xFFFF) % range; /* one of the next "range" sounds at random */
        }
        request_spatial_actor_sound_bank12(t, sound, 0); /* heard from where the enemy stands */
    }
}

/* Code note: File 2's copy of the next function also answers whether the sound played (1 or 0); File 1's answers
   nothing. These two short names stand in for that difference (the answer's kind, and the answer itself, in File 2
   only), so one copy of the code builds both games. */
#ifdef VERSION_F2
#define PLAYED_T s32
#define PLAYED(v) return v
#else
#define PLAYED_T void
#define PLAYED(v)
#endif

/* Plays a sound from the enemy, or a variation of it, when its animation passes a frame.

   In: frame; t, the enemy; sound; vary: 0 always "sound"; 1 "sound" or "sound" + 1, by whether the game's frame count
   is even or odd; 2 or more one of that many sounds from "sound" on, at random; speed. Out: in File 2, 1 when the
   sound played, 0 when not; in File 1, nothing.

   How the games differ: only File 2's copy gives an answer.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
PLAYED_T Enemy_PlayVariedSoundAtFrame(s32 frame, Thing *t, s32 sound,
    s32 vary, f32 speed) {
    if (Motion_PassesFrame(t, 0, frame, speed)) {
        switch (vary) {
        case 1:
            sound += gGame.playFrames & 1;
            break;
        case 0:
            break;
        default:
            sound += random_number(1) % vary;
            break;
        }
        request_spatial_actor_sound_bank12(t, sound, 0);
        PLAYED(1);
    }
    PLAYED(0);
}

/* Makes a mark on the floor (a splash or dust) under one part of the enemy's body when its animation passes a frame.
   Kinds 1 and 2 (and the others started through Effect_SpawnSurfaceEffectOnFloor) show only on floors of kind 0x81;
   kind 0 uses another starter (spawn_surface_effect89, effect 0x89), and whether that one keeps to those floors is not
   traced here. Which floors those are, and what each effect looks like, is not known yet. The Queen Leech's and
   Neptune's event lists call it.

   In: frame; t, the enemy; kind, which effect (below); unused, not read; part, the bone of its skeleton (a bone is one
   moving part of the model, like a foot); speed. Out: nothing.
        0  effect 0x89 on the floor under the bone
        1  floor effect 0, three times its usual size
        2  floor effect 1, three times its usual size
        3  floor effect 0 under the bone, three times its usual size, on any kind of floor
        4  floor effect 1, twice its usual size, moved sideways by the next of eight steps in turn (D_0023A828), so
           marks made one after another do not land on the same spot

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_SpawnFloorEffectAtFrame(s32 frame, Thing *t, s32 kind, s32 unused, s32 part, f32 speed) {
    f32 size[3];
    FlBone *b;

    if (Motion_PassesFrame(t, 0, frame, speed)) {
        switch (kind) {
        case 0:
            spawn_surface_effect89((u8 *)((FlBone **)t->model->blockTable)[part]->world[3]);
            break;
        case 1:
            b = ((FlBone **)t->model->blockTable)[part];
            size[0] = 3.0f;
            size[1] = 3.0f;
            size[2] = 3.0f;
            Effect_SpawnSurfaceEffectOnFloor((u8 *)b->world[3], size, 0);
            break;
        case 2:
            b = ((FlBone **)t->model->blockTable)[part];
            size[0] = 3.0f;
            size[1] = 3.0f;
            size[2] = 3.0f;
            Effect_SpawnSurfaceEffectOnFloor((u8 *)b->world[3], size, 1);
            break;
        case 3:
            size[0] = 3.0f;
            size[1] = 3.0f;
            size[2] = 3.0f;
            Effect_SpawnSurfaceEffectAtBone(&t->actor, part, 0, size, 0, 1);
            break;
        case 4:
            b = ((FlBone **)t->model->blockTable)[part];
            size[0] = 2.0f;
            size[1] = 2.0f;
            size[2] = 2.0f;
            t->unkC37 &= 7; /* unkC37 counts which of the eight sideways steps is next (0 to 7) */
            b->world[3][0] = t->pos[0] + D_0023A828[t->unkC37]; /* the bone's place moved sideways from the enemy's */
            Effect_SpawnSurfaceEffectOnFloor((u8 *)b->world[3], size, 1);
            t->unkC37++; /* the next step for the next mark, back to 0 after 7 */
            t->unkC37 &= 7;
            break;
        }
    }
}

/* Plays one of two sounds from the enemy, picked by the floor it stands on, when its animation passes a frame (a
   footstep that sounds different on some floors).

   In: frame; t, the enemy; sound2, played on most floors; sound, played on floors whose sound kind is 1 (which floors
   those are is not known yet); alt, not 0 to play the sound after it on two frames of play in every four, for some
   variety; speed. Out: nothing. The G mutant's event list calls it.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_PlayEitherSoundAtFrame(s32 frame, Thing *t, s32 sound2, s32 sound, s32 alt, f32 speed) {
    if (Motion_PassesFrame(t, 0, frame, speed)) {
        /* test_actor_sound_selector_not_one answers 1 when the floor's sound kind is not 1 */
        sound = test_actor_sound_selector_not_one(&t->actor) == 0 ? sound : sound2;
        if (alt && (gGame.playFrames & 2)) {
            sound++;
        }
        request_spatial_actor_sound_bank12(t, sound, 0);
    }
}

/* Fires a shot from the enemy when its animation passes a frame. The zombie's event lists (both games) call it; which
   zombie motion fires it, and what the shot looks like, is not known yet.

   In: frame; t, the enemy; speed. Out: nothing. The shot starts 100 game units up and 90 forward of the enemy, turned
   the way the enemy faces.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_FireShotAtFrame(s32 frame, Thing *t, f32 speed) {
    f32 p[4];
    ActorMat m;

    if (Motion_PassesFrame(t, 0, frame, speed)) {
        m = *(ActorMat *)t->mtx;
        flvecApplyMat33(p, D_006F4D80, m.m); /* turn "100 up, 90 forward" the way the enemy faces */
        p[0] += t->pos[0];                   /* then measure it from where the enemy stands */
        p[1] += t->pos[1];
        p[2] += t->pos[2];
        Shot_Create(t, m.m, p, t->rot, 0, 0);
    }
}

/* Switches an enemy's attack on or off when its animation passes a frame, so that a swing hurts only during the frames
   the animation list sets.

   In: frame; t, the enemy; mode: 0 switches the attack on (its contact switches all cleared, so it takes part in hits
   again) and plays the sound, 2 switches it off (its "left out of hits and collision" switch back on); sound, the
   sound's number in sound bank 1 (a bank is one of the game's numbered sets of sounds); speed. Out: 1 when mode 0
   switched the attack on this frame; 0 otherwise. The event lists of the Queen Leech, type 32 and type 41 call it.
        mode 0  the enemy can now hurt what it touches (every contact flag off), and "sound" plays
        mode 2  the enemy stops hurting what it touches (contact flag 1 on)
        any other mode does nothing

   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 Enemy_SetAttackAtFrame(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed) {
    if (Motion_PassesFrame(t, 0, frame, speed)) {
        switch (mode) {
        case 2:
            t->contactFlags |= 1;
            break;
        case 0:
            t->contactFlags = 0;
            Sound_StartFromBank(t, sound, 1);
            return 1;
        }
    }
    return 0;
}

/* Makes a door move when the enemy's animation passes a frame (for an enemy that opens a door): the door's model,
   which the enemy keeps while it stands at the door, plays its own opening (Actor_StartDoorModelProgram). The
   zombie's and the alpha hunter's event lists call it.

   In: frame; t, the enemy; speed. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_StartDoorModelAtFrame(s32 frame, Thing *t, f32 speed) {
    if (Motion_PassesFrame(t, 0, frame, speed)) {
        Actor_StartDoorModelProgram(t, (u8)t->doorModel);
    }
}

/* Plays a sound from the enemy ("sound", its number in sound bank 1, one of the game's numbered sets of sounds) when
   its animation passes a frame, unless the enemy is hurt (action 3) or down (action 4). The zombie's event lists call
   it.

   In: frame; t, the enemy; sound; speed. Out: nothing.

   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Enemy_PlaySoundUnlessHurtAtFrame(s32 frame, Thing *t, s32 sound, f32 speed) {
    if (Motion_PassesFrame(t, 0, frame, speed) && t->act[0] != 3 && t->act[0] != 4) {
        Sound_StartFromBank(t, sound, 1);
    }
}

/* Plays a sound at a place in the room when the enemy's animation passes a frame. The zombie's event lists call it and
   give the place.

   In: frame; t, the enemy; pos, the place; sound; range, how many sounds to pick from, as in Enemy_PlaySoundAtFrame
   (0 or 1: always "sound"); speed. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_PlaySoundAtPointAtFrame(s32 frame, Thing *t, f32 *pos, s32 sound,
    s32 range, f32 speed) {
    if (Motion_PassesFrame(t, 0, frame, speed)) {
        if (range > 1) {
            sound += (random_number(1) & 0xFFFF) % range;
        }
        request_bank2_sound_remapped(pos, sound);
    }
}
