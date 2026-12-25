// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_death_and_door_walk_f2.c */
/* File 2's characters: how they die, walk through a spot, take hold of a thing, and look for the nearest of others. */

#include "common.h"
#include "enums/item_id.h"
#include "enums/actor_type.h"
#include "char_death_and_door_walk_f2.h"
#include "ctrl_bits.h"
#include "enums/condition.h"

/* Stands the character up again: action 1, step 0, with its standing motion.
   File 2 only. */
static inline void stand_again(DrawObjFull *o, f32 blend) {
    ActorF2 *a = (ActorF2 *)o;

    a->motionKind = 0;
    o->actionFlags &= ~1;
    a->act[0] = 1;
    a->act[1] = 0;
    a->act[2] = 1;
    a->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, blend);
    Actor_SetTrackRestartMarks(o);
}

/* Starts a step of an action.
   File 2 only. */
static inline void start_step(DrawObjFull *o, s32 action, s32 step) {
    o->act[0] = action;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
}

/* Runs action 4, dying or leaving the game: lets go of everything, notes it for the end screen, and runs its step.
   File 2 only. */
void Char_RunDeathAction(DrawObjFull *o) {
    o->status |= 0x04000000;
    o->status &= ~0x08000000;
    if (o->handItem != 0) {
        ItemSlot_PutAway(o->handItem);
        o->handItem = 0;
        o->weaponKind = 0;
    }
    if (!(o->flags & 0x02000000)) {
        Char_DropHeldItems(o, 0);
    }
    if (o->act[1] > 0 && o->act[2] == 0) {
        if (is_locally_controlled_actor(o) == 1) {
            if (o->act[1] != 7) {
                Log_EventRecordWithValues(0x26, 0, 0);
            }
        } else if (o->type == ACTOR_TYPE_PLAYER) {
            Log_EventRecordWithValues(0xC, ((o->character & 0xF) << 12) | (o->npcModel & 0xFFF), 0);
        }
    }
    switch (o->act[1]) {
    case 0:
        Char_StepCollapse(o);
        break;
    case 1:
        Char_StepTerminalMotion(o);
        break;
    case 2:
        Player_DieWithoutMotion(o);
        break;
    case 3:
        Char_StepDeathFall(o);
        break;
    case 4:
        Char_StepDead(o);
        break;
    case 5:
        Char_RemoveFromPlayA(o);
        break;
    case 6:
        Char_RemoveFromPlayB(o);
        break;
    case 7:
        Char_RemoveFromPlayQuietly(o);
        break;
    case 8:
        Char_RemoveFromPlayC(o);
        break;
    case 9:
        Char_StepLeaveGame(o);
        break;
    case 10:
        Char_StartCollapseA(o);
        break;
    case 11:
        Char_StartCollapseB(o);
        break;
    default:
        stand_again(o, 10.0f);
        break;
    }
}

/* Motion kinds 0x38 and 0x40: goes to its spot, waits as long as the door asks, then walks on for so many units.
   File 2 only. */
void Char_StepWalkOnFromSpot(DrawObjFull *o) {
    o->moveFlags |= 0xD;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        o->act[3]++;
        o->motionKind = 0x38;
        ((ActorF2 *)o)->unkD14 = 1;
        Char_SaveStart(o);
        o->moveStart[0] = ((ActorF2 *)o)->standPos[0];
        o->moveStart[2] = ((ActorF2 *)o)->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = ((ActorF2 *)o)->standHeading;
        o->act[2] = 0;
        Char_StepToDoorSpot(o, 0);
        break;
    case 1:
        if (Char_StepToDoorSpot(o, 0) != 0) {
            o->act[3] = 2;
            o->motionKind = 0x40;
        }
        break;
    case 2:
        o->motionKind = 0x40;
        *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
        o->rot[1] = o->moveHeading;
        ((ActorF2 *)o)->unkBC0 = 1.0f;
        or_primary_motion_track_flags_82(o);
        o->act[2] = 0;
        o->moveSum[2] = ((ActorF2 *)o)->walkOn;
        o->timer0 = ((ActorF2 *)o)->unkAEA;
        if (o->timer0 == 0) {
            o->act[3] = 4;
        } else {
            o->act[3]++;
            Char_StartMotion(o, 0x2051, 0.0f, ((ActorF2 *)o)->unkBB2 == 2 ? -16.0f : -8.0f);
            Actor_SetTrackRestartMarks(o);
        }
        break;
    case 3:
        if (o->timer0 == 0) {
            o->act[3]++;
        } else {
            o->timer0--;
        }
        Actor_AdvanceMotionTracks((ActorF2 *)o, ((ActorF2 *)o)->unkBC0);
        break;
    case 4:
        Char_StepWalk(o);
        o->moveSum[2] -= o->rootMove[2];
        if (o->moveSum[2] <= 0.0f) {
            stand_again(o, 10.0f);
        }
        break;
    }
}

/* Motion kind 8: takes hold of a thing of the room to push it, while the thing is still there.
   File 2 only. */
void Char_StepTakeHoldToPush(DrawObjFull *o) {
    u8 slot;

    o->moveFlags |= 0xC;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        o->status &= ~0x20000000;
        stand_again(o, 10.0f);
        return;
    }
    slot = *(u8 *)&((ActorF2 *)o)->unkCBC[1];
    if (gRoomObjects[slot].used == 0 || !(gRoomObjects[slot].flags & 1) || gRoomObjects[slot].unk2C == 0) {
        o->status &= ~0x20000000;
        stand_again(o, 0.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 8;
        ((ActorF2 *)o)->unkD14 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_0071DE98);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        if ((s8)Actor_AdvanceMotionTracks((ActorF2 *)o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
        break;
    }
}

/* Steps 0xA3 to 0xAB's check, for one who is held up by another: a button lets go, and so does the other's end of it.
   Returns 1 for a new step.
   File 2 only. */
/* match: Char_FindItemSlot has no prototype here: the original takes its result as a full int. */
s32 Char_CheckShoulderedStep(DrawObjFull *o) {
    DrawObjFull *p = Char_GetLinked(o);

    if (p == NULL) {
        o->act[0] = 1;
        o->act[1] = 0xAD;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if ((o->status & 2) && Char_FindItemSlot(p, ITEM_TOURNIQUET) != 0) {
        Char_Heal(o, 3);
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    switch (p->act[0]) {
    case 1:
        switch (p->act[1]) {
        case 0xA2:
        case 0xB5:
        case 0xDD:
            start_step(o, 1, 0xAD);
            o->act[3] = 0;
            return 1;
        }
        break;
    case 2:
        if (p->act[1] == 0x25) {
            start_step(o, 1, 0xAD);
            o->act[3] = 1;
            return 1;
        }
    default:
        start_step(o, 1, 0xAD);
        o->act[3] = 0;
        return 1;
    }
    switch (o->act[1]) {
    case 0xA3:
    case 0xA4:
    case 0xA5:
    case 0xA6:
    case 0xA7:
    case 0xA8:
    case 0xA9:
    case 0xAA:
    case 0xAB:
        if (o->ctrl.pressed & 0xE3F) {
            if (is_session_submode_1_or_2() == 1) {
                o->unkC64 = 2;
                o->unkC65 = 4;
                o->unkC66 = Char_GetNetId(p);
                Char_SendUpdate(o, 8);
                o->unkC64 = 0;
                start_step(o, 1, 0xAD);
                o->act[3] = 0;
            } else {
                p->act[0] = 1;
                p->act[1] = 0xA2;
                p->act[2] = p->act[3] = 0;
            }
            return 1;
        }
        break;
    }
    return 0;
}

/* Step 0x24's check: turns by the stick and, on the button, takes the item; online it asks the server and waits for the
   answer. Returns 1 for a new step.
   File 2 only. */
s32 Char_CheckTakeItemStep(DrawObjFull *o) {
    s32 held;

    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    turn_actor_yaw_to_stick_heading(o);
    held = o->handItem;
    if (held != 0 && (u8)held == o->useItem) {
        o->itemEvents |= 0x40;
        ItemSlot_PutAway(o->handItem);
        o->handItem = 0;
        o->weaponKind = 0;
    }
    if (is_session_offline() == 1 && o->isNpc != 0 && o->goal == 0) {
        o->ctrl.pressed |= CTRL_RUN;
        o->ctrl.cur |= CTRL_RUN;
        o->ctrl.prev[0] &= ~CTRL_RUN;
    }
    switch (o->act[2]) {
    case 0:
        o->serverAnswer = 0;
        clear_answer_and_send_item_message(o, 2, o->useItem);
        break;
    case 10:
        if (o->ctrl.pressed & CTRL_RUN) {
            o->act[2] = 20;
            o->timer3 = 1200;
            clear_answer_and_send_item_message(o, 1, o->useItem);
        }
    case 20:
        if (is_session_submode_1_or_2() == 0) {
            if (o->act[2] == 20) {
                ItemSlot_RemoveActor(o->useItem);
                start_step(o, 1, 0x25);
            }
        } else {
            if (o->serverAnswer != 0 && o->serverAnswerTo != o->requestId) {
                o->serverAnswer = 0;
            }
            switch (o->serverAnswer) {
            case 1:
                Item_RemoveFromRoomForActor(o, 0, o->useItem);
                start_step(o, 1, 0x25);
                Char_SendUpdate(o, 1);
                break;
            case 2:
                o->act[2] = 10;
                break;
            default:
                if (o->timer3 != 0) {
                    o->timer3--;
                }
                if (o->timer3 == 0) {
                    o->act[2] = 10;
                }
                break;
            }
            o->serverAnswer = 0;
        }
        break;
    }
    return 0;
}

/* Whether p is nearer than `best` in the same room and fit for what is asked (`how`): then its distance becomes `best`.
   Returns p, or NULL.
   File 2 only. */
DrawObjFull *Char_TakeIfNearer(DrawObjFull *o, DrawObjFull *p, f32 *best, s32 how) {
    Vec3 at;
    f32 d;
    DrawObjFull *found = NULL;

    if (p->active == 0 || p->visible == 0) {
        return NULL;
    }
    if (((ActorF2 *)o)->room != ((ActorF2 *)p)->room) {
        return NULL;
    }
    at = *(Vec3 *)o->pos;
    at.y = p->pos[1];
    d = flvecCalcDistance(&at, p->pos);
    if (d > *best) {
        return NULL;
    }
    switch ((u8)how) {
    case 0:
    default:
        *best = d;
        found = p;
        break;
    case 3:
        if (!(p->status & 0x40E0) && p->pos[1] <= 30.0f + o->pos[1] && p->pos[1] >= o->pos[1] - 30.0f) {
            if (Char_IsInFrontOf(o, p, 1) != 0) {
                *best = d;
                found = p;
            }
            if (found != NULL && o->condition == CONDITION_DANGER && !(p->status & 8)) {
                found = NULL;
            }
        }
        break;
    case 2:
        if (p->status & 0x41E0) {
            break;
        }
    case 1:
        if (Char_IsInFrontOf(o, p, 1) != 0) {
            *best = d;
            found = p;
        }
        break;
    case 4:
        if (!(p->status & 0x0B00A4E8) && Char_IsInFrontOf(o, p, 1) != 0) {
            *best = d;
            found = p;
        }
        break;
    case 5:
        if (!(p->status & 0x41E0) && p->pos[1] <= 300.0f + o->pos[1] && p->pos[1] >= o->pos[1] - 300.0f) {
            *best = d;
            found = p;
        }
        break;
    }
    return found;
}
