// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > objects > room_model_start_f2.c */
/* How File 2 starts the model of a door that someone goes through. */

#include "common.h"
#include "room_model_start_f2.h"
#include "enums/actor_type.h"
#include "enums/condition.h"

/* Whether a bit of a half-word is set.
   File 2 only. */
static inline s32 Flags_HasBit(u16 flags, u8 bit) {
    return flags & (1 << bit);
}

/* Moves a door's model with the character or enemy that goes through it: takes the door's switch record and starts the
   program (a list of moves) that its door action asks for, so that the door swings, slides or lifts with it. A person's
   program also goes by motion group and by whether they are in danger.
   Nothing starts when the room's bit for this door is set, or when the record is in use, except that this machine's
   own player takes it over.
   Runs when Actor_StartDoorModelProgram calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomModel_StartDoorProgram(void *who, u8 model) {
    RoomSwitch *e;
    DrawObjFull *o = who;
    u8 n;
    u8 *program;

    n = Room_FindModelIndex(model);
    if (Flags_HasBit(gWorldState.rooms[gOptions.room][2], n)) {
        return;
    }
    e = SWITCH(n);
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (gGame.playerNo != o->kind && e->runStep != 0) {
            return;
        }
    } else if (e->runStep != 0) {
        return;
    }
    bind_model_slot_to_pose(model, &e->mtx);
    e->model = model;
    e->state = 1;
    e->runStep = 1;
    /* @bug: a door action that no case below lists leaves the record's program as it was, and the door plays that. */
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        switch (o->doorAction) {
        case 2:
            e->anim = 0;
            break;
        case 1:
            e->anim = 1;
            break;
        case 6:
            e->anim = 2;
            break;
        case 5:
            e->anim = 3;
            break;
        case 0x1A:
            e->anim = 4;
            break;
        case 0x29:
            e->anim = 22;
            break;
        case 0x1D:
            e->anim = 5;
            break;
        case 0x1E:
            e->anim = 6;
            break;
        case 0x20:
            e->anim = 7;
            break;
        case 0x1F:
            e->anim = 8;
            break;
        case 0x2E:
        case 0x34:
            e->anim = 35;
            break;
        case 0x2F:
            e->anim = 9;
            break;
        case 0x30:
            e->anim = 23;
            break;
        case 0x33:
            e->anim = 36;
            break;
        }
        program = D_006ED840[e->anim];
        e->step = 0;
        e->moveKind = program[e->step];
        e->step++;
        e->part = D_006ED780[program[e->step]][0];
        if (o->condition != CONDITION_DANGER) {
            e->curve = (u8)o->motionGroup + program[e->step] * 4;
        } else {
            e->curve = (u8)o->motionGroup + (program[e->step] * 4 + 2);
        }
        break;
    case ACTOR_TYPE_ENEMY:
        switch (o->doorAction) {
        case 2:
            e->anim = 10;
            break;
        case 1:
            e->anim = 11;
            break;
        case 6:
            e->anim = 2;
            break;
        case 5:
            e->anim = 3;
            break;
        case 0x1A:
            e->anim = 4;
            break;
        case 0x29:
            e->anim = 22;
            break;
        case 0x1D:
            e->anim = 5;
            break;
        case 0x1E:
            e->anim = 6;
            break;
        case 0x20:
            e->anim = 7;
            break;
        case 0x1F:
            e->anim = 8;
            break;
        }
        program = D_006ED840[e->anim];
        e->step = 0;
        e->moveKind = program[e->step];
        e->step++;
        e->part = D_006ED780[program[e->step]][0];
        e->curve = program[e->step] * 4;
        break;
    }
}
