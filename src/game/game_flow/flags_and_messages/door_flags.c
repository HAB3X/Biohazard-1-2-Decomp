/* BOTH GAMES | game > game flow > flags and messages > door_flags.c */
/* The flag words of rooms and doors, what ends a character's interaction with a door, and how much a lock-pick wears
   a lock down (Lockpick_RollProgress).
   gWorldState.rooms[room][col] is one 16-bit word per room and column, with one bit per door or switch number (0 to 15)
   of the room. What the columns hold, as the code reads them:
     0 open (probably)                      3 in use: set at both ends of a door while someone goes through
     1 seen or used (not read here)         4 a switch is on (Switch_PlayByFlag)
     2 locked (Door_SetLockedTold)          5 not known; a set bit stops a lock-pick from wearing the lock down
   FlagWord_Set and FlagWord_Clear change one bit; the ...Told versions also send it to the other players
   (Net_SendFlagWord).
   When a character finishes at a door, Door_EndInteraction clears the in-use bits of the door and the one it leads to
   and queues reaction 0x12 (Actor_QueueReaction), which Char_StartReaction (player.c) later runs.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "item.h"
#include "game.h"
#include "options.h"
#include "savedtarget.h"
#include "gamedecl.h"
#include "enums/item_id.h"
#include "enemy_ai.h"
#include "game_flow_flags_and_messages_decls.h"
#include "door_flags_decls.h"

extern u8 D_004747C0[][0x60];   /* per door: its record (byte 1 is set when it is a door the player stands at) */
extern u8 D_004747CB[];         /* per switch (0x60 apart): a flag the switch animation clears */
extern u16 gRoomItemId[][30];   /* per room item: its item id first */
extern s16 *D_006E3850[];       /* per difficulty: the lock-pick limits */
void bind_model_slot_to_pose(s32 slot, void *pose);
void start_switch_motion_1d(s32 a);
void start_switch_motion_c(s32 a);

/* The task Door_SetLockedAndBindPose creates. */
typedef struct {
    u8 unk0[5];
    u8 kind;            /* 0x05: the door model's kind */
    u8 slot;            /* 0x06 */
    u8 unk7[0x28 - 7];
    s32 unk28;
    u8 unk2C[4];
    u8 pose[4];         /* 0x30 */
} DoorPoseTask;

/* Clears bit bit (a door or switch number, 0 to 15) of column col of room row's flag words. Its Told version, the
   room counters and the network flag messages call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void FlagWord_Clear(s32 row, s32 bit, s32 col) {
    gWorldState.rooms[row][(u8)col] &= ~(1 << bit);
}

/* Sets bit bit of column col of room row's flag words. Its Told version and the network flag messages call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void FlagWord_Set(s32 row, s32 bit, s32 col) {
    gWorldState.rooms[row][(u8)col] |= 1 << bit;
}

/* Locks (on 1) or unlocks door bit of room row (its bit in column 2) and tells the other players. The door zones
   call it when a door is unlocked or locked.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Door_SetLockedTold(u8 row, u8 bit, s32 on) {
    if (on != 0) {
        gWorldState.rooms[row][2] |= 1 << bit;
        Net_SendFlagWord(row, bit, 1, 2);
    } else {
        gWorldState.rooms[row][2] &= ~(1 << bit);
        Net_SendFlagWord(row, bit, 0, 2);
    }
}

/* Sets bit bit of column col of room row and tells the other players. The door zones, the room switches and room
   script op Scr_FlagWordSetTold call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void FlagWord_SetTold(s32 row, s32 bit, s32 col) {
    FlagWord_Set(row, bit, col);
    Net_SendFlagWord(row, bit, 1, col);
}

/* Clears bit bit of column col of room row and tells the other players. The door zones and Door_ClearInUseTold call
   it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void FlagWord_ClearTold(s32 row, s32 bit, s32 col) {
    FlagWord_Clear(row, bit, col);
    Net_SendFlagWord(row, bit, 0, col);
}

/* Marks door bit of room row as no longer in use (column 3) and tells the other players, when a character has gone
   through it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Door_ClearInUseTold(u8 row, u8 bit) {
    FlagWord_ClearTold(row, bit, 3);
}

/* When character o leaves the door it stood at (o->doorId): for our own player, marks that door and, for a kind-0
   door zone, the door it leads to (zone bytes 0x44 and 0x48: that room and its door number) as no longer in use;
   also clears our player's D_00476DC5. The room switches' update and the player steps call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Door_ReleaseForPlayer(u8 *o) {
    u8 *z;

    if (o[3] == gGame.playerNo) {
        Door_ClearInUseTold(gOptions.room, o[0xAD0]);
    }
    D_00476DC5[gGame.playerNo] = 0;
    z = Zone_FindDoor(o[0xAD0]);
    if (z != NULL && z[0x30] == 0 && o[3] == gGame.playerNo) {
        Door_ClearInUseTold(z[0x44], z[0x48]);
    }
}

/* Queues reaction code for a character (a short reaction such as standing still for a question, or the end of a door
   walk): Char_StartReaction (player.c) runs the reaction table's function for it on the next frame. Jobs, doors and
   item uses call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Actor_QueueReaction(DrawObjFull *o, u8 code) {
    o->reactionPending = 1;
    o->reaction = code;
}

/* Ends a character's walk through a door that has a record: marks the door and the one it leads to as no longer in
   use (as Door_ReleaseForPlayer does), then queues reaction 0x12. The reaction steps call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Door_EndInteraction(DrawObjFull *o) {
    u8 *d;

    if (D_004747C0[(u8)o->doorId][1] != 0) {
        if (o->kind == gGame.playerNo) {
            Door_ClearInUseTold(gOptionsRoom[0], o->doorId);
        }
        D_00476DC5[gGame.playerNo] = 0;
        d = Zone_FindDoor(o->doorId);
        if (d != NULL) {
            if (d[0x30] == 0 && o->kind == gGame.playerNo) {
                Door_ClearInUseTold(d[0x44], d[0x48]);
            }
        }
        Actor_QueueReaction(o, 0x12);
    }
}

/* Calls Door_EndInteraction, nothing else. The door-entry and push steps call it when a door walk ends.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Door_EndInteractionAdapter(void *o) {
    Door_EndInteraction(o);
}

/* When a character's door walk ends: queues reaction 0x12 when its door has a record, else reaction 0x27 when that
   door is not open (column 0). Door actions 0x2A, 0x2B and 0x2C queue nothing. The door-entry and push steps call
   it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Actor_QueueDoorReaction(DrawObjFull *o) {
    if (o->doorAction != 0x2B && o->doorAction != 0x2C && o->doorAction != 0x2A) {
        if (D_004747C0[(u8)o->doorId][1] != 0) {
            Actor_QueueReaction(o, 0x12);
        } else {
            u16 t = gWorldState.rooms[gOptionsRoom[0]][0];

            if ((t & (1 << (u8)o->doorId)) == 0) {
                Actor_QueueReaction(o, 0x27);
            }
        }
    }
}

#ifndef VERSION_F2
/* Plays switch chan of the current room as its flag says (bit chan of column 4): motion 0x1D when it is on, 0xC when
   it is off. Switches of other rooms only keep their flag. The network flag messages call it when another player
   turns a switch.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Switch_PlayByFlag(u8 room, s32 chan) {
    u16 w;

    if ((u8)chan < 0x10) {
        w = gWorldState.rooms[room][4];
        if (w & (1 << (u8)chan)) {
            if (room == gOptions.room) {
                D_004747CB[(u8)chan * 0x60] = 0;
                start_switch_motion_1d(chan);
            }
        } else if (room == gOptions.room) {
            D_004747CB[(u8)chan * 0x60] = 0;
            start_switch_motion_c(chan);
        }
    }
}
#endif

/* Locks (on 1) or unlocks door bit of room room (its bit in column 2; not told to the others). In the current room
   it also starts a task that ties the door's model to a pose, so the door shows its new state. The network flag
   messages and the model pose tasks call it.
   Name: worked out from what it does.
   Written this way so it rebuilds the original exactly; the game plays the same. match: `slot` is an s32 that the
   original leaves unset for door kinds other than 0 and 2; the clear mask is `(u16)~(1 << bit)`.
   Games: Both games.
   Versions: Japanese. */
void Door_SetLockedAndBindPose(u8 room, u8 bit, s32 on) {
    Zone *z;
    DoorPoseTask *t;
    s32 slot;

    if (on) {
        gWorldState.rooms[room][2] |= 1 << bit;
    } else {
        gWorldState.rooms[room][2] &= (u16)~(1 << bit);
    }
    if (room == gOptions.room) {
        z = Zone_FindDoor(bit);
        if (z != NULL) {
            switch (z->kind) {
            case 0:
                slot = (u8)z->unk4C;
                break;
            case 2:
                slot = (u8)z->unk44;
                break;
            }
            if ((t = create_callback_task(NULL, Overlay_EmptyStub)) != NULL) {
                bind_model_slot_to_pose(slot, t->pose);
                t->slot = slot;
                t->unk28 = 0;
                t->kind = D_00472F10[(u8)slot];
            }
        }
    }
}

#ifndef VERSION_F2
/* Answers the sound code of a door: 0xB for slot 0, 0xD for slot 1, plus 8 when the door's model kind (D_00472F10)
   is 1. The door zones and Door_PlayDoorSound pass it on to play the door's sound.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Door_ChooseSoundCode(u8 sel, u8 slot) {
    s32 r = 0;

    switch (slot) {
    case 0:
        r = 0xB;
        break;
    case 1:
        r = 0xD;
        break;
    }
    switch (D_00472F10[sel]) {
    case 0:
        break;
    case 1:
        r += 8;
        break;
    }
    return r;
}
#endif

/* How far one try of a lock-pick wears a lock down: a random number from 0 up to the limit D_006E3850 gives for the
   difficulty, the row base and the kind of lock-pick the room item is (ITEM_LOCKPICK_I to ITEM_LOCKPICK_P); 0 for
   any other item. The door zones subtract it from the lock's strength.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Lockpick_RollProgress(s16 base, u8 index) {
    u16 id = gRoomItemId[index][0];
    s16 *table;
    s32 range;

    if (id < ITEM_LOCKPICK_I || id > ITEM_LOCKPICK_P) {
        return 0;
    }
    table = D_006E3850[gGameDifficulty[0] & 3];
    if ((u32)(id - ITEM_LOCKPICK_I) >= 4) {
        return 0;
    }
    range = table[base + (id - ITEM_LOCKPICK_I) * 8] + 1;
    return random_number(1) % range;
}
