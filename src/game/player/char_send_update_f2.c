/* FILE 2 ONLY | game > player > char_send_update_f2.c */
/* Telling the other players' machines what our own character does, in File 2. File 1's copy is in
   motion_bind_and_door_walk.c. */

#include "common.h"
#include "char_send_update_f2.h"
#include "enums/actor_type.h"

/* (Online) tells the other players' machines what our own character is doing. Only the character this machine plays
   sends anything.
   kind 1: its action, place, heading, health, status and room, how far the virus is, the items in its hand and in use,
     its aim, the room object it pushes and who it aims at. First it takes the marks for standing and aiming (status
     bits 0x60000) off and, when the session mode is 1, rolls its weapon's chance of double damage for the next eight
     hits, so every machine uses the same rolls;
   kind 7: what it did with items this frame;
   kind 9: where the room object it pushes is;
   kind 0: nothing is sent. No caller uses another kind: that would send a message with nothing filled in.
   The player sees nothing here; the others see our character move and act on their screens.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_SendOwnUpdate(DrawObjFull *o, u8 kind) {
    CharUpdateMsg m;
    s32 pri = 4;

    if (!is_session_submode_1_or_2()) {
        return;
    }
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        if (o->kind != gGame.playerNo) {
            return;
        }
        break;
    default:
        return;
    }
    m.unk3 = 0;
    m.unk2 = 0;
    switch (kind) {
    case 0:
        return;
    case 1:
        pri = 4;
        o->status &= ~0x60000;
        if (get_session_mode_byte() == 1) {
            o->doubleDamageRolls =
                roll_eight_chances((ActorD *)o, (u16)o->weaponKind, D_00726F9C[(u16)o->weaponKind][0]);
        }
        m.kind = kind;
        m.len = 44;
        m.u.state.act[0] = o->act[0];
        m.u.state.act[1] = o->act[1];
        m.u.state.act[2] = o->act[2];
        m.u.state.act[3] = o->act[3];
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
        m.u.state.unkC80 = o->unk_C80;
        m.u.state.unkCB0 = o->pushObject;
        m.u.state.aimPitch = o->aimPitch;
        m.u.state.unkCDC = o->aimedAt;
        m.u.state.unkCAA[0] = o->loadItem;
        m.u.state.unkCAA[1] = o->loadWith;
        m.u.state.chance = o->doubleDamageRolls;
        if (o->flags & 0x20000000) {
            m.u.state.flag29 = 1;
        } else {
            m.u.state.flag29 = 0;
        }
        break;
    case 7:
        m.kind = kind;
        m.len = 12;
        pri = 4;
        m.u.item.events = o->itemEvents;
        m.u.item.itemA = o->itemA;
        m.u.item.itemB = o->itemB;
        m.u.item.holder = o->itemHolder;
        m.u.item.unkDA5 = o->unkDA5;
        m.u.item.useItem = o->useItem;
        break;
    case 9:
        m.kind = kind;
        m.len = 8;
        m.u.push.object = o->pushObject;
        m.u.push.x = gRoomObjects[o->pushObject].unk16;
        m.u.push.y = gRoomObjects[o->pushObject].unk17;
        m.u.push.unk3 = gRoomObjects[o->pushObject].unk1B;
        break;
    }
    Session_SendMessage(o->kind + 1, (u8 *)&m, 0, pri);
}
