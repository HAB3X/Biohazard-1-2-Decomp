/* BOTH GAMES | game > not sorted yet > character_steps_and_update_lists.c */
/* Small character steps and update lists that have no part of their own yet: running the task, shot and large-actor
   lists each frame, the motions of action 0x25, the item-action break-off checks, motion set 4's events, handing
   over an item, and two render mask bits.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "model.h"
#include "doormot.h"
#include "vu0.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "char_action_steps.h"
#include "effect_pool.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "low_detail_zombie.h"
#include "npc_script_f1.h"
#include "player_movement.h"
#include "actor_motion_step.h"
#include "room_change_decls.h"
#include "room_model_task.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "game_enemies_common_update_decls.h"
#include "game_items_inventory_decls.h"
#include "game_rooms_decls.h"
#include "game_not_sorted_yet_types.h"
#include "prompt_wait_step.h"
#include "room_model_turn.h"
#include "game_talk_speech_decls.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "character_steps_and_update_lists_decls.h"
#include "enums/actor_type.h"

/* The task that speaks for a character giving an item away. */
typedef struct {
    u8 unk0[8];
    u8 step;            /* 0x08 */
    u8 unk9[0x28 - 9];
    DrawObjFull *who;   /* 0x28 */
    u8 unk2C[0x80 - 0x2C];
    u8 slot;            /* 0x80: the item slot */
} ItemVoiceTask;

#ifdef VERSION_F2
typedef struct Updatable {
    u8 pad0[0x14];
    void (*update)(struct Updatable *o);
    u8 pad18[4];
    struct Updatable *next;
} Updatable;
#else
typedef struct Updatable {
    s8 active;          /* 0x00 */
    u8 unk1[0x14 - 1];
    void (*update)(struct Updatable *o); /* 0x14 */
    u8 unk18[4];
    struct Updatable *next; /* 0x1C */
} Updatable;
#endif

/* Per player, ten timed jobs (offline: players 1 and 2's too, each as "us"). */

typedef struct {
    s8 active;          /* 0x000 */
    u8 unk1[0x14 - 1];
    void (*update)(void *o); /* 0x014 */
    u8 unk18[0x1F0 - 0x18];
} Actor1F0;

/* A task (create_callback_task's, kind 5 in gTaskFirst's list) that makes a kind-5 zone's effect
   at its point until event flag (or flag, bit 15) unk52 is set. */

/* An item glint: a sparkle effect (one of three) at pos, and the next wait: wait's top bits
   count 0..2, its low 12 the frames. */

extern Updatable *gShotFirst;
extern Updatable *gTaskFirst;
extern Actor1F0 D_003939E0[4];

/* The room's animated textures and such (D_00470090). */

extern u32 D_003938E8[];



void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
s32 Char_StepReadyWeapon(DrawObjFull *o);
s32 Char_StartOwnSpecialStep(DrawObjFull *o);
u8 Char_FindItemSlot(void *o, s32 id);      /* inventory.c takes a u16; this caller passes id on as it is */
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Footstep(s32 frame, DrawObjFull *o, s32 se, f32 speed);
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);

/* Runs every task for this frame: calls the update of each one on the task list (gTaskFirst). The play loop calls it
   every frame (Game_UpdateFrame), and so does a message (cutscene) while it plays (GamePhase_PlayMessage).
   Games: Both games.
   Versions: Japanese. */
void func_005437C0(void) {
    Updatable *o;

    for (o = gTaskFirst; o != NULL; o = o->next) {
        o->update(o);
    }
}

/* Runs the update of each of the job system's four large records that is in use (D_003939E0: four records of 496
   bytes each, cleared when a room is left; which things in the game use them is not worked out yet). The play loop
   calls it every frame (Game_UpdateFrame), and so does a message (cutscene) while it plays.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void run_four_active_large_callbacks(void) {
    Actor1F0 *o;
    s32 i;

    for (o = D_003939E0, i = 0; i < 4; i++, o++) {
        if (o->active != 0) {
            o->update(o);
        }
    }
}

/* Step 215 (0xD7) of action 1, the normal actions: plays one scripted motion (the first of two named in the
   program's data, D_006D54B0) and stays in it, with its motion kind set to 37 (0x25, not named yet; the partners'
   code checks it). File 2 uses this step the same way (Char_StepScriptedMotionD7). It runs every frame while a
   character is in that step; the player sees the character hold the scripted pose.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void actor_phase_sequence_motion02fc(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x25; /* what others see it doing: number 0x25 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D54B0);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Step 216 (0xD8) of action 1: the same with the second scripted motion (D_006D54B8). File 2's copy is
   Char_StepScriptedMotionD8. It runs every frame while a character is in that step.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void actor_phase_sequence_motion02fd(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x25; /* what others see it doing: number 0x25 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D54B8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Runs every shot for this frame: calls the update of each one on the shot list (gShotFirst). The play loop calls it
   every frame (Game_UpdateFrame).
   Games: Both games.
   Versions: Japanese. */
void func_00551FF0(void) {
    Updatable *o;

    for (o = gShotFirst; o != NULL; o = o->next) {
        o->update(o);
    }
}

/* Breaks off the character's item action while it holds an item ready: when a room zone takes over (for a player,
   Char_CheckZonesAndIdle); when the confirm button is pressed (CTRL_CONFIRM: it raises its weapon instead,
   Char_StepReadyWeapon); when the run button is pressed and its own special step starts (CTRL_RUN); and, by going to
   step 9 of action 2 (not turned into C yet, so what the player sees there is not named), once both aim buttons
   (CTRL_AIM_ANY) are let go or button bit 8 is let go (CTRL_RIGHT in the button list, which marks that name as
   unsure). Returns 1 when it broke off. The item-action step (Char_RunItemActionStep) asks it every frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Char_StepAimCheck(DrawObjFull *o) {
    u32 f;

    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_AIM_ANY)) {
        o->act[0] = 2;
        o->act[1] = 9;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    f = o->ctrl.pressed;
    if (f & CTRL_CONFIRM) {
        Char_StepReadyWeapon(o);
        return 1;
    }
    if (f & CTRL_RUN) {
        if (Char_StartOwnSpecialStep(o)) {
            return 1;
        }
    }
    o->unkCDC = 0xFF;
    if (!(o->ctrl.cur & 8)) {
        o->act[0] = 2;
        o->act[1] = 9;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* The same as Char_StepAimCheck, but the button that must stay held is button bit 4 (CTRL_LEFT in the button list,
   marked unsure) in place of bit 8. Players and computer-run people both use it (it tests for a player only for the
   zone check), so the "Npc" and "Action4" in its name do not fit (a rename is proposed: Char_StepAimCheckButton4).
   The item-action step (Char_RunItemActionStep) asks it every frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Npc_BreakOffAction4(DrawObjFull *o) {
    u32 f;

    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_AIM_ANY)) {
        o->act[0] = 2;
        o->act[1] = 9;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    f = o->ctrl.pressed;
    if (f & CTRL_CONFIRM) {
        Char_StepReadyWeapon(o);
        return 1;
    }
    if (f & CTRL_RUN) {
        if (Char_StartOwnSpecialStep(o)) {
            return 1;
        }
    }
    o->unkCDC = 0xFF;
    if (!(o->ctrl.cur & 4)) {
        o->act[0] = 2;
        o->act[1] = 9;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* The heading (0x10000 a turn) a turned thing points along, seen from above: m (a matrix, the 16 numbers that hold a
   thing's position and turn) is applied to "straight up", and the direction that comes out is read as a compass
   heading. Effect_StartLocalFlight uses it to aim an effect the way its matrix faces.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Mat_GetHeading(f32 *m) {
    f32 v[3];
    f32 out[3];

    v[1] = 1.0f;
    v[0] = 0.0f;
    v[2] = 0.0f;
    flvecApplyMat33(out, v, m);
    return (u16)flConvertRtoS(flArcTan2(out[2], out[0]));
}

/* The first step of a sliding model (a room model that slides back and forth, SlidingModel_Update): it moves on to
   step 1 with its speeds and its timer cleared. It is the first of the six step functions in the sliding model's
   step list (D_006D5FF0).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void initialize_sliding_wait_phase(DrawObjFull *o) {
    o->act[1] = 1;
    o->vel[0] = 0.0f;
    o->accel[0] = 0.0f;
    o->moveScale = 0.0f;
    o->pushLocal[0] = 0.0f;
    o->timer0 = 0;
}

/* Whether o holds item id (Char_FindItemSlot finds a slot). Answers 1 or 0. Job_OfferItem135Use asks it before it
   offers the item.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Actor_HasItem(void *o, s32 id) {
    return Char_FindItemSlot(o, id) != 0;
}

#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays the footsteps, sounds and effects of some of a character's motions on its second animation layer as their
   listed frames pass (motions 0x65 to 0x68, 0x125, 0x12C and 0x12D; which moves they are is not named yet). For Jim,
   motion 0x125 also starts, on its first frame, the task that moves an item along a set path
   (create_class_two_actor_callback, Task_MoveItemAlongKeyCurves). The motion-event runners call it every frame for a
   character's second animation layer (Char_RunMotionEvents, MotionEvents_Dispatch); the player hears the steps and
   sees the small effects.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void MotionEvents_Set4(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x4C, o, 0, speed);
        MotEvent_Effect(0x22, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x4C, o, 6, 0x82, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        MotEvent_Footstep(0x72, o, 0, speed);
        MotEvent_Footstep(0xA0, o, 0, speed);
        MotEvent_Effect(0x1C, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x46, o, 6, 0x42, 0, speed);
        MotEvent_Effect(0x72, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA0, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x14, o, 1, speed);
        MotEvent_Footstep(0x2A, o, 1, speed);
        MotEvent_Sound(0x36, o, 2, 8, speed);
        MotEvent_Effect(0x14, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x2A, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    case 0x125:
        create_class_two_actor_callback(0, o, speed);
        MotEvent_Sound(0x5E, o, 0, 0x10, speed);
        MotEvent_Sound(0xB6, o, 0, 0x11, speed);
        break;
    case 0x12C:
        MotEvent_Sound(0, o, 0, 0x12, speed);
        MotEvent_Footstep(0x20, o, 2, speed);
        break;
    case 0x12D:
        MotEvent_Footstep(0x28, o, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    }
}
#endif

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/motion_set9_and_room_records_f2.c. */
/* Task of a character using or handing over an item in the "use item" pose (step 36, 0x24, of action 1): puts the
   item above its holder (ItemSlot_PlaceAboveHolder), says the character's line (and shows the short text) when it is
   not our player, and removes the item's model when the pose ends. Runs every frame while the pose lasts.
   Name: worked out from what it does (first given by a fan's label list; the "nine" in it is not explained by the
   code).
   Games: File 1 only.
   Versions: Japanese. */
void tick_item_action_nine_task(
    ItemVoiceTask *task) {
    DrawObjFull *p = task->who;
    Tbl8 voices = D_006D79D0;

    if (p->act[0] != 1 || p->act[1] != 0x24) {
        task->step = 0xFF;
    }
    switch (task->step) {
    case 0:
        task->step++;
        task->slot = p->useItem;
        ItemSlot_PlaceAboveHolder(task->slot);
        if (is_session_offline() == 1) {
            if (p->kind != 0) {
                TimedText_ShowMode2For60(0);
                request_actor_voice_stream(p, 0, voices.v[p->character]);
            }
        } else if (p->kind != gGame.playerNo) {
            TimedText_ShowMode2For60(0);
            request_actor_voice_stream(p, 0, voices.v[p->character]);
        }
        break;
    case 1:
        break;
    default:
        if (task->slot != 0) {
            ItemSlot_RemoveActor(task->slot);
        }
        Task_Free(task);
        break;
    }
}

/* Clears bit 28 + n of the room grid's mask word (D_003938E8; one bit for each moving room part n). Jobs that slide
   two door models use it (Job_SlideTwoDoorSlots, Job_SlideModelSlotPair), and so do room script
   commands; what the grid does with the bit is not traced yet.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Render_ClearUpperMaskBit(s32 n) {
    D_003938E8[0] &= ~(0x1000 << (n + 0x10));
}

/* Sets bit 28 + n of the room grid's mask word (D_003938E8; one bit for each moving room part n). Jobs that slide
   two door models use it (Job_SlideTwoDoorSlots, Job_SlideModelSlotPair), and so do room script
   commands; what the grid does with the bit is not traced yet.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Render_SetUpperMaskBit(s32 n) {
    D_003938E8[0] |= 0x1000 << (n + 0x10);
}


