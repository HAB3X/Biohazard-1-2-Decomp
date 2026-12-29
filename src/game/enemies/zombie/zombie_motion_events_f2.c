/* FILE 2 ONLY | game > enemies > zombie > zombie_motion_events_f2.c */
/* Zombie, File 2: the sounds, blows, shots and door moves that go with the frames of its animations (its footsteps
   as it walks, its groans, the moment its swipe can hurt you).

   When the game runs it: every frame, for the animation playing on the zombie's first track; each event happens
   once, on the frame the animation passes the frame number given. Frames are the animation's own (at normal speed,
   30 a second). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "model.h"
#include "game_enemies_common_decls.h"
#include "player_13_decls.h"
#include "events_footsteps_and_sounds_decls.h"
#include "enemy_motion_change_decls.h"
#include "enemy_ai.h"
#include "enums/act_zombie.h"

/* Where bone i of t's model is (its world translation). */
#define BONE_POS(t, i) (((FlBone **)((Slot1468 *)(t)->model)->blockTable)[i]->world[3])

/* The zombie's frame events. For the animation playing now (its number in the zombie's animation file, 0x64 and up;
   each case is one or a few of them, with a note of what it brings) it plays sounds, switches its blow on and off,
   fires a shot or opens a door when the animation passes given frames:
   - Enemy_PlaySoundAtFrame(frame, t, sound, range, speed): at that frame, sound `sound`, or with range 2 or more
     one of the `range` sounds from it at random. Its footsteps use the sounds picked at the top: sound 0 or 1 on
     dry floor, sound 0xF in water (and 9, 4 or 0x10 for its heavier steps). Sound 0x48 with range 0x10 is one of 16
     groans; in the idle motions 0x64 to 0x66 it comes one time in four, and only with a target of strong interest
     (4000).
   - Enemy_SetAttackAtFrame(frame, t, mode, sound, speed): mode 0 makes its blow live from that frame (it can hurt
     what it touches, with that sound); mode 2 ends it.
   - Enemy_PlaySoundAtPointAtFrame plays a sound at one of its bones; Enemy_PlaySoundUnlessHurtAtFrame plays one
     unless it is hurt or down; Enemy_FireShotAtFrame, Zombie_FireVariantShotAtFrame and Shot_Create fire shots;
     Enemy_StartDoorModelAtFrame makes its door move.
   Called by Enemy_RunMotionEvents for every zombie, each frame. */
void Zombie_PlayMotionEvents(Thing *t, f32 speed) {
    s32 snd;
    s32 snd2;
    s32 snd1;
    s32 range;
    s32 n;
    s32 bone;

    if (t->standsInWater != 0) {
        snd2 = 0x10;
        snd = 0xF;
        snd1 = 0x10;
        range = 0;
    } else {
        snd = 0;
        snd2 = 4;
        snd1 = 9;
        range = 2;
    }
    switch (t->motionTracks[0].motion) {
    case 0x64:
    case 0x65:
    case 0x66: /* a groan */
        if (Enemy_PickTarget(t, 0xFA0) != 0 && !(random_number(1) & 0xFFFF & 3)) {
            Enemy_PlaySoundAtFrame(0, t, 0x48, 0x10, speed);
        }
        break;
    case 0x6E: /* footsteps */
        Enemy_PlaySoundAtFrame(0x12, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x48, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x82, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xB0, t, snd, range, speed);
        break;
    case 0x6F: /* footsteps */
        Enemy_PlaySoundAtFrame(0x62, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xA4, t, snd, range, speed);
        break;
    case 0x70: /* footsteps */
        Enemy_PlaySoundAtFrame(0xC, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x50, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, snd, range, speed);
        break;
    case 0x71: /* footsteps; not in some steps */
        if (t->act[0] == ZOMBIE_ACT_WAIT_TO_APPEAR && t->act[1] == 0x17) {
            break;
        }
        Enemy_PlaySoundAtFrame(0x24, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x52, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x7C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xAC, t, snd, range, speed);
        break;
    case 0x72: /* footsteps */
        Enemy_PlaySoundAtFrame(0x14, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x38, t, snd, range, speed);
        break;
    case 0x73: /* footsteps */
        Enemy_PlaySoundAtFrame(0x1C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x32, t, snd, range, speed);
        break;
    case 0x74: /* other sounds */
        Enemy_PlaySoundAtFrame(0x52, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0xA6, t, 3, 0, speed);
        break;
    case 0x75: /* footsteps */
        Enemy_PlaySoundAtFrame(0x22, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x58, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xB8, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xEE, t, snd, range, speed);
        break;
    case 0x76: /* footsteps */
        Enemy_PlaySoundAtFrame(0x18, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x62, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x84, t, snd, range, speed);
        break;
    case 0x77: /* footsteps */
        Enemy_PlaySoundAtFrame(0x16, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x9C, t, snd, range, speed);
        break;
    case 0x78: /* footsteps */
        Enemy_PlaySoundAtFrame(0x1C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x38, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, snd, range, speed);
        break;
    case 0x79: /* other sounds */
        Enemy_PlaySoundAtFrame(0x7A, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x90, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0xB6, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0xD4, t, 3, 0, speed);
        break;
    case 0x7A: /* footsteps */
        Enemy_PlaySoundAtFrame(0x22, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, snd, range, speed);
        break;
    case 0x7B: /* footsteps */
        Enemy_PlaySoundAtFrame(0x22, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x4E, t, snd, range, speed);
        break;
    case 0x7C: /* heavier steps */
        Enemy_PlaySoundAtFrame(0x36, t, snd1, 0, speed);
        Enemy_PlaySoundAtFrame(0x68, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x74, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0xA0, t, snd2, 0, speed);
        break;
    case 0x82: /* other sounds; a sound at one of its bones; not in some steps; by its form */
        bone = (t->unkB9B & 1) ? 13 : 19;
        if (t->act[0] == ZOMBIE_ACT_MOVE && (t->act[1] == 0x12 || t->act[1] == 0x1D)) {
            Enemy_PlaySoundAtFrame(0x12, t, 8, 0, speed);
        } else if (t->act[0] == ZOMBIE_ACT_WAIT_TO_APPEAR && t->act[1] == 0x18) {
            Enemy_PlaySoundAtPointAtFrame(0x12, t, BONE_POS(t, bone), 0x106, 2, speed);
        } else if (t->act[0] == ZOMBIE_ACT_WAIT_TO_APPEAR &&
                (t->act[1] == 0x24 || t->act[1] == 0xB || t->act[1] == 0x1C)) {
            switch (t->params[6]) {
            case 1:
                Enemy_PlaySoundAtPointAtFrame(0x12, t, BONE_POS(t, bone), 0x106, 2, speed);
                break;
            case 2:
                Enemy_PlaySoundAtPointAtFrame(0x12, t, BONE_POS(t, bone), 0x15C, 2, speed);
                break;
            }
        }
        break;
    case 0x83:
        /* the two bones it plays from (19 and 15, or 13 and 11 in its second form) are kept in snd and range, which
           this animation does not use for footsteps. Code note: written so, as in the original; with locals of their
           own the original would not rebuild exactly. */
        if (t->unkB9B & 1) {
            snd = 13;
            range = 11;
        } else {
            snd = 19;
            range = 15;
        }
        if (t->act[0] == ZOMBIE_ACT_MOVE && t->act[1] == 0x12) {
            Enemy_PlaySoundAtFrame(0x18, t, 8, 0, speed);
            Enemy_PlaySoundAtFrame(0x5E, t, 8, 0, speed);
            Enemy_PlaySoundAtFrame(0x82, t, 8, 0, speed);
            Enemy_SetAttackAtFrame(0x18, t, 0, 0x16, speed);
            Enemy_SetAttackAtFrame(0x1A, t, 2, 0, speed);
            Enemy_SetAttackAtFrame(0x5E, t, 0, 0x16, speed);
            Enemy_SetAttackAtFrame(0x60, t, 2, 0, speed);
        } else if (t->act[0] == ZOMBIE_ACT_MOVE && t->act[1] == 0x1D) {
            Enemy_PlaySoundAtFrame(0x18, t, 8, 0, speed);
            Enemy_PlaySoundAtFrame(0x5E, t, 8, 0, speed);
            Enemy_PlaySoundAtFrame(0x82, t, 8, 0, speed);
            Enemy_SetAttackAtFrame(0x18, t, 0, 0x16, speed);
            Enemy_SetAttackAtFrame(0x1A, t, 2, 0, speed);
            Enemy_SetAttackAtFrame(0x5E, t, 0, 0x16, speed);
            Enemy_SetAttackAtFrame(0x60, t, 2, 0, speed);
        } else if (t->act[0] == ZOMBIE_ACT_WAIT_TO_APPEAR && t->act[1] == 0x18) {
            Enemy_PlaySoundAtPointAtFrame(0x18, t, BONE_POS(t, snd), 0x106, 2, speed);
            Enemy_PlaySoundAtPointAtFrame(0x5E, t, BONE_POS(t, snd), 0x106, 2, speed);
            Enemy_PlaySoundAtPointAtFrame(0x82, t, BONE_POS(t, range), 0x106, 2, speed);
        } else if (t->act[0] == ZOMBIE_ACT_WAIT_TO_APPEAR &&
                (t->act[1] == 0x24 || t->act[1] == 0xB || t->act[1] == 0x1C)) {
            switch (t->params[6]) {
            case 1:
                Enemy_PlaySoundAtPointAtFrame(0x18, t, BONE_POS(t, snd), 0x106, 2, speed);
                Enemy_PlaySoundAtPointAtFrame(0x5E, t, BONE_POS(t, snd), 0x106, 2, speed);
                Enemy_PlaySoundAtPointAtFrame(0x82, t, BONE_POS(t, range), 0x106, 2, speed);
                break;
            case 2:
                Enemy_PlaySoundAtPointAtFrame(0x18, t, BONE_POS(t, snd), 0x15C, 2, speed);
                Enemy_PlaySoundAtPointAtFrame(0x5E, t, BONE_POS(t, snd), 0x15C, 2, speed);
                Enemy_PlaySoundAtPointAtFrame(0x82, t, BONE_POS(t, range), 0x15C, 2, speed);
                break;
            }
        } else {
            Enemy_SetAttackAtFrame(0x18, t, 0, 0x16, speed);
            Enemy_SetAttackAtFrame(0x1A, t, 2, 0, speed);
            Enemy_SetAttackAtFrame(0x5E, t, 0, 0x16, speed);
            Enemy_SetAttackAtFrame(0x60, t, 2, 0, speed);
        }
        break;
    case 0x84: /* footsteps */
        Enemy_PlaySoundAtFrame(0x28, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, snd, range, speed);
        break;
    case 0x85: /* footsteps; a groan; a blow, live between the frames given; not in some steps; by its form */
        Enemy_PlaySoundAtFrame(0x20, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x48, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xA2, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(4, t, 0x48, 0x10, speed);
        if (t->act[0] == ZOMBIE_ACT_USE_DOOR) {
            Enemy_SetAttackAtFrame(0x1C, t, 2, 0, speed);
            Enemy_SetAttackAtFrame(0x32, t, 0, 0x94, speed);
            Enemy_SetAttackAtFrame(0x38, t, 2, 0, speed);
        } else if (is_session_offline() == 1) {
            if (t->unkB9B & 1) {
                Enemy_SetAttackAtFrame(0x16, t, 0, 0x77, speed);
                Enemy_SetAttackAtFrame(0x1C, t, 2, 0, speed);
                Enemy_SetAttackAtFrame(0x32, t, 0, 0x78, speed);
                Enemy_SetAttackAtFrame(0x38, t, 2, 0, speed);
            } else {
                Enemy_SetAttackAtFrame(0x16, t, 0, 0x75, speed);
                Enemy_SetAttackAtFrame(0x1C, t, 2, 0, speed);
                Enemy_SetAttackAtFrame(0x32, t, 0, 0x76, speed);
                Enemy_SetAttackAtFrame(0x38, t, 2, 0, speed);
            }
        } else if (t->unkB9B & 1) {
            Enemy_SetAttackAtFrame(0x16, t, 0, 0x5C, speed);
            Enemy_SetAttackAtFrame(0x1C, t, 2, 0, speed);
            Enemy_SetAttackAtFrame(0x32, t, 0, 0x5D, speed);
            Enemy_SetAttackAtFrame(0x38, t, 2, 0, speed);
        } else {
            Enemy_SetAttackAtFrame(0x16, t, 0, 0x5A, speed);
            Enemy_SetAttackAtFrame(0x1C, t, 2, 0, speed);
            Enemy_SetAttackAtFrame(0x32, t, 0, 0x5B, speed);
            Enemy_SetAttackAtFrame(0x38, t, 2, 0, speed);
        }
        break;
    case 0x86: /* footsteps; a groan; a blow, live between the frames given; by its form */
        Enemy_PlaySoundAtFrame(0x3A, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x56, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(4, t, 0x48, 0x10, speed);
        if (t->unkB9B & 1) {
            Enemy_SetAttackAtFrame(0xE, t, 0, 0x38, speed);
            Enemy_SetAttackAtFrame(0x16, t, 2, 0, speed);
        } else {
            Enemy_SetAttackAtFrame(0xE, t, 0, 0x29, speed);
            Enemy_SetAttackAtFrame(0x16, t, 2, 0, speed);
        }
        break;
    case 0x87: /* footsteps; a door opening */
        Enemy_PlaySoundAtFrame(0x1C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x40, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x56, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x92, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xBA, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xD2, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x10C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x124, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x144, t, snd, range, speed);
        Enemy_StartDoorModelAtFrame(0x88, t, speed);
        break;
    case 0x88: /* other sounds */
        Enemy_PlaySoundAtFrame(0x56, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x66, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x84, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0xAA, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0xCC, t, 3, 0, speed);
        break;
    case 0x89: /* footsteps; heavier steps; other sounds */
        Enemy_PlaySoundAtFrame(0xA, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x7E, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0xDC, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x14A, t, snd, 0, speed);
        Enemy_PlaySoundAtFrame(0x192, t, snd, 0, speed);
        break;
    case 0x8C: /* footsteps; other sounds */
        Enemy_PlaySoundAtFrame(2, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x80, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x9A, t, snd, range, speed);
        break;
    case 0x8D: /* footsteps; other sounds */
        Enemy_PlaySoundAtFrame(2, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0xA4, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xB8, t, snd, range, speed);
        break;
    case 0x8E: /* footsteps; other sounds */
        Enemy_PlaySoundAtFrame(2, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0xD6, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x10C, t, snd, range, speed);
        break;
    case 0x8F: /* footsteps; other sounds */
        Enemy_PlaySoundAtFrame(2, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0xA2, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xD8, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xE6, t, snd, range, speed);
        break;
    case 0x90: /* footsteps; other sounds */
        Enemy_PlaySoundAtFrame(2, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x56, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x78, t, snd, range, speed);
        break;
    case 0x91: /* footsteps; other sounds */
        Enemy_PlaySoundAtFrame(2, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0xA0, t, snd, range, speed);
        break;
    case 0x92: /* footsteps; heavier steps */
        Enemy_PlaySoundAtFrame(0x12, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x48, t, snd1, 0, speed);
        Enemy_PlaySoundAtFrame(0x82, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x9E, t, snd2, 0, speed);
        break;
    case 0xC8: /* other sounds; a shot */
        Enemy_PlaySoundAtFrame(5, t, 6, 0, speed);
        Enemy_FireShotAtFrame(0x32, t, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
    case 0x12F:
    case 0x130:
    case 0x131:
    case 0x132:
    case 0x133:
    case 0x134:
    case 0x135:
    case 0x136:
    case 0x137:
    case 0x138:
    case 0x139: /* other sounds; a shot, for two variants */
        Enemy_PlaySoundAtFrame(2, t, 0x38, 8, speed);
        Zombie_FireVariantShotAtFrame(2, t, speed);
        break;
    case 0x13A: /* footsteps; other sounds; a shot, for two variants */
        Enemy_PlaySoundAtFrame(2, t, 0x38, 8, speed);
        Enemy_PlaySoundAtFrame(0x10, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x7A, t, snd, range, speed);
        Zombie_FireVariantShotAtFrame(2, t, speed);
        break;
    case 0x13B: /* footsteps; other sounds; a shot, for two variants */
        Enemy_PlaySoundAtFrame(2, t, 0x38, 8, speed);
        Enemy_PlaySoundAtFrame(0x20, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x36, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x68, t, snd, range, speed);
        Zombie_FireVariantShotAtFrame(2, t, speed);
        break;
    case 0x13C: /* heavier steps; other sounds; not in some steps */
        if (t->act[0] == ZOMBIE_ACT_RUN_GRAB && t->act[1] == 0xA) {
            break;
        }
        if (t->act[0] == ZOMBIE_ACT_WAIT_TO_APPEAR && t->act[1] == 0x20) {
            break;
        }
        Enemy_PlaySoundAtFrame(2, t, 0x40, 8, speed);
        Enemy_PlaySoundAtFrame(0x32, t, snd2, 0, speed);
        break;
    case 0x13D: /* heavier steps; other sounds */
        Enemy_PlaySoundAtFrame(2, t, 0x40, 8, speed);
        Enemy_PlaySoundAtFrame(0x40, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, snd2, 0, speed);
        break;
    case 0x13E: /* heavier steps; other sounds */
        Enemy_PlaySoundAtFrame(2, t, 0x38, 8, speed);
        Enemy_PlaySoundAtFrame(0x32, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x92, t, snd2, 0, speed);
        break;
    case 0x13F: /* heavier steps; other sounds */
        Enemy_PlaySoundAtFrame(2, t, 0x38, 8, speed);
        Enemy_PlaySoundAtFrame(0x20, t, snd1, 0, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x74, t, snd2, 0, speed);
        break;
    case 0x140: /* heavier steps; a shot, for two variants */
        Enemy_PlaySoundAtFrame(0x22, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x48, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x60, t, snd2, 0, speed);
        Zombie_FireVariantShotAtFrame(2, t, speed);
        break;
    case 0x141: /* heavier steps; other sounds; not in some steps; a shot, for two variants */
        Enemy_PlaySoundAtFrame(2, t, 0x40, 8, speed);
        Enemy_PlaySoundAtFrame(0x26, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x4E, t, snd2, 0, speed);
        if (t->act[0] == ZOMBIE_ACT_WAIT_TO_APPEAR && t->act[1] == 0x28) {
            break;
        }
        Zombie_FireVariantShotAtFrame(2, t, speed);
        break;
    case 0x142: /* heavier steps; other sounds */
        Enemy_PlaySoundAtFrame(2, t, 0x40, 8, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x42, t, snd2, 0, speed);
        break;
    case 0x143:
    case 0x144: /* heavier steps */
        Enemy_PlaySoundAtFrame(0x22, t, snd1, 0, speed);
        Enemy_PlaySoundAtFrame(0x50, t, snd2, 0, speed);
        break;
    case 0x14B: /* heavier steps */
        Enemy_PlaySoundAtFrame(0x30, t, snd2, 0, speed);
        break;
    case 0x14F: /* footsteps */
        Enemy_PlaySoundAtFrame(0x15, t, snd, range, speed);
        break;
    case 0x150: /* footsteps; heavier steps */
        Enemy_PlaySoundAtFrame(0x12, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, snd2, 0, speed);
        break;
    case 0x151: /* footsteps */
        Enemy_PlaySoundAtFrame(0x38, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x46, t, snd, range, speed);
        break;
    case 0x152: /* heavier steps */
        Enemy_PlaySoundAtFrame(0x46, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x56, t, snd2, 0, speed);
        break;
    case 0x153: /* heavier steps */
        Enemy_PlaySoundAtFrame(0x24, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x68, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x72, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x80, t, snd2, 0, speed);
        break;
    case 0x154: /* heavier steps */
        Enemy_PlaySoundAtFrame(0x22, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x7C, t, snd2, 0, speed);
        break;
    case 0x155: /* other sounds */
        Enemy_PlaySoundAtFrame(2, t, 0x12, 0, speed);
        break;
    case 0x156: /* other sounds */
        Enemy_PlaySoundAtFrame(0x16, t, 0x12, 0, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 0x12, 0, speed);
        break;
    case 0x157: /* other sounds */
        Enemy_PlaySoundAtFrame(0x22, t, 0x40, 8, speed);
        break;
    case 0x158: /* other sounds */
        Enemy_PlaySoundAtFrame(0x14, t, 0x12, 0, speed);
        Enemy_PlaySoundAtFrame(0x50, t, 0x12, 0, speed);
        break;
    case 0x159: /* footsteps */
        Enemy_PlaySoundAtFrame(0x20, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x52, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x70, t, snd, range, speed);
        break;
    case 0x15A: /* footsteps */
        Enemy_PlaySoundAtFrame(0x16, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x24, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xD0, t, snd, range, speed);
        break;
    case 0x190: /* heavier steps */
        Enemy_PlaySoundAtFrame(0x40, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x4E, t, snd2, 0, speed);
        break;
    case 0x191: /* footsteps */
        Enemy_PlaySoundAtFrame(0xC, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x14, t, snd, range, speed);
        break;
    case 0x193: /* footsteps */
        Enemy_PlaySoundAtFrame(0x12, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, snd, range, speed);
        break;
    case 0x194: /* footsteps */
        Enemy_PlaySoundAtFrame(0xD0, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xF0, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x108, t, snd, range, speed);
        break;
    case 0x196: /* heavier steps */
        Enemy_PlaySoundAtFrame(0x5A, t, snd1, 0, speed);
        break;
    case 0x197: /* footsteps */
        Enemy_PlaySoundAtFrame(0x66, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x80, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x90, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xAE, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x100, t, snd, range, speed);
        break;
    case 0x198: /* footsteps; heavier steps */
        Enemy_PlaySoundAtFrame(0x74, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x8E, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xBE, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0xD4, t, snd2, 0, speed);
        break;
    case 0x199: /* other sounds */
        Enemy_PlaySoundAtFrame(0x3E, t, 0x30, 0, speed);
        break;
    case 0x19B: /* footsteps */
        Enemy_PlaySoundAtFrame(0x30, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x46, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x70, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x92, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xAC, t, snd, range, speed);
        break;
    case 0x19C: /* footsteps */
        Enemy_PlaySoundAtFrame(0x16, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x20, t, snd, range, speed);
        break;
    case 0x19D: /* footsteps; a groan; a sound unless it is hurt; by its form */
        Enemy_PlaySoundAtFrame(0x1C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x36, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(2, t, 0x48, 0x10, speed);
        if (t->unk4 != 6) {
            if (is_session_offline() == 1) {
                if (t->unkB9B & 1) {
                    n = 0x73;
                } else {
                    n = 0x71;
                }
            } else {
                if (t->unkB9B & 1) {
                    n = 0x56;
                } else {
                    n = 1;
                }
            }
            Enemy_PlaySoundUnlessHurtAtFrame(0xA, t, (u8)n, speed);
        }
        break;
    case 0x19F: /* footsteps */
        Enemy_PlaySoundAtFrame(0x40, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xBE, t, snd, range, speed);
        break;
    case 0x1A0: /* footsteps */
        Enemy_PlaySoundAtFrame(0x92, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xB8, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xE0, t, snd, range, speed);
        break;
    case 0x1A1: /* footsteps; heavier steps */
        Enemy_PlaySoundAtFrame(0x66, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x7C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xA2, t, snd1, 0, speed);
        break;
    case 0x1A2: /* other sounds */
        Enemy_PlaySoundAtFrame(0x24, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 3, 0, speed);
        break;
    case 0x1A3: /* a sound unless it is hurt; by its form */
        if (is_session_offline() == 1) {
            if (t->unkB9B & 1) {
                n = 0x74;
            } else {
                n = 0x72;
            }
        } else {
            if (t->unkB9B & 1) {
                n = 0x57;
            } else {
                n = 2;
            }
        }
        Enemy_PlaySoundUnlessHurtAtFrame(0x13, t, (u8)n, speed);
        break;
    case 0x1A6: /* other sounds */
        Enemy_PlaySoundAtFrame(0x3E, t, 0xC, 0, speed);
        break;
    case 0x1A7: /* heavier steps */
        Enemy_PlaySoundAtFrame(0x4C, t, snd2, 0, speed);
        break;
    case 0x1C2: /* a blow, live from frame 4; its end (frame 2) comes first, so this motion does not end it */
        Enemy_SetAttackAtFrame(4, t, 0, 0x28, speed);
        Enemy_SetAttackAtFrame(2, t, 2, 0, speed);
        break;
    case 0x1C4: /* a groan */
        Enemy_PlaySoundAtFrame(2, t, 0x48, 0x10, speed);
        break;
    case 0x1C5: /* other sounds */
        Enemy_PlaySoundAtFrame(0x16, t, 0x30, 0, speed);
        break;
    case 0x1F4: /* other sounds */
        Enemy_PlaySoundAtFrame(0x18, t, 0x30, 0, speed);
        break;
    case 0x1F5: /* other sounds */
        Enemy_PlaySoundAtFrame(0x28, t, 0x30, 0, speed);
        break;
    case 0x1F6: /* other sounds */
        Enemy_PlaySoundAtFrame(0x22, t, 0x30, 0, speed);
        break;
    case 0x1F7: /* other sounds */
        Enemy_PlaySoundAtFrame(0x16, t, 0x30, 0, speed);
        break;
    case 0x1FA: /* other sounds */
        Enemy_PlaySoundAtFrame(0x1A, t, 0x31, 0, speed);
        break;
    case 0x1FB: /* other sounds */
        Enemy_PlaySoundAtFrame(0x1A, t, 0x31, 0, speed);
        break;
    case 0x1FC: /* other sounds */
        Enemy_PlaySoundAtFrame(0xE, t, 0x30, 0, speed);
        break;
    }
}

/* When its animation passes frame `frame`, a zombie of variant 0x1F or 0x20 (two of the zombie's model variants,
   ThingKind.defs; which ones in the game is not known yet) fires a shot of kind 9 from bone 21 of its model, the way
   it faces. Other zombies fire nothing.
   Called by Zombie_PlayMotionEvents for some of its animations. */
void Zombie_FireVariantShotAtFrame(s32 frame, Thing *t, f32 speed) {
    if ((t->def == 0x1F || t->def == 0x20) && Motion_PassesFrame((DrawObjFull *)t, 0, frame, speed)) {
        Shot_Create((DrawObjFull *)t, (f32 *)&t->mtx, BONE_POS(t, 21), (s16 *)t->rot, 9, 0);
    }
}
