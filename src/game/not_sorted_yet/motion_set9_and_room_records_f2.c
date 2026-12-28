// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > not sorted yet > motion_set9_and_room_records_f2.c */
/* File 2 code with no folder of its own yet: the motion events of motion set 9, a zone condition that tests a
   character, the room's door and switch records, the task that plays an item's voice line, and the tentacle tip's
   step waits and hit.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "zone_interaction.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "batch_gameplay_step.h"
#include "player_movement.h"
#include "room_model_task.h"
#include "game_items_inventory_decls.h"
#include "game_not_sorted_yet_types.h"
#include "enemy_ai.h"
#include "game_types.h"
#include "motion_set9_and_room_records_f2_decls.h"
#include "enums/scenario.h"

void Actor_SoundAtFrame(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, u16 b, s32 c, f32 speed);
void Crowd_DebugMoveFigure(void);
void start_door_slot_program_from_zone(u8 i);

/* Answers 1 when a condition's result is not the one its record expects (`expect`). Script_CheckCharacterCondition
   uses it each time a zone tests a character.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 Cond_Differs(s32 result, s32 expect) {
    return result != expect;
}

/* Plays the footstep sounds, sounds and floor marks that go with the animations of characters whose animation set is
   9 (animations 0x65 to 0x68, 0x125 and 0x12C; which characters use set 9 is not known yet), as the listed frames
   pass; the first number of each call is the animation frame. The floor marks are effect 6, the mark
   create_random_surface_mark lays, with settings 0x81 and 0x82 or 0x41 and 0x42 (by the pairs, probably the two feet;
   not confirmed). MotionEvents_Dispatch runs it every frame the character moves.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_Set9(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        Actor_SoundAtFrame(0x1A, o, 0, 0, speed);
        Actor_SoundAtFrame(0x46, o, 0, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x46, o, 6, 0x82, 0, speed);
        break;
    case 0x66:
        Actor_SoundAtFrame(0x1A, o, 0, 0, speed);
        Actor_SoundAtFrame(0x4E, o, 0, 0, speed);
        Actor_SoundAtFrame(0x7E, o, 0, 0, speed);
        Actor_SoundAtFrame(0xB1, o, 0, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x4E, o, 6, 0x42, 0, speed);
        MotEvent_Effect(0x7E, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0xB1, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        Actor_SoundAtFrame(0x16, o, 1, 0, speed);
        Actor_SoundAtFrame(0x30, o, 1, 0, speed);
        MotEvent_Sound(0x34, o, 2, 8, speed);
        MotEvent_Effect(0x16, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x30, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(0x18, o, 0, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    case 0x125:
        Actor_SoundAtFrame(0x28, o, 0, 0, speed);
        Actor_SoundAtFrame(0x3E, o, 0, 0, speed);
        break;
    case 0x12C:
        Actor_SoundAtFrame(0xA, o, 0, 0, speed);
        MotEvent_Sound(0xA, o, 2, 8, speed);
        break;
    }
}

/* Tests one condition of a zone's record against a character; answers 1 when it holds, else 0. Mode 1 asks "is the
   character's player number not the record's value?" and mode 2 "is its character not the value?"; the condition
   holds when that answer (1 yes, 0 no) equals the record's `expect`, so one record can ask for a match or a
   mismatch. Mode 3 holds only offline and only for a character this machine does not control
   (is_locally_controlled_actor); mode 4 only for one it controls; mode 0 always. Zone_StartInteractionForCharacter
   asks it before a zone starts its action.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Script_CheckCharacterCondition(DrawObjFull *o, CheckRec *rec) {
    switch (rec->mode) {
    case 0:
        break;
    case 1:
        if (Cond_Differs(o->kind != rec->value, rec->expect)) {
            return 0;
        }
        break;
    case 2:
        if (Cond_Differs(o->character != rec->value, rec->expect)) {
            return 0;
        }
        break;
    case 3:
        if (is_session_offline() == 0) {
            return 0;
        }
        if (is_locally_controlled_actor(o) != 0) {
            return 0;
        }
        break;
    case 4:
        if (is_locally_controlled_actor(o) == 0) {
            return 0;
        }
        break;
    }
    return 1;
}

/* Runs the room's 16 door and switch records once a frame (records of 0x60 bytes in the room work area, D_00470090).
   Game_UpdateFrame and GamePhase_PlayMessage call it every frame.
   Steps:
   - when a drawing style for all models is set (styleForAll is not -1), it gives it to all 128 models;
   - in the scenario "Outbreak", room 0x19, it would run Crowd_DebugMoveFigure, but only while a debug switch is on
     (disabled_feature_query_zero(0x64), which always answers 0), so this never runs;
   - for each record that is waiting to start (startPending set) and idle (state 0), it starts the record's program
     (start_door_slot_program_from_zone) and clears the wait; when its hit mark is 0 or 0x80, the mark is
     cleared 40 frames later (1.3 seconds at 30 a second), else it is cleared at once;
   - it moves the switches on by one frame (Switch_UpdateAll);
   - it sets 32 counts of the room work area back to 0 (what they count is not known).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Room_UpdateDoorsAndSwitches(void) {
    s32 i;
    RoomSwitchWork *work;
    u8 *pending;
    u8 *hitMark;

    work = (RoomSwitchWork *)D_00470090;
    /* match: here and at the end the work area is reached by its own name; through work, 74 instructions differ here
       and 16 at the end. */
    if (((RoomSwitchWork *)D_00470090)->styleForAll != -1) {
        for (i = 0; i < 128; i++) {
            work->styles[i] = work->styleForAll;
        }
    }
    if (disabled_feature_query_zero(0x64) != 0 && gOptions.scenario == SCENARIO_OUTBREAK && gOptions.room == 0x19) {
        Crowd_DebugMoveFigure();
    }
    for (i = 0; i < 16; i++) {
        pending = &work->switches[i].startPending;
        if (*pending != 0 && work->switches[i].state == 0) {
            start_door_slot_program_from_zone(i);
            *pending = 0;
            hitMark = &work->switches[i].hitMark;
            if (*hitMark == 0x80 || *hitMark == 0) {
                work->switches[i].hitMarkTime = 40;
            } else {
                work->switches[i].hitMarkTime = 0;
                *hitMark = 0;
            }
        }
    }
    Switch_UpdateAll();
    for (i = 31; i >= 0; i--) {
        ((RoomSwitchWork *)D_00470090)->counts[i] = 0;
    }
}

/* A task that goes with a character's item step (action 1, step 0x24): on its first frame it puts the item on the
   character and, for a character this machine does not control (offline: a computer partner; online: another player),
   shows text line 0 and plays the character's voice line for the item (from D_007198F0 by character; NPC models other
   than 0x5B say line 0xBD; which NPC model 0x5B is is not known yet). It ends, taking the item's model away, when the
   character leaves that step or gets mark 0x2000000 (its flags). The step's own code
   (Char_StepUseHandItem) starts it. (The name's "nine" is a fan label's guess;
   the code shows step 0x24.)
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void tick_item_action_nine_task(DrawObjFull *o) {
    DrawObjFull *p = FIELD(o, DrawObjFull *, 0x28);
    Tbl8 voices = D_007198F0;
    s32 model;

    if (p->act[0] != 1 || p->act[1] != 0x24) {
        o->act[0] = 0xFF;
    }
    if (p->flags & 0x2000000) {
        o->act[0] = 0xFF;
    }
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        FIELD(o, u8, 0x80) = p->useItem;
        RoomItem_PlaceOnOwner(FIELD(o, u8, 0x80));
        if (is_session_offline() == 1) {
            if (p->kind != 0) {
                TimedText_ShowMode2For60(0);
                model = p->npcModel;
                if (model == 0 || (u16)model == 0x5B) {
                    start_object_stream(p, 1, voices.v[p->character]);
                } else {
                    start_object_stream(p, 1, 0xBD);
                }
            }
        } else if (p->kind != gGamePlayerNo[0]) {
            TimedText_ShowMode2For60(0);
            model = p->npcModel;
            if (model == 0 || (u16)model == 0x5B) {
                start_object_stream(p, 1, voices.v[p->character]);
            } else {
                start_object_stream(p, 1, 0xBD);
            }
        }
        break;
    case 1:
        break;
    default:
        if (FIELD(o, u8, 0x80) != 0) {
            ItemSlot_RemoveActor(FIELD(o, u8, 0x80));
        }
        Task_Free(o);
        break;
    }
}

/* Sets the wait of the tentacle tip's new step, at random by step, and clears its second count. In action 1: 5 to 10
   seconds for steps 1 and 4, half a second to 1.5 seconds for 2 and 6, 1 to 2 seconds for 3, 2 to 5 seconds for 5
   (counted in 60ths of a second, which dividing by gFrameStep turns into frames), Enemy_RandomWaitFrames for step 0;
   in action 2, 100 to 199 frames (3.3 to 6.6 seconds at 30 a second); in action 5 a wait by difficulty. Then it picks
   the step's variant (TentacleTip_PickStepVariant: which way it turns, or which player and body point it clings to).
   TentacleTip_Init, TentacleTip_Update, TentacleTip_ChooseAction and the other action starters call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void TentacleTip_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    *(s16 *)t->unkC = 0; /* its second count */
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 1:
        case 4:
            t->timer1 = (random_number(1) % 0x12C + 0x12C) / gFrameStep;
            break;
        case 2:
        case 6:
            t->timer1 = (random_number(1) % 0x3C + 0x1E) / gFrameStep;
            break;
        case 3:
            t->timer1 = (random_number(1) % 0x3C + 0x3C) / gFrameStep;
            break;
        case 5:
            t->timer1 = (random_number(1) % 0xB4 + 0x78) / gFrameStep;
            break;
        }
        break;
    case 2:
        if (t->act[1] == 0) {
            t->timer1 = random_number(1) % 0x64 + 0x64;
        }
        break;
    case 5:
        if (t->act[1] == 0) {
            t->timer1 = Enemy_RollWaitByDifficulty(t,
                    t->unkC2A);
        }
        break;
    }
    TentacleTip_PickStepVariant(t);
}

/* Answers a hit on the tentacle tip. TentacleTip_Update calls it every frame. A hit with no damage answers 0 at once,
   before any effect or sound. Otherwise it shows the hit's effect, plays bank-12 sound 6 and takes the damage. When
   that does not kill the tip it answers 0. When it kills the tip it marks the tip's enemy set dead, then:
   - a tip in action 2 (clinging) gets mark 1 of its byte parts[33] (what reads it is not known yet) and the dying step
     2 of action 4;
   - a tip already in action 4 (down) gets no new step and answers 0;
   - (only in File 1's form of this code, which this File 2 file never builds) a tip in action 5, step 4 gets step 4
     of action 4;
   - any other tip gets step 0 of action 4 when its byte parts2[0] is 2, else step 1.
   It answers 1 when it gave a dying step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 TentacleTip_HandleHit(Thing *t) {
    void *held = Enemy_FindAttacker(t);

    t->attacker = held;
    if (*(s32 *)&t->pad120[0x138 - 0x120] <= 0) { /* the hit's damage (at 0x138): none */
        return 0;
    }
    gHitEffects[t->parts2[1]](t, 0x37);
    request_spatial_actor_sound_bank12((Character *)t, 6, 0);
    if (*(s32 *)&t->pad120[0x138 - 0x120] > 0) {
        Player_ClearFrameCounterD2C(held);
    }
    if ((s8)Enemy_ApplyHitDamage(t, held, 1000) == 1) {
        gEnemySets[t->set].dead = 1;
    } else {
        return 0;
    }
    /* killed: pick the dying step */
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->act[0] == 2) {
        t->parts[33] |= 1; /* (what reads this mark is not known yet) */
        t->act[0] = 4;
        t->act[1] = 2;
    } else if (t->act[0] == 4) {
        return 0;
#ifndef VERSION_F2
    } else if (t->act[0] == 5 && t->act[1] == 4) { /* File 2 has no special case for step 4 of action 5 */
        t->act[0] = 4;
        t->act[1] = 4;
#endif
    } else {
        t->act[0] = 4;
        if (t->parts2[0] == 2) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
