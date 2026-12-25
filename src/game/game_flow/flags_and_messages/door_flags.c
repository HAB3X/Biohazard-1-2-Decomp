/* BOTH GAMES | game > game flow > flags and messages > door_flags.c */
/* The flag words of rooms and doors, what ends a character's interaction with a door, and how much a lock-pick wears
   a lock down (Lockpick_RollProgress).
   Each room keeps six flag lists ("columns", gWorldState.rooms[room][col]). Each list holds one on/off mark for each
   door or switch number (0 to 15) of the room. What the columns hold, as the code reads them (door_zones.c agrees):
     0 locked: a key or a lock-pick clears it    3 in use: set at both ends of a door while someone goes through
     1 set by the machine whose player is at     4 a switch is on (Switch_PlayByFlag)
       the door (not read here)
     2 locked from this side: a door a player    5 not known; a set mark stops a lock-pick from wearing the lock
       locks and unlocks by hand (door mode 2;     down
       Door_SetLockedTold); players' touches then do nothing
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

extern u8 D_004747C0[][0x60];   /* per door: its record; byte 1 is gDoorOpen, 0 while the door is shut */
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

/* Clears the mark of one door or switch (bit, 0 to 15) in one of room row's six flag lists (col; the top of this file
   lists what each holds). Its Told version, the room counters, room scripts and the network flag messages call it;
   the player sees the door or switch change state (for example a door no longer locked).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void FlagWord_Clear(s32 row, s32 bit, s32 col) {
    gWorldState.rooms[row][(u8)col] &= ~(1 << bit);
}

/* Sets the mark of one door or switch (bit, 0 to 15) in one of room row's six flag lists (col). Its Told version,
   room scripts and the network flag messages call it; the player sees the door or switch change state.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void FlagWord_Set(s32 row, s32 bit, s32 col) {
    gWorldState.rooms[row][(u8)col] |= 1 << bit;
}

/* Locks from this side (on 1) or unlocks door bit of room row and tells the other players. This is column 2, the lock
   a player works by hand on a door of mode 2 (door actions 0x1D lock and 0x1E unlock); a key lock is column 0. The
   door zones call it when the player locks or unlocks such a door.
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

/* Sets the mark of one door or switch (bit) in flag list col of room row and tells the other players. The door zones,
   the room switches and the room script command Scr_FlagWordSetTold call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void FlagWord_SetTold(s32 row, s32 bit, s32 col) {
    FlagWord_Set(row, bit, col);
    Net_SendFlagWord(row, bit, 1, col);
}

/* Clears the mark of one door or switch (bit) in flag list col of room row and tells the other players (for example
   when a key unlocks a door). The door zones and Door_ClearInUseTold call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void FlagWord_ClearTold(s32 row, s32 bit, s32 col) {
    FlagWord_Clear(row, bit, col);
    Net_SendFlagWord(row, bit, 0, col);
}

/* Marks door number bit of room row as no longer in use (the in-use list, column 3) and tells the other players, when
   a character has gone through it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Door_ClearInUseTold(u8 row, u8 bit) {
    FlagWord_ClearTold(row, bit, 3);
}

/* When character o leaves the door it stood at: for our own player (byte 3 of o is its player number), marks that door
   (byte 0xAD0, its door number) as no longer in use and, when the door leads to another room (zone kind 0), the door on
   the other side too (the zone's bytes 0x44 and 0x48 hold that room and its door number). It also clears our player's
   "opening a door together" mark (D_00476DC5, set by the door zones for doors of kind 5). The room switches' update
   and the push steps call it when a character steps away from a door.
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
   walk): Char_StartReaction (player.c) runs the reaction table's function for it on the next frame. The reaction
   numbers are slots of that table; player/reaction_steps.c lists them. Jobs, doors and item uses call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Actor_QueueReaction(DrawObjFull *o, u8 code) {
    o->reactionPending = 1;
    o->reaction = code;
}

/* Ends a character's walk through an open door (gDoorOpen, byte 1 of its record, not 0): marks the door and the one it
   leads to as no longer in use (as Door_ReleaseForPlayer does), then queues reaction 0x12, the after-door reaction
   (slot 0x12 of the reaction table). The reaction steps call it; the player sees the character finish going through.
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

/* Calls Door_EndInteraction, nothing else: a second name the door-entry and push steps call when a door walk ends
   (the original has it as a function of its own, so the decomp keeps it).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Door_EndInteractionAdapter(void *o) {
    Door_EndInteraction(o);
}

/* When a character's door walk ends: queues reaction 0x12 (the after-door reaction) when its door is open (gDoorOpen
   not 0), else reaction 0x27 when that door is not locked (its column 0 mark clear). Door actions 0x2A, 0x2B and 0x2C
   (door_zones.c lists the door actions) queue nothing. The door-entry and push steps call it.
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
/* Shows switch chan of the current room in the state its flag says (its mark in column 4, "switch is on"): the
   switch's "on" animation (0x1D) when it is on, its "off" animation (0xC) when it is off. First it clears a byte of the
   switch's record that its animation also clears (D_004747CB). Switches of other rooms only keep their flag. The
   network flag messages call it when another player turns a switch, so you see the switch move on your screen too.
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

/* Locks from this side (on 1) or unlocks door bit of room room (column 2, the hand-worked lock; not told to the
   others). In the current room it also starts a small job (a task: code the game runs each frame) that holds the
   door's model in a pose, so the door shows its new state. The network flag messages and the model pose tasks call
   it when another player locks or unlocks such a door.
   Name: worked out from what it does.
   @bug: for a door that is not kind 0 or 2 it never picks a model number, so it uses whatever number was left over.
   Code note: match: the code keeps that unset model number, and writes the clearing mask the original's way.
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
/* Answers which door sound to play: sound 0xB of the sound bank for sound slot 0, 0xD for slot 1, each 8 further on
   when model sel (the door's model number) is of model kind 1 (D_00472F10). The door zones and Door_PlayDoorSound pass
   it on; you hear the door (for example the click of a lock-pick try that fails). Which sounds these numbers are is
   not known yet.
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

/* How far one try of a lock-pick wears a lock down: a random number from 0 up to a limit from the table D_006E3850,
   picked by the difficulty, the lock's row (base, its power) and which of the four lock-pick items the room item is
   (ITEM_LOCKPICK_I, _S, _W or _P); 0 for any other item. The door zones subtract it from the lock's strength, set to
   200 when the character starts picking; at 0 the lock opens. You see the character work at the lock until it gives.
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
