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

/* Runs the update of each of the four large actors that is in use. The play loop calls it every frame
   (Game_UpdateFrame), and so does a message (cutscene) while it plays.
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

/* Plays motion D_006D54B0 of action 0x25 and stays in it. It is row 215 of the character step table jtbl_006DED10,
   run every frame while a character is in that step.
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

/* Plays motion D_006D54B8 of action 0x25 and stays in it. It is row 216 of the character step table jtbl_006DED10,
   run every frame while a character is in that step.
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

/* Breaks off the actor's action: for a zone, for a pressed 0x20 or 0x10, and (to action 2, substate 9) once control
   8 or both controls of 0x440 are let go; returns 1 when it did. The item-action step (Char_RunItemActionStep) asks
   it every frame.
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

/* The same as Char_StepAimCheck, but it watches control 4. The item-action step (Char_RunItemActionStep) asks it
   every frame.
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

/* The heading (0x10000 a turn) that matrix m turns the y axis to, seen from above. Effect_StartLocalFlight uses it
   to aim an effect the way its matrix faces.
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

/* Moves an action on to step 1 with its speeds and its timer cleared. It is the first of the six phase handlers in
   D_006D5FF0.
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

/* Plays the footsteps, sounds and effects of seven motions of a character's second layer as their listed frames
   pass; motion 0x125 also makes a class two callback on its first frame. The motion-event runners call it every
   frame for a character's second animation layer (Char_RunMotionEvents, MotionEvents_Dispatch).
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
/* Task of a character handing over an item (action 1 step 0x24): makes the item, says the character's line when it
   is not our player, and removes the item when the action ends. Runs every frame while the hand-over lasts.
   Name: worked out from what it does (first given by a fan's label list).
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

/* Clears bit n + 28 of D_003938E8. Jobs that slide two door models use it (Job_SlideTwoDoorSlots,
   Job_SlideModelSlotPair), and so do script ops.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Render_ClearUpperMaskBit(s32 n) {
    D_003938E8[0] &= ~(0x1000 << (n + 0x10));
}

/* Sets bit n + 28 of D_003938E8. Jobs that slide two door models use it (Job_SlideTwoDoorSlots,
   Job_SlideModelSlotPair), and so do script ops.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Render_SetUpperMaskBit(s32 n) {
    D_003938E8[0] |= 0x1000 << (n + 0x10);
}


