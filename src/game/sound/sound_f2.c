/* FILE 2 ONLY | game > sound > sound_f2.c */
/* File 2's sound lists, one per kind of enemy (how to read them: the top of sound.c), its footstep, and one room
   script job.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "motionm.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "job.h"
#include "actor_step.h"
#include "crow_actions.h"
#include "game_sound_decls.h"

s32 Motion_PassesFrame(ActorD *a, u8 layer, f32 frame, f32 speed);
void Actor_PlayKindSound();
void Job_Clear(Job *t);

   /* Plays enemy type 12's (not identified yet) sounds as its animations reach set frames (how to read the list: the
   top of sound.c).

   When the game runs it: every frame, from Enemy_RunMotionEvents.
   In: t, the enemy; speed, how fast its animation plays. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy12_PlayMotionEvents(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(0x78, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE6, t, 0, 2, speed);
        break;
    case 0x65:
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        break;
    case 0x66:
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        break;
    case 0x67:
        Enemy_PlaySoundAtFrame(0x32, t, 0, 2, speed);
        break;
    case 0x68:
        Enemy_PlaySoundAtFrame(0x50, t, 0, 2, speed);
        break;
    case 0x96:
    case 0x97:
        Enemy_PlaySoundAtFrame(1, t, 2, 0, speed);
        break;
    case 0x15E:
        Enemy_PlaySoundAtFrame(0xA, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, 0, 2, speed);
        break;
    case 0x15F:
        Enemy_PlaySoundAtFrame(0x20, t, 3, 2, speed);
        break;
    case 0x160:
        Enemy_PlaySoundAtFrame(1, t, 8, 0, speed);
        break;
    }
}

/* Plays a footstep when the enemy's animation passes a frame: the step itself (Actor_PlayKindSound, with kind 4
   played as kind 2), then a step sound from sound bank 12 (a set of sounds kept together; bank 12 is the one the
   enemies' own sounds come from, heard from where the enemy stands): sound 4 for kind 2, sound 2 or 3 at random for
   kind 1, and sound 0 or 1 at random for any other kind.

   When the game runs it: from File 2's sound lists, every frame.
   In: frame; a, the enemy; kind, the kind of step; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does.
   How the games differ: File 1's footstep is Sound_PlayFootstep.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_PlayFootstepAtFrame(s32 frame, ActorD *a, s32 kind, f32 speed) {
    s32 sound;

    if (Motion_PassesFrame(a, 0, (f32)frame, speed)) {
        if (kind == 4) {
            Actor_PlayKindSound(a, 2, 0);
        } else {
            Actor_PlayKindSound(a, (s8)kind, 0);
        }
        if (kind == 2) {
            sound = 4;
        } else if (kind == 1) {
            sound = (random_number(1) & 1) + 2;
        } else {
            sound = random_number(1) & 1;
        }
        request_spatial_actor_sound_bank12(a, sound, 0);
    }
}

/* Plays the alpha hunter's sounds as its animations reach set frames, and switches its attack on and off (how to read
   the list: the top of sound.c). As in File 1's copy, in action 7 (entering the room) some animations switch the
   attack at other frames, and animation 0x190 opens a door at frame 0x28 (40). A hunter whose byte at 0xC42 is 2
   (what that marks is not known yet) plays other attack sounds in several animations.

   When the game runs it: every frame, from Enemy_RunMotionEvents.
   In: t, the enemy; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_PlayMotionEventsF2(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        if (t->unk8 == 7) {
            if (t->unk9 == 0 || t->unk9 == 3) {
                if (t->unkA == 8) {
                    Enemy_SetAttackAtFrame(0x18, t, 0, 0x86, speed);
                    Enemy_SetAttackAtFrame(0x44, t, 2, 0, speed);
                }
            }
        }
        break;
    case 0x66:
        Enemy_PlaySoundAtFrame(8, t, 0x15, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0x15, 2, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 0x15, 2, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0x15, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0x14, 0, speed);
        Enemy_PlaySoundAtFrame(0x66, t, 0x17, 0, speed);
        break;
    case 0x67:
        Enemy_PlaySoundAtFrame(0xC, t, 0x12, 0, speed);
        Enemy_PlaySoundAtFrame(0x30, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 2, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(8, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 0, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(8, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x60, t, 0, 0, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x2E, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 1, 0, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(0xC, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 0, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(0x10, t, 9, 0, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(2, t, 2, 0, speed);
        break;
    case 0x12E:
        Enemy_PlaySoundAtFrame(0x10, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0xA, 0, speed);
        if (t->unkC42 == 2) {
            Enemy_SetAttackAtFrame(0x2E, t, 0, 0x9E, speed);
        } else {
            Enemy_SetAttackAtFrame(0x2E, t, 0, 0x67, speed);
        }
        break;
    case 0x12F:
        Enemy_PlaySoundAtFrame(2, t, 2, 0, speed);
        break;
    case 0x136:
        if (t->unk8 == 7) {
            Enemy_SetAttackAtFrame(0x18, t, 0, 0x86, speed);
            Enemy_SetAttackAtFrame(0x1A, t, 2, 0, speed);
        } else {
            Enemy_PlaySoundAtFrame(8, t, 0xA, 0, speed);
            if (t->unkC42 == 2) {
                Enemy_SetAttackAtFrame(6, t, 0, 0x9A, speed);
            } else {
                Enemy_SetAttackAtFrame(6, t, 0, 0x63, speed);
            }
        }
        break;
    case 0x137:
        Enemy_PlaySoundAtFrame(0x1C, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0x12, 0, speed);
        if (t->unkC42 == 2) {
            Enemy_SetAttackAtFrame(0x16, t, 0, 0x9D, speed);
        } else {
            Enemy_SetAttackAtFrame(0x16, t, 0, 0x66, speed);
        }
        break;
    case 0x138:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x9C, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0xAE, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xC4, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xD6, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0x13, 0, speed);
        if (t->unkC42 == 2) {
            Enemy_SetAttackAtFrame(0x9C, t, 0, 0x9C, speed);
        } else {
            Enemy_SetAttackAtFrame(0x9C, t, 0, 0x65, speed);
        }
        break;
    case 0x139:
        Enemy_PlaySoundAtFrame(0x14, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 0, speed);
        if (t->unk8 == 7) {
            Enemy_SetAttackAtFrame(0x14, t, 0, 0xB8, speed);
        } else {
            if (t->unkC42 == 2) {
                Enemy_SetAttackAtFrame(0x14, t, 0, 0x9B, speed);
            } else {
                Enemy_SetAttackAtFrame(0x14, t, 0, 0x64, speed);
            }
        }
        break;
    case 0x13A:
        Enemy_PlaySoundAtFrame(0x1C, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 0, speed);
        if (t->unkC42 == 2) {
            Enemy_SetAttackAtFrame(0x1A, t, 0, 0x9F, speed);
        } else {
            Enemy_SetAttackAtFrame(0x1A, t, 0, 0x7F, speed);
        }
        break;
    case 0x190:
        Enemy_PlaySoundAtFrame(0xA, t, 6, 0, speed);
        if (t->unk8 == 7) {
            Enemy_StartDoorModelAtFrame(0x28, t, speed);
        }
        break;
    case 0x191:
    case 0x192:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        break;
    case 0x193:
        Enemy_PlaySoundAtFrame(0xA, t, 6, 0, speed);
        break;
    case 0x194:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0, 0, speed);
        break;
    case 0x195:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 0, speed);
        break;
    case 0x196:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 4, 0, speed);
        break;
    case 0x197:
        Enemy_PlaySoundAtFrame(6, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 4, 0, speed);
        break;
    case 0x19A:
        Enemy_PlaySoundAtFrame(0x34, t, 5, 0, speed);
        break;
    case 0x19C:
        Enemy_PlaySoundAtFrame(8, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 4, 0, speed);
        break;
    case 0x19D:
        Enemy_PlaySoundAtFrame(8, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x82, t, 4, 0, speed);
        break;
    case 0x19E:
        Enemy_PlaySoundAtFrame(8, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x42, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 0x12, 0, speed);
        Enemy_PlaySoundAtFrame(0x98, t, 4, 0, speed);
        break;
    case 0x19F:
        Enemy_PlaySoundAtFrame(0x16, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x2E, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x54, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 0x12, 0, speed);
        Enemy_PlaySoundAtFrame(0xAE, t, 4, 0, speed);
        break;
    }
}

/* Plays enemy type 30's (not identified yet) sounds as its animations reach set frames (how to read the list: the top
   of sound.c). File 1's copy is in sound.c.

   When the game runs it: every frame, from Enemy_RunMotionEvents.
   In: t, the enemy; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy30_PlayMotionEvents(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x6E:
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        break;
    case 0x6F:
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(4, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0xA, 0, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x4E, t, 0xB, 4, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(6, t, 2, 2, speed);
        break;
    case 0x130:
        Enemy_PlaySoundAtFrame(6, t, 7, 2, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(6, t, 7, 2, speed);
        break;
    case 0x133:
        Enemy_PlaySoundAtFrame(0, t, 5, 2, speed);
        break;
    case 0x134:
        Enemy_PlaySoundAtFrame(0xE, t, 4, 2, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(0x16, t, 4, 2, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(0, t, 5, 2, speed);
        break;
    }
}

/* Plays enemy type 16's (not identified yet) sounds as its animations reach set frames; nothing plays while it is
   on a wall or ceiling (its byte at 0xBBB says how it is lined up: 0 on the floor, 1 to 3 on walls and ceilings)
   (how to read the list: the top of sound.c).

   When the game runs it: every frame, from Enemy_RunMotionEvents.
   In: t, the enemy; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy16_PlayMotionEvents(MotionActor *t, f32 speed) {
    if (t->unkBBB == 0) {
        switch ((u16)t->layers[0].motion) {
        case 0x64:
            Enemy_PlaySoundAtFrame(4, t, 0xB, 0, speed);
            break;
        case 0x96:
            Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
            Enemy_PlaySoundAtFrame(0x2C, t, 0, 2, speed);
            break;
        case 0x97:
            Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
            Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
            break;
        case 0x98:
        case 0x99:
            Enemy_PlaySoundAtFrame(2, t, 4, 2, speed);
            Enemy_PlaySoundAtFrame(0x7E, t, 0, 2, speed);
            break;
        case 0x9A:
        case 0x9B:
            Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
            break;
        case 0x9C:
            Enemy_PlaySoundAtFrame(0x14, t, 3, 0, speed);
            break;
        case 0x9D:
            Enemy_PlaySoundAtFrame(0x1A, t, 3, 0, speed);
            break;
        case 0xFA:
            Enemy_PlaySoundAtFrame(2, t, 3, 0, speed);
            Enemy_PlaySoundAtFrame(8, t, 8, 0, speed);
            Enemy_PlaySoundAtFrame(0x2E, t, 3, 0, speed);
            break;
        case 0xFB:
            Enemy_PlaySoundAtFrame(0x5C, t, 3, 0, speed);
            Enemy_PlaySoundAtFrame(0x90, t, 8, 0, speed);
            Enemy_PlaySoundAtFrame(0xB4, t, 3, 0, speed);
            break;
        case 0xFC:
            Enemy_PlaySoundAtFrame(0x1A, t, 9, 0, speed);
            break;
        case 0xFD:
            Enemy_PlaySoundAtFrame(0x40, t, 8, 0, speed);
            Enemy_PlaySoundAtFrame(0x8E, t, 9, 0, speed);
            Enemy_PlaySoundAtFrame(0xD2, t, 2, 0, speed);
            break;
        case 0x100:
            Enemy_PlaySoundAtFrame(0xE, t, 9, 0, speed);
            Enemy_PlaySoundAtFrame(0x3C, t, 0xC, 0, speed);
            Enemy_PlaySoundAtFrame(0x66, t, 3, 0, speed);
            break;
        case 0x12C:
            break;
        case 0x12D:
            Enemy_PlaySoundAtFrame(1, t, 7, 0, speed);
            Enemy_PlaySoundAtFrame(0x94, t, 3, 0, speed);
            break;
        case 0x12E:
            break;
        }
    }
}

/* Plays the crow's sounds as its animations reach set frames (how to read the list: the top of sound.c). File 1's copy
   is in sound.c.

   When the game runs it: every frame, from Enemy_RunMotionEvents.
   In: t, the enemy; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Crow_PlayMotionEvents(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x69:
        Enemy_PlaySoundAtFrame(6, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 8, 0, speed);
        break;
    case 0x96:
        Enemy_PlaySoundAtFrame(4, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x21, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, 1, 0, speed);
        break;
    case 0x97:
        Enemy_PlaySoundAtFrame(4, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 2, 0, speed);
        break;
    case 0xFA:
        Enemy_PlaySoundAtFrame(4, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0, 0, speed);
        break;
    case 0xFB:
        Enemy_PlaySoundAtFrame(0, t, 0, 0, speed);
        break;
    case 0xFC:
        Enemy_PlaySoundAtFrame(4, t, 0, 0, speed);
        break;
    case 0xFD:
        Enemy_PlaySoundAtFrame(0xA, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 1, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
        Enemy_PlaySoundAtFrame(0, t, 6, 0, speed);
        break;
    case 0x130:
        Enemy_PlaySoundAtFrame(2, t, 4, 0, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(0x26, t, 0, 0, speed);
        break;
    case 0x15E:
        Enemy_PlaySoundAtFrame(2, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0xC, 0, speed);
        break;
    case 0x15F:
        Enemy_PlaySoundAtFrame(4, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 1, 0, speed);
        break;
    }
}

/* The dog's animation events (type 2, and type 65, probably the hyena, uses it too): the sounds tied to frames of
   each animation. File 2's table of each enemy type's sound list (D_00718320) lists it for its type.
   When the game runs it: every frame, from File 2's enemy motion events, for each dog.
   In: t, the dog; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Dog_PlayMotionEventsF2(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(0x16, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x7C, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x8E, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xB6, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xD0, t, 0, 0, speed);
        break;
    case 0x69:
        Enemy_PlaySoundAtFrame(0x2E, t, 0xC, 0, speed);
        break;
    case 0x6A:
        Enemy_PlaySoundAtFrame(0x24, t, 9, 2, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, 9, 2, speed);
        Enemy_PlaySoundAtFrame(0x56, t, 9, 2, speed);
        Enemy_PlaySoundAtFrame(0x72, t, 9, 2, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x76, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x96, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x46, t, 2, 2, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x74, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x56, t, 2, 2, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x1A, t, 1, 0, speed);
        break;
    case 0xCC:
        Enemy_PlaySoundAtFrame(0x22, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 0, 0, speed);
        break;
    case 0xCD:
    case 0xD2:
        Enemy_PlaySoundAtFrame(4, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(8, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 0, speed);
        break;
    case 0xD5:
        Enemy_PlaySoundAtFrame(0xC, t, 0, 0, speed);
        break;
    case 0xD6:
    case 0xD7:
        Enemy_PlaySoundAtFrame(0x1E, t, 1, 0, speed);
        break;
    case 0xD9:
        Enemy_PlaySoundAtFrame(0x14, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x30, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x54, t, 0, 0, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(0xC, t, 8, 0, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(0xE, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0, 0, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(6, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 1, 0, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(0x16, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x4E, t, 0xF, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 0xF, 0, speed);
        break;
    case 0x193:
        Enemy_PlaySoundAtFrame(0x22, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x30, t, 4, 0, speed);
        break;
    case 0x194:
        Enemy_PlaySoundAtFrame(4, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xC, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0, 0, speed);
        break;
    case 0x195:
        Enemy_PlaySoundAtFrame(4, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 4, 0, speed);
        break;
    case 0x197:
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 4, 0, speed);
        break;
    case 0x199:
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x62, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x68, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x7E, t, 0, 0, speed);
        break;
    case 0x19A:
        Enemy_PlaySoundAtFrame(0x48, t, 4, 0, speed);
        break;
    case 0x19D:
        Enemy_PlaySoundAtFrame(0x1E, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 4, 0, speed);
        break;
    case 0x19F:
        Enemy_PlaySoundAtFrame(0xC, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x2E, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x54, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x68, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x74, t, 4, 0, speed);
        break;
    case 0x1A1:
        Enemy_PlaySoundAtFrame(0x10, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x48, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x6C, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x80, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x8E, t, 4, 0, speed);
        break;
    case 0x1A2:
        Enemy_PlaySoundAtFrame(0xA, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 0, speed);
        break;
    case 0x1A3:
        Enemy_PlaySoundAtFrame(0x24, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x54, t, 0, 0, speed);
        break;
    }
}

/* The licker's animation events (type 0): the sounds tied to frames of each animation. As in File 1's copy, two
   animations play theirs only while its motion state is 0 or 1, and one only in motion state 0x14 (the kind of move
   the licker's own code says it is making). File 2's table of each enemy type's sound list (D_00718320) lists it.
   When the game runs it: every frame, from File 2's enemy motion events, for each licker.
   In: t, the licker; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_PlayMotionEventsF2(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
    case 0x65:
        if (t->unk520 == 0 || t->unk520 == 1) {
            Enemy_PlaySoundAtFrame(0x5A, t, 8, 2, speed);
        }
        break;
    case 0x67:
    case 0x68:
        Enemy_PlaySoundAtFrame(0x70, t, 8, 2, speed);
        break;
    case 0x96:
        Enemy_PlaySoundAtFrame(0x24, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x30, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x74, t, 0, 2, speed);
        break;
    case 0x97:
        Enemy_PlaySoundAtFrame(0xC, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0, 2, speed);
        break;
    case 0x98:
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        break;
    case 0x99:
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x46, t, 0, 2, speed);
        break;
    case 0x9A:
    case 0x9B:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        break;
    case 0x9C:
    case 0x9D:
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        break;
    case 0x9E:
    case 0x9F:
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0, 2, speed);
        break;
    case 0xA0:
    case 0xA1:
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x46, t, 0, 2, speed);
        break;
    case 0xCA:
        if (t->unk520 == 0x14) {
            Enemy_PlaySoundAtFrame(2, t, 2, 0, speed);
        }
        break;
    case 0xFA:
    case 0xFB:
        Enemy_PlaySoundAtFrame(6, t, 0xA, 0, speed);
        break;
    case 0xFC:
    case 0xFD:
        Enemy_PlaySoundAtFrame(0x20, t, 0xC, 0, speed);
        break;
    case 0x134:
        Enemy_PlaySoundAtFrame(6, t, 4, 0, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(0x3A, t, 2, 0, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(4, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0xC6, t, 4, 0, speed);
        break;
    case 0x138:
        Enemy_PlaySoundAtFrame(0x14, t, 4, 0, speed);
        break;
    case 0x13A:
        Enemy_PlaySoundAtFrame(4, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0xAE, t, 4, 0, speed);
        break;
    case 0x15E:
        Enemy_PlaySoundAtFrame(0x36, t, 0xD, 0, speed);
        break;
    }
}

/* Plays the giant bee's sounds as its animations reach set frames (how to read the list: the top of sound.c). In
   animation 0x12F it is silent over water (floor kind 0x81, looked for from 500 game units above it), and in animation
   0x134 it plays sound 6 while it has health left, sound 7 once it has none. File 1's copy is in sound.c.

   When the game runs it: every frame, from Enemy_RunMotionEvents.
   In: t, the bee; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_PlayMotionEventsF2(MotionActor *t, f32 speed) {
    Vec3 probe;
    u8 kind;

    switch ((u16)t->layers[0].motion) {
    case 0xA0:
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x30, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x48, t, 0, 2, speed);
        break;
    case 0xA1:
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 0, 2, speed);
        break;
    case 0xA2:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 2, 0, speed);
        break;
    case 0xA3:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 2, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(0x54, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x74, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6C, t, 0, 2, speed);
        break;
    case 0xFA:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        break;
    case 0xFB:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x42, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 3, 0, speed);
        break;
    case 0xFC:
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xC, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(2, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0, 2, speed);
        break;
    case 0x12E:
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        break;
    case 0x12F:
        probe = *(Vec3 *)t->pos;
        probe.y += 500.0f;
        Coll_GetFloorHeight(&probe.x, &kind, 0x81);
        if (kind != 0x81) {
            Enemy_PlaySoundAtFrame(2, t, 4, 0, speed);
        }
        break;
    case 0x131:
        Enemy_PlaySoundAtFrame(0x2C, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0, 2, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(2, t, 9, 0, speed);
        Enemy_PlaySoundAtFrame(2, t, 5, 0, speed);
        break;
    case 0x133:
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        break;
    case 0x134:
        if (t->unk540 > 0) {
            Enemy_PlaySoundAtFrame(2, t, 6, 0, speed);
        } else {
            Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        }
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        break;
    }
}

/* Plays the giant spider's sounds as its animations reach set frames (how to read the list: the top of sound.c). File
   1's copy is in sound.c.

   When the game runs it: every frame, from Enemy_RunMotionEvents.
   In: t, the enemy; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_PlayMotionEvents(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(0, t, 0xB, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xC, t, 0, 2, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 2, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x46, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 0, 2, speed);
        break;
    case 0xCD:
        Enemy_PlaySoundAtFrame(0xC, t, 2, 0, speed);
        break;
    case 0xCE:
    case 0xCF:
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(0x10, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7E, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x98, t, 2, 0, speed);
        break;
    case 0x12E:
        Enemy_PlaySoundAtFrame(0x2A, t, 5, 0, speed);
        break;
    case 0x12F:
        Enemy_PlaySoundAtFrame(0x14, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 2, 0, speed);
        break;
    case 0x191:
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, 4, 0, speed);
        break;
    case 0x192:
        Enemy_PlaySoundAtFrame(0x16, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 4, 0, speed);
        break;
    case 0x193:
        Enemy_PlaySoundAtFrame(0, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x44, t, 0, 2, speed);
        break;
    case 0x194:
        Enemy_PlaySoundAtFrame(0x36, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        break;
    case 0x195:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x60, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x76, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xB2, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0xC0, t, 4, 0, speed);
        break;
    case 0x196:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 0xA, 0, speed);
        break;
    case 0x199:
        Enemy_PlaySoundAtFrame(8, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 4, 0, speed);
        break;
    }
}

/* Plays enemy type 49's sounds (probably the hornbill, a bird; see docs/VALUES.md) as its animations reach set
   frames: the crow's list, except that in animation 0x130 the sound depends on the floor (a different one over
   water, floor kind 0x81, looked for from 200 game units above it) (how to read the list: the top of sound.c).

   When the game runs it: every frame, from Enemy_RunMotionEvents.
   In: t, the enemy; speed, how fast its animation plays. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy49_PlayMotionEvents(MotionActor *t, f32 speed) {
    Vec3 probe;
    u8 kind;

    switch ((u16)t->layers[0].motion) {
    case 0x69:
        Enemy_PlaySoundAtFrame(6, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 8, 0, speed);
        break;
    case 0x96:
        Enemy_PlaySoundAtFrame(4, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x21, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, 1, 0, speed);
        break;
    case 0x97:
        Enemy_PlaySoundAtFrame(4, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 2, 0, speed);
        break;
    case 0xFA:
        Enemy_PlaySoundAtFrame(4, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0, 0, speed);
        break;
    case 0xFB:
        Enemy_PlaySoundAtFrame(0, t, 0, 0, speed);
        break;
    case 0xFC:
        Enemy_PlaySoundAtFrame(4, t, 0, 0, speed);
        break;
    case 0xFD:
        Enemy_PlaySoundAtFrame(0xA, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 1, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
        Enemy_PlaySoundAtFrame(0, t, 6, 0, speed);
        break;
    case 0x130:
        /* look for a floor of kind 0x81 from 200 units above it */
        probe = *(Vec3 *)t->pos;
        probe.y += 200.0f;
        Coll_GetFloorHeight(&probe.x, &kind, 0x81);
        if (kind == 0x81) {
            Enemy_PlaySoundAtFrame(2, t, 0xD, 0, speed);
        } else {
            Enemy_PlaySoundAtFrame(2, t, 4, 0, speed);
        }
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(0x26, t, 0, 0, speed);
        break;
    case 0x15E:
        Enemy_PlaySoundAtFrame(2, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0xC, 0, speed);
        break;
    case 0x15F:
        Enemy_PlaySoundAtFrame(4, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 1, 0, speed);
        break;
    }
}

/* A room script job (job kind 5 of File 2's job table D_00751090): starts a task (ModelTask_MoveByKeysThenFlag)
   on the room model that the job's third number names, and ends on the next frame.

   When the game runs it: once a frame while the job runs (two frames in all).
   In: j, the job. Out: nothing.

   The steps, by the number in j->step:
        0  start the task (step 0 ends here; step 1 runs on the next frame)
        1  end the job

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_CreateResourceCallback(Job *j) {
    u8 *task;
    s32 *args = j->args;

    switch (j->step) {
    case 0:
        j->step++;
        if ((task = create_callback_task(j, ModelTask_MoveByKeysThenFlag)) != NULL) {
            task[6] = resolve_resource_byte_id_table32(*(u8 *)&args[2]);
        }
        break;
    case 1:
        Job_Clear(j);
        break;
    }
}
