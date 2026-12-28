// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > send_char_update.c */
/* Online: telling the other machines about a character this one runs, in messages of a few kinds (char_update_msg.h).
   In an offline game the parts that concern other characters are done here at once.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "enums/actor_type.h"
#include "game.h"
#include "npc.h"
#include "object.h"
#include "options.h"
#include "thing.h"
#include "game_player_decls.h"
#include "send_char_update.h"

/* MARK_STANDING: marks in the status whether the character is in a standing step (File 1 mark 0x8000000; File 2 mark
   0x20000, and mark 0x40000 when it also aims), so the other machines know (the receiver then glides the character
   to its place instead of putting it there). match: (kept this way to rebuild the original exactly) a macro, as the
   original reads the status again after each test. */
#ifdef VERSION_F2
#define MARK_STANDING(o)                    \
    if (Char_NeedsPeriodicSync(o)) {                 \
        o->status |= 0x20000;               \
    } else {                                \
        o->status &= ~0x20000;              \
    }                                       \
    if (o->status & 0x20000) {              \
        if (Char_IsAiming((ActorD *)o)) {             \
            o->status |= 0x40000;           \
        } else {                            \
            o->status &= ~0x40000;          \
        }                                   \
    } else {                                \
        o->status &= ~0x40000;              \
    }
#else
#define MARK_STANDING(o)                    \
    if (Char_IsStandingStep(o)) {           \
        o->status |= 0x8000000;             \
    } else {                                \
        o->status &= ~0x8000000;            \
    }
#endif

/* Tells the other machines something about a character this machine runs: this machine's own player, or a
   computer character marked as run here (status bit 0x10000000; File 2 0x80000). The message kinds:
     1   its whole state (step, place, health, status, items, aim, virus band)
     2   where it is (and its status)
     3   the door it goes through          4   what it picks up
     5   the hit it took (who hit it, how hard, which way)
     6   where it is moved to (File 2: the held item and a count of shots used)
     7   what happens to items between characters
     8   a joint action with another character
     9   the room object it pushes          10, 12, 15  what it carries
     11  what it says (and whether its virus gauge is at 90% or more)
     14  its health                         0, 13  nothing is sent
   Sends only in an online game (gOptions.unk3B, the session's sub-mode, is 1 or 2), not while a message plays, not
   while mark 4 is set in the character's status (File 2: 0x200; what sets it is not worked out yet), and not a kind 1
   or 5 message right after another of the same kind (D_0023BF0C, the kind last sent; player_room_start.c and others
   clear it). Offline, kinds 7 and 8 do their part for the other character at
   once instead.
   Runs whenever a character's step changes or something above happens: steps call it as they start (as "send its
   new step"). In: o, the character; kind, as above. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2's messages pack the place differently (kind 1: x and z as whole numbers), kind 6
   sends the held item and its shots used instead of where it is moved, kind 9 adds a byte of the object, kind 11
   one more byte, and in session mode 1 File 2 first rolls the character's next eight critical hits
   (roll_eight_chances: eight rolls against the weapon's chance, D_00726F9C, plus the character's critical-hit chance)
   and sends them in kind 1, so every machine agrees which hits are critical. Message
   lengths are in bytes.

   Games: Both games.
   Versions: Japanese. */
void Char_SendUpdate(DrawObjFull *o, u8 kind) {
    CharUpdateMsg m;
    s32 pri = 4;
    DrawObjFull *p;

    if (is_session_submode_1_or_2() && gGame.msgPlaying == 0) {
        /* Only characters this machine runs. */
        switch (o->type) {
        case ACTOR_TYPE_PLAYER:
            if (o->kind != gGame.playerNo) {
                return;
            }
            break;
        case ACTOR_TYPE_NPC:
            if (!(o->status & VER(0x10000000, 0x80000))) {
                return;
            }
            break;
        default:
            return;
        }
        if (!(o->status & VER(4, 0x200)) && D_0023BF0C != kind) {
            m.unk3 = 0;
            m.unk2 = 0;
            /* Fill the message for its kind; pri is how urgent it is (2 for a place, 4 for the rest). */
            switch (kind) {
            case 0:
                return;
            /* Kind 1: the whole state, 0x2C bytes; a computer character adds its model. */
            case 1:
                pri = 4;
                MARK_STANDING(o); /* standing or not, for the receiver (see the macro) */
#ifdef VERSION_F2
                if (get_session_mode_byte() == 1) {
                    o->doubleDamageRolls = roll_eight_chances((ActorD *)o, (u16)o->weaponKind,
                                                            D_00726F9C[(u16)o->weaponKind][0]);
                }
#endif
                m.kind = kind;
                m.len = 0x2C;
                m.u.state.act[0] = o->act[0];
                m.u.state.act[1] = o->act[1];
                m.u.state.act[2] = o->act[2];
                m.u.state.act[3] = o->act[3];
#ifdef VERSION_F2
                m.u.state.x = o->pos[0];
                m.u.state.y = o->pos[1];
                m.u.state.z = o->pos[2];
                m.u.state.heading = o->rot[1];
                m.u.state.hp = o->hp;
                m.u.state.status = o->status;
                m.u.state.room = o->room;
                m.u.state.virusBand = Player_GetVirusBandLocal();
                m.u.state.handItem = o->handItem;
                m.u.state.useItem = o->useItem;
                /* bytes not named yet, sent as they are: unkC80 (byte 0xC80), unkCB0 (the pushed object), and
                   unkCDC below (0xFF when an aim starts or ends) */
                m.u.state.unkC80 = o->unkC80[0];
                m.u.state.unkCB0 = o->unkCB0;
                m.u.state.aimPitch = o->aimPitch;
                m.u.state.unkCDC = o->unkCDC;
                m.u.state.unkCAA[0] = o->loadItem;
                m.u.state.unkCAA[1] = o->loadWith;
                m.u.state.chance = o->doubleDamageRolls;
#else
                m.u.state.room = o->room;
                m.u.state.x = o->pos[0];
                m.u.state.y = o->pos[1];
                m.u.state.z = o->pos[2];
                m.u.state.heading = o->rot[1];
                m.u.state.hp = o->hp;
                m.u.state.status = o->status;
                m.u.state.handItem = o->handItem;
                m.u.state.useItem = o->useItem;
                /* bytes not named yet, sent as they are: unkC80 (byte 0xC80), unkCB0 (the pushed object), and
                   unkCDC below (0xFF when an aim starts or ends) */
                m.u.state.unkC80 = o->unkC80[0];
                m.u.state.unkCB0 = o->unkCB0;
                m.u.state.aimPitch = o->aimPitch;
                m.u.state.aimPitchAdd = o->aimPitchAdd;
                m.u.state.unkCDC = o->unkCDC;
                m.u.state.virusBand = Player_GetVirusBandLocal();
                m.u.state.unkCAA[0] = o->loadItem;
                m.u.state.unkCAA[1] = o->loadWith;
#endif
                if (o->flags & 0x20000000) {
                    m.u.state.flag29 = 1;
                } else {
                    m.u.state.flag29 = 0;
                }
                if (o->type == ACTOR_TYPE_NPC) {
                    m.u.state.npcModel = o->npcModel;
                }
                D_0023BF0C = kind;
                break;
            /* Kind 2: where it is and its status. */
            case 2:
                pri = 2;
                MARK_STANDING(o); /* standing or not, for the receiver (see the macro) */
                m.kind = kind;
#ifdef VERSION_F2
                m.len = 0x14;
                m.u.place.status = o->status;
                m.u.place.x = o->pos[0];
                m.u.place.y = o->pos[1];
                m.u.place.z = o->pos[2];
                m.u.place.heading = o->rot[1];
#else
                m.len = 0x18;
                m.u.place.x = o->pos[0];
                m.u.place.y = o->pos[1];
                m.u.place.z = o->pos[2];
                m.u.place.heading = o->rot[1];
                m.u.place.status = o->status;
#endif
                m.u.place.virusBand = Player_GetVirusBandLocal();
                break;
            /* Kind 3: the door it is going through, as the door step keeps it (doorPending). */
            case 3:
                m.kind = kind;
                pri = 4;
                m.len = 0x20;
                m.u.door = *(CharDoorMsg *)&o->doorPending;
                break;
            /* Kind 4: what it asked to pick up. */
            case 4:
                m.kind = kind;
                m.len = 8;
                pri = 4;
                m.u.pickUp = *(CharPickUpMsg *)&o->pickUpAsked;
                break;
            /* Kind 5: the hit it took: its step, place, health and status, who hit it (and who owns that), how hard,
               with which animation and weapon (File 2), and from which way. File 2 first clears status bits 0x20000
               and 0x40000 (standing and aiming). */
            case 5:
#ifdef VERSION_F2
                pri = 4;
#endif
#ifdef VERSION_F2
                o->status &= ~0x60000;
#endif
                m.kind = kind;
                m.len = VER(0x34, 0x38);
#ifndef VERSION_F2
                pri = 4;
#endif
                m.u.hit.act[0] = o->act[0];
                m.u.hit.act[1] = o->act[1];
                m.u.hit.act[2] = o->act[2];
                m.u.hit.act[3] = o->act[3];
                m.u.hit.x = o->pos[0];
                m.u.hit.y = o->pos[1];
                m.u.hit.z = o->pos[2];
                m.u.hit.heading = o->rot[1];
                m.u.hit.hp = o->hp;
#ifdef VERSION_F2
                m.u.hit.status = o->status;
                m.u.hit.room = o->room;
#else
                m.u.hit.room = o->room;
                m.u.hit.status = o->status;
#endif
                m.u.hit.hitterType = o->hitterType;
                m.u.hit.hitterIndex = o->hitterIndex;
                m.u.hit.hitterOwnerType = o->hitterOwnerType;
                m.u.hit.hitterOwnerIndex = o->hitterOwnerIndex;
                m.u.hit.hitStrength = o->hitStrength;
                m.u.hit.hitMotion = o->hitMotion;
                m.u.hit.unk14C = o->unk14C;
                m.u.hit.hitKind = o->hitKind;
#ifdef VERSION_F2
                m.u.hit.hitWeapon = o->hitWeapon;
#endif
                m.u.hit.hitFlags = o->hitFlags;
                m.u.hit.virusBand = Player_GetVirusBandLocal();
                m.u.hit.hitDir = *(Vec3 *)o->hitDir;
                m.u.hit.partner = o->partner;
                if (o->type == ACTOR_TYPE_NPC) {
                    m.u.hit.npcModel = o->npcModel;
                }
                D_0023BF0C = kind;
                break;
            /* Kind 6: File 1 where it is being moved to and the heading; File 2 the held item and its shots used. */
            case 6:
                m.kind = kind;
                m.len = VER(0x14, 8);
                pri = 4;
#ifdef VERSION_F2
                m.u.move.handItem = o->handItem;
                m.u.move.unkFB0 = o->unk_FB0[0];
#else
                m.u.move.x = o->moveStart[0];
                m.u.move.y = o->moveStart[1];
                m.u.move.z = o->moveStart[2];
                m.u.move.heading = o->moveHeading;
#endif
                break;
            /* Kind 7: what happens to items between characters. Offline, it also tells the other player at once to
               take the item: item event 1 (to itemB) and 0x100 (to the holder) with the item, at height 0; event 4
               (to the holder) at height 1. */
            case 7:
                m.kind = kind;
                m.len = 0xC;
                pri = 4;
                m.u.item.events = o->itemEvents;
                m.u.item.itemA = o->itemA;
                m.u.item.itemB = o->itemB;
                m.u.item.holder = o->itemHolder;
                m.u.item.unkDA5 = o->unkDA5;
                m.u.item.useItem = o->useItem;
                if (is_session_offline() == 1) {
                    if ((o->itemEvents & 1) && o->itemB) {
                        gPlayers[o->itemB - 1].pickUpAsked = 2;
                        gPlayers[o->itemB - 1].pickUpHeight = 0;
                        gPlayers[o->itemB - 1].pickUpItem = o->pickUpItem;
                    }
                    if ((o->itemEvents & 4) && o->itemHolder) {
                        gPlayers[o->itemHolder - 1].pickUpAsked = 2;
                        gPlayers[o->itemHolder - 1].pickUpHeight = 1;
                    }
                    if ((o->itemEvents & 0x100) && o->itemHolder) {
                        gPlayers[o->itemHolder - 1].pickUpAsked = 2;
                        gPlayers[o->itemHolder - 1].pickUpHeight = 0;
                        gPlayers[o->itemHolder - 1].pickUpItem = o->pickUpItem;
                    }
                }
                break;
            /* Kind 8: a joint action with another character (unkC64). Offline, it is written straight into the other
               character (a player, or a computer character found by model when the top bit 0x8000 is set); none
               found: nothing is sent. */
            case 8:
                m.kind = kind;
                m.len = 0xC;
                pri = 4;
                m.u.joint = *(CharJointMsg *)&o->unkC64;
                if (is_session_offline() == 1) {
                    switch ((m.u.joint.with & 0x8000) >> 15) {
                    case 0:
                        p = (DrawObjFull *)&gPlayers[m.u.joint.with & 0x7FFF];
                        break;
                    case 1:
                        p = Npc_FindInUseByModel(m.u.joint.with & 0x7FFF);
                        break;
                    }
                    if (p == NULL) {
                        return;
                    }
                    *(CharJointMsg *)&p->unkC64 = m.u.joint;
                    p->unkC66 = o->kind;
                }
                break;
            /* Kind 9: the room object it pushes and where that object is on the grid. */
            case 9:
                m.kind = kind;
                m.len = 8;
                pri = 4;
                m.u.push.object = o->unkCB0;
                m.u.push.x = gRoomObjects[o->unkCB0].x;
                m.u.push.y = gRoomObjects[o->unkCB0].y;
#ifdef VERSION_F2
                m.u.push.unk3 = gRoomObjects[o->unkCB0].unk1B;
#endif
                break;
            /* Kind 10: the item being loaded and what with, and its four carried items. */
            case 10:
                pri = 4;
                m.kind = kind;
                m.len = VER(0x10, 0xC);
                m.u.carry.unkCAA[0] = o->loadItem;
                m.u.carry.unkCAA[1] = o->loadWith;
                flMemcpy(m.u.carry.items, o->items, 4);
                break;
            /* Kind 11: what it says: the talk entry, who listens, what was picked, and whether its virus gauge is at
               90% or more (kept in unk_DB8 too). */
            case 11:
                m.kind = kind;
                m.len = 0x14;
                pri = 4;
                m.u.talk.entry = o->talkEntry;
                m.u.talk.listener = o->listener;
                m.u.talk.listenerPlayer = o->listenerPlayer;
                m.u.talk.unkDC1 = VER(o->unkDC1, (u8)o->unkDC1);
                m.u.talk.picked = o->talkPicked;
                m.u.talk.cmd = o->talkCmd;
#ifdef VERSION_F2
                m.u.talk.unk5F = o->unkDD4;
#endif
                m.u.talk.infected = Player_GetVirusPercent() >= 90.0f ? 1 : 0;
                o->unk_DB8 = m.u.talk.infected;
                break;
            /* Kind 12: its four carried items. */
            case 12:
                pri = 4;
                m.kind = kind;
                m.len = 8;
                flMemcpy(m.u.items, o->items, 4);
                break;
            case 13:
                return;
            /* Kind 14: its status and health. */
            case 14:
                m.kind = kind;
                m.len = 0xC;
                pri = 4;
                m.u.health.status = o->status;
                m.u.health.hp = o->hp;
                break;
            /* Kind 15: its four extra items (from extraItems[1]). */
            case 15:
                pri = 4;
                m.kind = kind;
                m.len = 8;
                flMemcpy(m.u.items, &o->extraItems[1], 4);
                break;
            }
            /* Send it, with the player's number + 1 (a computer character: the room's first owner + 1) and the
               urgency. */
            switch (o->type) {
            case ACTOR_TYPE_PLAYER:
                Session_SendMessage(o->kind + 1, &m, 0, pri);
                break;
            case ACTOR_TYPE_NPC:
                Session_SendMessage(get_first_room_owner(gOptions.room) + 1, &m, 0, pri);
                break;
            }
        }
    }
}
