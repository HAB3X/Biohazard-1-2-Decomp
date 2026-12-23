/* BOTH GAMES | game > player > motion events > motion_events_footsteps_and_sounds.c */
/* Sounds, attacks and effects that go with each character motion. */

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

/* (0x44 bytes each, by DrawObjFull.unkCA8) */

/* Effect events: 0 a muzzle (D_006D5C40[c]'s offset from bone b), 1 ..., 2 at its feet,
   3/6 by b, 4/5 the weapon in hand's. */

void request_actor_sound_or_class1_remap(DrawObjFull *o, u16 se);
void Sound_StartFromBank(DrawObjFull *o, u8 a, s32 b);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);

/* Motion events: each fires when layer 1's (0's for MotEvent_Footstep0) motion passes frame. */

/* MotEvent_Footstep: motion event, footstep.
   A footstep: sound se, then one of 12/13.
   File 1 only. */
void MotEvent_Footstep(s32 frame, DrawObjFull *o, s32 se, f32 speed) {
    if (Motion_PassesFrame(o, 1, frame, speed)) {
        play_footstep_sound(o, se);
        request_class0_actor_sound(o, (random_number(1) & 0xFFFF) % 2 + 12);
    }
}

/* MotEvent_Footstep0: motion event, footstep 0.
   MotEvent_Footstep on layer 0.
   File 1 only. */
void MotEvent_Footstep0(s32 frame, DrawObjFull *o, s32 se, f32 speed) {
    if (Motion_PassesFrame(o, 0, frame, speed)) {
        play_footstep_sound(o, se);
        request_class0_actor_sound(o, (random_number(1) & 0xFFFF) % 2 + 12);
    }
}

/* MotEvent_Sound: motion event, sound.
   Sound base (or one of the n from it).
   Both games. */
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed) {
    if (Motion_PassesFrame(o, 1, frame, speed)) {
        if (n != 0) {
            request_class0_actor_sound(o, (u16)base + (u16)random_number(1) % (u16)n);
        } else {
            request_class0_actor_sound(o, (u16)base);
        }
    }
}

/* MotEvent_Sound through request_class1_actor_sound_bank13.
   File 1 only. */
void request_bank13_sound_on_frame(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed) {
    if (Motion_PassesFrame(o, 1, frame, speed)) {
        if (n != 0) {
            request_class1_actor_sound_bank13(o, (u16)base + (u16)random_number(1) % (u16)n);
        } else {
            request_class1_actor_sound_bank13(o, (u16)base);
        }
    }
}

/* Motion event: request_actor_sound_or_class1_remap's sound se.
   Both games. */
void request_sound_on_frame_crossing(s32 frame, DrawObjFull *o, s32 unused, s32 se, f32 speed) {
    if (Motion_PassesFrame(o, 1, frame, speed)) {
        request_actor_sound_or_class1_remap(o, se);
    }
}

/* The weapon in hand's effect (Task_KeepItemInHand's) gets its timer set.
   Both games. */
void MotEvent_SetHeldWeaponEffectTimer(s32 frame, DrawObjFull *o, f32 speed) {
    s16 *p;

    if (Motion_PassesFrame(o, 1, frame,
            speed) && o->handItem != 0 && (p = create_callback_task(o,
            Task_KeepItemInHand)) != NULL) {
        p[6] = gOptions.halfRate ? 0x20 : 0x40;
    }
}

/* Motion event: Door_PlayDoorSound(o, a).
   Both games. */
void door_sound_on_frame_crossing(s32 frame, DrawObjFull *o, s32 a, f32 speed) {
    if (Motion_PassesFrame(o, 1, frame, speed)) {
        Door_PlayDoorSound(o, a);
    }
}

/* Motion event: request_bank2_sound_remapped's sound a at o.
   Both games. */
void request_bank2_sound_on_frame_crossing(s32 frame, DrawObjFull *o, s32 a, f32 speed) {
    if (Motion_PassesFrame(o, 1, frame, speed)) {
        request_bank2_sound_remapped(o->pos, a);
    }
}

/* MotEvent_Attack: motion event, attack.
   The hit of an attack (what: 0 by b, 1 the weapon's, 2 a thrust, 3 flag only).
   Both games. */
void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed) {
    u8 k;

    if (Motion_PassesFrame(o, 1, frame, speed)) {
        switch ((u16)what) {
        case 1:
            k = D_006E5944[(u16)o->weaponKind].unk1[1];
            o->unkF4[0x115 - 0xF4] &= ~1;
            Sound_StartFromBank(o, k, 0);
            break;
        case 2:
            o->unkF4[0x115 - 0xF4] &= ~1;
            Shot_Fire(o, (Mat44 *)((u8 *)o + 0x50), o->pos, o->handItem);
            break;
        case 3:
            o->unkF4[0x115 - 0xF4] |= 1;
            break;
        case 0:
            o->unkF4[0x115 - 0xF4] &= ~1;
            Sound_StartFromBank(o, b, 0);
            break;
        }
    }
}

/* MotEvent_Effect: motion event, effect.
   A hit or effect at a frame of the players' motion events.
   Both games. */
#ifdef NON_MATCHING   /* the original keeps the unused offset vector's stores; registers */
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed) {
    Mat44 **bones = (Mat44 **)((u8 *)o->model + 0x820);
    u8 *obj;
    u32 *e;
    Mat44 m;
    f32 v[4];
    f32 pos[4];

    if (Motion_PassesFrame(o, 1, frame, speed)) {
        switch ((u16)a) {
        case 0:
            if ((u8)gGame.unk60 != 0 && o->type == ACTOR_TYPE_ENEMY && o->kind == 1) {
                b = 0x12;
            }
            flmatInit(&m);
            c = (u16)c;
            flmatSetXYZ33(&m, D_006D5C40[c].rx, D_006D5C40[c].ry, 0.0f);
            v[0] = D_006D5C40[c].ofs[0];
            v[1] = D_006D5C40[c].ofs[1];
            v[2] = D_006D5C40[c].ofs[2] + D_006D5C40[c].dy;
            flmatMul2(&m, bones[(u16)b]);
            flmatGetTrans(pos, &m);
            flmatMakeScale(&m, 1.0f, 1.0f, 1.0f);
            dispatch_actor_contact_effect_type_to_bounded_emission_helpers_candidate(0, &m, pos, 1);
            create_random_surface_mark(o);
            return;
        case 1:
            o->status |= 0x80000000;
            Player_PutAwayHandItem(o);
            break;
        case 6:
            if (gOptions.scenario == SCENARIO_BELOW_FREEZING_POINT) {
                Effect_StartOwnerEffect(o, (u16)b);
            }
            break;
        case 3:
            Eff_SpawnWaterSplash(o, (u16)b);
            break;
        case 2:
            Effect_SpawnInZone(o->pos);
            break;
        case 4:
            if (gRoomItems[o->handItem].obj != NULL) {
                Effect_StartLocalFlight(o,
                        gRoomItems[o->handItem].obj + 0x1C0, o->weaponKind - 1);
            }
            break;
        case 5:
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

/* Motion event: Weapon_SelectMotionSet with 1-3 for what 2-4; what 5 runs it with 0 once, for flag 0x100000.
   Both games. */
void MotEvent_SelectWeaponMotionSet(s32 frame, DrawObjFull *o, s32 what, f32 speed) {
    if (Motion_PassesFrame(o, 1, frame, speed)) {
        switch ((u16)what) {
        case 0:
        case 1:
            break;
        case 5:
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

/* MotEvent_SpawnEffect41: motion event, spawn effect 41.
   Makes effect 0x41 at the actor's height when its motion passes a frame.
   Both games. */
void MotEvent_SpawnEffect41(s32 frame, DrawObjFull *o, s32 a, f32 speed) {
    if (Motion_PassesFrame(o, 1, (f32)frame, speed)) {
        Effect_Spawn41AtActor(o);
    }
}

/* MotEvent_Effect14AtFrame1A: motion event, effect 14 at frame 1 a.
   At frame 0x1A of motion 3 (and 0x35), an effect on node 0x14.
   File 1 only. */
void MotEvent_Effect14AtFrame1A(DrawObjFull *o, f32 speed) {
    switch (o->motionTracks[1].motion) {
    case 3:
    case 0x35:
        MotEvent_Effect(0x1A, o, 0, 0x14, 1, speed);
        break;
    }
}

/* MotEvent_Effect14AtFrame12: motion event, effect 14 at frame 12.
   At frame 0x12 of motion 0x12 (and 0x44), an effect on node 0x14.
   File 1 only. */
void MotEvent_Effect14AtFrame12(DrawObjFull *o, f32 speed) {
    switch (o->motionTracks[1].motion) {
    case 0x12:
    case 0x44:
        MotEvent_Effect(0x12, o, 0, 0x14, 1, speed);
        break;
    }
}

/* At frame 0x1A of motion 3 (and 0x35), an effect on node 0x14.
   File 1 only. */
void start_effect_for_motion_3_or_0x35(DrawObjFull *o, f32 speed) {
    switch (o->motionTracks[1].motion) {
    case 3:
    case 0x35:
        MotEvent_Effect(0x1A, o, 0, 0x14, 1, speed);
        break;
    }
}
