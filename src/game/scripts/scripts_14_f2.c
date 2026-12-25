// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > scripts > scripts_14_f2.c */
/* File 2's room script ops (instructions of the small program each room carries to run its events): the next
   routine, taking an item, the message op, a room flag test, room object flags, a kind 5 zone by difficulty, and
   partners (moving them, their actions, giving them items). Each op gets the numbers after its code (args[0],
   args[1] ...) and answers 0 to go on, 1 when it set the next instruction itself, or 2 when an if failed and it
   jumped.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"
#include "ver.h"
#include "batch_gameplay_step.h"
#include "game_scripts_types.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "game_scripts_f2_decls.h"
#include "game_items_room_items_decls.h"
#include "world_state.h"

extern s8 gCharacterCount;
void Zone_ResetKind5(Zone *z);
void func_7EA9E0(DrawObjFull *o, u16 a);
void func_7DA650(DrawObjFull *o, u16 a);


typedef struct {
    s8 active;
    u8 unk1;
    u8 id;
    u8 unk3[0x1D];
    s32 flags;
    u8 unk24[0x1C];
} RoomExtraSlot;

extern RoomExtraSlot gRoomObjects[16];

/* Room script op 0x07: ends this routine (one of the script's numbered parts) and jumps to the start of the next.
   Returns 1 (it set the next instruction itself).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Script_NextRoutine(u32 *args) {
    gScript.entry[(u8)gScript.cur]++;
    gScript.pc[(u8)gScript.cur] = gScript.base[(u8)gScript.cur][gScript.entry[(u8)gScript.cur]];
    return 1;
}

/* Room script op 0x35: takes item args[0] from whoever holds it (Item_TakeFromHolder). Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Script_TakeItem(u32 *args) {
    Item_TakeFromHolder(*(s16 *)args);
    return 0;
}

/* Room script op 0x62: shows a message (args[0] to args[4]: which text and how). When our character is in no state to
   see it (status bits 0x30), a stock message (D_007251E0) shows once instead and our character is marked out. With
   status bits 0x140 the message still shows when bits 0x30 are set too; otherwise they mark our character out with no
   message. A character marked out is then killed (kill_player_actor). Returns 0 (the script goes on).
   Name: worked out from what it does.
   How the games differ: File 1's Scr_Message tests bits 0x80 and 0x120 and calls Player_ForceDead.
   Games: File 2 only.
   Versions: Japanese. */
s32 Scr_MessageF2(u32 *args) {
    EventMsg m;

    if (gPlayers[gGame.playerNo].status & 0x30) {
        if (gGame.msgPlaying == 0) {
            args = D_007251E0;
            gGame.ownCharOut = 1;
        } else {
            return 0;
        }
    }
    gGame.msgPlaying = 1;
    if (gPlayers[gGame.playerNo].status & 0x140) {
        if (gPlayers[gGame.playerNo].status & 0x30) {
            m.v[0] = args[0];
            m.v[1] = args[1];
            m.v[2] = args[2];
            m.v[3] = args[3];
            m.v[4] = args[4];
            m.v[7] = 0;
            m.v[6] = 0;
            m.v[5] = 0;
            Msg_Queue(&m);
        } else {
            gGame.ownCharOut = 1;
        }
    } else {
        m.v[0] = args[0];
        m.v[1] = args[1];
        m.v[2] = args[2];
        m.v[3] = args[3];
        m.v[4] = args[4];
        m.v[7] = 0;
        m.v[6] = 0;
        m.v[5] = 0;
        Msg_Queue(&m);
    }
    if (gGame.ownCharOut != 0) {
        kill_player_actor(0);
    }
    D_0048BF50[0] = 0;
    return 0;
}

/* Room script op 0xB8, an if: passes when bit args[1] of room args[0]'s flag word (column 0 of gRoomState) is set and
   args[2] is not 0, or clear and args[2] is 0. When the test fails it skips to the matching else or endif and returns 2
   (the script reads on from there); when it passes it returns 0.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_0066FFF0(u32 *args) {
    s32 row = args[0];
    s32 bit = args[1];
    s32 v = args[2];
    u16 *w;

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        w = &gRoomState[row][0];
        if (!(*w & (1 << bit))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        w = &gRoomState[row][0];
        if (*w & (1 << bit)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0xC5: sets flag 0x10 of the room object (a thing you can push or stand on) with id args[0] (0 to 15).
   Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Script_SetGridFlag10(u8 *args) {
    u8 id = args[0];
    s16 i;
    RoomExtraSlot *s;

    if (id < 0 || id >= 0x10) {
        return 0;
    }
    for (i = 0, s = gRoomObjects; i < 16; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags |= 0x10;
            break;
        }
    }
    return 0;
}

/* Room script op 0xC7: sets flag 0x20 of the room object (a thing you can push or stand on) with id args[0] (0 to 15).
   Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Script_SetGridFlag20(u8 *args) {
    u8 id = args[0];
    s16 i;
    RoomExtraSlot *s;

    if (id < 0 || id >= 0x10) {
        return 0;
    }
    for (i = 0, s = gRoomObjects; i < 16; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags |= 0x20;
            break;
        }
    }
    return 0;
}

/* Room script op 0xC8: sets flag 0x40 of the room object (a thing you can push or stand on) with id args[0] (0 to 15).
   Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Script_SetGridFlag40(u8 *args) {
    u8 id = args[0];
    s16 i;
    RoomExtraSlot *s;

    if (id < 0 || id >= 0x10) {
        return 0;
    }
    for (i = 0, s = gRoomObjects; i < 16; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags |= 0x40;
            break;
        }
    }
    return 0;
}

/* Room script op 0x135: switches on the kind 5 zone (a spot the player can check) with id args[0], giving it the one of
   args[1] to args[4] picked by the difficulty, and starts its repeating effect when it was off and 0x308096 is set.
   Nothing happens when this player does not control their own character, when the pick is -1, is already in the scene's
   file list, or is meant for another character (the top half of the number: 8 is anyone). Returns 0 (the script goes
   on).
   Name: worked out from what it does.
   How the games differ: File 1's copy (scripts.c) picks one of the four at random through a difficulty table, and stops
   at 8 in the list.
   Games: File 2 only.
   Versions: Japanese. */
s32 Scr_ArmZoneRandom(u32 *args) {
    Zone *z;
    s32 id = args[0];
    s32 c[4];
    s32 *e;
    s32 i;
    u32 k;

    c[0] = args[1];
    c[1] = args[2];
    c[2] = args[3];
    c[3] = args[4];
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    if (is_locally_controlled_actor(&gPlayers[gGame.playerNo]) == 0) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id != id) {
                z = z->next;
            } else {
                e = &c[gGameDifficulty[0]];
                if (*e == -1) {
                    return 0;
                }
                for (i = 0; i < gWorldState.fileCount; i++) {
                    if (gWorldState.files[i] == *(u16 *)e) {
                        return 0;
                    }
                }
                k = (*e & 0xFFFF0000) >> 16;
                if (k != 8 && k != gPlayers[gGame.playerNo].character) {
                    return 0;
                }
                if (z->on == 0) {
                    if (*(u8 *)0x308096 != 0) {
                        create_periodic_effect_task(z);
                    }
                }
                Zone_ResetKind5(z);
                z->on = 1;
                z->unk32--;
                z->unk52 = *(u16 *)e | 0x4000;
                return 0;
            }
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Room script op 0x1A2: moves computer-controlled partner args[0] to room args[1], entry point args[2], starts it
   afresh standing still, and sets it walking the way from there when one is known; then it enters or leaves the room. A
   partner moved to a room other than ours is hidden. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
s32 script_op_warp_partner_to_room(s32 *args) {
    DrawObjFull *o;
    s32 room;
    s32 place;
    s32 move;

    room = args[1];
    place = args[2];
    o = &gPlayers[args[0]];
    if (o->active == 0 || o->isNpc == 0) {
        return 0;
    }
    o->room = room;
    o->waitPlace = place;
    func_7D7050(o->pos, room, place);
    func_7EA9E0(o, 0);
    func_7DA650(o, 0);
    /* Not in our room: hide it, with no fade. */
    if (o->room != gOptionsRoom[0]) {
        o->visible = 0; /* not drawn */
        o->flags &= 0xFFFF3FFF;
        o->fadeStep = 0;
        o->fadeTime = 0;
        o->fadeColor = -1;
    }
    o->motionKind = 0; /* what others see it doing: nothing special */
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    move = func_7D9630(room, place);
    if (move != -1) {
        o->moveWay = move;
        o->goalPlace = place;
        o->goalRoom = room;
        if (Partner_TakeWayToRoom(o, 1) == -1) {
            return 0;
        }
    }
    Partner_EnterOrLeaveRoom(o, 1);
    return 0;
}

/* Room script op 0x1A3: gives computer-controlled partner args[0] reaction args[1] and heading args[2] (0x1000 is a
   full turn), starting it afresh. A partner in another room is hidden, and, when it is not player 0, reaction 0x25
   starts at once. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
s32 script_op_set_partner_action(s32 *args) {
    DrawObjFull *o;
    s32 who = args[0];
    s32 reaction = args[1];
    s16 heading = *(s16 *)&args[2];

    o = &gPlayers[who];

    if (o->active == 0 || o->isNpc == 0) {
        return 0;
    }
    o->reactionPending = 1;
    o->reaction = reaction;
    o->rot[1] = heading;
    /* Not in our room: hide it, with no fade. */
    if (o->room != gOptionsRoom[0]) {
        o->visible = 0; /* not drawn */
        o->flags &= 0xFFFF3FFF;
        o->fadeStep = 0;
        o->fadeTime = 0;
        o->fadeColor = -1;
    }
    o->motionKind = 0; /* what others see it doing: nothing special */
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    if (who != 0) {
        if (gOptionsRoom[0] != o->room) {
            switch (reaction) {
            case 0x25:
                Char_StartReaction(o);
                break;
            }
        }
    }
    func_7EA9E0(o, 0);
    func_7DA650(o, 0);
    return 0;
}

/* Room script op: makes item args.item for the computer-controlled partner in player place args.player and hands it
   over with count args.count (func_7E9040). Nothing happens for a negative id, a player place out of range, or a player
   who is not a partner. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 script_op_give_slot_partner_item(GiveItemArgs *args) {
    s16 who = args->player;
    s16 id = args->item;
    s16 param = args->param;
    s16 count = args->count;
    DrawObjFull *obj;
    ItemSlot *item;

    if (id < 0) {
        return 0;
    }
    if (who < 0 || who >= gCharacterCount) {
        return 0;
    }
    obj = &gPlayers[who];
    if (obj == NULL || obj->active == 0 || obj->isNpc == 0) {
        return 0;
    }
    item = ItemSlot_NewOwned(who, id, param);
    if (item == NULL) {
        return 0;
    }
    func_7E9040(obj, item->index, count);
    return 0;
}

/* Room script op: as script_op_give_slot_partner_item, for the first active partner playing character args[0] (0 to 7);
   item args[1], count args[3]. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 script_op_give_partner_item(s16 *args) {
    s8 who = args[0];
    s16 arg = args[4];
    s16 count = args[6];
    DrawObjFull *obj = NULL;
    ItemSlot *item;
    s32 i;
    s16 id = args[2];

    if (id < 0) {
        return 0;
    }
    if (who < 0 || who > 7) {
        return 0;
    }
    for (i = 0; i < gCharacterCount; i++) {
        if (gPlayers[i].active != 0 && who == gPlayers[i].character) {
            obj = &gPlayers[i];
            break;
        }
    }
    if (obj == NULL || obj->active == 0 || obj->isNpc == 0) {
        return 0;
    }
    item = ItemSlot_NewOwned(i, id, arg);
    if (item == NULL) {
        return 0;
    }
    func_7E9040(obj, item->index, count);
    return 0;
}
