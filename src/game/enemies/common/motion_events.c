/* BOTH GAMES | game > enemies > common > motion_events.c */
/* Animation events: what enemies do on certain frames of their animations (a footstep sound, a splash, a shot).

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

void request_651350_clip_sounds(Actor *t, f32 speed);
void request_6509a0_clip_sounds(Actor *t, f32 speed);
void Sound_PlayMotion66(Thing *t, f32 speed);
void Crow_PlayMotionEvents(Thing *t, f32 speed);
void GiantSpider_PlayMotionEvents(Thing *t, f32 speed);
void request_60f710_clip_sounds(Actor *t, f32 speed);
void Enemy_PlayMotionSounds(Thing *t, f32 speed);
void dispatch_motion66_68_6e_6f_c8_c9_ca_d2_d3_d4_crossing_events_candidate(Thing *t, f32 speed);
void dispatch_actor_61c3e0_motion_primary_track_sound_crossings_candidate(Thing *t, f32 speed);
void Enemy30_PlayMotionEvents(Thing *t, f32 speed);
void run_frame_events_by_motion(Thing *t, f32 speed);
void MotionEvents_006C5480(Thing *t, f32 speed);
void func_005EA8B0(Thing *t, f32 speed);
void SeveredArms_PlayMotionEvents(Thing *t, f32 speed);

/* Returns 1 when moving the animation on by "speed" takes one of its layers past frame number "frame". */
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
   a type not listed below has no events.

   How the games differ: File 2's copy (common_f2.c) uses a table of functions in place of this list.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy_RunMotionEvents(Thing *t, f32 speed) {
    if (t->visible != 0) {
        switch (t->kind) {
        case ENEMY_LICKER:
            request_651350_clip_sounds(&t->actor, speed);
            break;
        case ENEMY_ZOMBIE:
            Zombie_PlayMotionEvents(t, speed);
            break;
        case ENEMY_DOG:
            request_6509a0_clip_sounds(&t->actor, speed);
            break;
        case ENEMY_RAT:
            Sound_PlayMotion66(t, speed);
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
            request_60f710_clip_sounds(&t->actor, speed);
            break;
        case ENEMY_CATERPILLAR:
            Sound_PlayMotionCrossings(t, speed);
            break;
        case 0x12:
            Enemy_PlayMotionSounds(t, speed);
            break;
        case ENEMY_QUEEN_LEECH:
            dispatch_motion66_68_6e_6f_c8_c9_ca_d2_d3_d4_crossing_events_candidate(t, speed);
            break;
        case ENEMY_REGIS_LICKER:
            dispatch_actor_61c3e0_motion_primary_track_sound_crossings_candidate(t, speed);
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
            dispatch_actor_67ce70_primary_motion_sound_variant_and_collision_crossings_candidate(t, speed);
            break;
        case 0x1E:
            Enemy30_PlayMotionEvents(t, speed);
            break;
        case ENEMY_SCISSORTAIL:
            Scissortail_PlayMotionEvents(t, speed);
            break;
        case 0x29:
            run_frame_events_by_motion(t, speed);
            break;
        case ENEMY_THANATOS:
            MotionEvents_006C5480(t, speed);
            break;
        case ENEMY_TENTACLE_TIP:
            func_005EA8B0(t, speed);
            break;
        case ENEMY_SEVERED_ARMS:
            SeveredArms_PlayMotionEvents(t, speed);
            break;
        }
    }
}

/* Plays a sound from the enemy when its animation passes a frame.

   In: frame; t, the enemy; sound, the sound's number; range, more than 1 to pick at random among that many sounds from
   "sound" on; speed, the animation's speed. Out: nothing.

   Games: Both games.
   Versions: Japanese. */
void Enemy_PlaySoundAtFrame(s32 frame, Thing *t, s32 sound, s32 range,
    f32 speed) {
    if (Motion_PassesFrame(t, 0, frame, speed)) {
        if (range > 1) {
            sound += (random_number(1) & 0xFFFF) % range;
        }
        request_spatial_actor_sound_bank12(t, sound, 0);
    }
}

/* File 2's copy of the next function also returns whether the sound played (1 or 0); File 1's returns nothing. */
#ifdef VERSION_F2
#define PLAYED_T s32
#define PLAYED(v) return v
#else
#define PLAYED_T void
#define PLAYED(v)
#endif

/* Plays a sound from the enemy, or a variation of it, when its animation passes a frame.

   In: frame; t, the enemy; sound; vary: 0 always the same sound, 1 two sounds by turns (odd and even frames of play),
   more picks one of that many at random; speed. Out: File 2 only: 1 when the sound played, 0 when not.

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

/* Makes a splash, or another effect on the floor, under one part of the enemy's body when its animation passes a frame.

   In: frame; t, the enemy; kind, which effect (below); unused; part, the bone of its skeleton; speed. Out: nothing.
        0  effect 0x89 on the floor under the bone
        1  floor effect 0 at three times the size
        2  floor effect 1 at three times the size
        3  an effect at the bone itself, at three times the size
        4  floor effect 1 at twice the size, shifted sideways by the next of eight offsets (D_0023A828)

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
            t->unkC37 &= 7;
            b->world[3][0] = t->pos[0] + D_0023A828[t->unkC37];
            Effect_SpawnSurfaceEffectOnFloor((u8 *)b->world[3], size, 1);
            t->unkC37++;
            t->unkC37 &= 7;
            break;
        }
    }
}

/* Plays one of two sounds from the enemy when its animation passes a frame.

   In: frame; t, the enemy; sound2 and sound, the two sounds: test_actor_sound_selector_not_one picks (0: sound); alt,
   not 0 to use the next sound up on two frames in every four; speed. Out: nothing.

   Games: Both games.
   Versions: Japanese. */
void Enemy_PlayEitherSoundAtFrame(s32 frame, Thing *t, s32 sound2, s32 sound,
                                                                      s32 alt, f32 speed) {
    if (Motion_PassesFrame(t, 0, frame, speed)) {
        sound = test_actor_sound_selector_not_one(&t->actor) == 0 ? sound : sound2;
        if (alt && (gGame.playFrames & 2)) {
            sound++;
        }
        request_spatial_actor_sound_bank12(t, sound, 0);
    }
}

/* Fires a shot from the enemy when its animation passes a frame.

   In: frame; t, the enemy; speed. Out: nothing. The shot starts 100 up and 90 forward of the enemy, turned the way the
   enemy faces.

   Games: Both games.
   Versions: Japanese. */
void Enemy_FireShotAtFrame(s32 frame, Thing *t, f32 speed) {
    f32 p[4];
    ActorMat m;

    if (Motion_PassesFrame(t, 0, frame, speed)) {
        m = *(ActorMat *)t->mtx;
        flvecApplyMat33(p, D_006F4D80, m.m);
        p[0] += t->pos[0];
        p[1] += t->pos[1];
        p[2] += t->pos[2];
        Shot_Create(t, m.m, p, t->rot, 0, 0);
    }
}

/* Switches an enemy's attack on or off when its animation passes a frame.

   In: frame; t, the enemy; mode; sound, the sound to play (a row of sound table 1); speed.
   Out: 1 when mode 0 switched the attack on this frame; 0 otherwise.
        mode 0  the enemy can now hurt what it touches, and "sound" plays
        mode 2  the enemy stops hurting what it touches (bit 0 of parts[33])

   Games: Both games.
   Versions: Japanese. */
s32 set_flag_or_sound_on_frame_crossing(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed) {
    if (Motion_PassesFrame(t, 0, frame, speed)) {
        switch (mode) {
        case 2:
            t->parts[33] |= 1;
            break;
        case 0:
            t->parts[33] = 0;
            Sound_StartFromBank(t, sound, 1);
            return 1;
        }
    }
    return 0;
}

/* Starts the program of the enemy's door model when its animation passes a frame (for an enemy that opens a door).

   Games: Both games.
   Versions: Japanese. */
void Enemy_SelectDoorModelAtFrame(s32 frame, Thing *t, f32 speed) {
    if (Motion_PassesFrame(t, 0, frame, speed)) {
        Actor_StartDoorModelProgram(t, (u8)t->doorModel);
    }
}

/* Plays an enemy's attack sound ("sound", from sound table 1) when its animation passes a frame, unless the enemy is
   hurt or down (action 3 or 4).

   Games: Both games.
   Versions: Japanese. */
void start_bank_sound_unless_action_3_or_4(s32 frame, Thing *t, s32 sound, f32 speed) {
    if (Motion_PassesFrame(t, 0, frame, speed) && t->act[0] != 3 && t->act[0] != 4) {
        Sound_StartFromBank(t, sound, 1);
    }
}

/* Plays a sound at a place in the room when the enemy's animation passes a frame.

   In: frame; t, the enemy; pos, the place; sound; range, more than 1 to pick at random among that many sounds from
   "sound" on; speed. Out: nothing.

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
