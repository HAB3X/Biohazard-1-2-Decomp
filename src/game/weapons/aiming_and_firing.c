/* BOTH GAMES | game > weapons > aiming_and_firing.c */
/* GAME.BIN, shared by both games: a player's upper body with the weapon up (act[0] == 2). One step per act[1], picked
   through a jump table: aiming, firing, recovering and putting the weapon away. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "thing.h"
#include "npc.h"
#include "gamedecl.h"
#include "actord.h"
#include "vu0.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "game_types.h"
#include "motionbank.h"
#include "shared_decls.h"
#include "game_weapons_decls.h"
#include "enums/condition.h"
#include "enums/character.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"

#ifdef VERSION_F2
#define evaluate_curve_matrix Curve_SetOwnerMatrixF2
#define select_actor_resource_pose_motion_and_secondary_channel_pair_candidate func_005A7050
#define Player_PutAwayHandItem func_00631C50
#define Char_EndItemUse func_00557680
#endif

/* The idle motion an upper body returns to; File 2 has its own after a shot. */
#define MOTION_IDLE 0x2050
#define MOTION_IDLE_AFTER_SHOT VER(0x2050, 0x2051)

/* The aim's elevation; File 1 adds the gun's own (unkCD4). */
#define AIM_PITCH(o) VER((o)->aimPitchAdd + (o)->aimPitch, (o)->aimPitch)

/* The weapon's hold style (WeaponInfo.hold). */
#define HOLD_STYLE(o) D_006E5945[(u16)(o)->weaponKind * 0x44]

typedef struct {
    u8 v;
    u8 pad[VER(0xD90, 0xDB0) - 1];
} ActorByte;

extern ActorByte D_004001F1[];      /* a thing's bone others aim at */
extern Thing gEnemyPool[50];
extern u8 D_006DC420[];         /* the aim's motions for characters 0, 1 and 5 */
extern u8 D_006DC470[];

u8 Char_StepDirectionalPose(DrawObjFull *o, f32 speed);
void select_actor_resource_pose_motion_and_secondary_channel_pair_candidate(DrawObjFull *o, s32 a);
u8 evaluate_curve_matrix(void *model, void *curves, f32 time);
void Player_PutAwayHandItem(DrawObjFull *o);
void Char_ThrowHeldItem(DrawObjFull *o, s32 a);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void Char_EndItemUse(DrawObjFull *o);
#ifdef VERSION_F2
void *Actor_FindByNumber(u8 id);
void get_angles_between_bones(DrawObjFull *o, u16 bone, DrawObjFull *p, u16 pbone, s16 *ang);
#else
void get_angles_between_bones(DrawObjFull *o, s32 bone, Thing *t, u8 at, s16 *angle);
#endif
void Sound_StartFromBank(DrawObjFull *o, s32 a, s32 b);
/* Written this way so it rebuilds the original exactly; the game plays the same. match: s32, so the slot loads into the
   argument register. */
u8 Char_GetItemPlace(DrawObjFull *o, s32 slot);

/* Lowers the weapon: back to the free upper body and its idle motion, blended over `blend` frames.
   Both games. */
static inline void lower_weapon(DrawObjFull *o, s16 idle, f32 blend) {
    o->motionKind = 0; /* what others see it doing: nothing special */
    o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_StartMotion(o, idle, 0.0f, blend);
    Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
}

/* Picks the motion row for the aim's height: up, level or down.
   Both games. */
static inline void pick_aim_height(DrawObjFull *o) {
    if (flAbs(AIM_PITCH(o)) <= 0x1555) {
        o->aimHeight = 1;
    } else if (AIM_PITCH(o) > 0) {
        o->aimHeight = 0;
    } else {
        o->aimHeight = 2;
    }
}

/* The aim's height for guns, which only fire level at exactly level.
   Both games. */
static inline void pick_exact_height(DrawObjFull *o) {
    s32 pitch = AIM_PITCH(o);

    if (pitch == 0) {
        o->aimHeight = 1;
    } else if (pitch > 0) {
        o->aimHeight = 0;
    } else {
        o->aimHeight = 2;
    }
}

/* Takes the motion's event byte: 0 none, 2 or more when no other event came with it, 1 otherwise.
   Both games. */
static inline u8 take_motion_event(DrawObjFull *o) {
    u8 event = 0;

    if (o->unkF4[0x116 - 0xF4]) {
        event = o->unkF4[0x116 - 0xF4];
        o->unkF4[0x116 - 0xF4] = 0;
        if (o->unkF4[0x117 - 0xF4] == 0xFF && o->unkF4[0x118 - 0xF4] == 0xFF && o->unkF4[0x119 - 0xF4] == 0xFF &&
            o->unkF4[0x11A - 0xF4] == 0xFF) {
            event++;
        } else {
            event = 1;
        }
    }
    return event;
}

/* Puts the hand item away if the character is our own.
   Both games. */
static inline void put_away_if_ours(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && o->kind == gGamePlayerNo[0]) {
        o->status |= 0x80000000;
        Player_PutAwayHandItem(o);
    }
}

/* Starts a step of an action, from its first part.
   File 2 only. */
static inline void start_step(DrawObjFull *o, s32 action, s32 step) {
    o->act[0] = action;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Returns to aiming once an upper-body step is over: our own character to the aim step, another
   player's to the one that only follows it (File 2: both to the aim step). */
#ifdef VERSION_F2
#define IS_AIMED_LOCALLY(o) ((o)->kind == gGamePlayerNo[0])
#else
#define IS_AIMED_LOCALLY(o) ((o)->kind == gGamePlayerNo[0] || (o)->type == 1)
#endif
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the second arm stores the
   step through a cast, or File 2's two equal arms fold into one */
#define RETURN_TO_AIM(o)                        \
    if (IS_AIMED_LOCALLY(o)) {                  \
        (o)->act[0] = 2;                        \
        (o)->act[1] = 1;                        \
        (o)->act[2] = 0;                        \
        (o)->act[3] = 0;                        \
        Char_SaveStart(o);                      \
    } else {                                    \
        (o)->act[0] = 2;                        \
        *(u8 *)&(o)->act[1] = VER(7, 1);        \
        (o)->act[2] = 0;                        \
        (o)->act[3] = 0;                        \
        Char_SaveStart(o);                      \
    }

/* A motion change ends a step. File 2 knows two kinds: 1 starts the step over, 2 ends it at once and tells the
   other players. */
#ifdef VERSION_F2
#define END_STEP_ON_CHANGE(o)                               \
    switch ((u8)Char_TakeMotionChange(o)) {                 \
    case 1:                                                 \
        (o)->act[2] = 0;                                    \
        break;                                              \
    case 2:                                                 \
        lower_weapon(o, MOTION_IDLE, 0.0f);                 \
        Char_SendUpdate(o, 1);      \
        return;                                             \
    }
#else
#define END_STEP_ON_CHANGE(o)                               \
    if (Char_TakeMotionChange(o)) {                         \
        lower_weapon(o, MOTION_IDLE, 10.0f);                \
        return;                                             \
    }
#endif

/* The aim step's sub-steps from the hold pose on: File 2 has two more before them. */
#define AIM_STEP(n) VER((n), (n) + 2)

/* Takes aim: readies the weapon in hand, holds the pose for the aim's height and plays the idle fidgets, which a
   change of height or elevation cuts short.
   Both games. */
void Char_StepAim(DrawObjFull *o) {
    s32 slot;
    u8 place;
    u8 height;
    u16 style;
    s32 flags;
    s32 pitch;

    END_STEP_ON_CHANGE(o);
    slot = o->handItem;
    if (slot != 0 && gRoomItems[(u8)slot].active == 0) {
        place = Char_GetItemPlace(o, slot);
        o->handItem = 0;
        if (place != -1) {
            o->items[place] = 0;
        }
    }
    o->weaponKind = Char_GetHeldWeaponKind(o);
    style = HOLD_STYLE(o);
    flags = gWeapons[(u16)o->weaponKind][0] & 2;
    height = o->aimHeight;
    if (flags) {
        pitch = AIM_PITCH(o);
        if (pitch == 0) {
            o->aimHeight = 1;
        } else if (pitch > 0) {
            o->aimHeight = 0;
        } else {
            o->aimHeight = 2;
        }
    } else {
        pick_aim_height(o);
    }
    if (
#ifdef VERSION_F2
        o->character != CHARACTER_MARK &&
#endif
        o->aimHeight != 1) {
        o->flags &= ~0x800;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0xA;
        o->motionKind = 0x80; /* what others see it doing: number 0x80 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->flags &= ~0x800;
#ifdef VERSION_F2
    case 0xA:
        o->act[2] = 0xC;
        o->aimWait = gOptionsHalfRate[0] ? 5 : 10;
#endif
    case AIM_STEP(0xA):
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        if (flags) {
            select_actor_resource_pose_motion_and_secondary_channel_pair_candidate(o, 0);
        } else {
            Char_StartMotion(o, D_006F17B2[style][o->aimHeight], 0.0f, 10.0f);
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->act[2]++; /* on to the next piece */
        break;
    case AIM_STEP(0xB):
        if (o->aimHeight != height) {
            o->act[2] = AIM_STEP(0xA);
        } else if (flags) {
            Char_StepDirectionalPose(o, 1.0f);
        } else {
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        }
        break;
    case AIM_STEP(0xC):
        o->act[2]++; /* on to the next piece */
        o->aimPitch = 0;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        switch (o->character) {
        case CHARACTER_KEVIN:
            o->act[2] = AIM_STEP(0xD);
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC420);
            break;
        case CHARACTER_MARK:
            o->act[2] = AIM_STEP(0xE);
            Char_StartMotionRef(o, 0.0f, VER(10.0f, 20.0f), D_006DC470);
            break;
        case CHARACTER_ALYSSA:
            o->act[2] = AIM_STEP(0xD);
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4D8);
            break;
        }
        break;
    case AIM_STEP(0xD):
        if (o->aimPitch != 0) {
            o->act[2] = AIM_STEP(0xA);
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2] = AIM_STEP(0xA);
            o->flags |= 0x800;
            request_actor_sound_or_class1_remap(o, 0x18);
        }
        break;
    case AIM_STEP(0xE):
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2] = AIM_STEP(0xF);
        }
        break;
    case AIM_STEP(0xF):
        o->act[2] = AIM_STEP(0x10);
        o->flags |= 0x800;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        switch (o->character) {
        case CHARACTER_MARK:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC468);
            break;
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
#ifndef VERSION_F2
        if (o->aimHeight != 1) {
            o->act[2] = 0;
        }
#endif
        break;
    case AIM_STEP(0x10):
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
#ifndef VERSION_F2
        if (o->aimHeight != 1) {
            o->act[2] = 0;
        }
#endif
        break;
    }
}

/* Fires: the volley's motion, then holds it for flagged weapons (one more volley per D_0023ACC8 frames) or goes back
   to aiming. An empty weapon clicks instead.
   Both games. */
void Char_StepFire(DrawObjFull *o) {
#ifndef VERSION_F2
    u16 style = HOLD_STYLE(o);
#endif
    s32 flags = gWeapons[(u16)o->weaponKind][0];
    u8 done;

    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    if (o->status & 0x80000000) {
        return;
    }
    pick_exact_height(o);
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0x14;
        o->motionKind = 0x80; /* what others see it doing: number 0x80 (not named yet) */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        if (gRoomItems[o->handItem].count == 0 && (o->kind == gGamePlayerNo[0] || o->type == ACTOR_TYPE_NPC)) {
            request_actor_sound_or_class1_remap(o, 1);
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            break;
        }
        o->startingMotion = 4;
    case 0x14:
        o->motionSpeed = 1.0f; /* animations play at normal speed */
#ifndef VERSION_F2
        if (o->condition == CONDITION_DANGER && style == 7) {
            o->motionSpeed = 0.75f;
        }
#endif
        select_actor_resource_pose_motion_and_secondary_channel_pair_candidate(o, 1);
        if (flags & 8) {
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
        o->status |= 0x80000000;
        Player_PutAwayHandItem(o);
        o->act[3] = 0;
        o->timer0 = 0;
        o->act[2]++; /* on to the next piece */
        break;
    case 0x15:
        done = Char_StepDirectionalPose(o, o->motionSpeed);
        if (!(flags & 8)) {
            if (done == 1) {
                o->motionSpeed = 1.0f; /* animations play at normal speed */
                if ((gWeapons[(u16)o->weaponKind][0] & 0x2000) && gRoomItems[o->handItem].count != 0) {
                    o->act[2]++; /* on to the next piece */
                } else {
                    RETURN_TO_AIM(o);
                }
            }
        } else {
            if (done == 1) {
                switch (HOLD_STYLE(o)) {
                case 8:
#ifndef VERSION_F2
                case 9:
#endif
                    select_actor_resource_pose_motion_and_secondary_channel_pair_candidate(o, 1);
                    break;
                }
            }
            if (o->timer0++ >= VER(D_0023ACC8, 3)) {
                o->status |= 0x80000000;
                Player_PutAwayHandItem(o);
#ifdef VERSION_F2
                if (o->act[3] < 0xFF) {
                    o->act[3]++;
                }
#else
                o->act[3]++;
#endif
                o->timer0 = 0;
            }
        }
        break;
    case 0x16:
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, VER(0x307E, 0x3070), 0.0f, 10.0f);
        Char_StartMotion(o, 0x206C, 0.0f, 10.0f);
        o->unk1EC[0x1F0 - 0x1EC] = 1;
        break;
    case 0x17:
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        if ((s8)o->unk204[0x211 - 0x204] == 0x40) {
            o->aimPitch = 0;
            o->aimHeight = 1;
            Char_EndItemUse(o);
        }
        break;
#ifdef VERSION_F2
    case 0x1E:    /* File 2: a further volley, the hand item left out */
        o->act[2] = 0x15;
        o->motionKind = 0x80; /* what others see it doing: number 0x80 (not named yet) */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        if (gRoomItems[o->handItem].count == 0 && (o->kind == gGamePlayerNo[0] || o->type == ACTOR_TYPE_NPC)) {
            request_actor_sound_or_class1_remap(o, 1);
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            break;
        }
        o->startingMotion = 4;
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        select_actor_resource_pose_motion_and_secondary_channel_pair_candidate(o, 1);
        if (flags & 8) {
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
        o->timer0 = 0;
        break;
#endif
    }
}

#ifndef VERSION_F2
/* Fires by hold style: steps 3 and 0xE. The motion's event byte sends some styles on to a second part, where the
   aim's height picks its motion; style 0 can go straight back to aiming while the button is held.
   File 1 only. */
void Char_StepStyleShot(DrawObjFull *o) {
    u16 style = HOLD_STYLE(o);
    u8 done;
    u8 event;

    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    if (o->status & 0x80000000) {
        return;
    }
    pick_aim_height(o);
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0x14;
        o->motionKind = 0x80; /* what others see it doing: number 0x80 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        if (is_locally_controlled_actor(o) == 1) {
            if ((u16)o->weaponKind != 0) {
                D_00389695[0] = 1;
                D_00389658[0]++;
            } else {
                D_00389660[0]++;
            }
        }
    case 0x14:
        o->fired = 1;
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        switch (o->act[1]) {
        case 0xE:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC478);
            break;
        default:
            Char_StartMotion(o, D_006F17BA[style][o->aimHeight], 0.0f, 4.0f);
            break;
        }
        o->act[3] = 0;
        o->timer0 = 0;
        o->act[2]++; /* on to the next piece */
        break;
    case 0x15:
        done = Actor_AdvanceMotionTracks(o, o->motionSpeed);
        event = take_motion_event(o);
        switch (style) {
        case 0:
            if (event && o->aimHeight != 2) {
                Char_StartMotion(o, 0x3089, 0.0f, 10.0f);
            }
            break;
        case 1:
            switch (event) {
            case 1:
                break;
            case 2:
                o->act[2] = 0x16;
                o->unkF4[0x115 - 0xF4] |= 1;
                break;
            case 3:
                break;
            }
            break;
        case 4:
            switch (event) {
            case 1:
                o->unkF4[0x115 - 0xF4] &= ~1;
                Sound_StartFromBank(o, 0x7A, 0);
                o->act[2] = 0x18;
                put_away_if_ours(o);
                break;
            case 2:
                o->act[2] = 0x16;
                o->unkF4[0x115 - 0xF4] |= 1;
                put_away_if_ours(o);
                break;
            case 3:
                break;
            }
            break;
        case 5:
            switch (event) {
            case 1:
                put_away_if_ours(o);
                break;
            case 2:
                o->act[2] = 0x16;
                o->unkF4[0x115 - 0xF4] |= 1;
                put_away_if_ours(o);
                break;
            case 3:
                break;
            }
            break;
        }
        if (done == 1) {
            switch (style) {
            case 0:
                if ((u16)o->weaponKind == 0) {
                    if (o->type == ACTOR_TYPE_PLAYER && o->kind == gGamePlayerNo[0] && (o->ctrl.cur & CTRL_AIM_ANY)) {
                        o->act[0] = 2;
                        o->act[1] = 1;
                        o->act[2] = 0;
                        o->act[3] = 0;
                        Char_SaveStart(o); /* remember where it stands as this begins */
                    } else {
                        lower_weapon(o, MOTION_IDLE, 10.0f);
                    }
                    break;
                }
            case 4:
            case 5:
            default:
                Char_EndItemUse(o);
                break;
            }
        }
        break;
    case 0x16:
        o->act[2]++; /* on to the next piece */
        switch (style) {
        case 1:
            Char_StartMotion(o, o->aimHeight + 0x300B, 0.0f, 6.0f);
            break;
        case 4:
            Char_StartMotion(o, o->aimHeight + 0x302E, 0.0f, 6.0f);
            break;
        case 5:
            Char_StartMotion(o, o->aimHeight + 0x303C, 0.0f, 6.0f);
            break;
        }
        break;
    case 0x17:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Char_EndItemUse(o);
        }
        break;
    case 0x18:
        if ((u8)Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            RETURN_TO_AIM(o);
        }
        break;
    }
}
#else
/* Fires by hold style: steps 3 and 0xE. As in File 1, but a swing without a gun (style 0) that touches something stops
   with a motion of its own, the fists go through a closing motion, and going back to stand is told to the others.
   @bug: another player's character starts aiming again after a stopped swing (sub-step 0x19), but is made to stand at
   once.
   File 2 only. */
void Char_StepStyleShotF2(DrawObjFull *o) {
    u16 style = HOLD_STYLE(o);
    u8 done;
    u8 event;

    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    if (o->status & 0x80000000) {
        return;
    }
    pick_aim_height(o);
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0x14;
        o->motionKind = 0x80; /* what others see it doing: number 0x80 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        if (is_locally_controlled_actor(o) == 1) {
            if ((u16)o->weaponKind != 0) {
                D_00389695[0] = 1;
                D_00389658[0]++;
            } else {
                D_00389660[0]++;
            }
        }
    case 0x14:
        o->fired = 1;
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        switch (o->act[1]) {
        case 0xE:
            Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DC440[(o->aimHeight + 7) * 8]);
            break;
        default:
            Char_StartMotion(o, D_006F17BA[style][o->aimHeight], 0.0f, 4.0f);
            break;
        }
        o->act[3] = 0;
        o->timer0 = 0;
        o->act[2]++; /* on to the next piece */
        if (o->character == CHARACTER_KEVIN) {
            o->noHitTimer = gOptionsHalfRate[0] ? 5 : 10;
        }
        break;
    case 0x15:
        done = Actor_AdvanceMotionTracks(o, o->motionSpeed);
        event = take_motion_event(o);
        switch (style) {
        case 0:
            if (event && o->aimHeight != 2 && (o->character != CHARACTER_KEVIN || o->motionTracks[0].frame < 40.0f)) {
                if (o->character == CHARACTER_KEVIN && o->motionTracks[0].frame < 32.0f) {
                    request_class0_actor_sound(o, (random_number(1) & 1) + 3);
                }
                /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
                or_primary_motion_track_flags_82(o);
                Char_StartMotion(o, 0x307B, 0.0f, o->character == CHARACTER_KEVIN ? 20.0f : 10.0f);
                o->act[2] = 0x19;
            }
            break;
        case 1:
            switch (event) {
            case 1:
                break;
            case 2:
                o->act[2] = 0x16;
                o->unkF4[0x115 - 0xF4] |= 1;
                Player_StartVibration(o, 5);
                break;
            case 3:
                break;
            }
            break;
        case 4:
            switch (event) {
            case 1:
                o->unkF4[0x115 - 0xF4] &= ~1;
                Sound_StartFromBank(o, 0x7A, 0);
                o->act[2] = 0x18;
                put_away_if_ours(o);
                break;
            case 2:
                o->act[2] = 0x16;
                o->unkF4[0x115 - 0xF4] |= 1;
                put_away_if_ours(o);
                break;
            case 3:
                break;
            }
            break;
        case 5:
            switch (event) {
            case 1:
                put_away_if_ours(o);
                break;
            case 2:
                o->act[2] = 0x16;
                o->unkF4[0x115 - 0xF4] |= 1;
                put_away_if_ours(o);
                break;
            case 3:
                break;
            }
            break;
        }
        if (done == 1) {
            switch (style) {
            case 0:
                if (o->type == ACTOR_TYPE_PLAYER) {
                    if (o->character == CHARACTER_KEVIN && o->aimHeight != 2) {
                        Char_StartMotionRef(o, 0.0f, 0.0f, D_0071DF78);
                        o->act[2] = 0x19;
                        break;
                    }
                    if (o->kind == gGamePlayerNo[0]) {
                        if (o->ctrl.cur & CTRL_AIM_ANY) {
                            start_step(o, 2, 1);
                            break;
                        }
                    } else {
                        start_step(o, 2, 1);
                        break;
                    }
                }
                lower_weapon(o, MOTION_IDLE_AFTER_SHOT, 10.0f);
                Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                break;
            case 4:
            case 5:
            default:
                Char_EndItemUse(o);
                break;
            }
        }
        break;
    case 0x16:
        o->act[2]++; /* on to the next piece */
        switch (style) {
        case 1:
            Char_StartMotion(o, o->aimHeight + 0x300B, 0.0f, 6.0f);
            break;
        case 4:
            Char_StartMotion(o, o->aimHeight + 0x302E, 0.0f, 6.0f);
            break;
        case 5:
            Char_StartMotion(o, o->aimHeight + 0x303C, 0.0f, 6.0f);
            break;
        }
        break;
    case 0x17:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Char_EndItemUse(o);
        }
        break;
    case 0x18:
        if ((u8)Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            RETURN_TO_AIM(o);
        }
        break;
    case 0x19:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            if (o->kind == gGamePlayerNo[0]) {
                if (o->ctrl.cur & CTRL_AIM_ANY) {
                    start_step(o, 2, 1);
                    break;
                }
            } else {
                start_step(o, 2, 1);
            }
            lower_weapon(o, MOTION_IDLE_AFTER_SHOT, 10.0f);
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        }
        break;
    }
}
#endif

/* One frame of the turn toward the target; back to aiming once the last one is done.
   Both games. */
static inline void turn_to_target(DrawObjFull *o) {
    if (o->timer0 != 0) {
        o->timer0--;
        o->rot[1] += *(s16 *)o->unkC4E;
        if (o->timer0 == 0) {
            RETURN_TO_AIM(o);
        }
    }
}

#ifndef VERSION_F2
/* Turns toward the target over 10 frames (5 at 30 frames a second), with the motion for that side.
   File 1 only. */
void Char_StepAimAtTarget(DrawObjFull *o) {
    u16 style = HOLD_STYLE(o);
    s16 ang[4];
    u8 k;

    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x80; /* what others see it doing: number 0x80 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        if (o->unkCDC != 0xFF) {
            k = D_0071A031[o->unkCDC].v;
            get_angles_between_bones(o, 0xB, &gEnemyPool[k], D_004001F1[k].v, ang);
            if (o->type == ACTOR_TYPE_PLAYER && is_session_offline() == 1 && o->isNpc) {
                o->aimPitch = ang[0];
                if (o->aimPitch > 0x2000) {
                    o->aimPitch = 0x2000;
                }
                if (o->aimPitch < -0x2000) {
                    o->aimPitch = -0x2000;
                }
            }
            o->timer0 = gOptionsHalfRate[0] ? 5 : 10;
            *(s16 *)o->unkC4E = (s16)((u16)ang[1] - (u16)o->rot[1]) / o->timer0;
        } else {
            *(s16 *)o->unkC4E = 0;
            o->timer0 = 0;
            RETURN_TO_AIM(o);
            /* Written this way so it rebuilds the original exactly; the game plays the same. match: not break, the two
               arms meet before leaving. */
            return;
        }
    case 1:
        o->act[2]++; /* on to the next piece */
        if (o->type == ACTOR_TYPE_PLAYER) {
            if (!(is_session_offline() == 1 && o->isNpc)) {
                Char_StartMotion(o, D_006F17B0[style][*(s16 *)o->unkC4E >= 0 ? 9 : 8], 0.0f, 10.0f);
                Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            }
        } else {
            Char_StartMotion(o, D_006F17B0[style][*(s16 *)o->unkC4E >= 0 ? 9 : 8], 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
        turn_to_target(o);
        break;
    case 2:
        if (o->type == ACTOR_TYPE_PLAYER) {
            if (!(is_session_offline() == 1 && o->isNpc)) {
                Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
            }
        } else {
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        }
        turn_to_target(o);
        break;
    }
}
#else
/* Turns toward the target over 10 frames (5 at 30 frames a second) without a motion of its own. The gun's elevation
   eases toward the target for another player's character, and for ours when is_session_offline() holds and it is not a
   computer-controlled partner.
   File 2 only. */
void Char_StepAimAtTarget(DrawObjFull *o) {
    Rot4 aim = *(Rot4 *)&o->unk90;
    DrawObjFull *target;

    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x80; /* what others see it doing: number 0x80 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        if (o->unkCDC != 0xFF) {
            target = Actor_FindByNumber(o->unkCDC);
            if (target == NULL) {
                o->unkCDC = 0xFF;
                *(s16 *)o->unkC4E = 0;
                o->timer0 = 0;
                RETURN_TO_AIM(o);
                /* Written this way so it rebuilds the original exactly; the game plays the same. match: not break, the
                   two arms meet before leaving. */
                return;
            }
            get_angles_between_bones(o, 0xB, target, target->unk550[1], aim.v);
            switch (o->type) {
            case ACTOR_TYPE_PLAYER:
                if (!is_session_offline() || o->isNpc) {
                    break;
                }
            case ACTOR_TYPE_NPC:
                Angle_Ease(&o->aimPitch, &o->aimPitch, aim.v, 1.0f, 4.0f);
                if (o->aimPitch > 0x2000) {
                    o->aimPitch = 0x2000;
                }
                if (o->aimPitch < -0x2000) {
                    o->aimPitch = -0x2000;
                }
                break;
            }
            o->timer0 = gOptionsHalfRate[0] ? 5 : 10;
            *(s16 *)o->unkC4E = (s16)((u16)aim.v[1] - (u16)o->rot[1]) / o->timer0;
        } else {
            *(s16 *)o->unkC4E = 0;
            o->timer0 = 0;
            RETURN_TO_AIM(o);
            /* Written this way so it rebuilds the original exactly; the game plays the same. match: as above. */
            return;
        }
    case 1:
        o->act[2]++; /* on to the next piece */
        turn_to_target(o);
        break;
    case 2:
        turn_to_target(o);
        break;
    }
}
#endif

/* Uses the held item: plays its hold style's motion, uses the item at frame 32 (36 with the character's own motion
   set) for hold styles 0, 1, 4 and 5, then stands.
   Both games. */
void Char_StepUseItem(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    if (!(o->status & 0x80000000)) {
        switch (o->act[2]) {
        case 0:
            o->act[2] = 0x14;
            o->motionKind = 0x80; /* what others see it doing: number 0x80 (not named yet) */
            o->startingMotion = 1; /* 1 while a special animation is being started */
            Char_SaveStart(o); /* remember where it stands as this begins */
            o->motionSpeed = 1.0f; /* animations play at normal speed */
            o->aimHeight = 1;
#ifdef VERSION_F2
            o->useItem = 0;
#endif
        case 0x14:
            o->motionSpeed = 1.0f; /* animations play at normal speed */
            Char_StartMotion(o, D_006F17CE[HOLD_STYLE(o)][0], 0.0f, 6.0f);
            o->act[3] = 0;
            o->timer0 = 0;
            o->act[2]++; /* on to the next piece */
            break;
        case 0x15:
            switch (HOLD_STYLE(o)) {
            case 1:
            case 4:
            case 5:
            case 0:
                if (Motion_PassesFrame(o, 0, (u8)o->motionGroup == 0 ? 32.0f : 36.0f, o->motionSpeed)) {
                    Char_ThrowHeldItem(o, 0);
                }
            }
            if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
                o->act[2] = 0x17;
            }
            break;
        case 0x16:
            if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
                o->act[2]++; /* on to the next piece */
            }
            break;
        case 0x17:
#ifdef VERSION_F2
            /* with uses left on the item, our own character goes on to another step */
            if (is_locally_controlled_actor(o) == 1 && gRoomItems[o->useItem].count > 0) {
                o->itemEvents |= 0x40;
                o->act[0] = 1;
                o->act[1] = 0x2F;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                break;
            }
#endif
            lower_weapon(o, MOTION_IDLE, 16.0f);
            break;
        }
    }
}

/* Turns on the spot with the weapon up, heading falling: holds the hold style's turning motion, which styles 0, 1
   and 6 start at its loop frame and play without moving.
   Both games. */
void Char_StepAimTurnNeg(DrawObjFull *o) {
    u16 style = HOLD_STYLE(o);

    END_STEP_ON_CHANGE(o);
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0x32;
        o->motionKind = 0x80; /* what others see it doing: number 0x80 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->aimPitch = 0;
        o->aimHeight = 1;
    case 0x32:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        switch (style) {
        case 1:
        case 0:
        case 6:
#ifdef VERSION_F2
        case 9:
#endif
            Char_StartMotion(o, D_006F17C0[style][0], Char_GetMotionLoopFrame(o, D_006F17C0[style][0], 0), 10.0f);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            break;
        default:
            Char_StartMotion(o, D_006F17C0[style][0], 0.0f, 10.0f);
            break;
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 0x33:
        o->rot[1] -= Char_GetTurnSpeed(o);
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        switch (style) {
        case 1:
        case 0:
        case 6:
#ifdef VERSION_F2
        case 9:
#endif
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            break;
        }
        break;
    }
}

/* As Char_StepAimTurnNeg, heading rising.
   Both games. */
void Char_StepAimTurnPos(DrawObjFull *o) {
    u16 style = HOLD_STYLE(o);

    END_STEP_ON_CHANGE(o);
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0x3C;
        o->motionKind = 0x80; /* what others see it doing: number 0x80 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->aimPitch = 0;
        o->aimHeight = 1;
    case 0x3C:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        switch (style) {
        case 1:
        case 0:
        case 6:
#ifdef VERSION_F2
        case 9:
#endif
            Char_StartMotion(o, D_006F17C0[style][1], Char_GetMotionLoopFrame(o, D_006F17C0[style][1], 0), 10.0f);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            break;
        default:
            Char_StartMotion(o, D_006F17C0[style][1], 0.0f, 10.0f);
            break;
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 0x3D:
        o->rot[1] += Char_GetTurnSpeed(o);
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        switch (style) {
        case 1:
        case 0:
        case 6:
#ifdef VERSION_F2
        case 9:
#endif
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            break;
        }
        break;
    }
}

/* Action 2, the weapon: sets the flag of someone who holds a weapon and runs the step.
   Runs as entry 2 of the table that Char_RunSecondaryAction and Player_Step read.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Char_RunWeaponAction(DrawObjFull *o) {
#ifdef VERSION_F2
    o->status &= ~0x400;
#endif
    o->flags |= 0x100;
    VER(jtbl_006DF100, jtbl_0071FFB0)[o->act[1]](o);
}

/* Action 2, step 0: takes the weapon up while it turns to who it was told to aim at (or, for a partner told to shoot
   at a place, to that place), with the sound of the weapon, and goes on to aiming. A change of motion ends it.
   Runs as entry 0 of the table that Char_RunWeaponAction reads.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Char_StepRaiseWeapon(DrawObjFull *o) {
    s16 ang[3];
    DrawObjFull *to;
    u16 style;

    o->weaponKind = Char_GetHeldWeaponKind(o);
    style = HOLD_STYLE(o);
    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 10;
        o->motionKind = 0x80;
        o->startingMotion = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->unkBC8 = 0;
    case 10:
        o->motionKind = 0x80;
        o->act[2]++;
        switch (o->type) {
        case ACTOR_TYPE_PLAYER:
            if (o->aimedAt != 0xFF) {
#ifdef VERSION_F2
                to = Actor_FindByNumber(o->aimedAt);
                if (to == NULL) {
                    o->aimedAt = 0xFF;
                    *(s16 *)o->unkC4E = 0;
                    o->timer0 = 0;
                    break;
                }
                get_angles_between_bones(o, 0, to, to->unk550[1], ang);
#else
                get_angles_between_characters(o, &gEnemyPool[gEnemySets[o->aimedAt].obj], ang);
#endif
                o->timer0 = gOptions.halfRate ? 5 : 10;
                *(s16 *)o->unkC4E = (s16)((u16)ang[1] - (u16)o->rot[1]) / o->timer0;
            } else {
                *(s16 *)o->unkC4E = 0;
                o->timer0 = 0;
            }
            break;
        case ACTOR_TYPE_NPC:
            switch (((Npc *)o)->way) {
            case 0xC:
                if (o->aimedAt != 0xFF) {
#ifdef VERSION_F2
                    to = Actor_FindByNumber(o->aimedAt);
                    if (to == NULL) {
                        o->aimedAt = 0xFF;
                        *(s16 *)o->unkC4E = 0;
                        o->timer0 = 0;
                        break;
                    }
                    get_angles_between_bones(o, 0, to, to->unk550[1], ang);
#else
                    get_angles_between_characters(o, &gEnemyPool[gEnemySets[o->aimedAt].obj], ang);
#endif
                    o->timer0 = gOptions.halfRate ? 5 : 10;
                    *(s16 *)o->unkC4E = (s16)((u16)ang[1] - (u16)o->rot[1]) / o->timer0;
                } else {
                    *(s16 *)o->unkC4E = 0;
                    o->timer0 = 0;
                }
                break;
            case 0xE:
                Geom_PitchAndHeadingTo(ang, o->pos, ((Npc *)o)->walkGoal);
                o->timer0 = gOptions.halfRate ? 5 : 10;
                *(s16 *)o->unkC4E = (s16)((u16)ang[1] - (u16)o->rot[1]) / o->timer0;
                break;
            }
            break;
        }
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, D_006F17B0[style][0], 0.0f, 10.0f);
        if (HOLD_STYLE(o) == 0xC) {
#ifdef VERSION_F2
            o->actionFlags |= 2;
#endif
            evaluate_curve_matrix(gRoomItems[o->handItem].obj,
                                  VER(D_006F16F0, D_007326E0)[o->condition][(u8)o->motionGroup], 0.0f);
        }
        break;
    case 11:
        if (o->timer0 != 0) {
            o->timer0--;
            o->rot[1] += *(s16 *)o->unkC4E;
        }
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            request_actor_sound_or_class1_remap(o, 0x18);
            o->act[2]++;
        }
        if (HOLD_STYLE(o) == 0xC) {
#ifdef VERSION_F2
            o->actionFlags |= 2;
#endif
            evaluate_curve_matrix(gRoomItems[o->handItem].obj,
                                  VER(D_006F16F0, D_007326E0)[o->condition][(u8)o->motionGroup], *(f32 *)o->unk204);
        }
        break;
    case 12:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, D_006F17B0[HOLD_STYLE(o)][2], 0.0f, -10.0f);
        break;
    case 13:
        Actor_AdvanceMotionTracks(o, o->motionSpeed);
        if ((o->motionTracks[1].event & 0x10) == 0) {
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
}

/* The shot's recovery: holds the weapon up until its motion ends, then lowers it.
   Both games. */
void Char_StepShotEnd(DrawObjFull *o) {
    f32 end = o->unk1E8;
    u8 model = o->condition;

    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0x14;
        o->motionKind = 0x80; /* what others see it doing: number 0x80 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
    case 0x14:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        Char_StartMotion(o, D_006F17B8[HOLD_STYLE(o)][0], 0.0f, 4.0f);
        if (HOLD_STYLE(o) == 0xC) {
#ifdef VERSION_F2
            o->actionFlags |= 2;
#endif
            evaluate_curve_matrix(gRoomItems[o->handItem].obj, D_006F1710[o->condition][(u8)o->motionGroup], 0.0f);
        }
        break;
    case 0x15:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            lower_weapon(o, MOTION_IDLE_AFTER_SHOT, 10.0f);
#ifdef VERSION_F2
            return;
#endif
        }
        if (HOLD_STYLE(o) == 0xC) {
#ifdef VERSION_F2
            o->actionFlags |= 2;
#endif
            evaluate_curve_matrix(gRoomItems[o->handItem].obj, D_006F1710[o->condition][(u8)o->motionGroup],
                                  *(f32 *)o->unk204);
        }
        switch (HOLD_STYLE(o)) {
        case 1:
            switch (model) {
            case CONDITION_FINE:
            case CONDITION_CAUTION:
                end = 50.0f;
                break;
            }
            if (o->unk1E4 >= end) {
                lower_weapon(o, MOTION_IDLE_AFTER_SHOT, 10.0f);
            }
            break;
        }
        break;
    }
}

/* Plays the motion for the aim's height (weapons flagged 2 play their pair of motions) and returns to aiming.
   Both games. */
void Char_StepAimMotion(DrawObjFull *o) {
    s32 style = HOLD_STYLE(o);
    s32 flags = gWeapons[(u16)o->weaponKind][0];

    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x80; /* what others see it doing: number 0x80 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
    case 1:
        o->act[2]++; /* on to the next piece */
        if (flags & 2) {
            select_actor_resource_pose_motion_and_secondary_channel_pair_candidate(o, 1);
        } else {
            Char_StartMotion(o, D_006F17C4[(u16)style][o->aimHeight], 0.0f, 4.0f);
        }
        break;
    case 2:
        if (flags & 2) {
            if (Char_StepDirectionalPose(o, o->motionSpeed) > 0) {
                /* RETURN_TO_AIM spelled out: here each arm leaves the function by itself */
                if (IS_AIMED_LOCALLY(o)) {
                    o->act[0] = 2;
                    o->act[1] = 1;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o); /* remember where it stands as this begins */
                    return;
                }
                o->act[0] = 2;
                o->act[1] = VER(7, 1);
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                return;
            }
        } else if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            RETURN_TO_AIM(o);
        }
        break;
    }
}

/* As Char_StepAimMotion with its own motions, ending as soon as bit 3 of the motion's event byte drops.
   Both games. */
void Char_StepAimBlend(DrawObjFull *o) {
    s32 style = HOLD_STYLE(o);

    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x80; /* what others see it doing: number 0x80 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, D_006F17B2[(u16)style][o->aimHeight], 0.0f, 14.0f);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            RETURN_TO_AIM(o);
        }
        if (!(((s8 *)o->unk1EC)[0x1F1 - 0x1EC] & 8)) {
            RETURN_TO_AIM(o);
        }
        break;
    }
}

/* Not decompiled yet for File 2: Char_StepSingleShot (times the status by a setting and reads event byte 0x116). */

/* A shot with a follow-up: fires at the aim's height, puts the hand item away if it was our own, then plays the
   recovery (the first weapon adds one more motion before lowering).
   File 1 only. */
void Char_StepShotFollowUp(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    pick_aim_height(o);
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0x14;
        o->motionKind = 0x80; /* what others see it doing: number 0x80 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        if (is_locally_controlled_actor(o) == 1) {
            D_00389695[0] = 1;
            D_00389664[0]++;
        }
    case 0x14:
        o->fired = 1;
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        Char_StartMotion(o, D_006F17BA[HOLD_STYLE(o)][o->aimHeight], 0.0f, 4.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->act[2]++; /* on to the next piece */
        break;
    case 0x15:
        if ((u8)Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            o->act[2]++; /* on to the next piece */
            if (o->type == ACTOR_TYPE_PLAYER && o->kind == gGamePlayerNo[0]) {
                o->status |= 0x80000000;
                Player_PutAwayHandItem(o);
            }
        }
        break;
    case 0x16:
        o->act[2]++; /* on to the next piece */
        o->unkF4[0x115 - 0xF4] |= 1;
        Char_StartMotion(o, D_006F1884[o->aimHeight], 0.0f, 10.0f);
        break;
    case 0x17:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            if ((u16)o->weaponKind == 0) {
                o->act[2]++; /* on to the next piece */
            } else {
                RETURN_TO_AIM(o);
            }
        }
        break;
    case 0x18:
        o->act[2]++; /* on to the next piece */
        Char_StartMotion(o, D_006F1878[0], 0.0f, 10.0f);
        break;
    case 0x19:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            lower_weapon(o, MOTION_IDLE, 10.0f);
        }
        break;
    }
}

/* Fires a weapon that keeps going while loaded: up to three volleys, then back to aiming.
   Both games. */
void Char_StepBurstFire(DrawObjFull *o) {
    s32 pitch;

    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    if (o->status & 0x80000000) {
        return;
    }
#ifdef VERSION_F2
    pitch = o->aimPitch;
#else
    pitch = o->aimPitchAdd + o->aimPitch;
#endif
    if (pitch == 0) {
        o->aimHeight = 1;
    } else if (pitch > 0) {
        o->aimHeight = 0;
    } else {
        o->aimHeight = 2;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0x14;
        o->motionKind = 0x80; /* what others see it doing: number 0x80 (not named yet) */
        o->startingMotion = 4;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->timer0 = 2;
    case 0x14:
        if (gRoomItems[o->handItem].count == 0) {
            if (o->timer0 == 2) {
                request_actor_sound_or_class1_remap(o, 1);
                RETURN_TO_AIM(o);
                return;
            } else {
                o->act[2] = 0x16;
                o->timer0 = 0;
            }
        } else {
            o->motionSpeed = 1.0f; /* animations play at normal speed */
            select_actor_resource_pose_motion_and_secondary_channel_pair_candidate(o, 1);
            o->status |= 0x80000000;
            Player_PutAwayHandItem(o);
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 0x15:
        if (o->timer0 != 0) {
            o->timer0--;
            o->act[2] = 0x14;
            Char_StepDirectionalPose(o, 0.1f);
        } else if (Char_StepDirectionalPose(o, o->motionSpeed) == 1) {
            RETURN_TO_AIM(o);
        }
        break;
    case 0x16:
        if (Char_StepDirectionalPose(o, o->motionSpeed) == 1) {
            RETURN_TO_AIM(o);
        }
        break;
    }
}

/* Not decompiled yet for File 2: Char_StepRowOfBlows (also looks up a per-character table and runs to 0x14 steps). */

/* Up to three shots in a row, each counted; the motion's event byte (0x116) cuts it over to the last part.
   File 1 only. */
void Char_StepMultiShot(DrawObjFull *o) {
    u16 style = HOLD_STYLE(o);
    s32 event;
    s32 row;

    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    if (o->status & 0x80000000) {
        return;
    }
    pick_aim_height(o);
    if (o->act[2] >= 2 && o->act[2] < 0xC) {
        event = o->unkF4[0x116 - 0xF4];
        if (event != 0) {
            o->unkF4[0x116 - 0xF4] = 0;
            if (o->unkF4[0x117 - 0xF4] == 0xFF && o->unkF4[0x118 - 0xF4] == 0xFF &&
                o->unkF4[0x119 - 0xF4] == 0xFF && o->unkF4[0x11A - 0xF4] == 0xFF) {
                /* Written this way so it rebuilds the original exactly; the game plays the same. match: the cast re-
                   masks the byte, as the original does. */
                switch ((u8)event) {
                case 1:
                    o->act[2] = 0x14;
                    o->unkF4[0x115 - 0xF4] |= 1;
                    break;
                case 2:
                    break;
                }
            }
        }
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 1;
        o->motionKind = 0x80; /* what others see it doing: number 0x80 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->fired = 1;
    case 1:
        o->act[2]++; /* on to the next piece */
        row = o->aimHeight;
        switch (row) {
        case 1:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4B8);
            break;
        case 0:
        case 2:
            Char_StartMotion(o, D_006F17BA[style][row], 0.0f, 4.0f);
            break;
        }
        o->act[3] = 0;
        o->timer0 = 0;
        if (is_locally_controlled_actor(o) == 1) {
            D_00389695[0] = 1;
            D_00389658[0]++;
        }
        break;
    case 2:
    case 0xA:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            Char_EndItemUse(o);
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        if (o->unk1E4 >= 26.0f) {
            o->act[2] = 4;
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        }
        break;
    case 4:
        o->act[2]++; /* on to the next piece */
        o->unkF4[0x115 - 0xF4] |= 1;
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4C0);
        if (is_locally_controlled_actor(o) == 1) {
            D_00389695[0] = 1;
            D_00389658[0]++;
        }
        break;
    case 5:
    case 0xB:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            Char_EndItemUse(o);
        }
        break;
    case 6:
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        if (o->unk1E4 >= 24.0f) {
            o->act[2] = 7;
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        }
        break;
    case 7:
        o->act[2]++; /* on to the next piece */
        o->unkF4[0x115 - 0xF4] |= 1;
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4C8);
        if (is_locally_controlled_actor(o) == 1) {
            D_00389695[0] = 1;
            D_00389658[0]++;
        }
        break;
    case 8:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            Char_EndItemUse(o);
        }
        break;
    case 0x14:
        o->act[2]++; /* on to the next piece */
        Char_StartMotion(o, o->aimHeight + 0x300B, 0.0f, 6.0f);
        break;
    case 0x15:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Char_EndItemUse(o);
        }
        break;
    }
}
