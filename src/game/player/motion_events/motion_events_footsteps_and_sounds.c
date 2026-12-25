/* BOTH GAMES | game > player > motion events > motion_events_footsteps_and_sounds.c */
/* The single events the motion-event lists use (motion_events.c's file top says how the lists work). Each fires on the
   one game frame the character's animation passes its animation frame (Motion_PassesFrame; layer 1's animation, layer
   0's for MotEvent_Footstep0): a footstep, a sound, a door sound, an attack event, an effect, a change of the weapon's
   animation set. Near the end are three small lists of their own.

   Frames: animation frames; the game itself runs at 30 frames a second (gOptions.halfRate; 60 only in File 2's
   COLLECTION).

   Sounds: the game keeps its sounds in numbered sets ("banks"). A player's own set is number 4 plus the player's
   number (request_class0_actor_sound plays only for players); set 13 holds the computer-run people's sounds and plays
   only for them; set 2 holds general sounds of the scenario (remap_sound_event_by_scenario picks the one for the
   scenario played).

   When they run: every event here is called from the motion-event lists (motion_events.c, motion_set_events_f2.c,
   motion_event_sets_f1.c and the others) once a frame while a character's animation plays; the event itself fires
   only on the frame the animation reaches its set frame.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "motion.h"
#include "model.h"
#include "gamedecl.h"
#include "shot.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "vu0.h"
#include "rwork.h"
#include "batch_gameplay_step.h"
#include "enemy_hit.h"
#include "game_types.h"
#include "game_not_sorted_yet_decls.h"
#include "game_player_decls.h"
#include "events_footsteps_and_sounds_decls.h"
#include "enums/scenario.h"
#include "enums/actor_type.h"

void request_actor_sound_or_class1_remap(DrawObjFull *o, u16 se);
void Sound_StartFromBank(DrawObjFull *o, u8 a, s32 b);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);

/* MotEvent_Footstep: Mot stands for motion.
   File 1's footstep event: the step sound of kind se (play_footstep_sound: 0 and 1 the left and right foot, 2 to 4
   other steps; the floor adds its own sound), then sound 12 or 13 of the character's own sound set at random.
   What the player hears: a footstep as the foot lands in the animation. File 2's copy is Actor_SoundAtFrame.
   When it runs: from File 1's motion-event lists, once a frame while the animation plays.
   In: frame, the animation frame; o, the character; se; speed, animation frames this frame. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void MotEvent_Footstep(s32 frame, DrawObjFull *o, s32 se, f32 speed) {
    if (Motion_PassesFrame(o, 1, frame, speed)) {
        play_footstep_sound(o, se);
        request_class0_actor_sound(o, (random_number(1) & 0xFFFF) % 2 + 12);
    }
}

/* MotEvent_Footstep0: Mot stands for motion.
   As MotEvent_Footstep, on the layer-0 animation (the main one): you hear a footstep as the foot lands. File 2's copy
   is Actor_SoundAtMainFrame.
   When it runs: from File 1's motion-event lists (the layer-0 parts), once a frame while the animation plays.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void MotEvent_Footstep0(s32 frame, DrawObjFull *o, s32 se, f32 speed) {
    if (Motion_PassesFrame(o, 0, frame, speed)) {
        play_footstep_sound(o, se);
        request_class0_actor_sound(o, (random_number(1) & 0xFFFF) % 2 + 12);
    }
}

/* MotEvent_Sound: Mot stands for motion.
   A sound event: sound number base of the character's own sound set (a player's; see the file top), or one of the n
   sounds from base at random (n 0: just base). You hear it as the animation reaches the frame.
   When it runs: from the motion-event lists of both games, once a frame while the animation plays.
   In: frame; o, the character; n; base; speed. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed) {
    if (Motion_PassesFrame(o, 1, frame, speed)) {
        if (n != 0) {
            request_class0_actor_sound(o, (u16)base + (u16)random_number(1) % (u16)n);
        } else {
            request_class0_actor_sound(o, (u16)base);
        }
    }
}

/* As MotEvent_Sound, from sound set 13, the computer-run people's sounds (it plays only for such a person). File 2's
   copy is Actor_RandomSoundAtFrame.
   When it runs: from File 1's motion events of animation set 0 (Char_PlayMotionSet0Events).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void request_bank13_sound_on_frame(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed) {
    if (Motion_PassesFrame(o, 1, frame, speed)) {
        if (n != 0) {
            request_class1_actor_sound_bank13(o, (u16)base + (u16)random_number(1) % (u16)n);
        } else {
            request_class1_actor_sound_bank13(o, (u16)base);
        }
    }
}

/* A sound event: when the animation reaches the frame, a hit sound se plays: for a player the sound of the item in its
   hand, for anyone else a sound of the computer-run people's set picked by se (request_actor_sound_or_class1_remap).
   The event takes one more number that it does nothing with.
   When it runs: from the motion-event lists of both games (motion sets 0, 1, 3, 4 and 6), once a frame while the
   animation plays.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void request_sound_on_frame_crossing(s32 frame, DrawObjFull *o, s32 unused, s32 se, f32 speed) {
    if (Motion_PassesFrame(o, 1, frame, speed)) {
        request_actor_sound_or_class1_remap(o, se);
    }
}

/* An event for the item in hand: when the character holds one, it starts a task (a small job the game then runs once a
   frame on its own) that keeps the item in the hand (Task_KeepItemInHand), and sets that task's timer to 32 frames
   (about 1 second at 30 a second; 64 in sixtieths).
   When it runs: from the motion events of animation sets 0 and 1 in both games (Char_PlayMotionSet0Events,
   Char_PlayMotionSet1Events).
   In: frame; o, the character; speed. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void MotEvent_SetHeldWeaponEffectTimer(s32 frame, DrawObjFull *o, f32 speed) {
    s16 *p;

    if (Motion_PassesFrame(o, 1, frame,
            speed) && o->handItem != 0 && (p = create_callback_task(o,
            Task_KeepItemInHand)) != NULL) {
        p[6] = gOptions.halfRate ? 0x20 : 0x40; /* the task's timer: 32 frames at 30 a second (64 sixtieths) */
    }
}

/* A door event: when the animation reaches the frame, the door makes its sound for what it does, a (0 and 1 are the
   door's two sounds, File 1 sounds 0xB and 0xD; Door_PlayDoorSound, motion_events.c). You hear the door.
   When it runs: from the motion events of animation sets 0 and 1 in both games, in the door animations.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void door_sound_on_frame_crossing(s32 frame, DrawObjFull *o, s32 a, f32 speed) {
    if (Motion_PassesFrame(o, 1, frame, speed)) {
        Door_PlayDoorSound(o, a);
    }
}

/* A sound event: sound a of set 2 (the scenario's general sounds; see the file top) at the character's position
   (request_bank2_sound_remapped). You hear it as the animation reaches the frame.
   When it runs: from the motion events of animation set 1 in both games and from two other-character lists
   (MotEvent_RunSecondTrackMotions, MotionEvents_005755B0).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void request_bank2_sound_on_frame_crossing(s32 frame, DrawObjFull *o, s32 a, f32 speed) {
    if (Motion_PassesFrame(o, 1, frame, speed)) {
        request_bank2_sound_remapped(o->pos, a);
    }
}

/* MotEvent_Attack: Mot stands for motion.
   An attack event, the moment a blow or a shot lands. The "hit flag" here is one yes/no mark the character keeps
   (bit 1 of one of its flag bytes); kind 3 sets it and the other kinds clear it. what picks the kind:
   - 0: plays sound number b (from sound table 0) and clears the hit flag;
   - 1: plays the weapon's own swing sound (from the weapons' table of animations and sounds, by weaponKind) and
     clears the hit flag;
   - 2: fires a shot from the item in hand (Shot_Fire) and clears the hit flag;
   - 3: sets the hit flag.
   What the player sees: the swing's sound, or the shot fired, at that moment of the animation.
   When it runs: from the motion-event lists of both games (the blows and shots of the motion sets and the
   other-character lists), once a frame while the animation plays.
   In: frame; o, the character; what; b; speed. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed) {
    u8 k;

    if (Motion_PassesFrame(o, 1, frame, speed)) {
        switch ((u16)what) {
        case 1: /* the weapon's own swing sound */
            k = D_006E5944[(u16)o->weaponKind].unk1[1];
            o->unkF4[0x115 - 0xF4] &= ~1;
            Sound_StartFromBank(o, k, 0);
            break;
        case 2: /* a shot from the item in hand */
            o->unkF4[0x115 - 0xF4] &= ~1;
            Shot_Fire(o, (Mat44 *)((u8 *)o + 0x50), o->pos, o->handItem);
            break;
        case 3: /* only the hit flag */
            o->unkF4[0x115 - 0xF4] |= 1;
            break;
        case 0: /* sound b */
            o->unkF4[0x115 - 0xF4] &= ~1;
            Sound_StartFromBank(o, b, 0);
            break;
        }
    }
}

#ifdef NON_MATCHING   /* the original keeps the unused offset vector's stores; registers */
/* MotEvent_Effect: Mot stands for motion.
   An effect event. a picks the kind:
   - 0: a contact effect (a burst where a blow meets the body) at the model's bone b, turned and moved by row c of a
     table of small offsets, and a mark on the surface (create_random_surface_mark); when one game-wide setting is on
     (gGame.unk60, not known yet), a zombie (enemy kind 1) uses bone 0x12 instead;
   - 1: status bit 0x80000000 on and the item in hand put away;
   - 2: an effect in the character's zone, at its position (Effect_SpawnInZone);
   - 3: a water splash, kind b;
   - 4: the item in hand's flight effect (Effect_StartLocalFlight);
   - 5: an effect of kind b that follows the item in hand and plays its sound;
   - 6: in scenario 35 (Below Freezing Point) only, the character's own effect b.
   What the player sees: the effect (a burst, a splash, a trail) at that moment of the animation.
   When it runs: from the motion-event lists of both games, once a frame while the animation plays.
   In: frame; o, the character; a; b; c; speed. Out: nothing.
   Name: worked out from what it does.
   Code note: a draft (NON_MATCHING), not yet rebuilt byte for byte: the original also writes an offset it never uses,
   and it keeps its numbers in other working slots of the processor. The game runs the original machine code
   meanwhile.

   Games: Both games.
   Versions: Japanese. */
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed) {
    Mat44 **bones = (Mat44 **)((u8 *)o->model + 0x820);
    u8 *obj;
    u32 *e;
    Mat44 m;
    f32 v[4];
    f32 pos[4];

    if (Motion_PassesFrame(o, 1, frame, speed)) {
        switch ((u16)a) {
        case 0: /* a contact effect at bone b, offset by row c of the offset table, and a mark on the surface */
            if ((u8)gGame.unk60 != 0 && o->type == ACTOR_TYPE_ENEMY && o->kind == 1) {
                b = 0x12;
            }
            /* turn by the row's angles, move by its offset, then place it at the bone */
            flmatInit(&m);
            c = (u16)c;
            flmatSetXYZ33(&m, D_006D5C40[c].rx, D_006D5C40[c].ry, 0.0f);
            v[0] = D_006D5C40[c].ofs[0];
            v[1] = D_006D5C40[c].ofs[1];
            v[2] = D_006D5C40[c].ofs[2] + D_006D5C40[c].dy;
            flmatMul2(&m, bones[(u16)b]);
            flmatGetTrans(pos, &m);
            flmatMakeScale(&m, 1.0f, 1.0f, 1.0f);
            Effect_SpawnContactByKind(0, &m, pos, 1);
            create_random_surface_mark(o);
            return;
        case 1: /* put the item in hand away */
            o->status |= 0x80000000;
            Player_PutAwayHandItem(o);
            break;
        case 6: /* the character's own effect, in Below Freezing Point only */
            if (gOptions.scenario == SCENARIO_BELOW_FREEZING_POINT) {
                Effect_StartOwnerEffect(o, (u16)b);
            }
            break;
        case 3: /* a water splash */
            Eff_SpawnWaterSplash(o, (u16)b);
            break;
        case 2: /* an effect at the character's position */
            Effect_SpawnInZone(o->pos);
            break;
        case 4: /* the item in hand's flight effect */
            if (gRoomItems[o->handItem].obj != NULL) {
                Effect_StartLocalFlight(o,
                        gRoomItems[o->handItem].obj + 0x1C0, o->weaponKind - 1);
            }
            break;
        case 5: /* an effect that follows the item in hand (it keeps the character and the item) */
            obj = gRoomItems[o->handItem].obj;
            if (obj != NULL) {
                flmatInit(&m);
                flmatCopy33(&m, (u8 *)o + 0x50);
                e = (u32 *)Effect_Spawn(&m, pos, 0xFF, (u16)b, 0, 0x1A193, Effect_FollowParentAndPlaySound);
                if (e != NULL) {
                    e[9] = (u32)o;
                    e[10] = (u32)obj;
                }
            }
            break;
        }
    }
}
#endif

/* A weapon event: what 2, 3 or 4 switches the character's weapon animations to set 1, 2 or 3 (Weapon_SelectMotionSet);
   what 5 switches back to set 0 once, when the character's flag 0x100000 is on (what sets that flag is not known
   yet), and clears it; 0 and 1 do nothing. The player sees the character's next weapon moves change.
   When it runs: from the motion events of animation sets 0 and 1 in both games (Char_PlayMotionSet0Events,
   Char_PlayMotionSet1Events).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void MotEvent_SelectWeaponMotionSet(s32 frame, DrawObjFull *o, s32 what, f32 speed) {
    if (Motion_PassesFrame(o, 1, frame, speed)) {
        switch ((u16)what) {
        case 0:
        case 1:
            break;
        case 5: /* back to set 0, once */
            if (o->flags & 0x100000) {
                Weapon_SelectMotionSet(o, 0);
                o->flags &= ~0x100000;
            }
            break;
        case 2:
            Weapon_SelectMotionSet(o, 1);
            break;
        case 3:
            Weapon_SelectMotionSet(o, 2);
            break;
        case 4:
            Weapon_SelectMotionSet(o, 3);
            break;
        }
    }
}

/* MotEvent_SpawnEffect41: Mot stands for motion.
   An effect event: effect 0x41 at the character (Effect_Spawn41AtActor, the same effect as when a character lands
   from a fall: dust where it touches down). The event takes one more number that it does nothing with.
   When it runs: from other-character motion-event lists of both games (MotEvent_RunLongPairedMotions,
   motion1_2_paired_kind2_audio, File 2's MotionEvents_00576FC0 and others).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void MotEvent_SpawnEffect41(s32 frame, DrawObjFull *o, s32 a, f32 speed) {
    if (Motion_PassesFrame(o, 1, (f32)frame, speed)) {
        Effect_Spawn41AtActor(o);
    }
}

/* File 1's motion events of kind 0 (a Licker; Char_RunMotionEvents): a contact effect (a burst where a blow meets the
   body) at bone 0x14 at frame 0x1A of animation 3 (and its twin 0x35). File 2's copy is func_00576470.
   When it runs: once a frame for a character playing a Licker's animations (Char_RunMotionEvents).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void MotEvent_Effect14AtFrame1A(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    case 3:
    case 0x35:
        MotEvent_Effect(0x1A, o, 0, 0x14, 1, speed);
        break;
    }
}

/* File 1's motion events of kind 0xC (an enemy type not identified yet; Char_RunMotionEvents): a contact effect (a
   burst where a blow meets the body) at bone 0x14 at frame 0x12 of animation 0x12 (and 0x44).
   When it runs: once a frame for a character playing that kind's animations (Char_RunMotionEvents).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void MotEvent_Effect14AtFrame12(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    case 0x12:
    case 0x44:
        MotEvent_Effect(0x12, o, 0, 0x14, 1, speed);
        break;
    }
}

/* File 1's motion events of kind 0x14 (a Regis Licker): the same as kind 0 (MotEvent_Effect14AtFrame1A). File 2's
   copy is func_00576F70.
   When it runs: once a frame for a character playing a Regis Licker's animations (Char_RunMotionEvents).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void start_effect_for_motion_3_or_0x35(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    case 3:
    case 0x35:
        MotEvent_Effect(0x1A, o, 0, 0x14, 1, speed);
        break;
    }
}
