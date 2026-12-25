// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > game flow > door_zones.c */
/* Doors: what happens when someone steps up to one.

   The two functions here decide which move the character makes at the door (open it, find it locked, unlock it with a
   key, pick the lock and so on), where the character stands for that move, and what is noted for the other players. The
   move is written as a "door action" number, counted from the door type's first one (the table D_0023A8F0): 1 open, 3
   unlock with a key, 5 locked, 9 unlock without a key, 0x18 open together, 0x21 to 0x25 pick the lock, 0x27 the door is
   in use. Doors that are walked through without a move use 0x1A and 0x29.

   Each room keeps six lists of door flags, one on/off mark per door (ROOM_WORD; door_flags.c calls them columns):
   word 0 locked (a key or a lock-pick clears it); word 2 locked from this side (a door of mode 2 the player locks and
   unlocks by hand, door actions 0x1D and 0x1E; Door_SetLockedTold), and a player's touch then does nothing; word 3 in
   use by someone; word 1 set by the machine whose player is using the door; word 5 not known yet (a set mark stops
   a lock-pick from wearing the lock down, and stops the in-use mark for a door opened together).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "enums/actor_type.h"
#include "game.h"
#include "npc.h"
#include "options.h"
#include "room.h"
#include "tentacle_tip.h"
#include "vu0.h"
#include "door_zones.h"

#define ROOM_WORD(n) (gRoomState[gOptions.room][n])     /* this room's flags of a kind, a bit per door */
#define CALL_ARG(p) VER((p)->callArg, (p)->callArg2)
#define WALK_ON VER(168.0f, 140.0f)

/* Answers not 0 when one of the room's door flag lists (w) has door number bit's mark on. Zone_OnDoorTouched and
   Zone_StepDoor use it for every door flag test.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline s32 has_bit(u16 w, s32 bit) {
    return w & (1 << bit);
}

/* Decides what happens when someone steps up to a door that has no other side (one that does not lead to another room).

   What the player sees: the character opens the door, finds it locked (with a line of text), unlocks it with the
   right key, or works on it with a lock-pick.
   When the game runs it: when a character touches the door's trigger.
   In: p, the door and who touched it. Out: nothing; the character gets its door action, the place and heading to stand
   at, and "doorPending" to start the move.

   A door's mode says how it is used: 0 an ordinary door, 1 and 3 walked through, 2 a door the player locks and unlocks
   by hand. Its kind says how its lock works: 2 a key or a lock-pick, 5 opened by two players together, 6 a lock-pick
   only. The numbers in brackets are door actions (the list at the top of this file).
   A player:
        nothing happens if the door is open (gDoorOpen not 0) or locked from this side (word 2); a door of mode 2
        is ignored only when gDoorOpen is 1, and skips the word 2 test
        a kind 5 door: our own player starts opening it together (0x18), if nobody is using the door
        a locked door (word 0) of mode 0, by its kind: kind 2, with a lock-pick in hand (the four lock-pick items,
        0x19E to 0x1A1) start picking (0x21), with the right key unlock it (3); kind 6, each try takes some of the
        lock's strength, and at 0 it opens (0x25), else the try fails with a sound (0x23); any other kind: unlock
        without a key when the door asks for none (9), else "locked" (5) with the door's line of text. A locked door
        of any other mode gets action 0: nothing happens
        an unlocked door, by its mode: 0 open it (1), or "in use" (0x27) when someone else is at it; 1 and 3 walk
        through (0x1A, 0x29); 2 lock or unlock it (0x1D, 0x1E) and note the lock for the other players
   A partner (NPC): "locked" or "open" only. An enemy: by whether the door is open and locked, with its own places to
   stand for a few enemy types (zombie and others).

   How the games differ: File 2 also notes which door part was touched (doorSide) in several places, and has one more
   enemy type in the list.

   Name: worked out from what it does. Row 2 of the zone kinds' table (D_006D6D00) holds it.
   Games: Both games.
   Versions: Japanese. */
void Zone_OnDoorTouched(DoorPanel *p) {
    f32 pos[3];
    f32 dir[3];
    DrawObjFull *o = p->actor;
    s32 told = 0;
    u16 held;

    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        if (p->mode == 2) {
            if (gDoorOpen[p->slot][0] == 1) {
                return;
            }
        } else {
            if (gDoorOpen[p->slot][0] != 0) {
                return;
            }
            if (has_bit(ROOM_WORD(2), p->slot)) {
                return;
            }
        }
        o->doorId = p->slot;
        if (p->kind == 5) {
            if (o->kind == gGame.playerNo && p->mode == 0 && gDoorOpen[p->slot][0] == 0 &&
                !has_bit(ROOM_WORD(3), p->slot)) {
                o->doorPending = 1;
                o->doorId = p->slot;
                o->doorSide = p->id;
                o->doorAction = D_0023A8F0[p->door] + 0x18;
                if (!has_bit(ROOM_WORD(5), p->slot)) {
                    FlagWord_SetTold(gOptions.room, p->slot, 3);
                }
                D_00476DC5[gGame.playerNo] = 1;
                if (is_locally_controlled_actor(o)) {
                    ROOM_WORD(1) |= (u16)(1 << p->slot);
                }
            } else {
                return;
            }
        } else if (has_bit(ROOM_WORD(0), p->slot)) {
            if (p->mode != 0) {
                o->doorAction = 0;
            } else {
                switch (p->kind) {
                case 2:
                    held = gRoomItemId[o->usedSlot][0];
                    if (held >= 0x19E && held < 0x1A2) {
                        o->doorAction = D_0023A8F0[p->door] + 0x21;
                        o->doorPending = 1;
                        p->hp = 200;
#ifdef VERSION_F2
                        o->doorSide = p->id;
#endif
                        if (is_locally_controlled_actor(o)) {
                            ROOM_WORD(1) |= (u16)(1 << p->slot);
                        }
                        ItemMenu_CloseStatus();
                    } else if (p->item == held) {
                        if (is_locally_controlled_actor(o)) {
                            RoomCamera_SetOverride(1);
                            TimedText_ShowMode2Delayed(2, 40, 60);
                            ROOM_WORD(1) |= (u16)(1 << p->slot);
                        }
                        o->doorAction = D_0023A8F0[p->door] + 3;
                        o->doorPending = 1;
#ifdef VERSION_F2
                        o->doorSide = p->id;
#endif
                        FlagWord_ClearTold(gOptions.room, p->slot, 0);
                        Char_UseItemById(o, p->item);
                        ItemMenu_CloseStatus();
                    } else {
                        o->doorAction = 0;
#ifdef VERSION_F2
                        o->doorPending = 0;
#endif
                    }
                    break;
                case 6:
                    if (p->hp != 0) {
                        if (!has_bit(ROOM_WORD(5), p->slot)) {
                            p->hp -= (s16)Lockpick_RollProgress(p->power, o->usedSlot);
                        }
                        if (p->hp <= 0) {
                            o->doorAction = D_0023A8F0[p->door] + 0x25;
                            if (is_locally_controlled_actor(o)) {
                                TimedText_ShowMode2Delayed(2, 30, 40);
                            }
                            FlagWord_ClearTold(gOptions.room, p->slot, 0);
                            o->doorPending = 1;
#ifdef VERSION_F2
                            o->doorSide = p->id;
#endif
                        } else {
                            o->doorAction = D_0023A8F0[p->door] + 0x23;
                            o->doorPending = 0;
#ifdef VERSION_F2
                            o->doorSide = p->id;
#endif
                            request_bank1_sound_no_owner(((TentacleModelView *)o->model)->bones[15]->world[3],
                                                         Door_ChooseSoundCode((u8)p->part, VER(1, 5)));
                        }
                    }
                    break;
                default:
                    if (is_locally_controlled_actor(o)) {
                        RoomCamera_SetOverride(1);
                        ROOM_WORD(1) |= (u16)(1 << p->slot);
                    }
                    if (p->item == -2) {
                        if (is_locally_controlled_actor(o)) {
                            TimedText_ShowMode2Delayed(2, 40, 60);
                        }
                        o->doorAction = D_0023A8F0[p->door] + 9;
                        FlagWord_ClearTold(gOptions.room, p->slot, 0);
                    } else {
                        o->doorAction = D_0023A8F0[p->door] + 5;
                        if (is_locally_controlled_actor(o)) {
                            if (p->text != 0xFFFF) {
                                TimedText_ShowMode0Delayed(p->text, 20, 40, 3);
                            }
                            RoomCamera_SetOverride(1);
                            ROOM_WORD(1) |= (u16)(1 << p->slot);
                        }
                    }
                    o->doorPending = 1;
#ifdef VERSION_F2
                    o->doorSide = p->id;
#endif
                    break;
                }
            }
            o->atDoor = 0;
        } else {
            if (p->kind == 2 || p->kind == 6) {
                return;
            }
            switch (p->mode) {
            case 0:
                if (is_locally_controlled_actor(o)) {
                    RoomCamera_SetOverride(1);
                    ROOM_WORD(1) |= (u16)(1 << p->slot);
                }
                if (has_bit(ROOM_WORD(3), p->slot)) {
                    o->doorAction = D_0023A8F0[p->door] + 0x27;
                    if (is_locally_controlled_actor(o)) {
                        TimedText_ShowMode2Delayed(1, 40, 60);
                    }
                } else {
                    o->doorAction = D_0023A8F0[p->door] + 1;
                    FlagWord_ClearTold(gOptions.room, p->slot, 3);
                }
                told = 1;
                break;
            case 1:
                if (is_locally_controlled_actor(o)) {
                    RoomCamera_SetOverride(1);
                    ROOM_WORD(1) |= (u16)(1 << p->slot);
                }
                o->walkOn = WALK_ON;
                o->doorAction = 0x1A;
                told = 1;
                break;
            case 2:
                if (gDoorOpen[p->slot][0] == 0) {
                    route_eight_byte_type_seven_three((u8)gOptions.room, (u8)p->slot, 1);
                    Door_SetLockedTold(gOptions.room, p->slot, 1);
                    o->doorAction = 0x1D;
                } else {
                    route_eight_byte_type_seven_three((u8)gOptions.room, (u8)p->slot, 0);
                    Door_SetLockedTold(gOptions.room, p->slot, 0);
                    o->doorAction = 0x1E;
                }
                break;
            case 3:
                if (is_locally_controlled_actor(o)) {
                    RoomCamera_SetOverride(1);
                    ROOM_WORD(1) |= (u16)(1 << p->slot);
                }
                o->walkOn = WALK_ON;
                o->doorAction = 0x29;
                told = 1;
                break;
            default:
                return;
            }
            o->doorPending = 1;
            o->atDoor = 0;
            o->doorId = p->slot;
            o->doorSide = p->id;
        }
        flmatGetTrans(pos, &D_00470090.partMtx[p->part].m[0][0]);
        /* Where to stand: the door part's place, plus an offset for this door type turned the way the door faces (one
           set of offsets for walking through, one for standing at the door). */
        if (o->doorAction == 0x1A || o->doorAction == 0x29) {
            flvecApplyMat33(dir, &gDoorWalkOffsets[p->door].x, &D_00470090.partMtx[p->part].m[0][0]);
        } else {
            flvecApplyMat33(dir, &gDoorStandOffsets[p->door].x, &D_00470090.partMtx[p->part].m[0][0]);
        }
        /* The door asked for a call to the session code when used for the first time: do it once. */
        if (told != 0 && p->call == 1) {
            p->call = -1;
            set_missing_session_flag((CALL_ARG(p) & 0xF000) >> 12, CALL_ARG(p) & 0x1FF);
        }
        break;
    case ACTOR_TYPE_NPC:
        o->atDoor = 0;
        o->doorId = p->slot;
        o->doorSide = p->id;
#ifdef VERSION_F2
        o->doorPending = 1;
#endif
        if (has_bit(ROOM_WORD(0), p->slot)) {
            o->doorAction = D_0023A8F0[p->door] + 5;
        } else {
            o->doorAction = D_0023A8F0[p->door] + 1;
        }
        flmatGetTrans(pos, &D_00470090.partMtx[p->part].m[0][0]);
        if (o->doorAction == 0x1A || o->doorAction == 0x29) {
            flvecApplyMat33(dir, &gDoorWalkOffsets[p->door].x, &D_00470090.partMtx[p->part].m[0][0]);
        } else {
            flvecApplyMat33(dir, &gDoorStandOffsets[p->door].x, &D_00470090.partMtx[p->part].m[0][0]);
        }
        break;
    case ACTOR_TYPE_ENEMY:
        switch (gDoorOpen[p->slot][0]) {
        case 0:
            if (has_bit(ROOM_WORD(0), p->slot)) {
                o->doorAction = D_0023A8F0[p->door] + 0x27;
            } else {
                switch (p->mode) {
                case 0:
                    if (has_bit(ROOM_WORD(2), p->slot)) {
                        o->doorAction = 7;
                    } else if (has_bit(ROOM_WORD(3), p->slot)) {
                        o->doorAction = D_0023A8F0[p->door] + 0x27;
                    } else {
                        o->doorAction = D_0023A8F0[p->door] + 1;
                    }
                    break;
                case 1:
                    o->walkOn = 168.0f;
                    o->doorAction = 0x1A;
                    break;
                case 2:
                    break;
                case 3:
                    o->walkOn = 168.0f;
                    o->doorAction = 0x29;
                    break;
                default:
                    return;
                }
            }
            flmatGetTrans(pos, &D_00470090.partMtx[p->part].m[0][0]);
            switch (o->kind) {
            case 1:
            case 0x16:
            case 0x1B:
            case 0x29:
#ifdef VERSION_F2
            case 0x2D:
#endif
#ifndef VERSION_F2
                if (o->doorAction == 0x27 || o->doorAction == 0x28) {
                    flvecApplyMat33(dir, &gDoorEnemyOffsetsLocked[p->door].x, &D_00470090.partMtx[p->part].m[0][0]);
                } else
#endif
                {
                    flvecApplyMat33(dir, &gDoorEnemyOffsets[p->door].x, &D_00470090.partMtx[p->part].m[0][0]);
                }
                break;
            }
            o->doorPending = 1;
            break;
        case 1:
            return;
        case 2:
            o->doorAction = 7;
            o->doorPending = 1;
            flmatGetTrans(pos, &D_00470090.partMtx[p->part].m[0][0]);
            switch (o->kind) {
            case 1:
            case 0x16:
            case 0x1B:
            case 0x29:
#ifdef VERSION_F2
            case 0x2D:
#endif
                flvecApplyMat33(dir, &gDoorEnemyOffsets[p->door].x, &D_00470090.partMtx[p->part].m[0][0]);
                break;
            }
            break;
        }
        break;
    }
    Vec3_Add(o->standPos, pos, dir);
    o->standHeading = p->heading;
#ifndef VERSION_F2
    o->doorPending = 1;
#endif
    o->doorModel = p->part;
}

/* Decides what happens when someone steps up to a door between two rooms.

   What the player sees: the same moves as at any door; a player who opens it goes through into the next room.
   When the game runs it: when a character touches the door's trigger.
   In: z, the door and who touched it. Out: nothing; the character gets its door action, the place and heading to stand
   at, and "doorPending" to start the move.
   How it differs from Zone_OnDoorTouched: a change to the lock is noted for the door's other side too (in the next
   room); our own player who opens it has the next room and its door noted for the room change (its "at a door" mark,
   atDoor, set to 1); a partner who opens it gets the next room and door as well. "doorPending" is the character's
   "start the door move" mark.

   How the games differ: File 2 has no doors of state 2 (the hand-worked lock) here, and a door that has been broken
   down gets a door action of its own (0x33).

   Name: worked out from what it does. Row 0 of the zone kinds' table (D_006D6D00) holds it.
   Games: Both games.
   Versions: Japanese. */
void Zone_StepDoor(DoorZone *z) {
    DrawObjFull *o = z->who;
    f32 v[4];
    f32 m[4];

    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
#ifndef VERSION_F2
        if (z->state == 2) {
            if (gDoorOpen[z->id][0] == 1) {
                return;
            }
        } else
#endif
        if (gDoorOpen[z->id][0] != 0) {
            return;
        } else if (has_bit(ROOM_WORD(2), z->id)) {
            return;
        }
        o->doorId = z->id;
        if (z->kind == 5) {
            if (o->kind == gGame.playerNo && z->state == 0 && gDoorOpen[z->id][0] == 0 &&
                !has_bit(ROOM_WORD(3), z->id)) {
            o->doorPending = 1;
            o->doorSide = 0xFF;
            o->doorAction = D_0023A8F0[z->type] + 0x18;
            if (!has_bit(ROOM_WORD(5), z->id)) {
                FlagWord_SetTold(gOptions.room, z->id, 3);
                FlagWord_SetTold(z->room2, z->id2, 3);
            }
            D_00476DC5[gGame.playerNo] = 1;
            if (is_locally_controlled_actor(o) != 0) {
                ROOM_WORD(1) |= (u16)(1 << z->id);
            }
            } else {
                return;
            }
        } else if (has_bit(ROOM_WORD(0), z->id)) {
            if (z->state != 0) {
                o->doorAction = 0;
            } else {
                switch (z->kind) {
                case 2: {
                    u16 it = gRoomItemId[o->usedSlot][0];
                    if (it >= 0x19E && it < 0x1A2) {
                        o->doorAction = D_0023A8F0[z->type] + 0x21;
                        o->doorPending = 1;
                        z->lock = 200;
                        if (is_locally_controlled_actor(o) != 0) {
                            ROOM_WORD(1) |= (u16)(1 << z->id);
                        }
                        ItemMenu_CloseStatus();
                    } else if (z->key == it) {
                        if (is_locally_controlled_actor(o) != 0) {
                            RoomCamera_SetOverride(1);
                            TimedText_ShowMode2Delayed(2, 0x28, 0x3C);
                            ROOM_WORD(1) |= (u16)(1 << z->id);
                        }
                        o->doorAction = D_0023A8F0[z->type] + 3;
                        o->doorPending = 1;
                        FlagWord_ClearTold(gOptions.room, z->id, 0);
                        if (z->linked != 0) {
                            FlagWord_ClearTold(z->room2, z->id2, 0);
                        }
                        Char_UseItemById(o, z->key);
                        ItemMenu_CloseStatus();
                    } else {
                        o->doorAction = 0;
                    }
                    break;
                }
                case 6:
                    if (z->lock == 0) {
                        break;
                    }
                    if (!has_bit(ROOM_WORD(5), z->id)) {
                        z->lock -= (s16)Lockpick_RollProgress(z->power, o->usedSlot);
                    }
                    if (z->lock <= 0) {
                        o->doorAction = D_0023A8F0[z->type] + 0x25;
                        FlagWord_ClearTold(gOptions.room, z->id, 0);
                        if (is_locally_controlled_actor(o) != 0) {
                            TimedText_ShowMode2Delayed(2, 0x28, 0x3C);
                        }
                        if (z->linked != 0) {
                            FlagWord_ClearTold(z->room2, z->id2, 0);
                        }
                        o->doorPending = 1;
                    } else {
                        o->doorAction = D_0023A8F0[z->type] + 0x23;
                        o->doorPending = 0;
                        request_bank1_sound_no_owner(((TentacleModelView *)o->model)->bones[15]->world[3],
                                                         Door_ChooseSoundCode((u8)z->model, VER(1, 5)));
                    }
                    break;
                default:
            if (is_locally_controlled_actor(o)) {
                RoomCamera_SetOverride(1);
                ROOM_WORD(1) |= (u16)(1 << z->id);
            }
                    if (z->key == -2) {
                        o->doorAction = D_0023A8F0[z->type] + 9;
                        if (is_locally_controlled_actor(o) != 0) {
                            TimedText_ShowMode2Delayed(2, 0x28, 0x3C);
                        }
                        FlagWord_ClearTold(gOptions.room, z->id, 0);
                        if (z->linked != 0) {
                            FlagWord_ClearTold(z->room2, z->id2, 0);
                        }
                    } else {
                        o->doorAction = D_0023A8F0[z->type] + 5;
                        if (is_locally_controlled_actor(o) != 0) {
                            if (z->text != 0xFFFF) {
                                TimedText_ShowMode0Delayed(z->text, 0x14, 0x28, 3);
                            }
                            RoomCamera_SetOverride(1);
                            ROOM_WORD(1) |= (u16)(1 << z->id);
                        }
                    }
                    o->doorPending = 1;
                    break;
                }
            }
            o->atDoor = 0;
        } else {
            if (z->kind == 2 || z->kind == 6) {
                return;
            }
            switch (z->state) {
            case 0:
                if (is_locally_controlled_actor(o)) {
#ifdef VERSION_F2
                    if (gDoorBroken[z->id][0] == 0) {
                        RoomCamera_SetOverride(1);
                    }
#else
                    RoomCamera_SetOverride(1);
#endif
                    ROOM_WORD(1) |= (u16)(1 << z->id);
                }
                if (has_bit(ROOM_WORD(3), z->id)) {
                    o->doorAction = D_0023A8F0[z->type] + 0x27;
                    if (is_locally_controlled_actor(o) != 0) {
                        TimedText_ShowMode2Delayed(1, 0x28, 0x3C);
                    }
                } else {
#ifdef VERSION_F2
                    FlagWord_ClearTold(gOptions.room, z->id, 3);
                    FlagWord_ClearTold(z->room2, z->id2, 3);
                    if (gDoorBroken[z->id][0] != 0) {
                        o->doorAction = D_0023A8F0[z->type] + 0x33;
                    } else {
                        o->doorAction = D_0023A8F0[z->type] + 1;
                        if (o->kind == gGame.playerNo) {
                            o->atDoor = 1;
                        }
                    }
#else
                    o->doorAction = D_0023A8F0[z->type] + 1;
                    FlagWord_ClearTold(gOptions.room, z->id, 3);
                    FlagWord_ClearTold(z->room2, z->id2, 3);
                    if (o->kind == gGame.playerNo) {
                        o->atDoor = 1;
                    }
#endif
                }
                break;
            case 1:
                if (is_locally_controlled_actor(o)) {
                    RoomCamera_SetOverride(1);
                    ROOM_WORD(1) |= (u16)(1 << z->id);
                }
                o->walkOn = WALK_ON;
                o->doorAction = 0x1A;
                o->atDoor = 1;
                break;
#ifndef VERSION_F2
            case 2:
                if (gDoorOpen[z->id][0] == 0) {
                    route_eight_byte_type_seven_three((u8)gOptions.room, (u8)z->id, 1);
                    Door_SetLockedTold(gOptions.room, z->id, 1);
                    route_eight_byte_type_seven_three((u8)z->room2, (u8)z->id2, 1);
                    o->doorAction = 0x1D;
                } else {
                    route_eight_byte_type_seven_three((u8)gOptions.room, (u8)z->id, 0);
                    Door_SetLockedTold(gOptions.room, z->id, 0);
                    route_eight_byte_type_seven_three((u8)z->room2, (u8)z->id2, 0);
                    o->doorAction = 0x1E;
                }
                break;
#endif
            case 3:
                if (is_locally_controlled_actor(o)) {
                    RoomCamera_SetOverride(1);
                    ROOM_WORD(1) |= (u16)(1 << z->id);
                }
                o->walkOn = WALK_ON;
                o->doorAction = 0x29;
                o->atDoor = 1;
                break;
            default:
                return;
            }
            o->doorPending = 1;
            o->doorSide = 0xFF;
            if (o->atDoor != 0 && is_locally_controlled_actor(o) != 0) {
                gGame.unk35 = z->id2;
                gGame.unk37 = 1;
                gOptions.unk20 = gOptions.scenario;
                gOptions.nextRoom = z->room2;
            }
        }
        flmatGetTrans(v, &D_00470090.partMtx[z->model].m[0][0]);
        if (o->doorAction == 0x1A || o->doorAction == 0x29) {
            flvecApplyMat33(m, &gDoorWalkOffsets[z->type].x, &D_00470090.partMtx[z->model].m[0][0]);
        } else {
            flvecApplyMat33(m, &gDoorStandOffsets[z->type].x, &D_00470090.partMtx[z->model].m[0][0]);
        }
        if (z->call == 1 && o->atDoor == 1) {
            z->call = -1;
            set_missing_session_flag((CALL_ARG(z) & 0xF000) >> 12, CALL_ARG(z) & 0x1FF);
        }
        break;
    case ACTOR_TYPE_NPC:
        if (gDoorOpen[z->id][0] != 0) {
            return;
        }
        o->doorId = z->id;
        o->doorSide = 0xFF;
        if (has_bit(ROOM_WORD(0), z->id)) {
            o->doorAction = D_0023A8F0[z->type] + 5;
            o->atDoor = 0;
        } else {
#ifdef VERSION_F2
            switch (z->state) {
            case 0:
                o->doorAction = D_0023A8F0[z->type] + 1;
                ((Npc *)o)->nextDoorId = z->id2;
                ((Npc *)o)->nextRoom = z->room2;
                o->atDoor = 1;
                break;
            case 1:
                o->walkOn = 140.0f;
                o->doorAction = 0x1A;
                ((Npc *)o)->nextDoorId = z->id2;
                ((Npc *)o)->nextRoom = z->room2;
                o->atDoor = 1;
                break;
            case 3:
                o->walkOn = 140.0f;
                o->doorAction = 0x29;
                ((Npc *)o)->nextDoorId = z->id2;
                ((Npc *)o)->nextRoom = z->room2;
                o->atDoor = 1;
                break;
            default:
                return;
            }
#else
            o->doorAction = D_0023A8F0[z->type] + 1;
            ((Npc *)o)->nextDoorId = z->id2;
            ((Npc *)o)->nextRoom = z->room2;
            o->atDoor = 1;
#endif
        }
        flmatGetTrans(v, &D_00470090.partMtx[z->model].m[0][0]);
        if (o->doorAction == 0x1A || o->doorAction == 0x29) {
            flvecApplyMat33(m, &gDoorWalkOffsets[z->type].x, &D_00470090.partMtx[z->model].m[0][0]);
        } else {
            flvecApplyMat33(m, &gDoorStandOffsets[z->type].x, &D_00470090.partMtx[z->model].m[0][0]);
        }
        o->doorPending = 1;
        break;
    case ACTOR_TYPE_ENEMY:
        switch (gDoorOpen[z->id][0]) {
        case 0:
            if (has_bit(ROOM_WORD(0), z->id)) {
                o->doorAction = D_0023A8F0[z->type] + 0x27;
            } else {
                switch (z->state) {
                case 0:
                    if (has_bit(ROOM_WORD(2), z->id)) {
                        o->doorAction = 7;
                    } else if (has_bit(ROOM_WORD(3), z->id)) {
                        o->doorAction = D_0023A8F0[z->type] + 0x27;
                    } else {
                        o->doorAction = D_0023A8F0[z->type] + 1;
                    }
                    break;
                case 1:
                    o->walkOn = 168.0f;
                    o->doorAction = 0x1A;
                    break;
                case 2:
                    break;
                case 3:
                    o->walkOn = 168.0f;
                    o->doorAction = 0x29;
                    break;
                default:
                    return;
                }
            }
            flmatGetTrans(v, &D_00470090.partMtx[z->model].m[0][0]);
            switch (o->kind) {
            case 1:
            case 0x16:
            case 0x29:
#ifdef VERSION_F2
            case 0x2D:
#endif
#ifndef VERSION_F2
                if (o->doorAction == 0x27 || o->doorAction == 0x28) {
                    flvecApplyMat33(m, &gDoorEnemyOffsetsLocked[z->id2].x, &D_00470090.partMtx[z->room2].m[0][0]);
                } else
#endif
                {
                    flvecApplyMat33(m, &gDoorEnemyOffsets[z->id2].x, &D_00470090.partMtx[z->room2].m[0][0]);
                }
                break;
            }
            o->doorPending = 1;
            break;
        case 1:
            return;
        case 2:
            o->doorAction = 7;
            o->doorPending = 1;
            flmatGetTrans(v, &D_00470090.partMtx[z->model].m[0][0]);
            switch (o->kind) {
            case 1:
            case 0x16:
            case 0x29:
#ifdef VERSION_F2
            case 0x2D:
#endif
                flvecApplyMat33(m, &gDoorEnemyOffsets[z->type].x, &D_00470090.partMtx[z->model].m[0][0]);
                break;
            }
            break;
        }
        break;
    }
    Vec3_Add(o->standPos, v, m);
    o->standHeading = (u16)(z->dir - 0x8000);
    o->doorModel = z->model;
}
